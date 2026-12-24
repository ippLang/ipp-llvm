#!/usr/bin/env python3
"""Clean-code check of this repository (docs/entwurf.md, section 9.1, "Prüfung"); the CTest test clean-code.

1. Self-test: every sample tests/clean-code/samples/*.cpp.sample names the one finding it must produce (or "none")
   in its first line, "// clean-code-sample: expect <finding>" or "// clean-code-sample: expect <finding> as <path>".
   The samples are checked with clang-tidy (-x c++, --config-file=.clang-tidy, so with rule 7) and with the checks
   of this script, against the sample work plan tests/clean-code/samples/arbeitsplan.md.sample. "as <path>" checks
   the sample with the clang-tidy arguments of a file at <path> (e.g. under tests/, without magic numbers); without
   it the arguments of a file under src/ are used. Every header in tests/clean-code/samples/include/ names its
   finding of the checks of this script in the same way, and "as <path>" decides whether it counts as a file under
   tests/; a clang-tidy finding in it belongs to the including sample.
2. clang-tidy with .clang-tidy on every .cpp file under src/ and tests/ (except the samples), with the compiler flags
   of compile_commands.json in the build folder; for files under tests/ without readability-magic-numbers
   (rule 7 does not apply there). CLion's clang-tidy comes without clang's own headers (stddef.h …), so the folder
   of these headers of the build's compiler is added with --compiler-headers.
3. The checks of this script on every .cpp and .h file under src/ and tests/ (except the samples):
   rule 5 (at most 500 lines per file), the two texts of rule 2 after NOLINTNEXTLINE(readability-function-size)
   ("dispatcher" and "length approved by the owner on <DD.MM.YYYY>: <reason>"), every approval of a longer function
   (with the complete line below it) in docs/arbeitsplan.md, part 2.3, and that the character sequence NOLINT occurs
   nowhere else: also not inside a word (XNOLINT) or a string literal, because clang-tidy obeys it there as well
   (docs/entwurf.md, section 9.1, "Prüfung"). Code that needs this text writes "NO" "LINT". A .h file that no .cpp
   file includes, directly or indirectly, is a finding too, because clang-tidy never sees it. For a .h file outside
   tests/ only .cpp files outside tests/ count, because the runs for files under tests/ do not check rule 7. Which
   headers were included is what clang itself reports in the runs of item 2 (option -H).

Exit code: 0 without findings, 1 with findings, 77 (skipped) if clang-tidy does not exist, e.g. when ctest runs
outside CLion's Flatpak sandbox.
"""

import argparse
import concurrent.futures
import json
import os
import re
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

EXIT_PASSED = 0
EXIT_FAILED = 1
EXIT_SKIPPED = 77

MAX_FILE_LINES = 500
SAMPLES_FOLDER = Path("tests/clean-code/samples")
SAMPLE_HEADERS_FOLDER = SAMPLES_FOLDER / "include"
SAMPLE_PLAN = SAMPLES_FOLDER / "arbeitsplan.md.sample"
WORK_PLAN = Path("docs/arbeitsplan.md")
CHECKED_FOLDERS = (Path("src"), Path("tests"))
FOLDERS_WITHOUT_MAGIC_NUMBERS = (Path("tests"),)

SAMPLE_EXPECTATION = re.compile(r"^// clean-code-sample: expect (\S+)(?: as (\S+))?$")
SAMPLE_DEFAULT_LOCATION = Path("src/sample.cpp")
NO_FINDING = "none"
# Every automatic rule has a sample that violates it and one at the allowed boundary (task M0.2, item 5).
REQUIRED_SAMPLE_EXPECTATIONS = {
    NO_FINDING, "function-size-lines", "function-size-nesting", "function-size-parameters", "magic-number",
    "braces", "file-length", "nolint-text", "nolint-approval", "not-included",
}
SUPPRESSION_WORD = "NOLINT"

