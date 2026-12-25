// Tests of the lexer for text blocks with and without the prefix `u8` (spec 2.7): the line of the opening `"""`, the
// content and the closing `"""`. A malformed escape sequence always stands behind the first line of a text block whose
// opening line is right, so its error line is open question S2; text behind the opening `"""` without a closing `"""`
// on the same line is open question S5 (work plan, stage M1, *Offene Fragen*). No test here expects anything for these
// cases.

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
const std::vector<std::string> OPENING_QUOTES = {"\"\"\"", "u8\"\"\""};
const std::string CLOSING_QUOTES = "\"\"\"";

// Characters behind the opening `"""` that do not count as text, or that change where the text block ends.
bool isTextThatNeedsNoTestOfItsOwn(char character) {
  return std::string(" \t\n\r\"\\").find(character) == std::string::npos;
}

// The text blocks of spec 2.7 and of valid/text_blocks.ipp.
TEST(LexerTextBlocks, textBlockOfSeveralLinesIsOneToken) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    for(const char* const content :
        {"    Roses are \"red\",\n      violets are \"\"blue\"\".\n    ", "    first\n    second", "    ", "",
         "      Tab:\\there\n      Escaped quotes: \\\"\"\"\n      ", "\n\n", "  \u00E4 and \u20AC\n"}) {
      EXPECT_TRUE(isOneToken(blockKind.literalWith(content), blockKind.kind));
    }
  }
}

TEST(LexerTextBlocks, eachLineBreakMayEndTheLinesOfATextBlock) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    const std::string openingQuotes = blockKind.opening.substr(0, blockKind.opening.size() - 1);
    for(const auto& lineBreak : LINE_BREAKS) {
      EXPECT_TRUE(
          isOneToken(openingQuotes + lineBreak + "a" + lineBreak + lineBreak + "b" + CLOSING_QUOTES, blockKind.kind));
    }
  }
}

TEST(LexerTextBlocks, spacesAndTabsMayFollowTheOpeningQuotes) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    const std::string openingQuotes = blockKind.opening.substr(0, blockKind.opening.size() - 1);
    for(const auto& lineBreak : LINE_BREAKS) {
      for(const char* const whitespace : {" ", "\t", " \t ", "\t\t  "}) {
        EXPECT_TRUE(isOneToken(openingQuotes + whitespace + lineBreak + "a" + CLOSING_QUOTES, blockKind.kind));
      }
    }
  }
}

TEST(LexerTextBlocks, everyAsciiCharacterExceptTheBackslashMayStandInTheContent) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    for(int code = 0; code <= HIGHEST_ASCII_CHARACTER; ++code) {
      const char character = static_cast<char>(code);
      if(character != '\\') {
        EXPECT_TRUE(isOneToken(blockKind.literalWith(std::string("a") + character + "b"), blockKind.kind)) << code;
      }
    }
  }
}

TEST(LexerTextBlocks, characterOutsideAsciiMayStandInTheContent) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    for(const char* const content : {"\u20AC", "\U0001F600", "\u2028", "\uFEFF", "\u0378", "\U0002EBF0"}) {
      EXPECT_TRUE(isOneToken(blockKind.literalWith(content), blockKind.kind));
    }
  }
}

// Spec 2.1: `//` and `/*` inside a text block do not begin a comment.
TEST(LexerTextBlocks, commentStartHasNoMeaningInATextBlock) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    for(const char* const content : {"// a", "/* a", "a /* b */ c"}) {
      EXPECT_TRUE(isOneToken(blockKind.literalWith(content), blockKind.kind));
    }
  }
}

TEST(LexerTextBlocks, oneOrTwoQuotesDoNotEndATextBlock) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    for(const char* const content : {"\"a", "\"\"a", "a \" b \"\" c", "\"\n", "\"\"\n", "\"\" \"\" ", "\"a\" \"b\" "}) {
      EXPECT_TRUE(isOneToken(blockKind.literalWith(content), blockKind.kind));
    }
  }
}

// Spec 2.7: `\"""` is the escape sequence `\"` followed by `""`.
TEST(LexerTextBlocks, escapedQuoteDoesNotCountForTheClosingQuotes) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    for(const char* const content :
        {"\\\"\"\" a", "\\\"\"\"\n", "\"\\\"\" ", "\"\"\\\"\"\" ", "a\\\"\\\"\\\"", "a\\\"", "\"\"\\\"", "\\\"\\\""}) {
      EXPECT_TRUE(isOneToken(blockKind.literalWith(content), blockKind.kind));
    }
  }
}

TEST(LexerTextBlocks, quotesBehindAnEscapedBackslashEndTheTextBlock) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    EXPECT_TRUE(isOneToken(blockKind.literalWith("a\\\\"), blockKind.kind));
  }
}

// Spec 2.7: the text block ends at the next `"""`, so in `a""""` the fourth `"` begins a new literal.
TEST(LexerTextBlocks, firstThreeOfFourQuotesEndTheTextBlock) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    const std::string block = blockKind.literalWith("a");
    const auto lexed = lexText(block + "\"\nx");
    EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{block, "x"}));
    EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2});
  }
}

