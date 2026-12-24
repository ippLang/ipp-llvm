#!/usr/bin/env python3
"""Clean-code check of this repository (docs/entwurf.md, section 9.1, "Prüfung"); the CTest test clean-code.

1. Self-test: every sample tests/clean-code/samples/*.cpp.sample names the one finding it must produce (or "none")
   in its first line, "// clean-code-sample: expect <finding>" or "// clean-code-sample: expect <finding> as <path>".
   The samples are checked with clang-tidy (-x c++, --config-file=.clang-tidy, so with rule 7) and with the checks
   of this script, against the sample work plan tests/clean-code/samples/arbeitsplan.md.sample. "as <path>" checks
   the sample with the clang-tidy arguments of a file at <path> (e.g. under tests/, without magic numbers); without
   it the arguments of a file under src/ are used.
2. clang-tidy with .clang-tidy on every .cpp file under src/ and tests/ (except the samples), with the compiler flags
   of compile_commands.json in the build folder; for files under tests/ without readability-magic-numbers
   (rule 7 does not apply there). CLion's clang-tidy comes without clang's own headers (stddef.h …), so the folder
   of these headers of the build's compiler is added with --compiler-headers.
3. The checks of this script on every .cpp and .h file under src/ and tests/ (except the samples):
   rule 5 (at most 500 lines per file), the two texts of rule 2 after NOLINTNEXTLINE(readability-function-size),
   every approval of a longer function in docs/arbeitsplan.md, part 2.3, and that no comment holds another NOLINT
   form (NOLINT, NOLINTBEGIN, NOLINTEND, NOLINTNEXTLINE for another check). The word NOLINT in a string or character
   literal is not a finding (docs/entwurf.md, section 9.1, "Prüfung").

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
    "braces", "file-length", "nolint-text", "nolint-approval",
}
NOLINT_WORD = re.compile(r"\bNOLINT")

DISPATCHER_SUPPRESSION = "// NOLINTNEXTLINE(readability-function-size): Verteiler"
APPROVAL_SUPPRESSION = re.compile(
    r"^// NOLINTNEXTLINE\(readability-function-size\): Länge freigegeben vom Besitzer am "
    r"(\d{2}\.\d{2}\.\d{4}): (.+)$")

# "<path>:<line>:<column>: error: <text> [<checks>]"; a diagnostic about the command line has no location.
CLANG_TIDY_DIAGNOSTIC = re.compile(
    r"^(?:(?P<path>.+?):(?P<line>\d+):\d+: )?(?P<severity>warning|error|note): (?P<text>.*?)"
    r"(?: \[(?P<checks>[^\]]+)\])?$")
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
class Approval:
    """One row of docs/arbeitsplan.md, part 2.3: an approved longer function."""
    file: str
    function: str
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
    """Runs one clang-tidy command and returns its findings; a failure without a parsed finding is a finding too."""
    result = subprocess.run(command, capture_output=True, text=True, check=False)
    findings = parse_clang_tidy_output(result.stdout + result.stderr, checked_file, source_dir)
    if result.returncode != 0 and not findings:
        output = (result.stdout + result.stderr).strip()
        findings.append(Finding(checked_file, 0, "clang-tidy-failed", f"exit code {result.returncode}: {output}"))
    return findings


def run_in_parallel(jobs, source_dir):
    """Runs (command, relative path) jobs of clang-tidy in parallel; returns the findings of each job, in job order."""
    with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 1) as executor:
        return list(executor.map(lambda job: run_clang_tidy(job[0], job[1], source_dir), jobs))


def tidy_arguments(arguments, location):
    """The clang-tidy arguments for a file at `location` (relative to the repository): the compiler headers and, under
    tests/, no readability-magic-numbers (rule 7 does not apply to test code)."""
    extra = []
    if arguments.compiler_headers:
        # After every other include folder, like clang's own headers, which CLion's clang-tidy does not bring.
        extra.append(f"--extra-arg=-idirafter{arguments.compiler_headers}")
    if any(folder in location.parents for folder in FOLDERS_WITHOUT_MAGIC_NUMBERS):
        extra.append("--checks=-readability-magic-numbers")
    return extra


# ---- Checks of this script -----------------------------------------------------------------------------------------

def count_lines(text):
    """Number of lines; a last line without line break counts as well."""
    return text.count("\n") + (0 if text == "" or text.endswith("\n") else 1)


def table_cells(row):
    """The cells of a Markdown table row, without backticks; "\\|" is the character | inside a cell."""
    cells = re.split(r"(?<!\\)\|", row.strip())[1:-1]
    return [cell.strip().replace("\\|", "|").strip("`") for cell in cells]


def read_approvals(plan_path):
    """Reads the table of docs/arbeitsplan.md, part 2.3 (columns: file, function, approved on, reason)."""
    approvals = []
    in_section = False
    for line in plan_path.read_text(encoding="utf-8").splitlines():
        if line.startswith("#"):
            in_section = line.startswith("### 2.3 ")
            continue
        cells = table_cells(line) if in_section and line.startswith("|") else []
        is_header_or_separator = not cells or cells[0] == "Datei" or set("".join(cells)) <= set("-: ")
        if len(cells) == 4 and not is_header_or_separator:
            approvals.append(Approval(cells[0], cells[1].removesuffix("()"), cells[2], cells[3]))
    return approvals


def check_file_length(relative_path, text):
    line_count = count_lines(text)
    if line_count <= MAX_FILE_LINES:
        return []
    return [Finding(relative_path, line_count, "file-length",
                    f"{line_count} lines, at most {MAX_FILE_LINES} are allowed (rule 5)")]


def is_listed_approval(relative_path, match, next_line, approvals):
    """An approved longer function needs the same approval in part 2.3 of the work plan (rule 2)."""
    date, reason = match.group(1), match.group(2)
    for approval in approvals:
        if (approval.file, approval.date, approval.reason) == (relative_path, date, reason) \
                and approval.function and approval.function in next_line:
            return True
    return False


def end_of_literal(text, start):
    """Index after the string or character literal that starts at `start` (a quote). A raw string R"d(...)d" ends at
    its delimiter; any other literal ends at the next unescaped quote of the same kind or at the end of the line."""
    quote = text[start]
    if quote == '"' and start > 0 and text[start - 1] == "R":
        opening = text.find("(", start)
        closing = text.find(")" + text[start + 1:opening] + '"', opening) if opening != -1 else -1
        return len(text) if closing == -1 else closing + opening - start + 1
    index = start + 1
    while index < len(text) and text[index] not in (quote, "\n"):
        index += 2 if text[index] == "\\" else 1
    return min(index + 1, len(text))


def comments_of(text):
    """(line number, comment text) for every line part that is inside a // or /* */ comment."""
    comments = []
    index = 0
    while index < len(text):
        is_digit_separator = text[index] == "'" and index > 0 and text[index - 1].isalnum()
        if text.startswith("//", index) or text.startswith("/*", index):
            closing = text.find("\n", index) if text[index + 1] == "/" else text.find("*/", index + 2)
            end = len(text) if closing == -1 else closing + (0 if text[index + 1] == "/" else 2)
            first_line = text.count("\n", 0, index) + 1
            comments += [(first_line + offset, part) for offset, part in enumerate(text[index:end].split("\n"))]
            index = end
        elif text[index] in "\"'" and not is_digit_separator:
            index = end_of_literal(text, index)
        else:
            index += 1
    return comments


