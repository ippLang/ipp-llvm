#pragma once

#include "TokenKind.h"

#include <optional>
#include <string_view>

namespace ipp::lexer {

/// The prefix of a hexadecimal integer literal (spec 2.4).
inline constexpr std::string_view HEXADECIMAL_PREFIX = "0x";

/// The kind of the well-formed number literal `text`: `IntegerLiteral` (spec 2.4) or `FloatingPointLiteral` (spec 2.5).
[[nodiscard]] TokenKind numberKindOf(std::string_view text);

/// The rule of spec 2.4 and 2.5 that the number literal `text`, read by `readNumber`, breaks, as an English message;
/// empty if it breaks none. If it breaks several rules, one of them is named. The value of the literal is not checked:
/// that `1e999` rounds to infinity is found by the parser (work plan, stage M1, *Was der Lexer nicht meldet*).
///
/// A `_` directly behind the suffix `f` is not named as a broken rule, because it is open question S10
/// (`hasSeparatorBehindSuffix`).
[[nodiscard]] std::optional<std::string_view> findBrokenNumberRule(std::string_view text);

/// Tells whether a `_` stands directly behind the suffix `f` of the number literal `text`, read by `readNumber`, as in
/// `1f_`: open question S10 (work plan, stage M1, *Offene Fragen*).
[[nodiscard]] bool hasSeparatorBehindSuffix(std::string_view text);

/// Tells whether the value of the well-formed number literal `text` rounds to infinity (spec 2.5), as in `1e999` and
/// `1e39f`. The lexer does not report this error (work plan, stage M1, *Was der Lexer nicht meldet*); it only has to
/// know it in the path of an import (question S7).
[[nodiscard]] bool roundsToInfinity(std::string_view text);

} // namespace ipp::lexer
