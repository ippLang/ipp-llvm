// Tests of the lexer for character literals (spec 2.6): exactly one character that is a single UTF-16 code unit, or one
// escape sequence. The escape sequences themselves are tested in EscapeSequencesTest.cpp.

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

// Spec 2.6: `'` is written as `\'`, a `\` begins an escape sequence (spec 2.8), and a line break is not allowed.
bool mayStandAloneInACharacterLiteral(char character) {
  return std::string("'\\\n\r").find(character) == std::string::npos;
}

TEST(LexerCharacterLiterals, everyOtherAsciiCharacterMayStandBetweenTheQuotes) {
  IPP_REQUIRE_STAGE(M1);
  for(int code = 0; code <= HIGHEST_ASCII_CHARACTER; ++code) {
    const char character = static_cast<char>(code);
    if(mayStandAloneInACharacterLiteral(character)) {
      EXPECT_TRUE(isOneToken(CHARACTER_KIND.literalWith(std::string(1, character)), TokenKind::CharacterLiteral))
          << code;
    }
  }
}

// ä, €, a letter of category Lo, U+0085, U+2028 and U+FEFF (no line breaks, spec 1), U+0378 (unassigned in
// Unicode 15.0), U+E000 (private use), and the neighbours of the surrogates.
TEST(LexerCharacterLiterals, characterOutsideAsciiMayStandBetweenTheQuotes) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const character :
      {"\u00E4", "\u20AC", "\u4E2D", "\u0085", "\u2028", "\uFEFF", "\u0378", "\uE000", "\uD7FF", "\uFFFE"}) {
    EXPECT_TRUE(isOneToken(CHARACTER_KIND.literalWith(character), TokenKind::CharacterLiteral));
  }
}

TEST(LexerCharacterLiterals, highestSingleCodeUnitIsAllowed) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(isOneToken("'\uFFFF'", TokenKind::CharacterLiteral));
}

TEST(LexerCharacterLiterals, characterAboveUFFFFIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"'\U00010000'", "'\U0001F600'", "'\U0010FFFF'"}) {
    EXPECT_TRUE(isMalformedCharacter(literal, SEVERAL_CODE_UNITS));
  }
}

TEST(LexerCharacterLiterals, emptyLiteralIsError) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(isMalformedCharacter("''", NO_CHARACTER));
}

TEST(LexerCharacterLiterals, severalCharactersOrEscapeSequencesAreError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"'ab'", "'abc'", "'  '", "'a\\n'", "'\\na'", "'\\n\\n'", "'\\u00E4b'", "'\\u12345'",
                                   "'\\uD83D\\uDE00'", "'//'", "'/*'", "'\"\"'", "'a\U0001F600'", "'\U0001F600a'"}) {
    EXPECT_TRUE(isMalformedCharacter(literal, SEVERAL_CHARACTERS));
  }
}

TEST(LexerCharacterLiterals, missingClosingQuoteIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"'", "'a", "'a;", "'ab", "'\\'", "'\\\\", "'\\q", "'\\u12", "'\U0001F600"}) {
    EXPECT_TRUE(isMalformedCharacter(literal, CHARACTER_NOT_CLOSED));
  }
}

TEST(LexerCharacterLiterals, eachLineBreakBeforeTheClosingQuoteIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& lineBreak : LINE_BREAKS) {
    const auto lexed = lexText("x 'a" + lineBreak + "y");
    EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1});
    EXPECT_EQ(lexed.diagnostics.size(), 1U);
    EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"x", "y"}));
  }
}

// Spec 2.8: a line continuation is only allowed in a regular string literal. The literal ends at the end of its line
// (docs/fragen.md, S15), so it is not closed.
TEST(LexerCharacterLiterals, eachLineBreakBehindABackslashEndsTheLiteral) {
  IPP_REQUIRE_STAGE(M2);
  for(const auto& lineBreak : LINE_BREAKS) {
    EXPECT_EQ(brokenRuleAtTheStartOf("'\\" + lineBreak + "'"), CHARACTER_NOT_CLOSED);
  }
}

