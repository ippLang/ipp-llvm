#pragma once

#include "TokenKind.h"

#include "diagnostics/SourcePosition.h"

#include <string>

namespace ipp::lexer {

/// What the preprocessor must know about the line on which a token starts and cannot see from the other tokens.
///
/// `continuesDirective`: this line continues the directive of the line before it, because that line ends with a `\`
/// outside comments and literals. So a directive goes on from its directive name over every token that starts on the
/// line on which the token before it ends, or that has `continuesDirective`. If the token before it is a literal of
/// several lines, the preprocessor decides whether the directive goes on behind it (question S9).
///
/// `hasTabBefore`: a tab outside a comment stands before the token on this line (question S8).
///
/// `hasErrorBefore`: before the token on this line stands, or ends, something that the lexer has reported as an error
/// and that gives no token: a malformed literal, a `#` that begins no directive name, a `\` or another character that
/// is no part of a token (questions S11 and S12).
///
/// The preprocessor needs the last two only for directive names; the lexer records them for every token.
///
/// **Sources:** docs/fragen.md, L6 (a `\` directly before the line break continues a directive); work plan, stage M1,
/// item 3 and *Offene Fragen*, S8, S11 and S12 (what a token records); spec 16.1 (a directive is the first token on its
/// line and ends at the end of that line).
struct TokenLine {
  const bool continuesDirective = false;
  const bool hasTabBefore = false;
  const bool hasErrorBefore = false;
};

/// One token of a module: its kind, its text, the positions of its first byte and of the byte after it, and what is
/// known about the line on which it starts.
///
/// `start` is the position of the first byte of the token. `end` is the position directly after its last byte (end
/// exclusive), so `end.offset - start.offset` is the number of bytes of `text`, and two tokens with nothing between
/// them have `first.end.offset == second.start.offset`. Lines count from 1 and offsets in bytes of the module text
/// (`diagnostics::SourcePosition`). The token `EndOfFile` has an empty text, and its start and end are the end of the
/// module text.
///
/// The functions that read a single token leave `line` at its default; `CurrentLine::withLine` fills it in.
///
/// **Sources:** spec 2 (a module is a sequence of tokens, whitespace and comments); work plan, stage M1, item 3 (a
/// token knows its start and its end, because spec 7.5 needs "no character between them" and spec 16.1 "the first
/// token on its line"); docs/entwurf.md, section 6.2 (the lexer delivers tokens with their position) and section 9
/// (data as a simple `struct` with `const` members).
struct Token {
  const TokenKind kind;
  const std::string text;
  const diagnostics::SourcePosition start;
  const diagnostics::SourcePosition end;
  const TokenLine line = {};
};

} // namespace ipp::lexer
