// Tests of what a token records about its line for the preprocessor (work plan, stage M1, *Offene Fragen*): a tab
// outside a comment before it (S8), and before it an error that gives no token (S11, S12). The preprocessor decides
// what that means; the lexer only records it. That a line continues a directive is tested in LineContinuationTest.cpp.

#include "LexedText.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <string>
#include <string_view>

namespace ipp::test {
namespace {

using lexer::Token;
using lexer::TokenKind;

// The first token `#define` of `text`.
Token directiveNameIn(std::string_view text) {
  for(const auto& token : lexText(text).tokens) {
    if(token.kind == TokenKind::DirectiveDefine) {
      return token;
    }
  }
  ADD_FAILURE() << text << " has no token #define";
  return Token{TokenKind::EndOfFile, "", {}, {}};
}

TEST(LexerTokenLine, tabBeforeADirectiveNameIsRecorded) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view before : {"\t", " \t ", "\t/* c */", "/* c */\t", "/* a\nb */\t", "x\t", "\t`"}) {
    EXPECT_TRUE(directiveNameIn(std::string(before) + "#define X").line.hasTabBefore) << before;
  }
}

TEST(LexerTokenLine, otherWhitespaceBeforeADirectiveNameIsNoTab) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view before : {"", "  ", "\n", "/* c */", "x "}) {
    EXPECT_FALSE(directiveNameIn(std::string(before) + "#define X").line.hasTabBefore) << before;
  }
}

// S8 names only a tab outside a comment.
TEST(LexerTokenLine, tabInACommentIsNotRecorded) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view before : {"/*\t*/", "/*\n\t*/", "//\t\n"}) {
    EXPECT_FALSE(directiveNameIn(std::string(before) + "#define X").line.hasTabBefore) << before;
  }
}

TEST(LexerTokenLine, tabOnAnotherLineOrBehindTheNameIsNotRecorded) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {"\t\n#define X", "\t/*\n*/#define X", "a\t\r#define X", "#define\tX"}) {
    EXPECT_FALSE(directiveNameIn(text).line.hasTabBefore) << text;
  }
}

// S8 speaks of every tab outside a comment, so one in a literal on the line of the directive name counts as well.
TEST(LexerTokenLine, tabInALiteralIsRecordedOnTheLineOfTheTab) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(directiveNameIn("\"\t\" #define X").line.hasTabBefore);
  EXPECT_TRUE(directiveNameIn("\"\"\"\n\t\"\"\" #define X").line.hasTabBefore);
  EXPECT_TRUE(directiveNameIn("\"a\\\r\t\" #define X").line.hasTabBefore);
  EXPECT_FALSE(directiveNameIn("\"\"\"\n\t\n\"\"\" #define X").line.hasTabBefore);
  EXPECT_FALSE(directiveNameIn("\"\t\\\n\" #define X").line.hasTabBefore);
  EXPECT_FALSE(directiveNameIn("\"\t\\\r\" #define X").line.hasTabBefore);
}

// A malformed literal, a `#` without a directive name, a `\` and another character of no token.
TEST(LexerTokenLine, errorBeforeADirectiveNameIsRecorded) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view before :
      {"100_ ", "''", "'ab' ", "\"\\q\" ", "#foo ", "# ", "#", "\\", "`", "` a ", "\"\"\"x\"\"\" "}) {
    EXPECT_TRUE(directiveNameIn(std::string(before) + "#define X").line.hasErrorBefore) << before;
  }
}

TEST(LexerTokenLine, tokenOrCommentBeforeADirectiveNameIsNoError) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view before : {"", "a ", "1 ", "'a' ", "\"a\\\nb\" ", "+ ", "/* ` */ "}) {
    EXPECT_FALSE(directiveNameIn(std::string(before) + "#define X").line.hasErrorBefore) << before;
  }
}

TEST(LexerTokenLine, errorOnAnotherLineOrBehindTheNameIsNotRecorded) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {"`\n#define X", "` /*\n*/ #define X", "'a\n#define X", "#define `X"}) {
    EXPECT_FALSE(directiveNameIn(text).line.hasErrorBefore) << text;
  }
}

// S12: the end of a malformed literal gives no token, so the directive name on this line records the error.
TEST(LexerTokenLine, endOfAMalformedLiteralOfSeveralLinesIsRecordedAsAnError) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(directiveNameIn("\"\\q \\\nb\" #define X").line.hasErrorBefore);
}

// S12: at a well-formed literal the preprocessor sees from its end position that it ends on this line.
TEST(LexerTokenLine, literalOfSeveralLinesEndsOnTheLineOfTheDirectiveNameBehindIt) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("\"\"\"\na\"\"\" #define X");
  ASSERT_EQ(lexed.tokens[1].kind, TokenKind::DirectiveDefine);
  EXPECT_EQ(lexed.tokens[0].end.line, lexed.tokens[1].start.line);
}

TEST(LexerTokenLine, continuedLineBeginsWithoutTabAndError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("\t#define ` \\\nz");
  EXPECT_FALSE(lexed.tokens[1].line.hasTabBefore);
  EXPECT_FALSE(lexed.tokens[1].line.hasErrorBefore);
}

TEST(LexerTokenLine, endOfFileOnALineOfItsOwnHasNothingBeforeIt) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("\t`\n");
  EXPECT_FALSE(lexed.tokens.back().line.hasTabBefore);
  EXPECT_FALSE(lexed.tokens.back().line.hasErrorBefore);
}

} // namespace
} // namespace ipp::test
