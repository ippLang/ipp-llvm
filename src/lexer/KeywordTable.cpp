#include "KeywordTable.h"

namespace ipp::lexer {

std::optional<TokenKind> keywordKindOf(std::string_view word) {
  return findTokenKind(KEYWORDS, word);
}

} // namespace ipp::lexer
