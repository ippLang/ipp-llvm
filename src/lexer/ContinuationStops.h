#pragma once

#include "CurrentLine.h"

namespace ipp::lexer {

// Each function stops the compiler in one open case of the spec in the state `fe3eea1` and does nothing in every other
// case (work plan, stage M1, *Offene Fragen*). The caller has read a `\` outside comments and literals that stands
// directly before the line break of `line`, and `line` belongs to a directive or to something that may be one: whether
// the `\` continues it (docs/fragen.md, L6) or is an error (spec 2) depends on the open question.
//
// Where S18 holds, S11 and S12 do not. None of the three holds on a line that continues a directive. If a literal of
// several lines begins behind the directive name or the `#` of one of them, the line on which it ends is a case of the
// same question, and if it begins in any other directive, a case of S9, whatever stands there behind the literal. If
// several cases hold after that, the first one in the order of the functions counts.

/// S11: the directive name stands behind something that is an error and gives no token, for example `100_ #define X \`.
void stopIfContinuedDirectiveNameIsBehindError(const CurrentLine& line);

/// S12: on the line of the directive name, only the end of a literal from an earlier line stands before it.
void stopIfContinuedDirectiveNameIsBehindLiteralEnd(const CurrentLine& line);

/// S18: instead of a directive name, a `#` with another name stands there, for example `#foo X \`, `# define X \` or
/// `#foo #define X \`. Is this a directive with a wrong name, which the `\` continues, or no directive (spec 2.10), so
/// that a `\` at the end of the next line is an error too?
void stopIfContinuedLineBeginsWithUnknownDirectiveName(const CurrentLine& line);

/// S9: a literal of several lines that began in the directive ends on this line.
void stopIfContinuedDirectiveEndsLiteralOfEarlierLine(const CurrentLine& line);

} // namespace ipp::lexer
