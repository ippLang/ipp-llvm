// Tests of the lexer for what stands beside a character literal, regular string literal or text block (spec 2, *Longest
// match*; spec 2.7, the prefix `u8`), for the reading behind a malformed one (docs/fragen.md; if it is not closed: S4,
// where the lexer reads on, and S13, one error), and for the end of the file inside one.

#include "LexedText.h"
#include "QuotedLiteralChecks.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {
namespace {

using lexer::TokenKind;

/// A text without an error, and the kinds and texts of its tokens.
///
/// **Sources:** spec 2 (*Longest match*), spec 2.7 (`u8` directly before the `"`).
struct NeighbouringTokens {
  const std::string_view text;
  const std::vector<TokenKind> kinds;
  const std::vector<std::string> texts;
};

const std::vector<NeighbouringTokens> LITERALS_BESIDE_OTHER_TOKENS = {
    {"a\"b\"c", {TokenKind::Identifier, TokenKind::StringLiteral, TokenKind::Identifier}, {"a", "\"b\"", "c"}},
    {"a'b'c", {TokenKind::Identifier, TokenKind::CharacterLiteral, TokenKind::Identifier}, {"a", "'b'", "c"}},
    {"1\"b\"2", {TokenKind::IntegerLiteral, TokenKind::StringLiteral, TokenKind::IntegerLiteral}, {"1", "\"b\"", "2"}},
    {"1'b'.5",
     {TokenKind::IntegerLiteral, TokenKind::CharacterLiteral, TokenKind::FloatingPointLiteral},
     {"1", "'b'", ".5"}},
    {"\"a\"\"b\"", {TokenKind::StringLiteral, TokenKind::StringLiteral}, {"\"a\"", "\"b\""}},
    {"\"a\"\"\"", {TokenKind::StringLiteral, TokenKind::StringLiteral}, {"\"a\"", "\"\""}},
    {"\"\" \"\"", {TokenKind::StringLiteral, TokenKind::StringLiteral}, {"\"\"", "\"\""}},
    {"'a''b'", {TokenKind::CharacterLiteral, TokenKind::CharacterLiteral}, {"'a'", "'b'"}},
    {"\"a\"'b'", {TokenKind::StringLiteral, TokenKind::CharacterLiteral}, {"\"a\"", "'b'"}},
    {"\"a\"u8\"b\"", {TokenKind::StringLiteral, TokenKind::Utf8StringLiteral}, {"\"a\"", "u8\"b\""}},
    {"\"a\"\"\"\"\nb\"\"\"", {TokenKind::StringLiteral, TokenKind::TextBlock}, {"\"a\"", "\"\"\"\nb\"\"\""}},
    {"\"\"\"\nb\"\"\"c", {TokenKind::TextBlock, TokenKind::Identifier}, {"\"\"\"\nb\"\"\"", "c"}},
    {"\"a\"/* c */'b'// d", {TokenKind::StringLiteral, TokenKind::CharacterLiteral}, {"\"a\"", "'b'"}},
};

const std::vector<NeighbouringTokens> WORDS_BEFORE_QUOTES = {
    {"u8 \"a\"", {TokenKind::U8, TokenKind::StringLiteral}, {"u8", "\"a\""}},
    {"u8\t\"a\"", {TokenKind::U8, TokenKind::StringLiteral}, {"u8", "\"a\""}},
    {"u8\n\"a\"", {TokenKind::U8, TokenKind::StringLiteral}, {"u8", "\"a\""}},
    {"u8/**/\"a\"", {TokenKind::U8, TokenKind::StringLiteral}, {"u8", "\"a\""}},
    {"u8 \"\"\"\na\"\"\"", {TokenKind::U8, TokenKind::TextBlock}, {"u8", "\"\"\"\na\"\"\""}},
    {"u8'a'", {TokenKind::U8, TokenKind::CharacterLiteral}, {"u8", "'a'"}},
    {"u16\"a\"", {TokenKind::U16, TokenKind::StringLiteral}, {"u16", "\"a\""}},
    {"U8\"a\"", {TokenKind::Identifier, TokenKind::StringLiteral}, {"U8", "\"a\""}},
    {"xu8\"a\"", {TokenKind::Identifier, TokenKind::StringLiteral}, {"xu8", "\"a\""}},
    {"u8u8\"a\"", {TokenKind::Identifier, TokenKind::StringLiteral}, {"u8u8", "\"a\""}},
};

// Malformed literals that are closed on their line, so the lexer reads on directly behind them.
const std::vector<std::string> CLOSED_MALFORMED_LITERALS = {
    "''", "'ab'", "'\\q'", "'\\u12'", "'\U0001F600'", "\"\\q\"", "u8\"\\q\"", "\"a\\x41\"", "u8\"\\u12\"",
};

std::vector<std::string> unclosedLiteralsOfOneLine() {
  std::vector<std::string> literals;
  for(const auto& quotedKind : ONE_LINE_KINDS) {
    literals.push_back(quotedKind.opening);
    literals.push_back(quotedKind.opening + "a b");
    literals.push_back(quotedKind.opening + "\\q");
  }
  return literals;
}

void expectTokensWithoutError(const NeighbouringTokens& expected) {
  const auto lexed = lexText(expected.text);
  EXPECT_EQ(kindsOf(lexed.tokens), expected.kinds) << expected.text;
  EXPECT_EQ(textsOf(lexed.tokens), expected.texts) << expected.text;
  EXPECT_TRUE(lexed.diagnostics.empty()) << expected.text;
}

TEST(LexerQuotedLiteralEnd, literalMayStandDirectlyBesideAnotherToken) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& expected : LITERALS_BESIDE_OTHER_TOKENS) {
    expectTokensWithoutError(expected);
  }
}

