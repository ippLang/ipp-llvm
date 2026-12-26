#pragma once

#include "TokenKind.h"

#include "diagnostics/SourcePosition.h"

#include <string>

namespace ipp::lexer {

/// Which part of a directive a token is. The lexer decides it (`CurrentLine`), because it needs the rule for a `\` at
/// the end of a line; the preprocessor finds from the tokens alone where each directive with a directive name begins
/// and which tokens belong to it.
///
/// - `None`: the token belongs to no directive. A directive name with `None` stands behind something else on its line
///   (a token, an error or the end of a literal from an earlier line). The token `EndOfFile` always has `None`.
/// - `Name`: the token is the directive name that begins a directive.
/// - `Content`: the token belongs to the directive of the last token with `Name` before it. This can also be a
///   directive name, which begins nothing new there.
/// - `UnknownDirective`: the token belongs to a directive that begins with a `#` without a directive name, which was
///   reported as an error and gives no token.
///
/// **Sources:** spec 16.1 (a directive is the first token on its line and ends at the end of that line);
/// docs/fragen.md, L6, S8, S9, S11, S12, S18 and S19 (what begins a directive and how far it goes).
enum class DirectivePart { None, Name, Content, UnknownDirective };

/// What the preprocessor must know about the line on which a token starts and cannot see from the other tokens.
///
/// `directivePart`: which part of a directive the token is.
///
/// `continuesDirective`: the line before belongs to a directive, and directly before its line break stands a `\` that
/// continues the directive on this line: a `\` outside comments and literals (L6; S18 for a directive with a wrong
/// name), or one at the end of a character literal or of the path of an import that is not closed (S19). It is false on
/// the line on which a literal of several lines ends, also if the literal began in a directive and this line therefore
/// belongs to the directive (S9); only `directivePart` tells that.
///
/// `hasErrorBefore`: before the token on this line stands, or ends, something that the lexer has reported as an error
/// and that gives no token: a malformed literal, the path of an import without its `>`, a `#` that begins no directive
/// name, a `\` or another character that is no part of a token. It does not tell which error it is. A block comment
/// that is not closed is not recorded; it reaches the end of the file, so only `EndOfFile` could record it.
///
/// The preprocessor needs `continuesDirective` and `hasErrorBefore` only to tell whether a directive name is the first
/// thing on a continued line (docs/fragen.md, S38, an open question).
///
/// **Sources:** docs/fragen.md, L6, S18 and S19 (a `\` directly before the line break continues a directive), S9 (a
/// literal of several lines in a directive) and S38.
struct TokenLine {
  const DirectivePart directivePart = DirectivePart::None;
  const bool continuesDirective = false;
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
/// The functions that read a single token leave `line` at its default; `CurrentLine::record` fills it in.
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