TEST(LexerTextBlocks, firstThreeOfFiveQuotesEndTheTextBlock) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    const std::string block = blockKind.literalWith("a");
    const auto lexed = lexText(block + "\"\"");
    EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{block, "\"\""}));
    EXPECT_EQ(kindsOf(lexed.tokens), (std::vector<TokenKind>{blockKind.kind, TokenKind::StringLiteral}));
    EXPECT_TRUE(lexed.diagnostics.empty());
  }
}

// invalid/lexer/text_block_same_line.ipp; the closing `"""` alone is something else than spaces and tabs as well.
TEST(LexerTextBlocks, closingQuotesOnTheOpeningLineAreError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& openingQuotes : OPENING_QUOTES) {
    for(const char* const text : {"text", "", " ", " \t ", "a \"b\" c", "\\\"", "\\\"\"\" a", "\\q", "/* c */", "//"}) {
      EXPECT_TRUE(isMalformedTextBlock(openingQuotes + text + CLOSING_QUOTES, TEXT_BEHIND_OPENING_QUOTES));
    }
  }
}

// The rule itself, without the question where the lexer reads on (S5).
TEST(LexerTextBlocks, everyOtherAsciiCharacterBehindTheOpeningQuotesBreaksTheRule) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& openingQuotes : OPENING_QUOTES) {
    for(int code = 0; code <= HIGHEST_ASCII_CHARACTER; ++code) {
      const char character = static_cast<char>(code);
      if(isTextThatNeedsNoTestOfItsOwn(character)) {
        const std::string block = openingQuotes + " " + character + "\n" + CLOSING_QUOTES;
        EXPECT_EQ(brokenRuleAtTheStartOf(block), TEXT_BEHIND_OPENING_QUOTES) << code;
      }
    }
  }
}

// A single `"`, an escape sequence, a `\` before the line break, U+00A0, U+000B and U+2028 (no spaces, spec 2.1).
TEST(LexerTextBlocks, otherTextBehindTheOpeningQuotesBreaksTheRule) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& openingQuotes : OPENING_QUOTES) {
    for(const char* const text : {"\"", "\"\"a", "\\n", "\\", "\u00A0", "\x0B", "\u2028", "// c", "\t x"}) {
      EXPECT_EQ(brokenRuleAtTheStartOf(openingQuotes + text + "\na" + CLOSING_QUOTES), TEXT_BEHIND_OPENING_QUOTES);
      EXPECT_EQ(brokenRuleAtTheStartOf("\n\n" + openingQuotes + text + "\na" + CLOSING_QUOTES),
                TEXT_BEHIND_OPENING_QUOTES);
    }
  }
}

TEST(LexerTextBlocks, missingClosingQuotesAreErrorOnTheLineOfTheOpeningQuotes) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& openingQuotes : OPENING_QUOTES) {
    for(const char* const rest :
        {"", " \t", "\n", "\n    text\n", "\n a \"\"", "\n a\\\"\"\"", "\n\"\n\"\n\"", "\n'a"}) {
      const auto lexed = lexText("x\ny " + openingQuotes + rest);
      EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2}) << rest;
      EXPECT_EQ(lexed.diagnostics.size(), 1U) << rest;
      EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"x", "y"})) << rest;
    }
  }
}

TEST(LexerTextBlocks, messageOfAnUnclosedTextBlockNamesTheMissingQuotes) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("\"\"\"\na");
  ASSERT_EQ(lexed.diagnostics.size(), 1U);
  EXPECT_EQ(lexed.diagnostics.front().message, "[Lexer] : malformed text block: " + std::string(TEXT_BLOCK_NOT_CLOSED));
}

// Spec 2.7 and 2.8: a text block must not contain a line continuation. Only the line of the error is open (S2).
TEST(LexerTextBlocks, eachLineBreakBehindABackslashBreaksTheRule) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    for(const auto& lineBreak : LINE_BREAKS) {
      EXPECT_EQ(brokenRuleAtTheStartOf(blockKind.literalWith("one \\" + lineBreak + "two\n")), MALFORMED_ESCAPE);
    }
  }
}

// Work plan, stage M1, *Was der Lexer nicht meldet*.
TEST(LexerTextBlocks, singleSurrogateIsNotReportedByTheLexer) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& blockKind : TEXT_BLOCK_KINDS) {
    EXPECT_TRUE(isOneToken(blockKind.literalWith("\\uD83D"), blockKind.kind));
  }
}

// The options of question S5 agree here: nothing behind the closing `"""` goes beyond the end of the line.
TEST(LexerTextBlocks, literalsAndCommentsInsideTheLineBehindAMalformedTextBlockDoNotChangeTheNextLine) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& openingQuotes : OPENING_QUOTES) {
    for(const char* const rest : {" /* c */", " // c", " \"a\"", " 'a'", " \"\"\"b\"\"\"", " \"a", " 'a"}) {
      const auto lexed = lexText(openingQuotes + "text" + CLOSING_QUOTES + rest + "\nx /* c\n */ \"a \\\n b\"");
      EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1}) << rest;
      EXPECT_EQ(textsOf(lexed.tokens).back(), "\"a \\\n b\"") << rest;
    }
  }
}

} // namespace
} // namespace ipp::test
