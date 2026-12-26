#pragma once

#include "TokenKind.h"

#include "diagnostics/SourcePosition.h"

#include <string>

namespace ipp::lexer {

/// What the preprocessor must know about the line on which a token starts and cannot see from the other tokens.
///
/// `continuesDirective`: this line continues the directive of the line before it, because that line ends with a `\`
/// outside comments and literals. So a directive goes on from its directive name over every token that starts on the
/// line on which the token before it ends, or that has `continuesDirective`. Behind a literal of several lines the
/// preprocessor decides whether the directive goes on (question S9). It sees a well-formed one from the end position of
/// its token; a malformed one gives no token, only `endsMalformedLiteralBefore`.
///
/// `hasTabBefore`: a tab outside a comment stands before the token on this line (question S8).
///
/// `hasErrorBefore`: before the token on this line stands, or ends, something that the lexer has reported as an error
/// and that gives no token: a malformed literal, a `#` that begins no directive name, a `\` or another character that
/// is no part of a token (questions S11, S12 and S18). It does not tell which error it is.
///
/// `endsMalformedLiteralBefore`: before the token on this line ends a malformed literal that began on an earlier line
/// (question S9); `hasErrorBefore` is then true as well. It does not tell on which line the literal began, so not
/// whether it began in the directive.
///
/// The preprocessor needs `hasTabBefore` and `hasErrorBefore` only for directive names; the lexer records everything
/// for every token.
///
/// **Sources:** docs/fragen.md, L6 (a `\` directly before the line break continues a directive); work plan, stage M1,
/// item 3 and *Offene Fragen*, S8, S9, S11, S12 and S18 (what a token records); spec 16.1 (a directive is the first
/// token on its line and ends at the end of that line).
struct TokenLine {
  const bool continuesDirective = false;
  const bool hasTabBefore = false;
  const bool hasErrorBefore = false;
  const bool endsMalformedLiteralBefore = false;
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
