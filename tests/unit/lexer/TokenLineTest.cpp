// Tests of what a token records about its line besides the directive (docs/fragen.md, S38): that an error which gives
// no token stands before it. That a line continues a directive is tested in LineContinuationTest.cpp, which directive
// a token belongs to in DirectivePartsTest.cpp.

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

// The end of a malformed literal gives no token, so the directive name on this line records the error.
TEST(LexerTokenLine, endOfAMalformedLiteralOfSeveralLinesIsRecordedAsAnError) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(directiveNameIn("\"\\q \\\nb\" #define X").line.hasErrorBefore);
}

TEST(LexerTokenLine, everyTokenBehindTheErrorOnItsLineRecordsIt) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string_view text : {"` y z", "\"\"\"\n\\q\"\"\" y z", "#define X \\\n` y z"}) {
    const auto tokens = lexText(text).tokens;
    EXPECT_TRUE(tokens[tokens.size() - 3].line.hasErrorBefore) << text;
    EXPECT_TRUE(tokens[tokens.size() - 2].line.hasErrorBefore) << text;
  }
}

TEST(LexerTokenLine, continuedLineBeginsWithoutError) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_FALSE(lexText("#define X ` \\\nz").tokens[2].line.hasErrorBefore);
}

// The unclosed literal stands on the line before (docs/fragen.md, S19).
TEST(LexerTokenLine, lineContinuedByAnUnclosedLiteralBeginsWithoutError) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_FALSE(lexText("#define X 'a \\\nz").tokens[2].line.hasErrorBefore);
}

TEST(LexerTokenLine, endOfFileBehindAnUnclosedLiteralOrPathRecordsTheError) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string_view text : {"'a", "\"a", "\"\"\"\na", "import <a"}) {
    EXPECT_TRUE(lexText(text).tokens.back().line.hasErrorBefore) << text;
  }
}

TEST(LexerTokenLine, endOfFileOnALineOfItsOwnHasNoErrorBeforeIt) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_FALSE(lexText("`\n").tokens.back().line.hasErrorBefore);
}

} // namespace
} // namespace ipp::test