DISPATCHER_SUPPRESSION = "// NOLINTNEXTLINE(readability-function-size): dispatcher"
APPROVAL_SUPPRESSION = re.compile(
    r"// NOLINTNEXTLINE\(readability-function-size\): length approved by the owner on "
    r"(\d{2}\.\d{2}\.\d{4}): (.+)")

# "<path>:<line>:<column>: error: <text> [<checks>]"; a diagnostic about the command line has no location.
CLANG_TIDY_DIAGNOSTIC = re.compile(
    r"^(?:(?P<path>.+?):(?P<line>\d+):\d+: )?(?P<severity>warning|error|note): (?P<text>.*?)"
    r"(?: \[(?P<checks>[^\]]+)\])?$")
# "<one dot per include level> <path>": what clang's option -H writes to standard error for every included header.
INCLUDED_HEADER = re.compile(r"^\.+ (.+)$", re.MULTILINE)
FUNCTION_SIZE_NOTES = (
    ("lines including whitespace and comments", "function-size-lines"),
    ("nesting level", "function-size-nesting"),
    ("parameters (threshold", "function-size-parameters"),
)
CHECK_KINDS = {
    "readability-magic-numbers": "magic-number",
    "readability-braces-around-statements": "braces",
}


@dataclass(frozen=True)
class Finding:
    """One violation: file, line, kind (e.g. "magic-number") and the message."""
    path: str
    line: int
    kind: str
    text: str

    def __str__(self):
        return f"{self.path}:{self.line}: {self.kind}: {self.text}"


@dataclass(frozen=True)
class TidyResult:
    """The result of one clang-tidy run: its findings and the paths of all headers it read."""
    findings: list
    headers: set


@dataclass(frozen=True)
class HeadersRead:
    """The resolved paths of the headers that clang-tidy read: in any run, and in the runs with
    readability-magic-numbers (those for .cpp files outside tests/)."""
    in_any_run: set
    with_magic_numbers: set


@dataclass(frozen=True)
class Approval:
    """One row of docs/arbeitsplan.md, part 2.3: an approved longer function."""
    file: str
    function_line: str
    date: str
    reason: str


# ---- clang-tidy ----------------------------------------------------------------------------------------------------

def kind_of_clang_tidy_finding(checks, notes):
    """Maps a clang-tidy diagnostic to a finding kind; readability-function-size is split by its notes."""
    check = checks.split(",")[0]
    if check == "readability-function-size":
        kinds = [kind for note in notes for marker, kind in FUNCTION_SIZE_NOTES if marker in note]
        return kinds or ["function-size-other"]
    return [CHECK_KINDS.get(check, check)]


def location_of(match, checked_file, source_dir):
    """The file of a diagnostic relative to the repository (absolute outside it) and its line; the checked file and
    line 0 for a diagnostic without location."""
    if match["path"] is None:
        return checked_file, 0
    path = Path(match["path"]).resolve()
    shown = path.relative_to(source_dir).as_posix() if source_dir in path.parents else str(path)
    return shown, int(match["line"])


def parse_clang_tidy_output(output, checked_file, source_dir):
    """Turns the warnings and errors of clang-tidy (with their notes) into findings."""
    diagnostics = []
    for line in output.splitlines():
        match = CLANG_TIDY_DIAGNOSTIC.match(line)
        if not match:
            continue
        if match["severity"] == "note":
            if diagnostics:
                diagnostics[-1]["notes"].append(match["text"])
            continue
        path, line_number = location_of(match, checked_file, source_dir)
        diagnostics.append({"path": path, "line": line_number, "text": match["text"],
                            "checks": str(match["checks"] or "clang-tidy"), "notes": []})
    return [Finding(diagnostic["path"], diagnostic["line"], kind,
                    diagnostic["text"] + "".join(f"; {note}" for note in diagnostic["notes"]))
            for diagnostic in diagnostics
            for kind in kind_of_clang_tidy_finding(diagnostic["checks"], diagnostic["notes"])]


