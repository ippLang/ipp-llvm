#pragma once

#include "QuotedLiteral.h"
#include "SourceCursor.h"

#include <set>
#include <vector>

namespace ipp::lexer {

/// The lines behind a malformed literal on which open questions decide how the lexer reads on; 0 means no line.
///
/// `behindUnclosedLiteral` is the line directly behind the last unclosed character literal or regular string literal
/// (S4). `behindThreeSingleQuotes` holds each line directly behind a line with `'''` (S4 and S14); it is a set, because
/// a `'''` on such a line must not hide the line itself. `ofTextBehindOpeningQuotes` is the line of the last text block
/// that has text behind its opening `"""` and closes on the same line (S5).
///
/// **Sources:** work plan, stage M1, *Offene Fragen*, S4, S5 and S14.
struct OpenLines {
  int behindUnclosedLiteral = 0;
  std::set<int> behindThreeSingleQuotes;
  int ofTextBehindOpeningQuotes = 0;
};

/// Keeps in `lines` what `literal` means for the reading of the characters behind it; `behindLiteral` stands directly
/// behind the literal.
void noteOpenLines(const QuotedLiteral& literal, const SourceCursor& behindLiteral, OpenLines& lines);

// Each function stops the compiler in one open case of the spec in the state `fe3eea1` and does nothing in every other
// case (work plan, stage M1, *Offene Fragen*).

/// S5: a comment, literal or continued directive from `startLine` to `endLine` stands behind a text block with text
/// behind its opening `"""`, on the line of this text block, and goes beyond the end of the line.
void stopIfItLeavesTheLineOfTextBehindOpeningQuotes(int startLine, int endLine, const OpenLines& lines);

/// S5: a text block has text behind its opening `"""` and no closing `"""` on the same line.
void stopIfTextBehindOpeningQuotesIsNotClosedOnItsLine(const QuotedLiteral& literal);

/// S4: an unclosed literal begins on the line directly behind an unclosed character literal or regular string literal,
/// or directly behind a line with `'''`. Whether an unclosed literal ends a line with `'''` can depend on S14; the
/// function stops in every case, also where neither reading leaves one there, for example behind `''' // it's`.
void stopIfUnclosedDirectlyBehindUnclosed(const QuotedLiteral& literal, const OpenLines& lines);

/// S15: a character literal has a `\` directly before a line break, and the file goes on behind this line break. Does
/// the literal end at the line break (spec 2.6) or contain it and go on, like a text block (spec 2.8)? At the end of
/// the file both readings give one error on the same line. `behindLiteral` stands directly behind `literal`.
void stopIfCharacterLiteralHasBackslashBeforeLineBreak(const QuotedLiteral& literal, const SourceCursor& behindLiteral);

/// S2: a closed literal has an error on a later line than its opening quotes.
void stopIfClosedLiteralHasErrorOnALaterLine(const QuotedLiteral& literal);

/// S13: an unclosed literal has a further error on a later line than its opening quotes. Whether this error is reported
/// beside the one for the missing closing quotes is open.
void stopIfUnclosedLiteralHasErrorOnALaterLine(const QuotedLiteral& literal);

/// S14: `'''`. The empty literal `''` and the start of another literal, or one malformed literal with the character `'`
/// (spec 2.6, example `chr j`)? Stops if a line break ends the line and the rest of the line contains `"""`, a `/*`
/// without a `*/` behind it, a `\` at its end, `import`, `from` or, if `import` or `from` is the last one of
/// `tokensBefore`, a `<`; otherwise both readings give errors on the same lines.
///
/// The function looks only at these characters, not at the tokens and comments of the rest of the line. So it never
/// misses a case in which the error lines differ, but it also stops in cases in which they agree, for example
/// `''' // see /*` and `''' important`. `behindLiteral` stands directly behind `literal`. `lines` must not yet contain
/// `literal` itself, because only the first `'''` of a line is checked. `tokensBefore` are the tokens before `literal`.
void stopIfThreeSingleQuotesDecideOverLaterLines(const QuotedLiteral& literal, const SourceCursor& behindLiteral,
                                                 const OpenLines& lines, const std::vector<Token>& tokensBefore);

} // namespace ipp::lexer
