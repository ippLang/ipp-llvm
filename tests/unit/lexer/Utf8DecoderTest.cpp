// Tests of the UTF-8 decoder of the lexer (spec 1: a module is valid UTF-8; The Unicode Standard 15.0, table 3-7).

#include "RequireStage.h"

#include "lexer/Utf8Decoder.h"

#include <gtest/gtest.h>

#include <array>
#include <string_view>

namespace ipp::lexer {
namespace {

using namespace std::string_view_literals;

// The nine rows of table 3-7, in its order: 00..7F; C2..DF 80..BF; E0 A0..BF 80..BF; E1..EC 80..BF 80..BF;
// ED 80..9F 80..BF; EE..EF 80..BF 80..BF; F0 90..BF 80..BF 80..BF; F1..F3 80..BF 80..BF 80..BF;
// F4 80..8F 80..BF 80..BF. The literals use `sv`, so that the byte 00 keeps its length.

// The smallest sequence of each row: every byte at the lower border of its range.
constexpr std::array<std::string_view, 9> FIRST_SEQUENCES = {
    "\x00"sv,         "\xC2\x80"sv,         "\xE0\xA0\x80"sv,     "\xE1\x80\x80"sv,     "\xED\x80\x80"sv,
    "\xEE\x80\x80"sv, "\xF0\x90\x80\x80"sv, "\xF1\x80\x80\x80"sv, "\xF4\x80\x80\x80"sv,
};

// The code points of FIRST_SEQUENCES, in the same order (table 3-7, first column: the lower border of each row).
constexpr std::array<char32_t, 9> FIRST_CODE_POINTS = {
    U'\u0000', U'\u0080', U'\u0800', U'\u1000', U'\uD000', U'\uE000', U'\U00010000', U'\U00040000', U'\U00100000',
};

// The largest sequence of each row: every byte at the upper border of its range.
constexpr std::array<std::string_view, 9> LAST_SEQUENCES = {
    "\x7F"sv,         "\xDF\xBF"sv,         "\xE0\xBF\xBF"sv,     "\xEC\xBF\xBF"sv,     "\xED\x9F\xBF"sv,
    "\xEF\xBF\xBF"sv, "\xF0\xBF\xBF\xBF"sv, "\xF3\xBF\xBF\xBF"sv, "\xF4\x8F\xBF\xBF"sv,
};

// The code points of LAST_SEQUENCES, in the same order (table 3-7, first column: the upper border of each row).
constexpr std::array<char32_t, 9> LAST_CODE_POINTS = {
    U'\u007F', U'\u07FF', U'\u0FFF', U'\uCFFF', U'\uD7FF', U'\uFFFF', U'\U0003FFFF', U'\U000FFFFF', U'\U0010FFFF',
};

// For each row with more than one byte: the lowest first byte of the row with every further byte at the upper border
// of its range.
constexpr std::array<std::string_view, 8> LOWEST_FIRST_BYTE_WITH_HIGHEST_FURTHER_BYTES = {
    "\xC2\xBF"sv,     "\xE0\xBF\xBF"sv,     "\xE1\xBF\xBF"sv,     "\xED\x9F\xBF"sv,
    "\xEE\xBF\xBF"sv, "\xF0\xBF\xBF\xBF"sv, "\xF1\xBF\xBF\xBF"sv, "\xF4\x8F\xBF\xBF"sv,
};

// For each row with more than one byte: the highest first byte of the row with every further byte at the lower border
// of its range.
constexpr std::array<std::string_view, 8> HIGHEST_FIRST_BYTE_WITH_LOWEST_FURTHER_BYTES = {
    "\xDF\x80"sv,     "\xE0\xA0\x80"sv,     "\xEC\x80\x80"sv,     "\xED\x80\x80"sv,
    "\xEF\x80\x80"sv, "\xF0\x90\x80\x80"sv, "\xF3\x80\x80\x80"sv, "\xF4\x80\x80\x80"sv,
};

// The bytes next to the first bytes of the table that are no first byte: 80 (after 7F), C1 (before C2) and F5 (after
// F4); C1 and F5 are followed by the continuation bytes that a sequence of their length would need.
constexpr std::array<std::string_view, 3> NO_FIRST_BYTES = {"\x80"sv, "\xC1\x80"sv, "\xF5\x80\x80\x80"sv};

// For each row with a second byte: the first sequence of the row with the second byte one below its range.
constexpr std::array<std::string_view, 8> SECOND_BYTES_BELOW_THEIR_RANGE = {
    "\xC2\x7F"sv,     "\xE0\x9F\x80"sv,     "\xE1\x7F\x80"sv,     "\xED\x7F\x80"sv,
    "\xEE\x7F\x80"sv, "\xF0\x8F\x80\x80"sv, "\xF1\x7F\x80\x80"sv, "\xF4\x7F\x80\x80"sv,
};

// For each row with a second byte: the first sequence of the row with the second byte one above its range.
constexpr std::array<std::string_view, 8> SECOND_BYTES_ABOVE_THEIR_RANGE = {
    "\xC2\xC0"sv,     "\xE0\xC0\x80"sv,     "\xE1\xC0\x80"sv,     "\xED\xA0\x80"sv,
    "\xEE\xC0\x80"sv, "\xF0\xC0\x80\x80"sv, "\xF1\xC0\x80\x80"sv, "\xF4\x90\x80\x80"sv,
};

// A third byte 7F or C0, next to 80..BF, in a three-byte and in a four-byte sequence.
constexpr std::array<std::string_view, 4> THIRD_BYTES_OUTSIDE_THEIR_RANGE = {
    "\xE1\x80\x7F"sv, "\xE1\x80\xC0"sv, "\xF1\x80\x7F\x80"sv, "\xF1\x80\xC0\x80"sv};

// A fourth byte 7F or C0, next to 80..BF.
constexpr std::array<std::string_view, 2> FOURTH_BYTES_OUTSIDE_THEIR_RANGE = {"\xF1\x80\x80\x7F"sv,
                                                                              "\xF1\x80\x80\xC0"sv};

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

TEST(LexerUtf8Decoder, firstSequenceOfEachRowIsValid) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view sequence : FIRST_SEQUENCES) {
    EXPECT_FALSE(findInvalidUtf8(sequence).has_value()) << sequence;
  }
}