def check_suppressions(relative_path, text, approvals):
    """Every NOLINT in a comment is a whole-line comment with one of the two texts of rule 2; every approval is listed
    in part 2.3. NOLINT in a string or character literal is not a comment and not checked."""
    findings = []
    lines = text.split("\n")
    for line_number, comment in comments_of(text):
        line = lines[line_number - 1].strip()
        if not NOLINT_WORD.search(comment):
            continue
        match = APPROVAL_SUPPRESSION.match(line) if line == comment.strip() else None
        if line == DISPATCHER_SUPPRESSION:
            continue
        if not match:
            findings.append(Finding(relative_path, line_number, "nolint-text",
                                    f"'{line}' is not one of the two texts of rule 2"))
        elif not is_listed_approval(relative_path, match, lines[line_number] if line_number < len(lines) else "",
                                    approvals):
            findings.append(Finding(relative_path, line_number, "nolint-approval",
                                    "the approval is missing in docs/arbeitsplan.md, part 2.3 (rule 2)"))
    return findings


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
    """Checks every sample and returns the problems of the check itself (empty if it works). A finding in a header
    that a sample includes belongs to that sample."""
    samples = sorted((source_dir / SAMPLES_FOLDER).glob("*.cpp.sample"))
    approvals = read_approvals(source_dir / SAMPLE_PLAN)
    tidy_findings = run_in_parallel([sample_job(source_dir, arguments, sample) for sample in samples], source_dir)
    problems = []
    expectations = set()
    for sample, sample_findings in zip(samples, tidy_findings):
        relative_path = sample.relative_to(source_dir).as_posix()
        expected, _ = sample_expectation(sample)
        expectations.add(expected)
        found = sample_findings + check_with_script(source_dir, sample, approvals)
        expected_kinds = set() if expected == NO_FINDING else {expected}
        if expected is None or {finding.kind for finding in found} != expected_kinds:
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
    jobs = [clang_tidy_job(source_dir, arguments, path) for path in sources if path.resolve() in compiled]
    # A diagnostic in a header included by several files is reported once.
    findings += dict.fromkeys(finding for job_findings in run_in_parallel(jobs, source_dir) for finding in job_findings)
    approvals = read_approvals(source_dir / WORK_PLAN)
    all_files = checked_files(source_dir, {".cpp", ".h"})
    for path in all_files:
        findings += check_with_script(source_dir, path, approvals)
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
