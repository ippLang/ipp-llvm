// Tests of the lexer for integer literals (spec 2.4): the four forms, their digits and prefixes. The separator `_` is
// tested in NumberSeparatorsTest.cpp, the end of a number literal in NumberEndTest.cpp.

#include "NumberLiteralChecks.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <string>

namespace ipp::test {
namespace {

using lexer::TokenKind;

TEST(LexerIntegerLiterals, decimalDigitsAreOneIntegerLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1234", "1000", "128", "255", "10", "0123456789", "9876543210"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::IntegerLiteral));
  }
}

TEST(LexerIntegerLiterals, everySingleDecimalDigitIsAnIntegerLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char digit : std::string("0123456789")) {
    EXPECT_TRUE(isOneToken(std::string(1, digit), TokenKind::IntegerLiteral));
  }
}

// Spec 2.4: `017` is the decimal literal 17, so 8 and 9 may follow a leading 0 as well.
TEST(LexerIntegerLiterals, leadingZeroIsAllowedInADecimalLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"017", "00", "08", "09", "0001"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::IntegerLiteral));
  }
}

// In `0x1f`, `0x1e5` and `0xb1` the letters are hexadecimal digits: no suffix, no exponent, no prefix.
TEST(LexerIntegerLiterals, hexadecimalLiteralIsOneIntegerLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0xFF", "0xaBcD", "0xff", "0x1f", "0x1e5", "0xb1", "0x0123456789abcdefABCDEF"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::IntegerLiteral));
  }
}

TEST(LexerIntegerLiterals, everySingleHexadecimalDigitMayFollowThePrefix) {
  IPP_REQUIRE_STAGE(M1);
  for(const char digit : std::string("0123456789abcdefABCDEF")) {
    EXPECT_TRUE(isOneToken(std::string("0x") + digit, TokenKind::IntegerLiteral));
  }
}

TEST(LexerIntegerLiterals, binaryLiteralIsOneIntegerLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0b1010", "0b0", "0b1", "0b01"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::IntegerLiteral));
  }
}

TEST(LexerIntegerLiterals, octalLiteralIsOneIntegerLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0o17", "0o0", "0o7", "0o01234567"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::IntegerLiteral));
  }
}

TEST(LexerIntegerLiterals, upperCasePrefixIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0XFF", "0B1", "0O7", "0X1f", "0X", "0B", "0O"}) {
    EXPECT_TRUE(isOneErrorOf(literal, UPPER_CASE_PREFIX));
  }
}

TEST(LexerIntegerLiterals, prefixAloneIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0x", "0b", "0o"}) {
    EXPECT_TRUE(isOneErrorOf(literal, NO_DIGIT_BEHIND_PREFIX));
  }
}

TEST(LexerIntegerLiterals, prefixBeforeACharacterThatIsNoDigitOfItsFormIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0b2", "0o8", "0xg", "0xG", "0bf", "0oa", "0x.5", "0b.", "0o.1", "0x\u00E4"}) {
    EXPECT_TRUE(isOneErrorOf(literal, NO_DIGIT_BEHIND_PREFIX));
  }
}

TEST(LexerIntegerLiterals, prefixBeforeOnlySeparatorsIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0x_", "0b_", "0o_", "0x__"}) {
    EXPECT_TRUE(isOneError(literal));
  }
}

// A prefix is a single 0 and a letter: behind other digits, x, b and o are letters behind a decimal literal.
TEST(LexerIntegerLiterals, prefixLetterBehindOtherDigitsIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"00x1", "1x1", "10b1", "2o7", "1X1"}) {
    EXPECT_TRUE(isOneErrorOf(literal, CHARACTER_BEHIND_LITERAL));
  }
}

// Whether the value fits a type is not checked by the lexer (work plan, stage M1).
TEST(LexerIntegerLiterals, rangeOfTheValueIsNotChecked) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"99999999999999999999999999", "0xFFFFFFFFFFFFFFFFFFFFFFFF"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::IntegerLiteral));
  }
}

} // namespace
} // namespace ipp::test
