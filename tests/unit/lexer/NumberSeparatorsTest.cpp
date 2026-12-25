// Tests of the lexer for the separator `_` in number literals (spec 2.4): directly between two digits in every literal,
// and only at a group boundary in each of the three digit parts of a decimal literal. No test here has a `_` directly
// behind the suffix `f`: the spec leaves that case open (src/lexer/NumberRules.h).

#include "NumberLiteralChecks.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <string>

namespace ipp::test {
namespace {

using lexer::TokenKind;

// Counts of digits on one side of a `_`, up to the end of the fourth group.
constexpr std::size_t MAX_DIGITS_BESIDE_SEPARATOR = 12;

bool isWholeGroups(std::size_t digitCount) {
  return digitCount % 3 == 0;
}

TEST(LexerNumberSeparators, separatorMayStandBetweenAnyTwoDigitsBehindAPrefix) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0xF_FFF", "0xFF_FF", "0xa_B_1", "0xe_f", "0b1_0_1", "0b1111_0000", "0o7_77"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::IntegerLiteral));
  }
}

TEST(LexerNumberSeparators, separatorDirectlyBehindAPrefixIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0x_FF", "0b_1", "0o_7"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, separatorAtTheEndOfAPrefixedLiteralIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0xFF_", "0b1_", "0o7_"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, twoSeparatorsNextToEachOtherBehindAPrefixAreError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0xF__F", "0b1__0", "0o7__7", "0xF___F"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

// The character behind the `_` is no digit of the form of the literal.
TEST(LexerNumberSeparators, separatorBeforeACharacterThatIsNoDigitOfThePrefixedFormIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0b1_2", "0o7_8", "0xF_g", "0xF_.5"}) {
    EXPECT_TRUE(isOneError(literal));
  }
}

TEST(LexerNumberSeparators, separatorsAtGroupBoundariesOfADecimalIntegerAreAllowed) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1_000", "1_000_000", "9_000_000_000", "123_456", "0_000"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::IntegerLiteral));
  }
}

TEST(LexerNumberSeparators, notEveryGroupBoundaryNeedsASeparator) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1000_000", "1_000000", "1000000_000"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::IntegerLiteral));
  }
}

TEST(LexerNumberSeparators, separatorsAtGroupBoundariesOfAFloatingPointLiteralAreAllowed) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal :
      {"1_000.5", "1_000.", "1_000f", "1_000e5", "1_000.f", "0.000_1", "1_000.000_1", "0.000000_1", ".000_1",
       "0.000_100_01", "0.000_1f", "0.000_1e5", "1e0_100", "2e-0_010", "1e+1_000", "1e0_100f", ".5e1_000_000"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::FloatingPointLiteral));
  }
}

TEST(LexerNumberSeparators, multipleOfThreeDigitsBehindASeparatorIsAllowedInAnInteger) {
  IPP_REQUIRE_STAGE(M1);
  for(std::size_t count = 3; count <= MAX_DIGITS_BESIDE_SEPARATOR; count += 3) {
    EXPECT_TRUE(isOneToken("1_" + std::string(count, '0'), TokenKind::IntegerLiteral));
  }
}

TEST(LexerNumberSeparators, otherDigitCountBehindASeparatorIsErrorInAnInteger) {
  IPP_REQUIRE_STAGE(M1);
  for(std::size_t count = 1; count <= MAX_DIGITS_BESIDE_SEPARATOR; ++count) {
    if(!isWholeGroups(count)) {
      EXPECT_TRUE(isOneErrorOf("1_" + std::string(count, '0'), SEPARATOR_OFF_GROUP_BOUNDARY));
    }
  }
}

TEST(LexerNumberSeparators, multipleOfThreeDigitsBehindASeparatorIsAllowedBeforeThePoint) {
  IPP_REQUIRE_STAGE(M1);
  for(std::size_t count = 3; count <= MAX_DIGITS_BESIDE_SEPARATOR; count += 3) {
    EXPECT_TRUE(isOneToken("1_" + std::string(count, '0') + ".5", TokenKind::FloatingPointLiteral));
  }
}

// The digits behind the point or in the exponent do not count: `1_00.0` has 2 digits behind the `_`, not 3.
TEST(LexerNumberSeparators, otherDigitCountBehindASeparatorIsErrorBeforeThePointOrTheExponent) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1_00.0", "1_0.00", "1_0000.5", "10_0.", "1_00e5", "1_00f"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_OFF_GROUP_BOUNDARY));
  }
}

