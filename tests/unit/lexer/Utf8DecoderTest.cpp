// Tests of the UTF-8 decoder of the lexer (spec 1: a module is valid UTF-8; The Unicode Standard 15.0, table 3-7).

#include "RequireStage.h"

#include "lexer/Utf8Decoder.h"

#include <gtest/gtest.h>

#include <array>
#include <string_view>

namespace ipp::lexer {
namespace {

TEST(LexerUtf8Decoder, oneToFourByteSequencesAreDecoded) {
  IPP_REQUIRE_STAGE(M1);
  const std::string_view text = "a\xC3\xA4\xE2\x82\xAC\xF0\x9F\x98\x80";
  constexpr std::array<char32_t, 4> CODE_POINTS = {U'a', U'\u00E4', U'\u20AC', U'\U0001F600'};
  std::size_t offset = 0;
  for(std::size_t i = 0; i < CODE_POINTS.size(); ++i) {
    const auto character = decodeUtf8(text, offset);
    ASSERT_TRUE(character.has_value()) << i;
    EXPECT_EQ(character->codePoint, CODE_POINTS[i]) << i;
    EXPECT_EQ(character->byteCount, i + 1) << i;
    offset += character->byteCount;
  }
}

TEST(LexerUtf8Decoder, smallestAndLargestCodePointsAreValid) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_FALSE(
      findInvalidUtf8(std::string_view("\x00\xC2\x80\xE0\xA0\x80\xF0\x90\x80\x80\xF4\x8F\xBF\xBF", 14)).has_value());
}

TEST(LexerUtf8Decoder, charactersNextToTheSurrogatesAreValid) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_FALSE(findInvalidUtf8("\xED\x9F\xBF\xEE\x80\x80").has_value());
}

// The last sequence of each row of table 3-7 whose last first byte is not tested above: DF BF (U+07FF),
// EC BF BF (U+CFFF), EF BF BF (U+FFFF), F3 BF BF BF (U+FFFFF).
TEST(LexerUtf8Decoder, lastSequenceOfEachRowIsValid) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view sequence : {"\xDF\xBF", "\xEC\xBF\xBF", "\xEF\xBF\xBF", "\xF3\xBF\xBF\xBF"}) {
    EXPECT_FALSE(findInvalidUtf8(sequence).has_value()) << sequence;
  }
}

// Counterexample of spec 1: the byte FF is never valid in UTF-8.
TEST(LexerUtf8Decoder, byteFfIsInvalid) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(findInvalidUtf8("ab\xFF"), 2U);
}

TEST(LexerUtf8Decoder, overlongFormsAreInvalid) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(findInvalidUtf8("\xC0\xAF"), 0U);
  EXPECT_EQ(findInvalidUtf8("\xC1\xBF"), 0U);
  EXPECT_EQ(findInvalidUtf8("\xE0\x9F\xBF"), 0U);
  EXPECT_EQ(findInvalidUtf8("\xF0\x8F\xBF\xBF"), 0U);
}

TEST(LexerUtf8Decoder, encodedSurrogatesAreInvalid) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(findInvalidUtf8("\xED\xA0\x80"), 0U);
  EXPECT_EQ(findInvalidUtf8("\xED\xBF\xBF"), 0U);
}

TEST(LexerUtf8Decoder, codePointsAboveU10FFFFAreInvalid) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(findInvalidUtf8("\xF4\x90\x80\x80"), 0U);
  EXPECT_EQ(findInvalidUtf8("\xF5\x80\x80\x80"), 0U);
}

TEST(LexerUtf8Decoder, truncatedSequencesAreInvalid) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(findInvalidUtf8("a\xE2\x82"), 1U);
  EXPECT_EQ(findInvalidUtf8("a\xE2\x82 b"), 1U);
}

TEST(LexerUtf8Decoder, continuationByteWithoutAFirstByteIsInvalid) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(findInvalidUtf8("a\x80"), 1U);
}

TEST(LexerUtf8Decoder, nothingIsDecodedAtTheEnd) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_FALSE(decodeUtf8("ab", 2).has_value());
}

} // namespace
} // namespace ipp::lexer
