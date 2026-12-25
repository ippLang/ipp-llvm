// Tests that the lexer of task M1.1 stops the compiler where a token of a later task of stage M1 begins (numbers M1.2;
// character literals, strings and text blocks M1.3; operators, punctuation, directive names and `\` M1.4), instead of
// reporting an error in the program or guessing the token. One test per later part; which characters begin which
// part is tested in TokenStartTest.cpp. A last test checks that a stop is no crash.

#include "LexedText.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

TEST(LexerLaterTaskDeathTest, numberStopsWithTaskM12) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("i32 x\n1")),
               "\\[Lexer\\] : line 2: integer and floating-point literals are built in task M1\\.2");
}

TEST(LexerLaterTaskDeathTest, characterOrStringLiteralStopsWithTaskM13) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("x\nu8\"a\"")),
               "\\[Lexer\\] : line 2: character literals, string literals and text blocks are built in task M1\\.3");
}

TEST(LexerLaterTaskDeathTest, operatorStopsWithTaskM14) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("a\n+ b")),
               "\\[Lexer\\] : line 2: operators and punctuation are built in task M1\\.4");
}

TEST(LexerLaterTaskDeathTest, directiveNameStopsWithTaskM14) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("a\n#define X")),
               "\\[Lexer\\] : line 2: directive names are built in task M1\\.4");
}

TEST(LexerLaterTaskDeathTest, backslashStopsWithTaskM14) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("a\n\\ b")),
               "\\[Lexer\\] : line 2: a \\\\ outside comments and literals is built in task M1\\.4");
}

// A stop stands for a known limit of this build, not for a crash (src/lexer/LexerStop.h). Without a fatal error
// handler, as in this test, llvm::report_fatal_error then calls exit(1) instead of abort(). The handler of the driver
// ends both with exit code 3 (docs/entwurf.md, sections 6.10 and 9).
TEST(LexerLaterTaskDeathTest, stopIsNoCrash) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EXIT(static_cast<void>(lexText("a\n1")), testing::ExitedWithCode(1), "\\[Lexer\\] : line 2: ");
}

} // namespace
} // namespace ipp::test
