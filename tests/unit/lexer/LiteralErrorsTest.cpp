// Tests of the lexer for the number and the lines of the errors of a malformed string literal (docs/fragen.md, S2, S5,
// S13 and S16) and for the reading behind it. Which literals are malformed is tested in StringLiteralsTest.cpp,
// TextBlocksTest.cpp and EscapeSequencesTest.cpp, character literals in CharacterLiteralsTest.cpp.
//
// In the comments, `/` stands for a line break.

#include "LexedText.h"
#include "QuotedLiteralChecks.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <string>
#include <vector>

namespace ipp::test {
namespace {

const std::string TEXT_BLOCK_QUOTES = "\"\"\"";

// The example of S2: `\q` in a text block that begins on line 1 and in a string that begins on line 5.
TEST(LexerLiteralErrors, errorInAClosedLiteralStandsOnTheLineOfTheBackslash) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines(
      "str t = \"\"\"\n    eins\n    zwei \\q\n    \"\"\";\nstr s = \"eins \\\n    zwei \\q\";", {3, 6}));
}

// The example of S16.
TEST(LexerLiteralErrors, everyMalformedEscapeSequenceOfATextBlockIsReported) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("str t = \"\"\"\n    eins \\q\n    zwei \\q\n    \"\"\";", {2, 3}));
}

TEST(LexerLiteralErrors, eachBackslashOfOneLineIsAnErrorOfItsOwn) {
  IPP_REQUIRE_STAGE(M2);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    EXPECT_TRUE(hasErrorsOnLines(blockKind.literalWith("\\q \\\\ \\q\n\\q"), {2, 2, 3}));
  }
  for(const auto& stringKind : REGULAR_STRING_KINDS) {
    EXPECT_TRUE(hasErrorsOnLines(stringKind.literalWith("\\q\\q \\\n\\n \\q"), {1, 1, 2}));
  }
}

// Spec 2.8: a line continuation in a text block is an error, on the line of its `\`.
TEST(LexerLiteralErrors, lineContinuationInATextBlockIsErrorOnTheLineOfTheBackslash) {
  IPP_REQUIRE_STAGE(M2);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    for(const auto& lineBreak : LINE_BREAKS) {
      EXPECT_TRUE(hasErrorsOnLines(blockKind.literalWith("one \\" + lineBreak + "two\n"), {2}));
    }
  }
}

TEST(LexerLiteralErrors, eachErrorOfAClosedLiteralNamesTheEscapeSequence) {
  IPP_REQUIRE_STAGE(M2);
  const auto lexed = lexText("\"\\q \\\n\\q\"");
  ASSERT_EQ(lexed.diagnostics.size(), 2U);
  for(const auto& diagnostic : lexed.diagnostics) {
    EXPECT_EQ(diagnostic.message, "[Lexer] : malformed regular string literal: " + std::string(MALFORMED_ESCAPE));
  }
}

TEST(LexerLiteralErrors, closedLiteralWithErrorsOnLaterLinesGivesNoToken) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string literal : {"\"a \\\n\\q\"", "\"\"\"\n\\q\n\"\"\"", "\"\"\"x\n\"\"\""}) {
    EXPECT_EQ(textsOf(lexText("x " + literal + " y").tokens), (std::vector<std::string>{"x", "y"})) << literal;
  }
}

// The example of S5: `"""text` on line 1, the closing `"""` on line 3.
TEST(LexerLiteralErrors, textBehindTheOpeningQuotesIsOneError) {
  IPP_REQUIRE_STAGE(M2);
  const std::string text = "str t = \"\"\"text\n    mehr\n    \"\"\";";
  EXPECT_TRUE(hasErrorsOnLines(text, {1}));
  EXPECT_EQ(textsOf(lexText(text).tokens), (std::vector<std::string>{"str", "t", "=", ";"}));
}

TEST(LexerLiteralErrors, messageForTextBehindTheOpeningQuotesOfSeveralLinesNamesTheRule) {
  IPP_REQUIRE_STAGE(M2);
  const auto lexed = lexText("\"\"\"text\n\"\"\"");
  ASSERT_EQ(lexed.diagnostics.size(), 1U);
  EXPECT_EQ(lexed.diagnostics.front().message,
            "[Lexer] : malformed text block: " + std::string(TEXT_BEHIND_OPENING_QUOTES));
}

// Order of the controller for S5: the error stands for everything wrong on the line of the opening quotes.
TEST(LexerLiteralErrors, backslashBehindTheOpeningQuotesIsNoFurtherError) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string behind : {"\\q", "\\q \\q", "\\", "x \\", "\\q\"\"\" \"\"\""}) {
    EXPECT_TRUE(hasErrorsOnLines(TEXT_BLOCK_QUOTES + behind + "\n" + TEXT_BLOCK_QUOTES, {1})) << behind;
  }
}

TEST(LexerLiteralErrors, backslashOnALaterLineOfATextBlockWithTextBehindItsOpeningQuotesIsAFurtherError) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("\"\"\"a \\q\n\\q\n\\n\n\\q\"\"\"", {1, 2, 4}));
}

// The closing `"""` on the line of the opening one ends the text block, so what follows is read as everywhere.
TEST(LexerLiteralErrors, textBehindATextBlockOfOneLineMayGoBeyondTheLine) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string rest : {"/* c\n */ y", "\"c \\\n\" y", "\"\"\"\nc\"\"\" y"}) {
    const auto lexed = lexText("\"\"\"text\"\"\" " + rest);
    EXPECT_EQ(textsOf(lexed.tokens).back(), "y") << rest;
    EXPECT_EQ(lexed.diagnostics.size(), 1U) << rest;
  }
}

// The example of S13: the closing `"` is missing, and `\q` stands on line 2.
TEST(LexerLiteralErrors, unclosedStringWithAnErrorOnALaterLineIsOneError) {
  IPP_REQUIRE_STAGE(M2);
  const std::string text = "str s = \"eins \\\n    zwei \\q\ni32 k = 1;";
  EXPECT_TRUE(hasErrorsOnLines(text, {1}));
  EXPECT_EQ(textsOf(lexText(text).tokens), (std::vector<std::string>{"str", "s", "=", "i32", "k", "=", "1", ";"}));
}

TEST(LexerLiteralErrors, unclosedTextBlockWithAnErrorOnALaterLineIsOneError) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("x\n\"\"\"\n\\q\n#define X \\\n1\n", {2}));
}

TEST(LexerLiteralErrors, unclosedTextBlockWithTextBehindItsOpeningQuotesIsOneError) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("x\n\"\"\"text\n\\q\n", {2}));
}

} // namespace
} // namespace ipp::test
