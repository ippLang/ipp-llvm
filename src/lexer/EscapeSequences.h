#pragma once

#include "QuotedLiteral.h"
#include "SourceCursor.h"

namespace ipp::lexer {

/// How an escape sequence is written.
///
/// **Sources:** spec 2.8 (a `\` in a literal must be followed by one of the forms in the table).
enum class EscapeForm { WellFormed, Malformed };

/// Reads the escape sequence that begins at the cursor, which must stand on a `\` in a literal of the form `form` (spec
/// 2.8).
///
/// If one of the forms of the table of spec 2.8 stands there, the cursor moves behind it. A `\` directly followed by a
/// line break (line continuation) is such a form only in a regular string literal. Otherwise the escape sequence is
/// malformed, and the cursor moves only behind the `\`. The character behind such a `\` is never a quote or another
/// `\`. It can be a line break: a character literal ends there (docs/fragen.md, S15), a text block goes on.
[[nodiscard]] EscapeForm readEscapeSequence(SourceCursor& cursor, QuotedForm form);

} // namespace ipp::lexer
