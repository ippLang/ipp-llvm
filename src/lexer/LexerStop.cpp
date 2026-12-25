#include "LexerStop.h"

#include "diagnostics/MessageOrigin.h"

#include <llvm/Support/ErrorHandling.h>

namespace ipp::lexer {

void stopAtOpenQuestion(const llvm::Twine& question, const llvm::Twine& detail) {
  // No crash diagnostics: a stop is a known limit of this build, not a crash.
  llvm::report_fatal_error(llvm::Twine(diagnostics::messagePrefix(diagnostics::MessageOrigin::Lexer)) +
                               "open question " + question + ": " + detail,
                           /*gen_crash_diag=*/false);
}

} // namespace ipp::lexer
