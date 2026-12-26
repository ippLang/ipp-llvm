#pragma once

#include "TokenKind.h"

#include <optional>
#include <string_view>

namespace ipp::lexer {

/// The prefix of a hexadecimal integer literal (spec 2.4).
inline constexpr std::string_view HEXADECIMAL_PREFIX = "0x";

/// The kind of the well-formed number literal `text`: `IntegerLiteral` (spec 2.4) or `FloatingPointLiteral` (spec 2.5).
[[nodiscard]] TokenKind numberKindOf(std::string_view text);

/// The rule of spec 2.4 and 2.5 or, for a `_` directly behind the suffix `f`, of docs/fragen.md, S10, that the number
/// literal `text`, read by `readNumber`, breaks, as an English message; empty if it breaks none. If it breaks several
/// rules, one of them is named. The value of the literal is not checked: that `1e999` rounds to infinity is found by
/// the parser (work plan, stage M1, *Was der Lexer nicht meldet*).
[[nodiscard]] std::optional<std::string_view> findBrokenNumberRule(std::string_view text);

} // namespace ipp::lexer