TEST(LexerUtf8Decoder, lastSequenceOfEachRowIsValid) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view sequence : LAST_SEQUENCES) {
    EXPECT_FALSE(findInvalidUtf8(sequence).has_value()) << sequence;
  }
}

TEST(LexerUtf8Decoder, firstSequenceOfEachRowDecodesToItsCodePoint) {
  IPP_REQUIRE_STAGE(M1);
  for(std::size_t row = 0; row < FIRST_SEQUENCES.size(); ++row) {
    const auto character = decodeUtf8(FIRST_SEQUENCES[row], 0);
    ASSERT_TRUE(character.has_value()) << row;
    EXPECT_EQ(character->codePoint, FIRST_CODE_POINTS[row]) << row;
    EXPECT_EQ(character->byteCount, FIRST_SEQUENCES[row].size()) << row;
  }
}

TEST(LexerUtf8Decoder, lastSequenceOfEachRowDecodesToItsCodePoint) {
  IPP_REQUIRE_STAGE(M1);
  for(std::size_t row = 0; row < LAST_SEQUENCES.size(); ++row) {
    const auto character = decodeUtf8(LAST_SEQUENCES[row], 0);
    ASSERT_TRUE(character.has_value()) << row;
    EXPECT_EQ(character->codePoint, LAST_CODE_POINTS[row]) << row;
    EXPECT_EQ(character->byteCount, LAST_SEQUENCES[row].size()) << row;
  }
}

TEST(LexerUtf8Decoder, lowestFirstByteOfEachRowWithHighestFurtherBytesIsValid) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view sequence : LOWEST_FIRST_BYTE_WITH_HIGHEST_FURTHER_BYTES) {
    EXPECT_FALSE(findInvalidUtf8(sequence).has_value()) << sequence;
  }
}

TEST(LexerUtf8Decoder, highestFirstByteOfEachRowWithLowestFurtherBytesIsValid) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view sequence : HIGHEST_FIRST_BYTE_WITH_LOWEST_FURTHER_BYTES) {
    EXPECT_FALSE(findInvalidUtf8(sequence).has_value()) << sequence;
  }
}

TEST(LexerUtf8Decoder, byteNextToTheFirstBytesOfTheTableIsNoFirstByte) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view sequence : NO_FIRST_BYTES) {
    EXPECT_EQ(findInvalidUtf8(sequence), 0U) << sequence;
  }
}

TEST(LexerUtf8Decoder, secondByteBelowItsRangeIsInvalid) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view sequence : SECOND_BYTES_BELOW_THEIR_RANGE) {
    EXPECT_EQ(findInvalidUtf8(sequence), 0U) << sequence;
  }
}

TEST(LexerUtf8Decoder, secondByteAboveItsRangeIsInvalid) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view sequence : SECOND_BYTES_ABOVE_THEIR_RANGE) {
    EXPECT_EQ(findInvalidUtf8(sequence), 0U) << sequence;
  }
}

TEST(LexerUtf8Decoder, thirdByteOutsideItsRangeIsInvalid) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view sequence : THIRD_BYTES_OUTSIDE_THEIR_RANGE) {
    EXPECT_EQ(findInvalidUtf8(sequence), 0U) << sequence;
  }
}

TEST(LexerUtf8Decoder, fourthByteOutsideItsRangeIsInvalid) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view sequence : FOURTH_BYTES_OUTSIDE_THEIR_RANGE) {
    EXPECT_EQ(findInvalidUtf8(sequence), 0U) << sequence;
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
