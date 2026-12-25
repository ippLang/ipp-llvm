// Tests of the line breaks from spec 1, the way the test harness counts lines (like `Files.readAllLines` in Java).

#include "TextLines.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

using Lines = std::vector<std::string>;

TEST(TextLines, lineFeedEndsALine) {
  EXPECT_EQ(splitLines("a\nb\n"), (Lines{"a", "b"}));
}

TEST(TextLines, carriageReturnLineFeedIsOneLineBreak) {
  EXPECT_EQ(splitLines("a\r\nb"), (Lines{"a", "b"}));
}

TEST(TextLines, loneCarriageReturnEndsALine) {
  EXPECT_EQ(splitLines("a\rb"), (Lines{"a", "b"}));
}

TEST(TextLines, lineFeedCarriageReturnIsTwoLineBreaks) {
  EXPECT_EQ(splitLines("a\n\rb"), (Lines{"a", "", "b"}));
}

TEST(TextLines, lineSeparatorIsNotALineBreak) {
  EXPECT_EQ(splitLines("a\u2028b"), (Lines{"a\u2028b"}));
}

TEST(TextLines, emptyTextHasNoLines) {
  EXPECT_TRUE(splitLines("").empty());
}

} // namespace
} // namespace ipp::test
