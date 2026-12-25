#pragma once

#include "QuotedLiteral.h"
#include "SourceCursor.h"

namespace ipp::lexer {

/// Reads the character literal, regular string literal or text block that begins at the cursor (`'`, `"`, `u8"`, `"""`
/// or `u8"""`; spec 2.6 and 2.7) and moves behind it, whether it is well-formed or malformed; `findBrokenQuotedRule`
/// tells which of the two it is.
///
/// `"""` always begins a text block, never the empty string `""` (spec 2.7). The literal goes up to the first closing
/// quotes that do not belong to an escape sequence. A character literal and a regular string literal without them end
/// directly before the line break that ends their line (a line continuation in a regular string literal does not end
/// it), so the lexer reads on at the start of the next line; an unclosed text block ends at the end of the file.
///
/// Whether a character literal also ends at a line break directly behind a `\` is open question S15. This function ends
/// it there; `stopIfCharacterLiteralHasBackslashBeforeLineBreak` stops the compiler where that makes a difference.
[[nodiscard]] QuotedLiteral readQuotedLiteral(SourceCursor& cursor);

} // namespace ipp::lexer
