#pragma once

#include "LiteralChecks.h"

#include <gtest/gtest.h>

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {

// The broken rules that the messages for malformed literals between quotes name (spec 2.6, 2.7 and 2.8), written out
// again here, independent of the lexer.
inline constexpr std::string_view CHARACTER_NOT_CLOSED = "it is not closed by ' before the end of its line";
inline constexpr std::string_view STRING_NOT_CLOSED = "it is not closed by \" before the end of its line";
inline constexpr std::string_view TEXT_BLOCK_NOT_CLOSED = "it is not closed by \"\"\" before the end of the file";
inline constexpr std::string_view NO_CHARACTER =
    "there must be one character or one escape sequence between the quotes";
inline constexpr std::string_view SEVERAL_CHARACTERS =
    "there must be only one character or one escape sequence between the quotes";
inline constexpr std::string_view SEVERAL_CODE_UNITS = "a character above U+FFFF is not a single UTF-16 code unit";
inline constexpr std::string_view TEXT_BEHIND_OPENING_QUOTES =
    "only spaces and tabs may stand between the opening \"\"\" and the end of its line";
inline constexpr std::string_view MALFORMED_ESCAPE =
    "a \\ must be followed by n, t, r, 0, \\, \", ', by u and 4 hexadecimal digits or, only in a regular string "
    "literal, by a line break";

/// What stands before and behind the content of a well-formed literal between quotes, and its token kind.
///
/// **Sources:** spec 2.6 (character literals), spec 2.7 (the four forms of a string literal; the content of a text
/// block begins on the line behind its opening quotes).
struct QuotedKind {
  const std::string opening;
  const std::string closing;
  const lexer::TokenKind kind;

  /// The literal of this kind with `content`.
  [[nodiscard]] std::string literalWith(std::string_view content) const;
};

inline const QuotedKind CHARACTER_KIND = {"'", "'", lexer::TokenKind::CharacterLiteral};
inline const std::vector<QuotedKind> REGULAR_STRING_KINDS = {
    {"\"", "\"", lexer::TokenKind::StringLiteral},
    {"u8\"", "\"", lexer::TokenKind::Utf8StringLiteral},
};
inline const std::vector<QuotedKind> TEXT_BLOCK_KINDS = {
    {"\"\"\"\n", "\"\"\"", lexer::TokenKind::TextBlock},
    {"u8\"\"\"\n", "\"\"\"", lexer::TokenKind::Utf8TextBlock},
};
/// The character literal, the two regular string literals and the two text blocks.
inline const std::vector<QuotedKind> ALL_QUOTED_KINDS = {
    CHARACTER_KIND, REGULAR_STRING_KINDS[0], REGULAR_STRING_KINDS[1], TEXT_BLOCK_KINDS[0], TEXT_BLOCK_KINDS[1],
};
/// The kinds that may contain no line break without a `\`; an error in their only line is reported on this line
/// whatever the answer to question S2 is.
inline const std::vector<QuotedKind> ONE_LINE_KINDS = {
    CHARACTER_KIND,
    REGULAR_STRING_KINDS[0],
    REGULAR_STRING_KINDS[1],
};

/// The three line breaks of spec 1.
inline const std::vector<std::string> LINE_BREAKS = {"\n", "\r\n", "\r"};

/// Tells whether `literal` is one error that names `brokenRule` for a character literal.
[[nodiscard]] testing::AssertionResult isMalformedCharacter(std::string_view literal, std::string_view brokenRule);

/// Tells whether `literal` is one error that names `brokenRule` for a regular string literal.
[[nodiscard]] testing::AssertionResult isMalformedString(std::string_view literal, std::string_view brokenRule);

/// Tells whether `literal` is one error that names `brokenRule` for a text block.
[[nodiscard]] testing::AssertionResult isMalformedTextBlock(std::string_view literal, std::string_view brokenRule);

/// The rule that the first literal of `text` breaks; empty if it breaks none. Only line breaks may stand before the
/// literal. This asks only whether the literal is malformed, not for the line of the error, which is open question S2
/// for a line behind the first one of the literal.
[[nodiscard]] std::optional<std::string_view> brokenRuleAtTheStartOf(std::string_view text);

} // namespace ipp::test
