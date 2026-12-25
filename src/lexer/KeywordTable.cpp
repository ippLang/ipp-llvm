#include "KeywordTable.h"

#include <algorithm>

namespace ipp::lexer {

std::optional<TokenKind> keywordKindOf(std::string_view word) {
  const auto* const entry = std::find_if(KEYWORDS.begin(), KEYWORDS.end(),
                                         [word](const KeywordEntry& candidate) { return candidate.text == word; });
  if(entry == KEYWORDS.end()) {
    return std::nullopt;
  }
  return entry->kind;
}

} // namespace ipp::lexer