// The example of S15: line 2 is right.
TEST(LexerCharacterLiterals, lineBehindALiteralWithABackslashAtItsEndIsCode) {
  IPP_REQUIRE_STAGE(M2);
  const std::string text = "chr a = 'x\\\nchr b = 'y';";
  EXPECT_TRUE(hasErrorsOnLines(text, {1}));
  EXPECT_EQ(textsOf(lexText(text).tokens), (std::vector<std::string>{"chr", "a", "=", "chr", "b", "=", "'y'", ";"}));
}

// At the end of the file the literal is not closed (spec 2.6), which is one error on the line of its `'` (test README).
TEST(LexerCharacterLiterals, backslashAtTheEndOfTheFileIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"'\\", "'a\\"}) {
    for(const char* const end : {"", "\n", "\r\n", "\r"}) {
      const auto lexed = lexText(std::string("x\ny ") + literal + end);
      EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2});
      EXPECT_EQ(lexed.diagnostics.size(), 1U);
      EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"x", "y"}));
    }
  }
}

// Spec 2.6, example `chr j`; invalid/lexer/char_literals.ipp; docs/fragen.md, S14: `''` is the empty literal, and the
// third `'` begins another one, which is not closed.
TEST(LexerCharacterLiterals, threeSingleQuotesAreAnEmptyAndAnUnclosedLiteral) {
  IPP_REQUIRE_STAGE(M2);
  const auto lexed = lexText("chr j = ''';\ny");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"chr", "j", "=", "y"}));
  ASSERT_EQ(lexed.diagnostics.size(), 2U);
  EXPECT_EQ(lexed.diagnostics[0].message, "[Lexer] : malformed character literal: " + std::string(NO_CHARACTER));
  EXPECT_EQ(lexed.diagnostics[1].message,
            "[Lexer] : malformed character literal: " + std::string(CHARACTER_NOT_CLOSED));
}

// The third `'` can begin a well-formed literal.
TEST(LexerCharacterLiterals, literalDirectlyBehindAnEmptyLiteralIsRead) {
  IPP_REQUIRE_STAGE(M2);
  const auto lexed = lexText("'''a'");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"'a'"});
  EXPECT_EQ(lexed.diagnostics.size(), 1U);
}

// The example of S14: the `/*` belongs to the unclosed literal, so line 2 is code.
TEST(LexerCharacterLiterals, commentStartBehindThreeSingleQuotesBelongsToTheUnclosedLiteral) {
  IPP_REQUIRE_STAGE(M2);
  const std::string text = "chr j = ''' /*\ni32 k = 100_;\n*/";
  EXPECT_TRUE(hasErrorsOnLines(text, {1, 1, 2}));
  EXPECT_EQ(textsOf(lexText(text).tokens), (std::vector<std::string>{"chr", "j", "=", "i32", "k", "=", ";", "*", "/"}));
}

TEST(LexerCharacterLiterals, textBlockQuotesBehindThreeSingleQuotesBelongToTheUnclosedLiteral) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("''' \"\"\"\n100_\n", {1, 1, 2}));
}

// Nothing here reaches another line: a `/* … */` that is closed on the line, a `\` inside the line, two `"`, further
// `'''`, and a `/*` on the last line of the file.
TEST(LexerCharacterLiterals, threeSingleQuotesAreErrorOnlyOnTheirLineWithMoreTextBehindThem) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const text : {"''' /* c */\ny", "''' \\ a\ny", "''' \"\"\ny", "'''a' '''b' '''\ny"}) {
    const auto lexed = lexText(text);
    EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1}) << text;
    EXPECT_EQ(textsOf(lexed.tokens).back(), "y") << text;
  }
  EXPECT_EQ(errorLinesOf(lexText("''' /*").diagnostics), std::set<int>{1});
}

} // namespace
} // namespace ipp::test