TEST(LexerNumberSeparators, multipleOfThreeDigitsBeforeASeparatorIsAllowedBehindThePoint) {
  IPP_REQUIRE_STAGE(M1);
  for(std::size_t count = 3; count <= MAX_DIGITS_BESIDE_SEPARATOR; count += 3) {
    EXPECT_TRUE(isOneToken("0." + std::string(count, '0') + "_1", TokenKind::FloatingPointLiteral));
  }
}

TEST(LexerNumberSeparators, otherDigitCountBeforeASeparatorIsErrorBehindThePoint) {
  IPP_REQUIRE_STAGE(M1);
  for(std::size_t count = 1; count <= MAX_DIGITS_BESIDE_SEPARATOR; ++count) {
    if(!isWholeGroups(count)) {
      EXPECT_TRUE(isOneErrorOf("0." + std::string(count, '0') + "_1", SEPARATOR_OFF_GROUP_BOUNDARY));
    }
  }
}

// Behind the point the digits are counted from the point, not from the end: `0.0_000` has 1 digit before the `_`. The
// digits before the point do not count either: `1.00_0`.
TEST(LexerNumberSeparators, onlyDigitsBetweenThePointAndTheSeparatorCountBehindThePoint) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0.0_000", "0.00_000", "1.00_0", "11.0_00", ".00_01"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_OFF_GROUP_BOUNDARY));
  }
}

TEST(LexerNumberSeparators, multipleOfThreeDigitsBehindASeparatorIsAllowedInTheExponent) {
  IPP_REQUIRE_STAGE(M1);
  for(std::size_t count = 3; count <= MAX_DIGITS_BESIDE_SEPARATOR; count += 3) {
    EXPECT_TRUE(isOneToken("1e0_" + std::string(count, '0'), TokenKind::FloatingPointLiteral));
  }
}

TEST(LexerNumberSeparators, otherDigitCountBehindASeparatorIsErrorInTheExponent) {
  IPP_REQUIRE_STAGE(M1);
  for(std::size_t count = 1; count <= MAX_DIGITS_BESIDE_SEPARATOR; ++count) {
    if(!isWholeGroups(count)) {
      EXPECT_TRUE(isOneErrorOf("1e0_" + std::string(count, '0'), SEPARATOR_OFF_GROUP_BOUNDARY));
    }
  }
}

// Before the point and in the exponent the digits are counted from the end: 3 digits before the `_` do not help.
TEST(LexerNumberSeparators, digitsBeforeASeparatorDoNotCountBeforeThePointAndInTheExponent) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"100_0", "100_00", "100_0.5", "1e100_0", "1e-100_00f"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_OFF_GROUP_BOUNDARY));
  }
}

// One of the two `_` stands at a group boundary, the other one does not.
TEST(LexerNumberSeparators, everySeparatorOfADigitPartMustStandAtAGroupBoundary) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal :
      {"1_00_000", "1_000_0", "0.000_00_1", "0.0_00_1", "1e1_00_000", "1e1_000_0", "1_000.00_1", "1_0.000_1"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_OFF_GROUP_BOUNDARY));
  }
}

TEST(LexerNumberSeparators, separatorAtTheEndOfADecimalLiteralIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"100_", "1_", "1_000_", "0.000_", ".000_", "1e100_", "1e1_000_"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, separatorDirectlyBeforeThePointIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1_000_.5", "100_.", "1_.5"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, separatorDirectlyBehindThePointIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0._1", "3._", "1._000", "1._000_1"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, separatorDirectlyBeforeTheExponentIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1_e5", "1_000_e5", "0.000_e5"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, separatorDirectlyBehindTheExponentLetterOrItsSignIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1e_100", "1e+_100", "1e-_100", "1e_"}) {
    EXPECT_TRUE(isOneError(literal));
  }
}

TEST(LexerNumberSeparators, separatorDirectlyBeforeTheSuffixIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1_000_f", "1_f", "0.000_f", "1e100_f"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, twoSeparatorsNextToEachOtherInADecimalLiteralAreError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1__000", "1_000__000", "1__000.5", "0.000__1", "1e1__000", "1___000"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

} // namespace
} // namespace ipp::test
