#include "DirectiveNameReader.h"

#include "DirectiveNameTable.h"
#include "UnicodeCategories.h"

namespace ipp::lexer {
namespace {

bool isDirectiveNamePart(char32_t codePoint) {
  return codePoint == U'-' || isLetter(codePoint);
}

} // namespace

std::string_view readHashAndName(SourceCursor& cursor) {
  const diagnostics::SourcePosition start = cursor.position();
  cursor.advance();
  while(!cursor.atEnd() && isDirectiveNamePart(cursor.current())) {
    cursor.advance();
  }
  return cursor.textBetween(start, cursor.position());
}

std::optional<TokenKind> directiveKindOf(std::string_view hashAndName) {
  return findTokenKind(DIRECTIVE_NAMES, hashAndName);
}

} // namespace ipp::lexer
