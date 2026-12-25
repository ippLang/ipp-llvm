#pragma once

#include "QuotedLiteral.h"
#include "SourceCursor.h"

namespace ipp::lexer {

/// The lines behind a malformed literal on which open questions decide how the lexer reads on; 0 means no line.
///
/// `behindUnclosedLiteral` is the line directly behind the last unclosed character literal or regular string literal
/// (S4). It is also set behind `'''`, because one reading of this case leaves an unclosed literal on its line.
/// `ofTextBehindOpeningQuotes` is the line of the last text block that has text behind its opening `"""` and closes on
/// the same line (S5).
///
/// **Sources:** work plan, stage M1, *Offene Fragen*, S4 and S5.
struct OpenLines {
  int behindUnclosedLiteral = 0;
  int ofTextBehindOpeningQuotes = 0;
};

/// Keeps in `lines` what `literal` means for the reading of the characters behind it; `behindLiteral` stands directly
/// behind the literal.
void noteOpenLines(const QuotedLiteral& literal, const SourceCursor& behindLiteral, OpenLines& lines);

// Each function stops the compiler in one open case of the spec in the state `fe3eea1` and does nothing in every other
// case (work plan, stage M1, *Offene Fragen*). The last two cases have no number yet.

/// S5: a comment or literal from `startLine` to `endLine` begins behind a text block with text behind its opening
/// `"""`, on the line of this text block, and goes beyond the end of the line.
void stopIfItLeavesTheLineOfTextBehindOpeningQuotes(int startLine, int endLine, const OpenLines& lines);

/// S5: a text block has text behind its opening `"""` and no closing `"""` on the same line.
void stopIfTextBehindOpeningQuotesIsNotClosedOnItsLine(const QuotedLiteral& literal);

/// S4: an unclosed literal begins on the line directly behind an unclosed character literal or regular string literal.
void stopIfUnclosedDirectlyBehindUnclosed(const QuotedLiteral& literal, const OpenLines& lines);

/// S2: a closed literal has an error on a later line than its opening quotes.
void stopIfClosedLiteralHasErrorOnALaterLine(const QuotedLiteral& literal);

/// No number yet: an unclosed literal has a further error on a later line than its opening quotes. Whether this error
/// is reported beside the one for the missing closing quotes is open.
void stopIfUnclosedLiteralHasErrorOnALaterLine(const QuotedLiteral& literal);

/// No number yet: `'''`. The empty literal `''` and the start of another literal, or one malformed literal with the
/// character `'` (spec 2.6, example `chr j`)? Stops only where the rest of the line can go beyond its end, because
/// otherwise both readings give errors on the same lines; `behindLiteral` stands directly behind `literal`.
void stopIfThreeSingleQuotesDecideOverLaterLines(const QuotedLiteral& literal, const SourceCursor& behindLiteral);

} // namespace ipp::lexer
