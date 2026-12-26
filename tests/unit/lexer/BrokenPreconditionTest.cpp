// Tests of the functions of the lexer that need something to stand at the cursor. If it does not, that is a bug of the
// compiler, which ends it with llvm::report_fatal_error and the prefix of the lexer (src/lexer/BrokenPrecondition.h).
// The lexer never gets there, because classifyTokenStart decides before which function reads. The same for the
// SourceCursor is tested in SourceCursorTest.cpp.
//
// Every test expects `LLVM ERROR: `, which only llvm::report_fatal_error prints: llvm_unreachable, which is undefined
// behaviour in Release, prints the bare text in Debug and ends the process as well.

#include "RequireStage.h"

#include "lexer/BrokenPrecondition.h"
#include "lexer/OperatorReader.h"
#include "lexer/QuotedLiteralReader.h"

#include <gtest/gtest.h>

#include <csignal>

namespace ipp::lexer {
namespace {

// Without a fatal error handler, as in this test, llvm::report_fatal_error calls abort() for a crash and exit(1) for a
// stop (LexerStopTest.cpp).
TEST(LexerBrokenPreconditionDeathTest, brokenPreconditionIsACrash) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EXIT(stopAtBrokenPrecondition("some detail"), testing::KilledBySignal(SIGABRT),
              "LLVM ERROR: \\[Lexer\\] : some detail");
}

TEST(LexerBrokenPreconditionDeathTest, readingAnOperatorWhereNoneBeginsIsACompilerBug) {
  IPP_REQUIRE_STAGE(M1);
  SourceCursor cursor("a");
  EXPECT_DEATH(static_cast<void>(readOperator(cursor)),
               "LLVM ERROR: \\[Lexer\\] : an operator or punctuation token is read where none begins");
}

TEST(LexerBrokenPreconditionDeathTest, readingALiteralBetweenQuotesWhereNoneBeginsIsACompilerBug) {
  IPP_REQUIRE_STAGE(M1);
  SourceCursor cursor("a");
  EXPECT_DEATH(static_cast<void>(readQuotedLiteral(cursor)),
               "LLVM ERROR: \\[Lexer\\] : a literal between quotes is read where none begins");
}

} // namespace
} // namespace ipp::lexer
