#include "TokenTable.h"

#include <algorithm>

namespace ipp::lexer {

std::optional<TokenKind> findTokenKind(std::span<const TokenTableEntry> table, std::string_view text) {
  const auto entry = std::find_if(table.begin(), table.end(),
                                  [text](const TokenTableEntry& candidate) { return candidate.text == text; });
  if(entry == table.end()) {
    return std::nullopt;
  }
  return entry->kind;
}

} // namespace ipp::lexer
