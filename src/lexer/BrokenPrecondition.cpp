#include "BrokenPrecondition.h"

#include "diagnostics/MessageOrigin.h"

#include <llvm/Support/ErrorHandling.h>

namespace ipp::lexer {

// report_fatal_error keeps its crash diagnostics here (unlike the stops in LexerStop.cpp): this is a crash.
void stopAtBrokenPrecondition(const llvm::Twine& detail) {
  llvm::report_fatal_error(llvm::Twine(diagnostics::messagePrefix(diagnostics::MessageOrigin::Lexer)) + detail);
}

} // namespace ipp::lexer
