// Tests of the lexer for regular string literals with and without the prefix `u8` (spec 2.7): characters, closing quote
// and line continuation. The escape sequences themselves are tested in EscapeSequencesTest.cpp, the reading behind a
// literal in QuotedLiteralEndTest.cpp. An error behind a line continuation is open question S2 (work plan, stage M1,
// *Offene Fragen*), so no test here expects a line for it.

#include "LexedText.h"
#include "QuotedLiteralChecks.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <set>
#include <string>
#include <vector>

namespace ipp::test {
namespace {

using lexer::TokenKind;

constexpr char HIGHEST_ASCII_CHARACTER = '\x7F';

// Spec 2.7: `"` ends the literal, a `\` begins an escape sequence (spec 2.8), and a line break is not allowed.
bool mayStandAloneInAString(char character) {
  return std::string("\"\\\n\r").find(character) == std::string::npos;
}

TEST(LexerStringLiterals, emptyLiteralIsAllowed) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    EXPECT_TRUE(isOneToken(stringKind.literalWith(""), stringKind.kind));
  }
}

TEST(LexerStringLiterals, everyOtherAsciiCharacterMayStandInALiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    for(int code = 0; code <= HIGHEST_ASCII_CHARACTER; ++code) {
      const char character = static_cast<char>(code);
      if(mayStandAloneInAString(character)) {
        EXPECT_TRUE(isOneToken(stringKind.literalWith(std::string("a") + character + "b"), stringKind.kind)) << code;
      }
    }
  }
}

// Spec 2: inside a literal, `` ` `` and `€` belong to the value; so do an unassigned character, U+2028 and U+FEFF.
TEST(LexerStringLiterals, characterOutsideAsciiMayStandInALiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    for(const char* const content :
        {"` and \u20AC", "\u00E4b", "\U0001F600", "\u2028", "\u0085", "\uFEFF", "\u0378", "\U0002EBF0", "\U0010FFFF"}) {
      EXPECT_TRUE(isOneToken(stringKind.literalWith(content), stringKind.kind));
    }
  }
}

// Spec 2.1: `//` and `/*` inside a string literal do not begin a comment.
TEST(LexerStringLiterals, commentStartHasNoMeaningInALiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    for(const char* const content : {"// no comment", "/* no comment */", "/*", "a // b"}) {
      EXPECT_TRUE(isOneToken(stringKind.literalWith(content), stringKind.kind));
    }
  }
}

TEST(LexerStringLiterals, singleQuotesAndHashMayStandInALiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    for(const char* const content : {"'", "'a'", "'''", "#define X", "u8"}) {
      EXPECT_TRUE(isOneToken(stringKind.literalWith(content), stringKind.kind));
    }
  }
}

// The literals of invalid/lexer/string_line_break.ipp and unterminated_string.ipp, and shorter ones.
TEST(LexerStringLiterals, missingClosingQuoteIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    for(const char* const content : {"", "abc", "a // b", "a /* b */", "a\\\"", "\\\\\\\"", "a'", "a\\q", "a\\u12"}) {
      EXPECT_TRUE(isMalformedString(stringKind.opening + content, STRING_NOT_CLOSED));
    }
  }
}

TEST(LexerStringLiterals, eachLineBreakBeforeTheClosingQuoteIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    for(const auto& lineBreak : LINE_BREAKS) {
      const auto lexed = lexText("x " + stringKind.opening + "a" + lineBreak + "y");
      EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1});
      EXPECT_EQ(lexed.diagnostics.size(), 1U);
      EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"x", "y"}));
    }
  }
}

TEST(LexerStringLiterals, eachLineBreakDirectlyBehindABackslashContinuesTheLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    for(const auto& lineBreak : LINE_BREAKS) {
      EXPECT_TRUE(isOneToken(stringKind.literalWith("Hello \\" + lineBreak + "  \t World"), stringKind.kind));
    }
  }
}

TEST(LexerStringLiterals, continuationMayStandAtTheStartAndAtTheEndOfTheContent) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    for(const char* const content : {"\\\n", "\\\na", "a\\\n", "a\\\n\\\n\\\nb", "\\\\\\\na", "a\\\nb\\n\\u00E4\\\""}) {
      EXPECT_TRUE(isOneToken(stringKind.literalWith(content), stringKind.kind));
    }
  }
}

// The `\` in `\\` is not the `\` of a line continuation.
TEST(LexerStringLiterals, lineBreakBehindAnEscapedBackslashIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    EXPECT_TRUE(isMalformedString(stringKind.opening + "a\\\\", STRING_NOT_CLOSED));
  }
}

// Spec 2.8: the line break must follow the `\` directly.
TEST(LexerStringLiterals, spaceBetweenTheBackslashAndTheLineBreakIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    EXPECT_TRUE(isMalformedString(stringKind.opening + "a\\ ", STRING_NOT_CLOSED));
    EXPECT_TRUE(isMalformedString(stringKind.opening + "a\\\t", STRING_NOT_CLOSED));
  }
}

// U+2028 and U+000C are no line breaks (spec 1), so a `\` before them begins no line continuation.
TEST(LexerStringLiterals, characterThatIsNoLineBreakDoesNotContinueALiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    for(const char* const content : {"a\\\u2028b", "a\\\u0085b", "a\\\x0C"}) {
      EXPECT_TRUE(isMalformedString(stringKind.literalWith(content), MALFORMED_ESCAPE));
    }
  }
}

// Test README, *Where an error is reported*: the line of the opening quote, not the line where the closing one is
// missing.
TEST(LexerStringLiterals, missingClosingQuoteBehindAContinuationIsErrorOnTheLineOfTheOpeningQuote) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    EXPECT_TRUE(isMalformedString(stringKind.opening + "a \\\n b \\\n c", STRING_NOT_CLOSED));
  }
}

// An error on the line of the opening quote is reported there under every option of question S2.
TEST(LexerStringLiterals, errorBeforeAContinuationIsReportedOnItsLine) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    EXPECT_TRUE(isMalformedString(stringKind.literalWith("a\\q \\\n b"), MALFORMED_ESCAPE));
    EXPECT_TRUE(isMalformedString(stringKind.opening + "a\\q \\\n b", STRING_NOT_CLOSED));
  }
}

// Work plan, stage M1, *Was der Lexer nicht meldet*: the parser computes the value.
TEST(LexerStringLiterals, singleSurrogateIsNotReportedByTheLexer) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    for(const char* const content : {"\\uD83D", "\\uDE00", "\\uDE00\\uD83D", "\\uD83D\\uDE00"}) {
      EXPECT_TRUE(isOneToken(stringKind.literalWith(content), stringKind.kind));
    }
  }
}

} // namespace
} // namespace ipp::test
