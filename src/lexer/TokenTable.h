#pragma once

#include "TokenKind.h"

#include <optional>
#include <span>
#include <string_view>

namespace ipp::lexer {

/// One entry of a table of tokens with a fixed text: this text and its token kind.
///
/// **Sources:** spec 2.3 (keywords), spec 2.9 (operators and punctuation), spec 2.10 (directive names); work plan,
/// stage M1, item 5 (they stand in tables, so that question S1 and PR #14 of the Java version change little more than
/// entries; the token `#<` of PR #14 also needs a change in `readHashAndName`, which reads only letters and `-` behind
/// the `#`).
struct TokenTableEntry {
  const std::string_view text;
  const TokenKind kind;
};

/// The token kind of the entry of `table` whose text is exactly `text`; empty if there is none.
[[nodiscard]] std::optional<TokenKind> findTokenKind(std::span<const TokenTableEntry> table, std::string_view text);

} // namespace ipp::lexer
