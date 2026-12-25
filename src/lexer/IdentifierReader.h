#pragma once

#include "SourceCursor.h"
#include "Token.h"

namespace ipp::lexer {

/// Tells whether `codePoint` may begin an identifier: a letter or `_` (spec 2.2).
[[nodiscard]] bool isIdentifierStart(char32_t codePoint);

/// Reads the longest identifier that begins at the cursor (spec 2, *Longest match*; spec 2.2) and gives it the kind of
/// its keyword (spec 2.3, `when`: question S1) or `Identifier`. The cursor must stand on an identifier start.
/// `u8` directly followed by `"` begins a string literal (spec 2.7); there the lexer stops (task M1.3).
[[nodiscard]] Token readIdentifierOrKeyword(SourceCursor& cursor);

} // namespace ipp::lexer
