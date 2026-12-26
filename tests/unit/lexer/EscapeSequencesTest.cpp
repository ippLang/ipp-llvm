// Tests of the lexer for the escape sequences of spec 2.8, each in every kind of literal between quotes. The line
// continuation is tested with the literals (StringLiteralsTest.cpp, CharacterLiteralsTest.cpp, TextBlocksTest.cpp), the
// number and the lines of the errors of a malformed literal in LiteralErrorsTest.cpp.

#include "QuotedLiteralChecks.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {
namespace {

constexpr std::string_view HEXADECIMAL_DIGITS = "0123456789abcdefABCDEF";
constexpr std::size_t UNICODE_ESCAPE_DIGIT_COUNT = 4;
constexpr char HIGHEST_ASCII_CHARACTER = '\x7F';

// Every escape sequence of the table of spec 2.8 except `\uXXXX` and the line continuation.
const std::vector<std::string> SINGLE_CHARACTER_ESCAPES = {"\\n", "\\t", "\\r", "\\0", "\\\\", "\\\"", "\\'"};

// What does not follow a `\`: the characters of the table of spec 2.8 (`u` begins `\uXXXX`) and the line breaks.
bool beginsNoEscapeSequence(char character) {
  return std::string("ntr0\\\"'u\n\r").find(character) == std::string::npos;
}

// `\u` and four digits, of which the one at `index` is `digit`.
std::string unicodeEscapeWith(char digit, std::size_t index) {
  std::string digits(UNICODE_ESCAPE_DIGIT_COUNT, '1');
  digits[index] = digit;
  return "\\u" + digits;
}

// Tells whether `escape` is malformed in every kind of literal: one error on its line in a literal of one line, the
// broken rule in a text block.
testing::AssertionResult isMalformedInEveryKind(std::string_view escape) {
  for(const auto& quotedKind : ONE_LINE_KINDS) {
    const std::string literal = quotedKind.literalWith(escape);
    if(auto oneError = isOneError(literal); !oneError) {
      return oneError;
    }
    if(brokenRuleAtTheStartOf(literal) != MALFORMED_ESCAPE) {
      return testing::AssertionFailure() << literal << " breaks another rule or none";
    }
  }
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    const std::string literal = blockKind.literalWith(std::string(escape) + "\n");
    if(brokenRuleAtTheStartOf(literal) != MALFORMED_ESCAPE) {
      return testing::AssertionFailure() << literal << " breaks another rule or none";
    }
  }
  return testing::AssertionSuccess();
}

TEST(LexerEscapeSequences, eachSingleCharacterEscapeMayStandInEveryKindOfLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& quotedKind : ALL_QUOTED_KINDS) {
    for(const auto& escape : SINGLE_CHARACTER_ESCAPES) {
      EXPECT_TRUE(isOneToken(quotedKind.literalWith(escape), quotedKind.kind));
    }
  }
}

TEST(LexerEscapeSequences, everyHexadecimalDigitMayStandAtEachPlaceOfAUnicodeEscape) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& quotedKind : ALL_QUOTED_KINDS) {
    for(const char digit : HEXADECIMAL_DIGITS) {
      for(std::size_t index = 0; index < UNICODE_ESCAPE_DIGIT_COUNT; ++index) {
        EXPECT_TRUE(isOneToken(quotedKind.literalWith(unicodeEscapeWith(digit, index)), quotedKind.kind));
      }
    }
  }
}

// U+D7FF, a high and a low surrogate, U+E000 and the highest and lowest code unit.
TEST(LexerEscapeSequences, unicodeEscapeOfEveryCodeUnitIsAllowed) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& quotedKind : ALL_QUOTED_KINDS) {
    for(const char* const escape :
        {"\\uD7FF", "\\uD800", "\\uDBFF", "\\uDC00", "\\uDFFF", "\\uE000", "\\uFFFF", "\\u0000"}) {
      EXPECT_TRUE(isOneToken(quotedKind.literalWith(escape), quotedKind.kind));
    }
  }
}

TEST(LexerEscapeSequences, severalEscapeSequencesMayFollowEachOtherInAString) {
  IPP_REQUIRE_STAGE(M1);
  const std::string content = "\\n\\t\\r\\0\\\\\\'\\u00E4\\u00e4\\\"n \\\\n\\\\u12 \\01";
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    EXPECT_TRUE(isOneToken(stringKind.literalWith(content), stringKind.kind));
  }
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    EXPECT_TRUE(isOneToken(blockKind.literalWith(content), blockKind.kind));
  }
}

