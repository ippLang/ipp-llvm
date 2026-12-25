#pragma once

#include "lexer/TokenKind.h"

#include <gtest/gtest.h>

#include <string_view>

namespace ipp::test {

// The broken rules that the messages for malformed number literals name (spec 2.4 and 2.5), written out again here,
// independent of the lexer.
inline constexpr std::string_view UPPER_CASE_PREFIX = "the prefixes 0x, 0b and 0o are written in lower case only";
inline constexpr std::string_view NO_DIGIT_BEHIND_PREFIX =
    "a prefix must be followed by at least one digit of its form";
inline constexpr std::string_view NO_DIGIT_IN_EXPONENT =
    "the e of an exponent and its sign must be followed by a digit";
inline constexpr std::string_view SEPARATOR_NOT_BETWEEN_DIGITS = "_ stands only directly between two digits";
inline constexpr std::string_view SEPARATOR_OFF_GROUP_BOUNDARY =
    "in a decimal literal _ stands only between groups of three digits, counted from the point or, before the point "
    "and in the exponent, from the last digit of that part";
inline constexpr std::string_view CHARACTER_BEHIND_LITERAL =
    "a letter, a digit or . must not stand directly behind a number literal";

/// Tells whether the lexer reads `literal`, alone in a file, as one token of `kind` with exactly this text and without
/// a diagnostic.
[[nodiscard]] testing::AssertionResult isOneToken(std::string_view literal, lexer::TokenKind kind);

/// Tells whether the lexer reports exactly one diagnostic for `literal`, an error on the line of the literal, makes no
/// token of it and reads the tokens on the lines before and behind it.
[[nodiscard]] testing::AssertionResult isOneError(std::string_view literal);

/// Tells whether `isOneError` holds and the message names `brokenRule`.
[[nodiscard]] testing::AssertionResult isOneErrorOf(std::string_view literal, std::string_view brokenRule);

} // namespace ipp::test
