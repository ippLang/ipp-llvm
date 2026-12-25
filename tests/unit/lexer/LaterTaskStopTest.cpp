// Tests that the lexer of task M1.1 stops the compiler at a character that begins a token of a later task of stage M1
// (numbers M1.2; character literals, strings and text blocks M1.3; operators, punctuation, directive names and `\`
// M1.4), instead of reporting an error in the program or guessing the token.

#include "LexedText.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

TEST(LexerLaterTaskDeathTest, digitStopsWithTaskM12) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("i32 x\n1")), "line 2: .*task M1\\.2");
}

TEST(LexerLaterTaskDeathTest, fullStopBeforeADigitStopsWithTaskM12) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText(".5")), "task M1\\.2");
}

TEST(LexerLaterTaskDeathTest, quoteStopsWithTaskM13) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("\"a\"")), "task M1\\.3");
}

TEST(LexerLaterTaskDeathTest, apostropheStopsWithTaskM13) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("'a'")), "task M1\\.3");
}

// Spec 2.7: `u8` directly followed by `"` begins a string literal, not the keyword u8.
TEST(LexerLaterTaskDeathTest, u8DirectlyBeforeAQuoteStopsWithTaskM13) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("u8\"a\"")),
               "u8 directly followed by \" begins a string literal.*task M1\\.3");
}

TEST(LexerLaterTaskDeathTest, u8DirectlyBeforeATextBlockStopsWithTaskM13) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("x\nu8\"\"\"\n\"\"\"")), "line 2: u8 directly followed by \"");
}

TEST(LexerLaterTaskDeathTest, operatorStopsWithTaskM14) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("a + b")), "operators and punctuation are built in task M1\\.4");
}

TEST(LexerLaterTaskDeathTest, slashWithoutCommentStopsWithTaskM14) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("a / b")), "operators and punctuation are built in task M1\\.4");
}

TEST(LexerLaterTaskDeathTest, hashStopsWithTaskM14) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("#define X")), "directive names are built in task M1\\.4");
}

TEST(LexerLaterTaskDeathTest, backslashStopsWithTaskM14) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("a \\ b")), "task M1\\.4");
}

} // namespace
} // namespace ipp::test