def run_clang_tidy(command, checked_file, source_dir):
    """Runs one clang-tidy command and returns its result; a failure without a parsed finding is a finding too."""
    result = subprocess.run(command, capture_output=True, text=True, check=False)
    findings = parse_clang_tidy_output(result.stdout + result.stderr, checked_file, source_dir)
    if result.returncode != 0 and not findings:
        output = INCLUDED_HEADER.sub("", result.stdout + result.stderr).strip()
        findings.append(Finding(checked_file, 0, "clang-tidy-failed", f"exit code {result.returncode}: {output}"))
    return TidyResult(findings, set(INCLUDED_HEADER.findall(result.stderr)))


def run_in_parallel(jobs, source_dir):
    """Runs (command, relative path) jobs of clang-tidy in parallel; returns the result of each job, in job order."""
    with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 1) as executor:
        return list(executor.map(lambda job: run_clang_tidy(job[0], job[1], source_dir), jobs))


def is_under_tests(location):
    """True if rule 7 does not apply to a file at `location` (relative to the repository)."""
    return any(folder in location.parents for folder in FOLDERS_WITHOUT_MAGIC_NUMBERS)


def resolved_headers(results):
    """The resolved paths of all headers that the clang-tidy runs with these results read."""
    return {Path(header).resolve() for header in set().union(*(result.headers for result in results))}


def headers_read(locations, results):
    """The headers that the clang-tidy runs read; the run with results[i] checked a .cpp file at locations[i]."""
    with_magic_numbers = [result for location, result in zip(locations, results) if not is_under_tests(location)]
    return HeadersRead(resolved_headers(results), resolved_headers(with_magic_numbers))


def tidy_arguments(arguments, location):
    """The clang-tidy arguments for a file at `location` (relative to the repository): the list of included headers, the
    compiler headers and, under tests/, no readability-magic-numbers (rule 7 does not apply to test code)."""
    extra = ["--extra-arg=-H"]
    if arguments.compiler_headers:
        # After every other include folder, like clang's own headers, which CLion's clang-tidy does not bring.
        extra.append(f"--extra-arg=-idirafter{arguments.compiler_headers}")
    if is_under_tests(location):
        extra.append("--checks=-readability-magic-numbers")
    return extra


# ---- Checks of this script -----------------------------------------------------------------------------------------

def count_lines(text):
    """Number of lines; a last line without line break counts as well."""
    return text.count("\n") + (0 if text == "" or text.endswith("\n") else 1)


def table_cells(row):
    """The cells of a Markdown table row, each without one enclosing pair of backticks; "\\|" is the character | inside
    a cell. Other backticks belong to the cell."""
    cells = re.split(r"(?<!\\)\|", row.strip())[1:-1]
    return [re.sub(r"^`(.*)`$", r"\1", cell.strip().replace("\\|", "|")) for cell in cells]


def read_approvals(plan_path):
    """Reads the table of docs/arbeitsplan.md, part 2.3 (columns: file, function, approved on, reason). Column function
    holds the complete source line below the approval comment."""
    approvals = []
    in_section = False
    for line in plan_path.read_text(encoding="utf-8").splitlines():
        if line.startswith("#"):
            in_section = line.startswith("### 2.3 ")
            continue
        cells = table_cells(line) if in_section and line.startswith("|") else []
        is_header_or_separator = not cells or cells[0] == "Datei" or set("".join(cells)) <= set("-: ")
        if len(cells) == 4 and not is_header_or_separator:
            approvals.append(Approval(*cells))
    return approvals


def check_file_length(relative_path, text):
    line_count = count_lines(text)
    if line_count <= MAX_FILE_LINES:
        return []
    return [Finding(relative_path, line_count, "file-length",
                    f"{line_count} lines, at most {MAX_FILE_LINES} are allowed (rule 5)")]


def is_listed_approval(relative_path, match, next_line, approvals):
    """True if part 2.3 of the work plan lists the approval (rule 2): file, date, reason and `next_line`, the complete
    line below the comment without leading and trailing whitespace, are equal. An empty line is never listed."""
    approved_line = next_line.strip()
    return approved_line != "" and Approval(relative_path, approved_line, match.group(1), match.group(2)) in approvals


