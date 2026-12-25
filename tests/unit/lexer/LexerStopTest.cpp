// Test of how the lexer ends the process in an open case of the spec (src/lexer/LexerStop.h). It calls the stop itself
// with an invented question, so it expects nothing in an open case.

#include "RequireStage.h"

#include "lexer/LexerStop.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

// A stop stands for a known limit of this build, not for a crash. Without a fatal error handler, as in this test,
// llvm::report_fatal_error then calls exit(1) instead of abort(). The handler of the driver ends both with exit code 3
// (docs/entwurf.md, sections 6.10 and 9).
TEST(LexerStopDeathTest, stopIsNoCrash) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EXIT(lexer::stopAtOpenQuestion("INVENTED", "some detail"), testing::ExitedWithCode(1),
              "\\[Lexer\\] : open question INVENTED: some detail");
}

} // namespace
} // namespace ipp::test
