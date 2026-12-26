#!/usr/bin/env python3
"""Generates src/lexer/UnicodeTables.h, the code point ranges of letters and of unassigned characters.

Usage (from the root folder of the repository):

    python3 scripts/generate-unicode-tables.py <DerivedGeneralCategory.txt> src/lexer/UnicodeTables.h

The only allowed source is DerivedGeneralCategory.txt of the Unicode Character Database 15.0.0 (work plan, stage M1,
*Offene Fragen*, S6): a letter is a character of the general categories Lu, Ll, Lt, Lm and Lo (spec 2.2), and a
character of the category Cn is unassigned in Unicode 15.0. The script refuses every other file (version line and
SHA-256 are checked). It reads nothing else and writes only the output file. Adjacent ranges are merged.
"""

import hashlib
import re
import sys
from pathlib import Path

EXPECTED_VERSION_LINE = "# DerivedGeneralCategory-15.0.0.txt"
EXPECTED_SHA256 = "fe29a45c0882500e591140aaa5c4f5067e6a5d746806148af34400c48b9c06f9"
LETTER_CATEGORIES = {"Lu", "Ll", "Lt", "Lm", "Lo"}
UNASSIGNED_CATEGORY = "Cn"
RANGES_PER_LINE = 5
# "<first>[..<last>] ; <category> # <comment>"
DATA_LINE = re.compile(r"^([0-9A-F]{4,6})(?:\.\.([0-9A-F]{4,6}))?\s*;\s*([A-Za-z]{2})\s*(?:#.*)?$")
EXIT_USAGE = 2


def read_ranges(text, categories):
    """The ranges (first, last) of all code points whose category is in `categories`, sorted and merged."""
    ranges = []
    for line in text.splitlines():
        match = DATA_LINE.match(line)
        if match and match.group(3) in categories:
            first = int(match.group(1), 16)
            last = int(match.group(2), 16) if match.group(2) else first
            ranges.append((first, last))
    return merge(sorted(ranges))


def merge(sorted_ranges):
    """Merges overlapping and adjacent ranges."""
    merged = []
    for first, last in sorted_ranges:
        if merged and first <= merged[-1][1] + 1:
            merged[-1] = (merged[-1][0], max(merged[-1][1], last))
        else:
            merged.append((first, last))
    return merged


def table_lines(ranges):
    """The elements of a table, RANGES_PER_LINE ranges per line. Every code point has six hexadecimal digits, so all
    cells have the same width and clang-format (.clang-format) leaves the layout as it is."""
    cells = [f"{{0x{first:06X}, 0x{last:06X}}}," for first, last in ranges]
    return ["    " + " ".join(cells[i:i + RANGES_PER_LINE]) for i in range(0, len(cells), RANGES_PER_LINE)]


def table(name, count_name, ranges, comment):
    return ([f"/// {comment}",
             f"inline constexpr std::size_t {count_name} = {len(ranges)};",
             f"inline constexpr std::array<CodePointRange, {count_name}> {name} = {{{{"]
            + table_lines(ranges) + ["}};", ""])


def header(source_path, sha256, letters, unassigned):
    """The complete text of the generated header."""
    return "\n".join([
        "#pragma once",
        "",
        "// Generated file, do not edit. Source: DerivedGeneralCategory.txt of the Unicode Character Database, version",
        f"// 15.0.0, SHA-256 {sha256}.",
        "// Generator command (from the root folder of the repository):",
        f"//   python3 scripts/generate-unicode-tables.py {source_path} src/lexer/UnicodeTables.h",
        f"// Ranges after merging adjacent ranges: {len(letters)} letter ranges, {len(unassigned)} unassigned ranges.",
        "",
        "#include \"CodePointRange.h\"",
        "",
        "#include <array>",
        "#include <cstddef>",
        "",
        "namespace ipp::lexer {",
        "",
        *table("LETTER_RANGES", "LETTER_RANGE_COUNT", letters,
               "Code points of the general categories Lu, Ll, Lt, Lm and Lo in Unicode 15.0.0 (spec 2.2; S6)."),
        *table("UNASSIGNED_RANGES", "UNASSIGNED_RANGE_COUNT", unassigned,
               "Code points of the general category Cn (unassigned) in Unicode 15.0.0 (S6)."),
        "} // namespace ipp::lexer",
        "",
    ])


def main():
    if len(sys.argv) != 3:
        print("usage: generate-unicode-tables.py <DerivedGeneralCategory.txt> <output header>", file=sys.stderr)
        return EXIT_USAGE
    source_path, output_path = sys.argv[1], Path(sys.argv[2])
    data = Path(source_path).read_bytes()
    sha256 = hashlib.sha256(data).hexdigest()
    text = data.decode("utf-8")
    if text.split("\n", 1)[0] != EXPECTED_VERSION_LINE or sha256 != EXPECTED_SHA256:
        print(f"{source_path} is not DerivedGeneralCategory.txt 15.0.0 (SHA-256 {sha256})", file=sys.stderr)
        return EXIT_USAGE
    letters = read_ranges(text, LETTER_CATEGORIES)
    unassigned = read_ranges(text, {UNASSIGNED_CATEGORY})
    output_path.write_text(header(source_path, sha256, letters, unassigned), encoding="utf-8")
    print(f"wrote {output_path}: {len(letters)} letter ranges, {len(unassigned)} unassigned ranges")
    return 0


if __name__ == "__main__":
    sys.exit(main())
