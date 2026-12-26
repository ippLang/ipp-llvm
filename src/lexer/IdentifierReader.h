#pragma once

#include "SourceCursor.h"
#include "Token.h"

namespace ipp::lexer {

/// Tells whether `codePoint` may begin an identifier: a letter or `_` (spec 2.2).
[[nodiscard]] bool isIdentifierStart(char32_t codePoint);

/// Tells whether `codePoint` may follow the first character of an identifier: a letter, `_` or one of the digits `0` to
/// `9`; other Unicode digits are not digits (spec 2.2).
[[nodiscard]] bool isIdentifierPart(char32_t codePoint);

/// Reads the longest identifier that begins at the cursor (spec 2, *Longest match*; spec 2.2) and gives it the kind of
/// its keyword (spec 2.3; docs/fragen.md, S1, for `when`) or `Identifier`. The cursor must stand on an identifier start
/// that `classifyTokenStart` has classified as `IdentifierOrKeyword` (so not on the `u8` of `u8"`).
[[nodiscard]] Token readIdentifierOrKeyword(SourceCursor& cursor);

} // namespace ipp::lexer
