// Tests of the UTF-8 decoding that the test harness needs for whitespace (spec 1: a .ipp file is valid UTF-8).

#include "Utf8.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

TEST(Utf8, threeByteSequenceIsOneCodePoint) {
  const auto codePoint = decodeCodePoint("\xE3\x80\x80", 0);
  ASSERT_TRUE(codePoint.has_value());
  EXPECT_EQ(codePoint->value, U'\u3000');
  EXPECT_EQ(codePoint->byteCount, 3U);
}

TEST(Utf8, asciiAndFourByteTextIsValid) {
  EXPECT_TRUE(isValidUtf8("abc \xF0\x9F\x98\x80"));
}

// Counterexample from spec 1: the byte FF is never valid in UTF-8.
TEST(Utf8, byteFfIsInvalid) {
  EXPECT_FALSE(isValidUtf8("a\xFF"));
}

TEST(Utf8, overlongEncodingIsInvalid) {
  EXPECT_FALSE(isValidUtf8("\xC0\xAF"));
}

TEST(Utf8, encodedSurrogateIsInvalid) {
  EXPECT_FALSE(isValidUtf8("\xED\xA0\x80"));
}

TEST(Utf8, truncatedSequenceIsInvalid) {
  EXPECT_FALSE(isValidUtf8("\xE3\x80"));
}

} // namespace
} // namespace ipp::test
