// Tests of the SourceCursor of the lexer at a broken precondition. Reading a character at the end of the text or in
// invalid UTF-8 is a bug of the compiler (src/lexer/SourceCursor.h), which ends it with llvm::report_fatal_error and
// the prefix of the lexer. The lexer never gets there: it checks the UTF-8 of the whole file first and asks for the
// end of the text before it reads.

#include "RequireStage.h"

#include "lexer/SourceCursor.h"

#include <gtest/gtest.h>

namespace ipp::lexer {
namespace {

// `LLVM ERROR: ` for the reason given in BrokenPreconditionTest.cpp.
constexpr const char* CURSOR_BUG_MESSAGE =
    "LLVM ERROR: \\[Lexer\\] : the cursor reached invalid UTF-8 or the end of the text";

TEST(LexerSourceCursorDeathTest, readingAtTheEndOfTheTextIsACompilerBug) {
  IPP_REQUIRE_STAGE(M1);
  const SourceCursor cursor("");
  EXPECT_DEATH(static_cast<void>(cursor.current()), CURSOR_BUG_MESSAGE);
}

TEST(LexerSourceCursorDeathTest, readingInvalidUtf8IsACompilerBug) {
  IPP_REQUIRE_STAGE(M1);
  const SourceCursor cursor("\xFF");
  EXPECT_DEATH(static_cast<void>(cursor.current()), CURSOR_BUG_MESSAGE);
}

} // namespace
} // namespace ipp::lexer