def check_suppressions(relative_path, text, approvals):
    """Every line with the character sequence NOLINT, wherever it stands in the line, is one of the two whole-line
    comments of rule 2 (indentation is allowed); every approval is listed in part 2.3."""
    findings = []
    lines = text.split("\n")
    for line_number, line in enumerate(lines, start=1):
        suppression = line.lstrip()
        if SUPPRESSION_WORD not in line or suppression == DISPATCHER_SUPPRESSION:
            continue
        match = APPROVAL_SUPPRESSION.fullmatch(suppression)
        if not match or line.count(SUPPRESSION_WORD) > 1:
            findings.append(Finding(relative_path, line_number, "nolint-text",
                                    f"'{line.strip()}' is not one of the two texts of rule 2"))
        elif not is_listed_approval(relative_path, match, lines[line_number] if line_number < len(lines) else "",
                                    approvals):
            findings.append(Finding(relative_path, line_number, "nolint-approval",
                                    "the approval is missing in docs/arbeitsplan.md, part 2.3 (rule 2)"))
    return findings


def check_inclusion(source_dir, path, location, headers):
    """A .h file that clang-tidy did not read with every rule for a file at `location` is a finding: under tests/ any
    run counts, elsewhere only a run with readability-magic-numbers, so one for a .cpp file outside tests/."""
    under_tests = is_under_tests(location)
    checked_headers = headers.in_any_run if under_tests else headers.with_magic_numbers
    if path.suffix != ".h" or path.resolve() in checked_headers:
        return []
    text = ("no .cpp file of the build includes it, directly or indirectly, so clang-tidy cannot check it"
            if under_tests else
            "no .cpp file of the build outside tests/ includes it, directly or indirectly, so clang-tidy cannot check "
            "it with readability-magic-numbers (rule 7)")
    return [Finding(path.relative_to(source_dir).as_posix(), 0, "not-included", text)]


def check_with_script(source_dir, path, approvals):
    relative_path = path.relative_to(source_dir).as_posix()
    text = path.read_text(encoding="utf-8")
    return check_file_length(relative_path, text) + check_suppressions(relative_path, text, approvals)


# ---- Self-test with the samples ------------------------------------------------------------------------------------

def sample_expectation(path):
    """The expected finding of a sample and the location it is checked as; (None, default) without a first line."""
    first_line = path.read_text(encoding="utf-8").split("\n", 1)[0]
    match = SAMPLE_EXPECTATION.match(first_line)
    if not match:
        return None, SAMPLE_DEFAULT_LOCATION
    return match.group(1), Path(match.group(2)) if match.group(2) else SAMPLE_DEFAULT_LOCATION


def sample_job(source_dir, arguments, sample):
    _, location = sample_expectation(sample)
    command = [arguments.clang_tidy, "--quiet", f"--config-file={source_dir / '.clang-tidy'}"]
    command += tidy_arguments(arguments, location)
    return command + [str(sample), "--", "-x", "c++", "-std=c++20"], sample.relative_to(source_dir).as_posix()


def self_test(source_dir, arguments):
    """Checks every sample and returns the problems of the check itself (empty if it works). A clang-tidy finding in a
    header that a sample includes belongs to that sample."""
    cpp_samples = sorted((source_dir / SAMPLES_FOLDER).glob("*.cpp.sample"))
    samples = cpp_samples + sorted((source_dir / SAMPLE_HEADERS_FOLDER).glob("*.h"))
    approvals = read_approvals(source_dir / SAMPLE_PLAN)
    results = run_in_parallel([sample_job(source_dir, arguments, sample) for sample in cpp_samples], source_dir)
    tidy_findings = {sample: result.findings for sample, result in zip(cpp_samples, results)}
    headers = headers_read([sample_expectation(sample)[1] for sample in cpp_samples], results)
    problems = []
    expectations = set()
    for sample in samples:
        relative_path = sample.relative_to(source_dir).as_posix()
        expected, location = sample_expectation(sample)
        expectations.add(expected)
        found = (tidy_findings.get(sample, []) + check_with_script(source_dir, sample, approvals)
                 + check_inclusion(source_dir, sample, location, headers))
        expected_kinds = [] if expected == NO_FINDING else [expected]
        if expected is None or [finding.kind for finding in found] != expected_kinds:
            details = "".join(f"\n    {finding}" for finding in found) or " no finding"
            problems.append(f"sample {relative_path} expects {expected}, got:{details}")
    for missing in sorted(REQUIRED_SAMPLE_EXPECTATIONS - expectations):
        problems.append(f"no sample expects '{missing}'")
    return problems, len(samples)


