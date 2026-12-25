#pragma once

#include "Token.h"
#include "TokenKind.h"

#include <optional>
#include <string_view>

namespace ipp::lexer {

/// The prefix of a hexadecimal integer literal (spec 2.4).
inline constexpr std::string_view HEXADECIMAL_PREFIX = "0x";

/// The kind of the well-formed number literal `text`: `IntegerLiteral` (spec 2.4) or `FloatingPointLiteral` (spec 2.5).
[[nodiscard]] TokenKind numberKindOf(std::string_view text);

/// The rule of spec 2.4 and 2.5 that `number`, read by `readNumber`, breaks, as an English message; empty if the
/// literal is well-formed. If it breaks several rules, one of them is named. The value of the literal is not checked:
/// that `1e999` rounds to infinity is found by the parser (work plan, stage M1, *Was der Lexer nicht meldet*).
///
/// The spec in the state `fe3eea1` leaves open whether a `_` directly behind the suffix `f` (`1f_`) belongs to the
/// literal, and is then an error, or begins an identifier. There the compiler stops with `llvm::report_fatal_error`.
[[nodiscard]] std::optional<std::string_view> findBrokenNumberRule(const Token& number);

} // namespace ipp::lexer
