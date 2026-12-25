#pragma once

#include "CurrentLine.h"

namespace ipp::lexer {

// Each function stops the compiler in one open case of the spec in the state `fe3eea1` and does nothing in every other
// case (work plan, stage M1, *Offene Fragen*). The caller has read a `\` outside comments and literals that stands
// directly before the line break of `line`, and `line` belongs to a directive or to something that may be one: whether
// the `\` continues it (docs/fragen.md, L6) or is an error (spec 2) depends on the open question. If several cases
// hold, the first one in the order of the functions counts.

/// S11: the directive name stands behind something that is an error and gives no token, for example `100_ #define X \`.
void stopIfContinuedDirectiveNameIsBehindError(const CurrentLine& line);

/// S12: on the line of the directive name, only the end of a literal from an earlier line stands before it.
void stopIfContinuedDirectiveNameIsBehindLiteralEnd(const CurrentLine& line);

/// An open case without a number: the line begins with a `#` that begins no directive name, for example `#Define X \`.
/// Is it a directive line whose name is wrong (spec 2.10: "The name of the directive is the sequence of letters (2.2)
/// and `-` directly after the `#`"), so that the `\` continues it? Or is it no directive line, because a directive
/// begins with one of the directive names (spec 2.10) and is the first token on its line (spec 16.1)? Then a `\` at the
/// end of the next line is an error too.
void stopIfContinuedLineBeginsWithUnknownDirectiveName(const CurrentLine& line);

/// S9: a literal of several lines that began in the directive ends on this line.
void stopIfContinuedDirectiveEndsLiteralOfEarlierLine(const CurrentLine& line);

} // namespace ipp::lexer
