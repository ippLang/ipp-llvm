#include "Markers.h"

#include "Whitespace.h"

#include <string_view>

namespace ipp::test {
namespace {

constexpr std::string_view EXPECT_ERROR = "// expect-error";
constexpr std::string_view EXPECT_WARNING = "// expect-warning";
// A marker on the line with index i (0-based) marks the line with number i + 2 (1-based).
constexpr int MARKED_LINE_OFFSET = 2;

std::set<int> linesMarkedBy(const std::vector<std::string>& lines, std::string_view marker) {
  std::set<int> markedLines;
  for(std::size_t i = 0; i < lines.size(); ++i) {
    if(stripJavaWhitespace(lines[i]).starts_with(marker)) {
      markedLines.insert(static_cast<int>(i) + MARKED_LINE_OFFSET);
    }
  }
  return markedLines;
}

} // namespace

MarkedLines findMarkedLines(const std::vector<std::string>& lines) {
  return MarkedLines{linesMarkedBy(lines, EXPECT_ERROR), linesMarkedBy(lines, EXPECT_WARNING)};
}

} // namespace ipp::test
