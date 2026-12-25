// Tests of what a token records about its line for the preprocessor (work plan, stage M1, item 3 and *Offene Fragen*):
// a tab outside a comment before it (S8), before it an error that gives no token (S11, S12, S18), and before it the end
// of a malformed literal from an earlier line (S9). The preprocessor decides what that means; the lexer only records
// it. That a line continues a directive is tested in LineContinuationTest.cpp.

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
  for(const std::string_view text :
      {"\t\n#define X", "\t/*\n*/#define X", "a\t\r#define X", "\t\"a \\\nb\" #define X", "#define\tX"}) {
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
  for(const std::string_view text : {"`\n#define X", "` /*\n*/ #define X", "'a\n#define X", "` \"a \\\nb\" #define X",
                                     "\"\\q \\\nb\" \"a \\\nb\" #define X", "#define `X"}) {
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

// Work plan, stage M1, item 3: a malformed literal gives no token, so the tokens behind it record that it ends there.
// Of the malformed literals of several lines, only a closed string with a wrong escape on its first line is no open
// case and can have tokens behind it on its last line.
TEST(LexerTokenLine, everyTokenBehindTheEndOfAMalformedLiteralFromAnEarlierLineRecordsIt) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text :
      {"\"\\q \\\nb\" #define X", "#define S \"\\q \\\nb\" y z", "\"\\q \\\n\\\n\" ` y z"}) {
    const auto tokens = lexText(text).tokens;
    EXPECT_TRUE(tokens[tokens.size() - 3].line.endsMalformedLiteralBefore) << text;
    EXPECT_TRUE(tokens[tokens.size() - 2].line.endsMalformedLiteralBefore) << text;
  }
}

TEST(LexerTokenLine, malformedLiteralOnOneLineIsNotRecordedAsAnEndFromAnEarlierLine) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view before : {"\"\\q\" ", "'ab' ", "100_ ", "\"\"\"x\"\"\" "}) {
    EXPECT_FALSE(directiveNameIn(std::string(before) + "#define X").line.endsMalformedLiteralBefore) << before;
  }
}

TEST(LexerTokenLine, otherErrorIsNotRecordedAsTheEndOfAMalformedLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view before : {"` ", "#foo ", "\\ ", "\"a \\\nb\" ` "}) {
    EXPECT_FALSE(directiveNameIn(std::string(before) + "#define X").line.endsMalformedLiteralBefore) << before;
  }
}

TEST(LexerTokenLine, wellFormedLiteralOfSeveralLinesIsNotRecordedAsMalformed) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view before : {"\"a \\\nb\" ", "\"\"\"\na\"\"\" ", "\"\\q \\\nb\" \"a \\\nb\" "}) {
    EXPECT_FALSE(directiveNameIn(std::string(before) + "#define X").line.endsMalformedLiteralBefore) << before;
  }
}

TEST(LexerTokenLine, endOfAMalformedLiteralIsNotRecordedOnTheNextLine) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view before : {"\"\\q \\\nb\"\n", "\"\\q \\\nb\" /*\n*/ ", "#undef Y \"\\q \\\nb\"\n"}) {
    EXPECT_FALSE(directiveNameIn(std::string(before) + "#define X").line.endsMalformedLiteralBefore) << before;
  }
}

TEST(LexerTokenLine, continuedLineBeginsWithoutTab) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_FALSE(lexText("\t#define X \\\nz").tokens[2].line.hasTabBefore);
}

TEST(LexerTokenLine, continuedLineBeginsWithoutError) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_FALSE(lexText("#define X ` \\\nz").tokens[2].line.hasErrorBefore);
}

TEST(LexerTokenLine, endOfFileOnALineOfItsOwnHasNoTabBeforeIt) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_FALSE(lexText("\t\n").tokens.back().line.hasTabBefore);
}

TEST(LexerTokenLine, endOfFileOnALineOfItsOwnHasNoErrorBeforeIt) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_FALSE(lexText("`\n").tokens.back().line.hasErrorBefore);
}

} // namespace
} // namespace ipp::test
