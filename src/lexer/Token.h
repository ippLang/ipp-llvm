#pragma once

#include "TokenKind.h"

#include "diagnostics/SourcePosition.h"

#include <string>

namespace ipp::lexer {

/// One token of a module: its kind, its text and the positions of its first byte and of the byte after it.
///
/// `start` is the position of the first byte of the token. `end` is the position directly after its last byte (end
/// exclusive), so `end.offset - start.offset` is the number of bytes of `text`, and two tokens with nothing between
/// them have `first.end.offset == second.start.offset`. Lines count from 1 and offsets in bytes of the module text
/// (`diagnostics::SourcePosition`). The token `EndOfFile` has an empty text, and its start and end are the end of the
/// module text.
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
};

} // namespace ipp::lexer
