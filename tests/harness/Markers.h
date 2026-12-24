#pragma once

#include <set>
#include <string>
#include <vector>

namespace ipp::test {

/// The lines of a `.ipp` file that a marker `// expect-error` or `// expect-warning` marks.
///
/// **Sources:** test README, section *Markers* (a marker applies to the next line, also inside a block comment);
/// docs/entwurf.md, section 7, difference 2 (whitespace).
struct MarkedLines {
  const std::set<int> errorLines;
  const std::set<int> warningLines;
};

/// Finds the marked lines (numbers from 1). A line is a marker if, after removing the whitespace at its start and end,
/// it starts with `// expect-error` or `// expect-warning`; it marks the line after it.
[[nodiscard]] MarkedLines findMarkedLines(const std::vector<std::string>& lines);

/// Tells whether a file has at least one marker. A file under `invalid/` without a marker makes each of its phase tests
/// fail, like in `IppSourceFileTest.java` (`assertInvalid`, docs/entwurf.md, section 7, difference 9 (g6)).
[[nodiscard]] bool hasAnyMarker(const MarkedLines& markedLines);

} // namespace ipp::test
