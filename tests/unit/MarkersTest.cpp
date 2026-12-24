// Tests of finding the marked lines (test README, "Markers"; docs/entwurf.md, section 7, difference 2).

#include "Markers.h"
#include "TextLines.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

MarkedLines markedLinesOf(std::string_view text) {
  return findMarkedLines(splitLines(text));
}

TEST(Markers, expectErrorMarksTheNextLine) {
  EXPECT_EQ(markedLinesOf("// expect-error\n  str s = \"abc\n").errorLines, (std::set<int>{2}));
}

TEST(Markers, indentedMarkerCounts) {
  EXPECT_EQ(markedLinesOf("fn f() {\n  \t// expect-warning\n  i32 x;\n}\n").warningLines, (std::set<int>{3}));
}

TEST(Markers, markerAfterIdeographicSpaceCounts) {
  EXPECT_EQ(markedLinesOf("\xE3\x80\x80// expect-error\nx\n").errorLines, (std::set<int>{2}));
}

TEST(Markers, markerAfterNoBreakSpaceDoesNotCount) {
  EXPECT_TRUE(markedLinesOf("\xC2\xA0// expect-error\nx\n").errorLines.empty());
}

TEST(Markers, readmeMarkerInsideBlockCommentCounts) {
  const auto marked = markedLinesOf("#define X 1 /* the line break in this comment ends the directive\n"
                                    "// expect-error\n"
                                    "   */ + 2\n");
  EXPECT_EQ(marked.errorLines, (std::set<int>{3}));
}

TEST(Markers, markerAfterCodeOnTheSameLineDoesNotCount) {
  const auto marked = markedLinesOf("  i32 e = 1; // expect-error\n");
  EXPECT_TRUE(marked.errorLines.empty());
}

TEST(Markers, errorMarkerIsNoWarningMarker) {
  const auto marked = markedLinesOf("// expect-error\nx\n");
  EXPECT_TRUE(marked.warningLines.empty());
}

TEST(Markers, markerWithoutSpaceAfterSlashesDoesNotCount) {
  EXPECT_TRUE(markedLinesOf("//expect-error\nx\n").errorLines.empty());
}

TEST(Markers, fileWithOnlyAWarningMarkerHasAMarker) {
  EXPECT_TRUE(hasAnyMarker(markedLinesOf("// expect-warning\nx\n")));
}

TEST(Markers, fileWithoutMarkerHasNoMarker) {
  EXPECT_FALSE(hasAnyMarker(markedLinesOf("// stage: M1\nx\n")));
}

} // namespace
} // namespace ipp::test
