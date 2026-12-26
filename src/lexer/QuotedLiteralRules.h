#pragma once

#include "QuotedLiteral.h"

#include <string_view>
#include <vector>

namespace ipp::lexer {

/// One error of a malformed literal between quotes: the line in the module on which it is reported, and the rule that
/// the literal breaks, as an English message.
///
/// **Sources:** spec 2.6, 2.7 and 2.8 (the rules); test README, *Where an error is reported* (an unclosed literal);
/// docs/fragen.md, S2, S5, S13 and S16 (the lines and the number of the errors).
struct QuotedLiteralError {
  const int line;
  const std::string_view brokenRule;
};

/// The errors of `literal` by the rules of spec 2.6, 2.7 and 2.8, in the order of their lines; empty if it is
/// well-formed. `docs/fragen.md` settles how many there are:
///
/// - An unclosed literal has exactly one error, on the line of its opening quotes, whatever else is wrong in it (S13).
/// - A character literal, which stands on one line, has at most one error; if it breaks several rules, one of them is
///   named (consequence under S16).
/// - In a closed regular string literal or text block, every `\` that begins no escape sequence is an error of its own
///   on its line (S2 and S16), except on the line of an opening `"""`:
/// - Text behind the opening `"""` is one error on this line, which stands for every `\` there as well (S5).
///
/// Only the form is checked: a single surrogate in a `u8` string literal is found by the parser, which computes the
/// value (work plan, stage M1, *Was der Lexer nicht meldet*).
[[nodiscard]] std::vector<QuotedLiteralError> findQuotedLiteralErrors(const QuotedLiteral& literal);

} // namespace ipp::lexer
