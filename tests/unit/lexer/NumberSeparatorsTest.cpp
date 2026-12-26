// Tests of the lexer for the separator `_` in number literals (spec 2.4): directly between two digits in every literal,
// and only at a group boundary in each of the three digit parts of a decimal literal. A `_` directly behind the suffix
// `f` makes the literal malformed (docs/fragen.md, S10).

#include "NumberLiteralChecks.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {
namespace {

using lexer::TokenKind;

// Counts of digits on one side of a `_`, up to the end of the fourth group.
constexpr std::size_t MAX_DIGITS_BESIDE_SEPARATOR = 12;

// What may stand around one digit part of a floating-point literal: every combination of the other parts, present or
// absent (spec 2.5, forms 1 and 2). An integer literal has only one digit part; it has tests of its own.
const std::vector<std::string_view> BEHIND_THE_PART_BEFORE_THE_POINT = {
    ".", ".5", "e5", ".e5", ".5e5", "f", ".f", ".5f", "e5f", ".e5f", ".5e5f",
};
const std::vector<std::string_view> BEFORE_THE_PART_BEHIND_THE_POINT = {"1.", "."};
const std::vector<std::string_view> BEHIND_THE_PART_BEHIND_THE_POINT = {"", "e5", "f", "e5f"};
const std::vector<std::string_view> BEFORE_THE_DIGITS_OF_THE_EXPONENT = {
    "1e", "1.e", "1.5e", ".5e", "1e+", "1.e+", "1.5e+", ".5e+", "1e-", "1.e-", "1.5e-", ".5e-",
};
const std::vector<std::string_view> BEHIND_THE_DIGITS_OF_THE_EXPONENT = {"", "f"};

// `digitPart` between every one of `beginnings` and every one of `endings`.
std::vector<std::string> combine(const std::vector<std::string_view>& beginnings, std::string_view digitPart,
                                 const std::vector<std::string_view>& endings) {
  std::vector<std::string> literals;
  for(const std::string_view beginning : beginnings) {
    for(const std::string_view ending : endings) {
      literals.push_back(std::string(beginning) + std::string(digitPart) + std::string(ending));
    }
  }
  return literals;
}

std::vector<std::string> withPartBeforeThePoint(std::string_view digitPart) {
  return combine({""}, digitPart, BEHIND_THE_PART_BEFORE_THE_POINT);
}

std::vector<std::string> withPartBehindThePoint(std::string_view digitPart) {
  return combine(BEFORE_THE_PART_BEHIND_THE_POINT, digitPart, BEHIND_THE_PART_BEHIND_THE_POINT);
}

std::vector<std::string> withDigitsOfTheExponent(std::string_view digitPart) {
  return combine(BEFORE_THE_DIGITS_OF_THE_EXPONENT, digitPart, BEHIND_THE_DIGITS_OF_THE_EXPONENT);
}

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

TEST(LexerNumberSeparators, separatorOffAGroupBoundaryIsErrorBesideAPointAndAnExponent) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0.00_01e5", "1.5e1_00", ".5e1_00"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_OFF_GROUP_BOUNDARY));
  }
}

TEST(LexerNumberSeparators, separatorAtTheEndOfADecimalLiteralIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"100_", "1_", "1_000_", "0.000_", ".000_", "1e100_", "1e1_000_", "1.5e100_"}) {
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

// See docs/fragen.md, S10; `1f_a` is its example.
TEST(LexerNumberSeparators, separatorDirectlyBehindTheSuffixIsError) {
  IPP_REQUIRE_STAGE(M2);
  for(const char* const literal : {"1f_a", "1f_", "1f__", "1.5f_1", ".5f_x.y", "3.f_", "1e5f_", "1_000f_000"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, twoSeparatorsNextToEachOtherInADecimalLiteralAreError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal :
      {"1__000", "1_000__000", "1__000.5", "0.000__1", "1e1__000", "1___000", "1.5e1__000"}) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, groupBoundaryBeforeThePointIsAllowedBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : withPartBeforeThePoint("1_000")) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::FloatingPointLiteral));
  }
}

TEST(LexerNumberSeparators, groupBoundaryBehindThePointIsAllowedBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : withPartBehindThePoint("000_1")) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::FloatingPointLiteral));
  }
}

TEST(LexerNumberSeparators, groupBoundaryInTheExponentIsAllowedBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : withDigitsOfTheExponent("1_000")) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::FloatingPointLiteral));
  }
}

// 2 digits to the right of the `_`; the 3 digits to its left do not count.
TEST(LexerNumberSeparators, otherPlaceBeforeThePointIsErrorBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : withPartBeforeThePoint("100_00")) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_OFF_GROUP_BOUNDARY));
  }
}

// 2 digits to the left of the `_`; the 3 digits to its right do not count.
TEST(LexerNumberSeparators, otherPlaceBehindThePointIsErrorBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : withPartBehindThePoint("00_001")) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_OFF_GROUP_BOUNDARY));
  }
}

// 2 digits to the right of the `_`; the 3 digits to its left do not count.
TEST(LexerNumberSeparators, otherPlaceInTheExponentIsErrorBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : withDigitsOfTheExponent("100_00")) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_OFF_GROUP_BOUNDARY));
  }
}

TEST(LexerNumberSeparators, separatorAtTheEndOfThePartBeforeThePointIsErrorBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : withPartBeforeThePoint("100_")) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, separatorAtTheEndOfThePartBehindThePointIsErrorBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : withPartBehindThePoint("000_")) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, separatorAtTheEndOfTheExponentIsErrorBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : withDigitsOfTheExponent("100_")) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, twoSeparatorsBeforeThePointAreErrorBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : withPartBeforeThePoint("1__000")) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, twoSeparatorsBehindThePointAreErrorBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : withPartBehindThePoint("000__1")) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, twoSeparatorsInTheExponentAreErrorBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : withDigitsOfTheExponent("1__000")) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

// Only with digits before the point: `._000` begins with the token `.` (spec 2.5, clarification). For the part before
// the point there is no such test, because `_1000` is an identifier (spec 2.4, clarification).
TEST(LexerNumberSeparators, separatorAtTheStartOfThePartBehindThePointIsErrorBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : combine({"1."}, "_000", BEHIND_THE_PART_BEHIND_THE_POINT)) {
    EXPECT_TRUE(isOneErrorOf(literal, SEPARATOR_NOT_BETWEEN_DIGITS));
  }
}

TEST(LexerNumberSeparators, separatorAtTheStartOfTheExponentIsErrorBesideAnyOtherParts) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : withDigitsOfTheExponent("_100")) {
    EXPECT_TRUE(isOneError(literal));
  }
}

} // namespace
} // namespace ipp::test
