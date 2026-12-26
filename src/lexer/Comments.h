#pragma once

#include "SourceCursor.h"

namespace ipp::lexer {

/// How a comment ends: closed (a line comment always is), or a block comment without `*/` before the end of the file.
///
/// **Sources:** spec 2.1 (line comments, block comments; a block comment that is not closed is an error).
enum class CommentEnd { Closed, Unclosed };

/// Tells whether a comment begins at the cursor: `//` or `/*` (spec 2.1).
[[nodiscard]] bool atCommentStart(const SourceCursor& cursor);

/// Moves the cursor behind the comment that begins at it (`atCommentStart` must be true) and tells how it ends. A line
/// comment ends before the line break that ends its line. A block comment ends behind the first `*/` after its `/*`;
/// without one the cursor stops at the end of the text.
[[nodiscard]] CommentEnd skipComment(SourceCursor& cursor);

} // namespace ipp::lexer
