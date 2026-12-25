#pragma once

#include <llvm/ADT/Twine.h>

namespace ipp::lexer {

/// A part of the lexer that a later task of stage M1 builds.
///
/// **Sources:** work plan, stage M1, *Aufgaben* (M1.3 character literals, strings and text blocks; M1.4 operators,
/// directive names and `\` at the end of a line).
enum class LaterLexerTask { CharacterAndStringLiterals, OperatorsAndPunctuation, DirectiveNames, Backslash };

// Both functions end the compiler with `llvm::report_fatal_error` and the message `[Lexer] : …`, without crash
// diagnostics. They stand for a case that this build knowingly does not handle, never for an error in the i++ program
// (docs/entwurf.md, section 9) and never for a bug of the compiler.

/// Stops the compiler: the character on `line` begins a token of `task`, which this build cannot read yet.
[[noreturn]] void stopAtLaterTask(LaterLexerTask task, int line);

/// Stops the compiler with the message `open question <question>: <detail>`: the spec in the state `fe3eea1` leaves
/// the case open (work plan, stage M1, *Offene Fragen*, and the case that `NumberRules.h` describes).
[[noreturn]] void stopAtOpenQuestion(const llvm::Twine& question, const llvm::Twine& detail);

} // namespace ipp::lexer
