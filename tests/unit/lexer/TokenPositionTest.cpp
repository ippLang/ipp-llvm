// Tests of the positions of tokens (work plan, stage M1, item 3): start and end, each with line and byte offset; the
// end is the position directly after the last byte of the token.

#include "LexedText.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

using lexer::TokenKind;

TEST(LexerTokenPosition, startAndEndAreByteOffsetsWithAnExclusiveEnd) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("ab  cd");
  EXPECT_EQ(lexed.tokens[0].start.offset, 0U);
  EXPECT_EQ(lexed.tokens[0].end.offset, 2U);
  EXPECT_EQ(lexed.tokens[1].start.offset, 4U);
  EXPECT_EQ(lexed.tokens[1].end.offset, 6U);
}

TEST(LexerTokenPosition, offsetsCountBytesNotCharacters) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("gr\u00F6\u00DFe x");
  EXPECT_EQ(lexed.tokens[0].end.offset, 7U);
  EXPECT_EQ(lexed.tokens[1].start.offset, 8U);
}

TEST(LexerTokenPosition, startAndEndCarryTheLineOfTheToken) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\r\n  bc");
  EXPECT_EQ(lexed.tokens[1].start.line, 2);
  EXPECT_EQ(lexed.tokens[1].end.line, 2);
}

// CR LF is one line break (spec 1) but two bytes of the module text.
TEST(LexerTokenPosition, carriageReturnLineFeedTakesTwoBytesOfTheOffset) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\r\nbc");
  EXPECT_EQ(lexed.tokens[1].start.offset, 3U);
}

TEST(LexerTokenPosition, commentBetweenTokensLeavesAGap) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a/**/b");
  EXPECT_EQ(lexed.tokens[0].end.offset, 1U);
  EXPECT_EQ(lexed.tokens[1].start.offset, 5U);
}

TEST(LexerTokenPosition, numberLiteralStartsAtItsFirstAndEndsBehindItsLastCharacter) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("x\n 1_000.5e+3f 0xFF");
  EXPECT_EQ(lexed.tokens[1].start.offset, 3U);
  EXPECT_EQ(lexed.tokens[1].end.offset, 14U);
  EXPECT_EQ(lexed.tokens[2].start.offset, 15U);
  EXPECT_EQ(lexed.tokens[2].end.offset, 19U);
}

TEST(LexerTokenPosition, numberLiteralCarriesItsLineAtItsStartAndItsEnd) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("x\n17\n");
  EXPECT_EQ(lexed.tokens[1].start.line, 2);
  EXPECT_EQ(lexed.tokens[1].end.line, 2);
}

TEST(LexerTokenPosition, malformedNumberLiteralLeavesAGap) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a 2f\u00E4st 17");
  EXPECT_EQ(lexed.tokens[0].end.offset, 1U);
  EXPECT_EQ(lexed.tokens[1].start.offset, 9U);
}

TEST(LexerTokenPosition, literalOfSeveralLinesStartsOnItsFirstAndEndsOnItsLastLine) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view literal :
      {"\"a \\\r\n b\"", "u8\"a \\\r\n b\"", "\"\"\"\n b\"\"\"", "u8\"\"\"\r\n\"\"\""}) {
    const auto lexed = lexText("x\n " + std::string(literal) + "y");
    ASSERT_EQ(lexed.tokens.size(), 4U) << literal;
    EXPECT_EQ(lexed.tokens[1].start.line, 2) << literal;
    EXPECT_EQ(lexed.tokens[1].start.offset, 3U) << literal;
    EXPECT_EQ(lexed.tokens[1].end.line, 3) << literal;
    EXPECT_EQ(lexed.tokens[1].end.offset, 3U + literal.size()) << literal;
    EXPECT_EQ(lexed.tokens[2].start.line, 3) << literal;
    EXPECT_EQ(lexed.tokens[2].start.offset, 3U + literal.size()) << literal;
  }
}

TEST(LexerTokenPosition, literalOfOneLineStartsAtItsFirstQuoteOrPrefixAndEndsBehindItsLastQuote) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("x\n '\u20AC' u8\"\u00E4\"");
  EXPECT_EQ(lexed.tokens[1].start.offset, 3U);
  EXPECT_EQ(lexed.tokens[1].end.offset, 8U);
  EXPECT_EQ(lexed.tokens[1].end.line, 2);
  EXPECT_EQ(lexed.tokens[2].start.offset, 9U);
  EXPECT_EQ(lexed.tokens[2].end.offset, 15U);
}

TEST(LexerTokenPosition, malformedLiteralBetweenQuotesLeavesAGap) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a '\u20ACb' 17");
  EXPECT_EQ(lexed.tokens[0].end.offset, 1U);
  EXPECT_EQ(lexed.tokens[1].start.offset, 9U);
}

TEST(LexerTokenPosition, lastTokenIsEndOfFileAtTheEndOfTheText) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("ab\n");
  ASSERT_EQ(lexed.tokens.size(), 2U);
  const auto& endOfFile = lexed.tokens.back();
  EXPECT_EQ(endOfFile.kind, TokenKind::EndOfFile);
  EXPECT_EQ(endOfFile.text, "");
  EXPECT_EQ(endOfFile.start.line, 2);
  EXPECT_EQ(endOfFile.start.offset, 3U);
  EXPECT_EQ(endOfFile.end.line, 2);
  EXPECT_EQ(endOfFile.end.offset, 3U);
}

TEST(LexerTokenPosition, emptyFileHasOnlyTheEndOfFileTokenOnLineOne) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("");
  ASSERT_EQ(lexed.tokens.size(), 1U);
  EXPECT_EQ(lexed.tokens.front().kind, TokenKind::EndOfFile);
  EXPECT_EQ(lexed.tokens.front().start.line, 1);
  EXPECT_EQ(lexed.tokens.front().start.offset, 0U);
}

TEST(LexerTokenPosition, textOfATokenIsItsBytesBetweenStartAndEnd) {
  IPP_REQUIRE_STAGE(M1);
  const std::string_view text = "  _x1\t\u00E9t\u00E9";
  const auto lexed = lexText(text);
  ASSERT_EQ(lexed.tokens.size(), 3U);
  for(std::size_t i = 0; i + 1 < lexed.tokens.size(); ++i) {
    const auto& token = lexed.tokens[i];
    EXPECT_EQ(token.text, text.substr(token.start.offset, token.end.offset - token.start.offset));
  }
}

} // namespace
} // namespace ipp::test