TEST(LexerEscapeSequences, everyOtherAsciiCharacterBehindABackslashIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(int code = 0; code <= HIGHEST_ASCII_CHARACTER; ++code) {
    const char character = static_cast<char>(code);
    if(beginsNoEscapeSequence(character)) {
      EXPECT_TRUE(isMalformedInEveryKind(std::string("\\") + character)) << code;
    }
  }
}

TEST(LexerEscapeSequences, characterOutsideAsciiBehindABackslashIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const escape : {"\\\u00E4", "\\\u20AC", "\\\U0001F600", "\\\uFF4E"}) {
    EXPECT_TRUE(isMalformedInEveryKind(escape));
  }
}

// `\x41`, `\q` and `\U`: the examples of spec 2.8 and the upper case letter.
TEST(LexerEscapeSequences, unknownEscapeSequenceIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const escape : {"\\x41", "\\q", "\\U00E4", "\\N"}) {
    EXPECT_TRUE(isMalformedInEveryKind(escape));
  }
}

TEST(LexerEscapeSequences, unicodeEscapeWithFewerThanFourDigitsIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const escape : {"\\u", "\\u1", "\\u12", "\\u123"}) {
    EXPECT_TRUE(isMalformedInEveryKind(escape));
  }
}

// The neighbours of the digits in ASCII (`/`, `:`, `@`, `G`, `` ` ``, `g`), a space, `-`, `_` and a digit that is not
// ASCII (its first byte).
TEST(LexerEscapeSequences, otherCharacterAtEachPlaceOfAUnicodeEscapeIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char character : std::string("/:@G`g -_")) {
    for(std::size_t index = 0; index < UNICODE_ESCAPE_DIGIT_COUNT; ++index) {
      EXPECT_TRUE(isMalformedInEveryKind(unicodeEscapeWith(character, index)));
    }
  }
  for(const char* const escape : {"\\uZZZZ", "\\u\u0663111", "\\u111\u0663", "\\u+111", "\\u{1}"}) {
    EXPECT_TRUE(isMalformedInEveryKind(escape));
  }
}

// The quote that closes the literal is never one of the four digits.
TEST(LexerEscapeSequences, quoteBehindAnIncompleteUnicodeEscapeClosesTheLiteral) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(isMalformedCharacter("'\\u12'", MALFORMED_ESCAPE));
  EXPECT_TRUE(isMalformedString("\"\\u12\"", MALFORMED_ESCAPE));
  EXPECT_TRUE(isMalformedString("u8\"\\u12\"", MALFORMED_ESCAPE));
}

TEST(LexerEscapeSequences, oneMalformedAmongWellFormedEscapeSequencesIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    for(const char* const content : {"\\q\\n", "\\n\\q", "\\n\\q\\n", "a\\qb", "\\\\\\q"}) {
      EXPECT_TRUE(isMalformedString(stringKind.literalWith(content), MALFORMED_ESCAPE));
    }
  }
}

// A character literal stands on one line and has at most one error (docs/fragen.md, consequence under S16).
TEST(LexerEscapeSequences, severalMalformedEscapeSequencesOfACharacterLiteralAreOneError) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(isMalformedCharacter("'\\q \\x41 \\u12'", MALFORMED_ESCAPE));
}

// See docs/fragen.md, S16: each of them is an error of its own, also on one line.
TEST(LexerEscapeSequences, eachMalformedEscapeSequenceOfAStringIsAnErrorOfItsOwn) {
  IPP_REQUIRE_STAGE(M2);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    EXPECT_TRUE(hasErrorsOnLines("\n" + stringKind.literalWith("\\q \\x41 \\n \\u12"), {2, 2, 2}));
  }
}

// `\q` and the `\'` or `\"` behind it: the `\` of `\q` does not take the next `\` with it.
TEST(LexerEscapeSequences, escapedQuoteBehindAMalformedEscapeSequenceDoesNotCloseTheLiteral) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(isMalformedCharacter("'\\q\\''", MALFORMED_ESCAPE));
  EXPECT_TRUE(isMalformedString("\"\\u\\\"\"", MALFORMED_ESCAPE));
}

} // namespace
} // namespace ipp::test
