#pragma once

#include <llvm/ADT/Twine.h>

namespace ipp::lexer {

/// Ends the compiler with `llvm::report_fatal_error` and the message `[Lexer] : <detail>`, because a function of the
/// lexer was called although its precondition does not hold. That is a bug of the compiler, never an error in the i++
/// program and never an open question of the spec (`stopAtOpenQuestion`).
///
/// **Sources:** docs/entwurf.md, section 9 (a bug of the compiler ends with `llvm::report_fatal_error`; prefix
/// `[Lexer]`).
[[noreturn]] void stopAtBrokenPrecondition(const llvm::Twine& detail);

} // namespace ipp::lexer
