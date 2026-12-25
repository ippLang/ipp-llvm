#pragma once

#include "TokenKind.h"

#include <optional>
#include <string_view>

namespace ipp::lexer {

/// The token kind of `word` if it is a keyword of spec 2.3 or the word `when` (question S1); empty for every other
/// word. Keywords are case-sensitive (spec 2.3).
[[nodiscard]] std::optional<TokenKind> keywordKindOf(std::string_view word);

} // namespace ipp::lexer