TEST(LexerQuotedLiteralEnd, onlyTheWordU8DirectlyBeforeADoubleQuoteIsAPrefix) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& expected : WORDS_BEFORE_QUOTES) {
    expectTokensWithoutError(expected);
  }
}

// Spec 2.7, example `str e`: the second `"` ends the literal.
TEST(LexerQuotedLiteralEnd, quoteWithoutBackslashEndsAString) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("\"She said \"hi\" \"");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"\"She said \"", "hi", "\" \""}));
}

// Spec 2.4: a letter directly behind a number belongs to the malformed number, so `u8` is no prefix there.
TEST(LexerQuotedLiteralEnd, literalBehindAMalformedNumberIsRead) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("1u8\"a\"");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"\"a\""});
  EXPECT_EQ(lexed.diagnostics.size(), 1U);
}

TEST(LexerQuotedLiteralEnd, tokenDirectlyBehindAClosedMalformedLiteralIsRead) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : CLOSED_MALFORMED_LITERALS) {
    const auto lexed = lexText("1 " + literal + "x \"y\"");
    EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"1", "x", "\"y\""})) << literal;
    EXPECT_EQ(lexed.diagnostics.size(), 1U) << literal;
  }
}

TEST(LexerQuotedLiteralEnd, eachMalformedLiteralOfALineIsReported) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("'' 'ab' \"\\q\" u8\"\\q\" \"a");
  EXPECT_EQ(lexed.diagnostics.size(), 5U);
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1});
}

TEST(LexerQuotedLiteralEnd, lexerReadsOnAtTheNextLineBehindAnUnclosedLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : unclosedLiteralsOfOneLine()) {
    for(const auto& lineBreak : LINE_BREAKS) {
      const auto lexed = lexText("x " + literal + lineBreak + "y \"z\"");
      EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"x", "y", "\"z\""})) << literal;
      EXPECT_EQ(lexed.tokens[1].start.line, 2) << literal;
      EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1}) << literal;
    }
  }
}

// The example of docs/fragen.md, S4: the `"` on line 2 begins another string, which is not closed either.
TEST(LexerQuotedLiteralEnd, unclosedLiteralOnTheNextLineIsAnErrorOfItsOwn) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("str d = \"Hello\nWorld\";", {1, 2}));
  for(const auto& literal : unclosedLiteralsOfOneLine()) {
    const std::string text = literal + "\n" + literal + "\n" + literal + "\ny";
    EXPECT_TRUE(hasErrorsOnLines(text, {1, 2, 3}));
    EXPECT_EQ(textsOf(lexText(text).tokens), std::vector<std::string>{"y"}) << literal;
  }
}

TEST(LexerQuotedLiteralEnd, closedMalformedLiteralOnTheNextLineIsReported) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : unclosedLiteralsOfOneLine()) {
    const auto lexed = lexText(literal + "\n\"\\q\" 'ab'");
    EXPECT_EQ(errorLinesOf(lexed.diagnostics), (std::set<int>{1, 2})) << literal;
    EXPECT_EQ(lexed.diagnostics.size(), 3U) << literal;
  }
}

TEST(LexerQuotedLiteralEnd, unclosedLiteralsWithALineBetweenThemAreTwoErrors) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : unclosedLiteralsOfOneLine()) {
    const auto lexed = lexText(literal + "\nx\n" + literal + "\ny");
    EXPECT_EQ(errorLinesOf(lexed.diagnostics), (std::set<int>{1, 3})) << literal;
    EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"x", "y"})) << literal;
  }
}

