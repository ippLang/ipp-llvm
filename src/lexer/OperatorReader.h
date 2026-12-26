#pragma once

#include "SourceCursor.h"
#include "Token.h"

namespace ipp::lexer {

/// Tells whether an entry of `OPERATORS` stands at the cursor (spec 2.9). It says nothing about a comment or a number
/// literal that begins with the same character: `//`, `/*` and `.5` begin with an entry as well.
[[nodiscard]] bool atOperator(const SourceCursor& cursor);

/// Reads the longest entry of `OPERATORS` at the cursor (spec 2, *Longest match*) and moves behind it. The cursor must
/// stand on a character that `classifyTokenStart` has classified as `OperatorOrPunctuation`.
[[nodiscard]] Token readOperator(SourceCursor& cursor);

} // namespace ipp::lexer
