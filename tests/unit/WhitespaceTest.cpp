// Tests of the whitespace from docs/entwurf.md, section 7, difference 2.

#include "Whitespace.h"

#include <gtest/gtest.h>

#include <array>
#include <string>

namespace ipp::test {
namespace {

constexpr std::array<char32_t, 25> LISTED_WHITESPACE = {
    U'\u0009', U'\u000A', U'\u000B', U'\u000C', U'\u000D', U'\u001C', U'\u001D', U'\u001E', U'\u001F',
    U'\u0020', U'\u1680', U'\u2000', U'\u2001', U'\u2002', U'\u2003', U'\u2004', U'\u2005', U'\u2006',
    U'\u2008', U'\u2009', U'\u200A', U'\u2028', U'\u2029', U'\u205F', U'\u3000'};

TEST(Whitespace, everyListedCharacterIsWhitespace) {
  for(const char32_t codePoint : LISTED_WHITESPACE) {
    EXPECT_TRUE(isJavaWhitespace(codePoint)) << static_cast<unsigned>(codePoint);
  }
}

TEST(Whitespace, noBreakSpacesAreNotWhitespace) {
  EXPECT_FALSE(isJavaWhitespace(U'\u00A0'));
  EXPECT_FALSE(isJavaWhitespace(U'\u2007'));
  EXPECT_FALSE(isJavaWhitespace(U'\u202F'));
}

TEST(Whitespace, characterNextToARangeIsNotWhitespace) {
  EXPECT_FALSE(isJavaWhitespace(U'\u0008'));
  EXPECT_FALSE(isJavaWhitespace(U'\u000E'));
  EXPECT_FALSE(isJavaWhitespace(U'\u200B'));
}

// Like Java's `Character.isWhitespace`: U+FEFF (BOM) is not whitespace, `String.strip()` does not remove it.
TEST(Whitespace, byteOrderMarkIsNotWhitespace) {
  EXPECT_FALSE(isJavaWhitespace(U'\uFEFF'));
}

TEST(Whitespace, stripRemovesListedWhitespaceAtBothEnds) {
  EXPECT_EQ(stripJavaWhitespace("\t \xE3\x80\x80// stage: M4\xE2\x80\xA8\r\n"), "// stage: M4");
}

TEST(Whitespace, stripKeepsNoBreakSpace) {
  EXPECT_EQ(stripJavaWhitespace("\xC2\xA0M0 "), "\xC2\xA0M0");
}

TEST(Whitespace, stripKeepsWhitespaceInside) {
  EXPECT_EQ(stripJavaWhitespace("  a  b  "), "a  b");
}

TEST(Whitespace, stripOfOnlyWhitespaceIsEmpty) {
  EXPECT_EQ(stripJavaWhitespace(" \t\xE2\x80\x80"), "");
}

} // namespace
} // namespace ipp::test
