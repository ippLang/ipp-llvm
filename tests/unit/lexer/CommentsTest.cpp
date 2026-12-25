// Tests of the lexer for comments (spec 2.1): line comments, block comments that do not nest, and the error of an
// unclosed block comment on the line of its `/*` (test README, *Where an error is reported*).

#include "LexedText.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <string>

namespace ipp::test {
namespace {

TEST(LexerComments, lineCommentEndsAtTheEndOfItsLine) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a // b c\nd");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", "d"}));
  EXPECT_EQ(lexed.tokens[1].start.line, 2);
}

TEST(LexerComments, lineCommentEndsBeforeCarriageReturnLineFeed) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a // b\r\nd");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", "d"}));
  EXPECT_EQ(lexed.tokens[1].start.line, 2);
}

TEST(LexerComments, lineCommentEndsBeforeALoneCarriageReturn) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a // b\rd");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", "d"}));
}

TEST(LexerComments, lineCommentMayEndAtTheEndOfTheFile) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a // b");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"a"});
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerComments, lineSeparatorDoesNotEndALineComment) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("// a \u2028 b\nc");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"c"});
  EXPECT_TRUE(lexed.diagnostics.empty());
}

// Spec 2.1: every character of a comment is ignored, also one that is an error outside a comment.
TEST(LexerComments, charactersThatAreErrorsElsewhereAreIgnoredInComments) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("// \u20AC ` \\ \u00A0 1 \"\n/* \u20AC ` \\ \u00A0 1 ' # + */ a");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"a"});
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerComments, blockCommentMaySpanSeveralLines) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a /* b\nc\r\nd\re */ f");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", "f"}));
}

TEST(LexerComments, lineBreaksInsideABlockCommentAreCounted) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a /* b\nc\r\nd\re */ f");
  EXPECT_EQ(lexed.tokens[1].start.line, 4);
}

TEST(LexerComments, blockCommentSeparatesTokens) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a/* c */b");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", "b"}));
}

// Spec 2.1, clarification: `/* a /* b */ c */` is the comment `/* a /* b */` followed by c (and `*`, `/`).
TEST(LexerComments, blockCommentsDoNotNest) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("/* a /* b */ c");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"c"});
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerComments, emptyBlockCommentIsComplete) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("/**/ a");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"a"});
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerComments, slashStarSlashDoesNotCloseTheBlockComment) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("/*/ a */ b");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"b"});
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerComments, lineCommentInsideABlockCommentHasNoMeaning) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("/* // */ a");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"a"});
}

TEST(LexerComments, blockCommentStartInsideALineCommentHasNoMeaning) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("// /* \na");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"a"});
  EXPECT_TRUE(lexed.diagnostics.empty());
}

// Counterexample of spec 2.1: `i32 g = 5; /* not closed` as the last line (here without `= 5;`, task M1.4).
TEST(LexerComments, unclosedBlockCommentIsErrorOnTheLineOfItsStart) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\ni32 g /* not closed\nb\n");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2});
}

TEST(LexerComments, tokensBeforeAnUnclosedBlockCommentAreKept) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\ni32 g /* not closed\nb\n");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", "i32", "g"}));
}

// invalid/lexer/unterminated_block_comment_slash.ipp: the `/*/` never closes.
TEST(LexerComments, blockCommentOfOnlySlashStarSlashIsUnclosed) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\n/*/ no closing follows\n");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2});
}

TEST(LexerComments, blockCommentEndingInAStarIsUnclosed) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("/* a *");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1});
}

TEST(LexerComments, unclosedBlockCommentMessageHasTheLexerPrefix) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("/*");
  ASSERT_EQ(lexed.diagnostics.size(), 1U);
  EXPECT_EQ(lexed.diagnostics.front().message,
            "[Lexer] : block comment is not closed by */ before the end of the file");
}

} // namespace
} // namespace ipp::test
