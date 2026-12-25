// Tests that the lexer of task M1.3 stops the compiler where a token of task M1.4 begins (operators, punctuation,
// directive names and `\`), instead of reporting an error in the program or guessing the token. One test per later
// part; which characters begin which part is tested in TokenStartTest.cpp. A last test checks that a stop is no crash.

#include "LexedText.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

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
  EXPECT_EXIT(static_cast<void>(lexText("a\n+")), testing::ExitedWithCode(1), "\\[Lexer\\] : line 2: ");
}

} // namespace
} // namespace ipp::test