# ---- Check of the repository ---------------------------------------------------------------------------------------

def checked_files(source_dir, suffixes):
    samples = (source_dir / SAMPLES_FOLDER).resolve()
    files = []
    for folder in CHECKED_FOLDERS:
        for path in sorted((source_dir / folder).rglob("*")):
            if path.suffix in suffixes and path.is_file() and samples not in path.resolve().parents:
                files.append(path)
    return files


def compiled_files(build_dir):
    database = build_dir / "compile_commands.json"
    entries = json.loads(database.read_text(encoding="utf-8"))
    return {Path(entry["directory"], entry["file"]).resolve() for entry in entries}


def clang_tidy_job(source_dir, arguments, path):
    relative = path.relative_to(source_dir)
    command = [arguments.clang_tidy, "--quiet", f"--config-file={source_dir / '.clang-tidy'}",
               "-p", str(arguments.build_dir.resolve())]
    return command + tidy_arguments(arguments, relative) + [str(path)], relative.as_posix()


def check_repository(source_dir, arguments):
    sources = checked_files(source_dir, {".cpp"})
    compiled = compiled_files(arguments.build_dir.resolve())
    findings = [Finding(path.relative_to(source_dir).as_posix(), 0, "not-compiled",
                        "not in compile_commands.json, so clang-tidy cannot check it")
                for path in sources if path.resolve() not in compiled]
    checked = [path for path in sources if path.resolve() in compiled]
    results = run_in_parallel([clang_tidy_job(source_dir, arguments, path) for path in checked], source_dir)
    # A diagnostic in a header included by several files is reported once.
    findings += dict.fromkeys(finding for result in results for finding in result.findings)
    headers = headers_read([path.relative_to(source_dir) for path in checked], results)
    approvals = read_approvals(source_dir / WORK_PLAN)
    all_files = checked_files(source_dir, {".cpp", ".h"})
    for path in all_files:
        findings += check_with_script(source_dir, path, approvals)
        findings += check_inclusion(source_dir, path, path.relative_to(source_dir), headers)
    return findings, len(sources), len(all_files)


def main():
    parser = argparse.ArgumentParser(description=(__doc__ or "").split("\n", 1)[0])
    parser.add_argument("--source-dir", type=Path, required=True)
    parser.add_argument("--build-dir", type=Path, required=True)
    parser.add_argument("--clang-tidy", required=True)
    parser.add_argument("--compiler-headers", help="folder with stddef.h etc. of the compiler of the build")
    arguments = parser.parse_args()
    source_dir = arguments.source_dir.resolve()
    if not os.access(arguments.clang_tidy, os.X_OK):
        print(f"clang-tidy not found at {arguments.clang_tidy} (run ctest inside CLion's Flatpak sandbox)")
        return EXIT_SKIPPED

    problems, sample_count = self_test(source_dir, arguments)
    for problem in problems:
        print(f"self-test: {problem}")
    findings, cpp_count, file_count = check_repository(source_dir, arguments)
    for finding in findings:
        print(finding)
    print(f"self-test: {sample_count} samples, {len(problems)} problems; clang-tidy on {cpp_count} .cpp files, "
          f"script checks on {file_count} .cpp/.h files: {len(findings)} findings")
    return EXIT_PASSED if not problems and not findings else EXIT_FAILED


if __name__ == "__main__":
    sys.exit(main())