// The second unclosed literal begins on line 4, where the text block ends, not on line 2 directly behind the first one.
TEST(LexerQuotedLiteralEnd, unclosedLiteralBehindATextBlockThatBeginsOnTheNextLineIsReported) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("\"a\n\"\"\"\nb\n\"\"\" \"c\nx");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), (std::set<int>{1, 4}));
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"\"\"\"\nb\n\"\"\"", "x"}));
}

TEST(LexerQuotedLiteralEnd, unclosedLiteralBehindALineWithClosedLiteralsIsReported) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const line : {"x", "\"a\"", "'a'", "u8\"a\"", "'a''b'", "\"\"'a'", "\"a\\\nb\"", "\"\"\"\na\"\"\""}) {
    const auto lexed = lexText(std::string(line) + "\n\"c\ny");
    EXPECT_EQ(lexed.diagnostics.size(), 1U) << line;
    EXPECT_EQ(textsOf(lexed.tokens).back(), "y") << line;
  }
  for(const char* const line : {"''", "'ab'", "\"\\q\"", "\"\"\"x\"\"\""}) {
    const auto lexed = lexText(std::string(line) + "\n\"c\ny");
    EXPECT_EQ(errorLinesOf(lexed.diagnostics), (std::set<int>{1, 2})) << line;
    EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"y"}) << line;
  }
}

TEST(LexerQuotedLiteralEnd, commentOrLiteralBehindAClosedLiteralMayGoBeyondTheLine) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const line : {"''", "'a''b'", "'a'", "\"\"'a'", "'ab'", "\"\\q\"", "\"a\"", "\"\"\"\na\"\"\""}) {
    for(const char* const rest : {"/* c\n */ y", "\"c \\\n\" y", "\"\"\"\nc\"\"\" y"}) {
      const std::string text = std::string(line) + " " + rest;
      const auto lexed = lexText(text);
      EXPECT_EQ(textsOf(lexed.tokens).back(), "y") << text;
      EXPECT_LE(lexed.diagnostics.size(), 1U) << text;
    }
  }
}

// The unclosed string goes up to the end of line 2, so the lexer reads on at line 3.
TEST(LexerQuotedLiteralEnd, lexerReadsOnBehindTheLastLineOfAnUnclosedContinuedString) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    const auto lexed = lexText(stringKind.opening + "a \\\nb\nx\n\"c");
    EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"x"});
    EXPECT_EQ(lexed.tokens.front().start.line, 3);
    EXPECT_EQ(errorLinesOf(lexed.diagnostics), (std::set<int>{1, 4}));
  }
}

// Every beginning of the literal, from its opening quotes up to the last character before its closing quotes.
TEST(LexerQuotedLiteralEnd, endOfFileAtEveryPlaceInsideALiteralIsOneErrorOnTheLineOfItsStart) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& quotedKind : ALL_QUOTED_KINDS) {
    const bool isOneLineKind = quotedKind.opening.back() != '\n';
    const std::string content = isOneLineKind ? "a\\n\\u00E4\\\"\\' b" : " a \"\" ' b\n\n  c\n\"\"";
    for(std::size_t length = 0; length <= content.size(); ++length) {
      const auto lexed = lexText("x\ny " + quotedKind.opening + content.substr(0, length));
      EXPECT_EQ(lexed.diagnostics.size(), 1U) << content.substr(0, length);
      EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2}) << content.substr(0, length);
      EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"x", "y"})) << content.substr(0, length);
    }
  }
}

TEST(LexerQuotedLiteralEnd, endOfFileAtEveryPlaceBehindALineContinuationIsOneErrorOnTheLineOfItsStart) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    for(const auto& lineBreak : LINE_BREAKS) {
      for(const char* const rest : {"", " ", "  b", "b c"}) {
        const auto lexed = lexText("x\ny " + stringKind.opening + "a\\" + lineBreak + rest);
        EXPECT_EQ(lexed.diagnostics.size(), 1U) << rest;
        EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2}) << rest;
        EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"x", "y"})) << rest;
      }
    }
  }
}

TEST(LexerQuotedLiteralEnd, openingQuotesWithoutTheirLastQuoteAreAnotherLiteral) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(isOneToken("\"\"", TokenKind::StringLiteral));
  EXPECT_TRUE(isOneToken("u8\"\"", TokenKind::Utf8StringLiteral));
}

} // namespace
} // namespace ipp::test
