#pragma once

#include "QuotedLiteral.h"
#include "SourceCursor.h"

namespace ipp::lexer {

/// Reads the character literal, regular string literal or text block that begins at the cursor (`'`, `"`, `u8"`, `"""`
/// or `u8"""`; spec 2.6 and 2.7) and moves behind it, whether it is well-formed or malformed; `findQuotedLiteralErrors`
/// tells which of the two it is.
///
/// `"""` always begins a text block, never the empty string `""` (spec 2.7), also if text follows on its line
/// (docs/fragen.md, S5). The literal goes up to the first closing quotes that do not belong to an escape sequence, so
/// `'''` is the empty literal `''` and the start of another one (S14). A character literal and a regular string literal
/// without closing quotes end directly before the line break that ends their line, or at the end of the file, so the
/// lexer reads on at the start of the next line (S4). For a character literal this holds also behind a `\` (S15); in a
/// regular string literal a `\` before the line break is a line continuation and does not end the literal. An unclosed
/// text block ends at the end of the file.
[[nodiscard]] QuotedLiteral readQuotedLiteral(SourceCursor& cursor);

} // namespace ipp::lexer
