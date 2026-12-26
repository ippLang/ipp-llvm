#pragma once

#include "QuotedLiteral.h"

#include <optional>
#include <string_view>

namespace ipp::lexer {

/// The rule of spec 2.6, 2.7 and 2.8 that `literal` breaks, as an English message; empty if it breaks none. If it
/// breaks several rules, one of them is named.
///
/// Only the form is checked: a single surrogate in a `u8` string literal is found by the parser, which computes the
/// value (work plan, stage M1, *Was der Lexer nicht meldet*).
[[nodiscard]] std::optional<std::string_view> findBrokenQuotedRule(const QuotedLiteral& literal);

/// Tells whether `literal` is a text block with something else than spaces and tabs between its opening `"""` and the
/// end of that line (spec 2.7); closing quotes on that line count as well.
[[nodiscard]] bool hasTextBehindOpeningQuotes(const QuotedLiteral& literal);

/// Tells whether a `\` that begins no escape sequence of `literal` stands on a later line than the opening quotes.
[[nodiscard]] bool hasMalformedEscapeOnALaterLine(const QuotedLiteral& literal);

} // namespace ipp::lexer
