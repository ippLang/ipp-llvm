#pragma once

#include "CurrentLine.h"
#include "SourceCursor.h"

#include <string_view>

namespace ipp::lexer {

/// Continues the directive of `currentLine` over the `\` at the cursor and the line break behind it, if the line
/// belongs to a directive and a line break directly follows; the cursor then stands at the start of the next line.
/// Returns whether that was so; otherwise the `\` is an error (spec 2; docs/fragen.md, L6 and S18).
[[nodiscard]] bool continueDirectiveAtBackslash(SourceCursor& cursor, CurrentLine& currentLine);

/// The same for a `\` at the end of `unclosedText`: a character literal, a regular string literal, a text block or the
/// path of an import that is not closed. The cursor stands directly behind it. An unclosed text block ends at the end
/// of the file, so nothing happens for it. If the line belongs to a directive and a line break follows, the number of
/// `\` at the end of the text decides:
///
/// - none: the directive ends with the line, and nothing happens;
/// - odd: the last `\` continues the directive, although it belongs to the literal or path (docs/fragen.md, S19); a
///   regular string literal never ends like this, because the `\` would be a line continuation in it;
/// - even: stops the compiler. In a literal, the last two are the escape sequence `\\`, and whether its second `\`
///   continues the directive is an open question (docs/fragen.md, S44). For a path this depends on S45 as well.
void continueDirectiveBehindUnclosedText(std::string_view unclosedText, SourceCursor& cursor, CurrentLine& currentLine);

} // namespace ipp::lexer
