#pragma once

#include "QuotedLiteral.h"
#include "SourceCursor.h"

namespace ipp::lexer {

/// S15 and S19: a character literal has a `\` directly before a line break, and the file goes on behind this line
/// break. Stops the compiler there and does nothing in every other case; `behindLiteral` stands directly behind
/// `literal`.
void stopIfCharacterLiteralHasBackslashBeforeLineBreak(const QuotedLiteral& literal, const SourceCursor& behindLiteral);

} // namespace ipp::lexer
