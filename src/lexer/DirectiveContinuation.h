#pragma once

#include "CurrentLine.h"
#include "SourceCursor.h"

#include <string_view>

namespace ipp::lexer {

/// Continues the directive of `currentLine` over the `\` at the cursor and the line break behind it, if the line
/// belongs to a directive and a line break directly follows; the cursor then stands at the start of the next line.
/// Returns whether that was so; otherwise the `\` is an error (spec 2; docs/fragen.md, L6 and S18).
[[nodiscard]] bool continueDirectiveAtBackslash(SourceCursor& cursor, CurrentLine& currentLine);

/// The same for a `\` that belongs to `unclosedText`: a character literal, a regular string literal or the path of an
/// import that the end of its line has ended. The cursor stands directly behind it. A single `\` at its end continues
/// the directive although it belongs to the literal or path (docs/fragen.md, S19).
///
/// Stops the compiler if the line belongs to a directive and an escape sequence `\\` stands directly before the line
/// break: whether its second `\` continues the directive is an open question (docs/fragen.md, S44).
void continueDirectiveBehindUnclosedText(std::string_view unclosedText, SourceCursor& cursor, CurrentLine& currentLine);

} // namespace ipp::lexer
