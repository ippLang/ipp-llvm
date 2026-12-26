// Tests of the lexer for floating-point literals (spec 2.5): forms 1 and 2, exponent and suffix `f`. The separator `_`
// is tested in NumberSeparatorsTest.cpp, the end of a number literal in NumberEndTest.cpp.

#include "NumberLiteralChecks.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <string>

namespace ipp::test {
namespace {

using lexer::TokenKind;

TEST(LexerFloatingPointLiterals, digitsWithAPointAreAFloatingPointLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"3.14", "0.5", "1.0", "017.5", "0123456789.0123456789"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::FloatingPointLiteral));
  }
}

TEST(LexerFloatingPointLiterals, pointMayEndALiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"3.", "0.", "10."}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::FloatingPointLiteral));
  }
}

TEST(LexerFloatingPointLiterals, pointBeforeADigitBeginsALiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {".5", ".0", ".9", ".0123456789"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::FloatingPointLiteral));
  }
}

TEST(LexerFloatingPointLiterals, exponentMayFollowEveryPartBeforeIt) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1.5e10", "1e5", "3.e5", ".5e3", "0e0", "1e0123456789"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::FloatingPointLiteral));
  }
}

TEST(LexerFloatingPointLiterals, exponentMayHaveAPlusSign) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1e+5", "1.5e+5", "3.e+5", ".5e+3", "2.5e+3f"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::FloatingPointLiteral));
  }
}

TEST(LexerFloatingPointLiterals, exponentMayHaveAMinusSign) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"2e-3", "1.5e-5", "3.e-5", ".5e-3", "2e-3f"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::FloatingPointLiteral));
  }
}

TEST(LexerFloatingPointLiterals, suffixMayFollowEveryPartBeforeIt) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"3.14f", "1f", "3.f", "1.5e3f", ".5f", ".5e3f", "0f", "1e5f"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::FloatingPointLiteral));
  }
}

TEST(LexerFloatingPointLiterals, exponentWithoutDigitsIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1e", "1.5e", "3.e", ".5e"}) {
    EXPECT_TRUE(isOneErrorOf(literal, NO_DIGIT_IN_EXPONENT));
  }
}

TEST(LexerFloatingPointLiterals, exponentSignWithoutDigitsIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1e+", "1e-", "1.5e+", "3.e-", ".5e+"}) {
    EXPECT_TRUE(isOneErrorOf(literal, NO_DIGIT_IN_EXPONENT));
  }
}

TEST(LexerFloatingPointLiterals, exponentBeforeACharacterThatIsNoDigitIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1ef", "1e+f", "1ex", "1e.5", "1ee5", "1e-x"}) {
    EXPECT_TRUE(isOneErrorOf(literal, NO_DIGIT_IN_EXPONENT));
  }
}

TEST(LexerFloatingPointLiterals, upperCaseExponentIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1E5", "1.5E3", "3.E5", ".5E3"}) {
    EXPECT_TRUE(isOneErrorOf(literal, CHARACTER_BEHIND_LITERAL));
  }
}

TEST(LexerFloatingPointLiterals, upperCaseSuffixIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1F", "3.14F", "3.F", ".5F", "1.5e3F"}) {
    EXPECT_TRUE(isOneErrorOf(literal, CHARACTER_BEHIND_LITERAL));
  }
}

// Spec 2.5: there are no hexadecimal, binary or octal floating-point literals.
TEST(LexerFloatingPointLiterals, pointExponentOrSuffixBehindAPrefixedLiteralIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0x1.5", "0b1.", "0b1.1", "0o7.5", "0b1e1", "0o7e5", "0b1f", "0o7f"}) {
    EXPECT_TRUE(isOneErrorOf(literal, CHARACTER_BEHIND_LITERAL));
  }
}

// The parser reports a value that rounds to infinity (work plan, stage M1, *Was der Lexer nicht meldet*).
TEST(LexerFloatingPointLiterals, valueThatRoundsToInfinityIsNotReportedByTheLexer) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1e999", "1e39f"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::FloatingPointLiteral));
  }
}

TEST(LexerFloatingPointLiterals, valueThatIsTooSmallForItsTypeIsNoError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"5e-324", "1e-999"}) {
    EXPECT_TRUE(isOneToken(literal, TokenKind::FloatingPointLiteral));
  }
}

} // namespace
} // namespace ipp::test
