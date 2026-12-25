#pragma once

#include "LiteralChecks.h"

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

/// Tells whether `isOneError` (LiteralChecks.h) holds and the message names `brokenRule`.
[[nodiscard]] testing::AssertionResult isOneErrorOf(std::string_view literal, std::string_view brokenRule);

} // namespace ipp::test
