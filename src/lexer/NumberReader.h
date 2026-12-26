#pragma once

#include "SourceCursor.h"
#include "Token.h"

namespace ipp::lexer {

/// Reads the number literal that begins at the cursor (a digit, or `.` directly followed by a digit; spec 2.4 and 2.5)
/// and moves behind it, whether it is well-formed or malformed; `findBrokenNumberRule` tells which of the two it is,
/// except where it names no rule and a `_` stands directly behind the suffix `f`: whether that `_` belongs to the
/// literal is open question S10.
///
/// One rule decides how far the literal goes: it is the longest sequence of letters (spec 2.2), the digits `0` to `9`,
/// `_` and `.`, and of a `+` or `-` directly behind an `e`, except in a literal that begins with `0x`, where `e` is a
/// digit. For a well-formed literal this is the longest match of spec 2: a letter, a digit or `.` directly behind a
/// number literal is an error (spec 2.4, *End of a number literal*), so it never begins a token of its own there. A
/// malformed literal is skipped by the same rule. The sequence contains no line break, so the lexer reads on behind it
/// on the same line.
///
/// The kind of a malformed literal has no meaning.
[[nodiscard]] Token readNumber(SourceCursor& cursor);

} // namespace ipp::lexer
