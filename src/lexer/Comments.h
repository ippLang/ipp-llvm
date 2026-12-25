#pragma once

#include "LexerErrors.h"
#include "SourceCursor.h"

namespace ipp::lexer {

/// Tells whether a comment begins at the cursor: `//` or `/*` (spec 2.1).
[[nodiscard]] bool atCommentStart(const SourceCursor& cursor);

/// Moves the cursor behind the comment that begins at it (`atCommentStart` must be true). A line comment ends before
/// the line break that ends its line. A block comment ends behind the first `*/` after its `/*`; without one it is an
/// error on the line of the `/*`, and the cursor stops at the end of the text.
void skipComment(SourceCursor& cursor, const LexerErrors& errors);

} // namespace ipp::lexer
