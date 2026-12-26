#pragma once

#include <llvm/ADT/Twine.h>

namespace ipp::lexer {

/// Stops the compiler with `llvm::report_fatal_error` and the message `[Lexer] : open question <question>: <detail>`,
/// without crash diagnostics: the spec in the state `fe3eea1` leaves the case open (work plan, stage M1, *Offene
/// Fragen*: S2 to S7, S9 to S15, S17 and S18). A stop stands for a case that this build knowingly does not handle,
/// never for an error in the i++ program (docs/entwurf.md, section 9) and never for a bug of the compiler.
[[noreturn]] void stopAtOpenQuestion(const llvm::Twine& question, const llvm::Twine& detail);

} // namespace ipp::lexer
