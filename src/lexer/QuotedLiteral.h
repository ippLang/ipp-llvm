#pragma once

#include "Token.h"

#include <vector>

namespace ipp::lexer {

/// The forms of a literal between quotes that have different rules; the prefix `u8` changes no rule that the lexer
/// checks.
///
/// **Sources:** spec 2.6 (character literals), spec 2.7 (regular string literals, text blocks).
enum class QuotedForm { Character, RegularString, TextBlock };

/// How a literal between quotes ends: with its closing quotes, or without them at the end of a line or of the file (a
/// text block: only at the end of the file).
///
/// **Sources:** spec 2.6 and 2.7 (a literal without its closing quotes is an error); docs/fragen.md, S4 and S15 (an
/// unclosed regular string literal or character literal ends at the end of a line).
enum class QuotedEnd { Closed, Unclosed };

/// One part of the text between the quotes of a literal: a character, a whole escape sequence, or only a `\` that
/// begins no escape sequence of this literal (the characters behind it are parts of their own).
///
/// `codePoint` is the first character of the part, so it is `\` for an escape sequence, well-formed or not. `line` is
/// the line of this character in the module.
///
/// **Sources:** spec 2.6 (one character or one escape sequence), spec 2.7, spec 2.8 (the forms that may follow a `\`);
/// docs/fragen.md, S2 (in a closed literal, the error for a `\` that begins no escape sequence stands on its line).
struct QuotedPart {
  const char32_t codePoint;
  const int line;
  const bool isMalformedEscape;
};

/// A character literal, regular string literal or text block as it stands in the module, well-formed or malformed: its
/// parts between the quotes, and the token that it is if it is well-formed.
///
/// **Sources:** spec 2.6, 2.7 and 2.8; work plan, stage M1, task M1.3 (a malformed literal gives no token).
struct QuotedLiteral {
  const QuotedForm form;
  const QuotedEnd end;
  const std::vector<QuotedPart> parts;
  const Token token;
};

} // namespace ipp::lexer
