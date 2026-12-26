#pragma once

#include "SourceCursor.h"

namespace ipp::lexer {

/// What the character at the cursor begins, decided by this character and, for `/`, `.` and `u8`, the ones after it.
///
/// `Hash` is a `#`; whether it begins a directive name or is an error depends on the name behind it. `Backslash` is a
/// `\`; whether it continues a directive or is an error depends on its line.
///
/// **Sources:** docs/entwurf.md, section 6.2 (a `switch` over the first character of a token); spec 1 (line breaks),
/// spec 2 (kinds of tokens; a character that is not part of any token; `\`), spec 2.1 (whitespace, comments), spec 2.2
/// (identifiers), spec 2.4 and 2.5 (numbers begin with a digit or with `.` and a digit), spec 2.6 and 2.7 (`'`, `"`,
/// `u8"`), spec 2.9 (operators and punctuation), spec 2.10 (`#`); work plan, stage M1, *Offene Fragen*, S6.
enum class TokenStart {
  Whitespace,
  Comment,
  IdentifierOrKeyword,
  Number,
  CharacterOrString,
  OperatorOrPunctuation,
  Hash,
  Backslash,
  Unassigned,
  NotPartOfAnyToken,
};

/// What the character at the cursor begins; the cursor must not be at the end.
[[nodiscard]] TokenStart classifyTokenStart(const SourceCursor& cursor);

} // namespace ipp::lexer
