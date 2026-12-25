#include "IdentifierReader.h"

#include "KeywordTable.h"
#include "UnicodeCategories.h"

#include <string>
#include <string_view>

namespace ipp::lexer {
namespace {

// Only the ASCII digits 0 to 9 are digits in an identifier; other Unicode digits are not (spec 2.2).
bool isIdentifierPart(char32_t codePoint) {
  const bool isAsciiDigit = codePoint >= U'0' && codePoint <= U'9';
  return isIdentifierStart(codePoint) || isAsciiDigit;
}

} // namespace

bool isIdentifierStart(char32_t codePoint) {
  return codePoint == U'_' || isLetter(codePoint);
}

Token readIdentifierOrKeyword(SourceCursor& cursor) {
  const diagnostics::SourcePosition start = cursor.position();
  cursor.advance();
  while(!cursor.atEnd() && isIdentifierPart(cursor.current())) {
    cursor.advance();
  }
  const diagnostics::SourcePosition end = cursor.position();
  const std::string_view text = cursor.textBetween(start, end);
  return Token{keywordKindOf(text).value_or(TokenKind::Identifier), std::string(text), start, end};
}

} // namespace ipp::lexer
