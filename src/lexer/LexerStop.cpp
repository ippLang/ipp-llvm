#include "LexerStop.h"

#include "diagnostics/MessageOrigin.h"

#include <llvm/Support/ErrorHandling.h>

namespace ipp::lexer {
namespace {

// NOLINTNEXTLINE(readability-function-size): dispatcher
const char* laterTaskText(LaterLexerTask task) {
  switch(task) {
    case LaterLexerTask::Numbers: return "integer and floating-point literals are built in task M1.2";
    case LaterLexerTask::CharacterAndStringLiterals:
      return "character literals, string literals and text blocks are built in task M1.3";
    case LaterLexerTask::OperatorsAndPunctuation: return "operators and punctuation are built in task M1.4";
    case LaterLexerTask::DirectiveNames: return "directive names are built in task M1.4";
    case LaterLexerTask::Backslash: return "a \\ outside comments and literals is built in task M1.4";
  }
  llvm_unreachable("every LaterLexerTask has a text");
}

// No crash diagnostics: both callers below stand for a known limit of this build, not for a crash.
[[noreturn]] void stopLexer(const llvm::Twine& message) {
  llvm::report_fatal_error(llvm::Twine(diagnostics::messagePrefix(diagnostics::MessageOrigin::Lexer)) + message,
                           /*gen_crash_diag=*/false);
}

} // namespace

void stopAtLaterTask(LaterLexerTask task, int line) {
  stopLexer("line " + llvm::Twine(line) + ": " + laterTaskText(task));
}

void stopAtOpenQuestion(const llvm::Twine& question, const llvm::Twine& detail) {
  stopLexer("open question " + question + ": " + detail);
}

} // namespace ipp::lexer
