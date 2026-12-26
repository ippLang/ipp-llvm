#pragma once

#include <llvm/ADT/Twine.h>

namespace ipp::lexer {

/// Stops the compiler with `llvm::report_fatal_error` and the message `[Lexer] : open question <question>: <detail>`,
/// without crash diagnostics: neither the spec in the state `fe3eea1` nor an answer of the owner decides the case
/// (docs/fragen.md, S43, S44 and S45). A stop stands for a case that this build knowingly does not handle, never for an
/// error in the i++ program (docs/entwurf.md, section 9) and never for a bug of the compiler.
[[noreturn]] void stopAtOpenQuestion(const llvm::Twine& question, const llvm::Twine& detail);

} // namespace ipp::lexer
