#include "NumberReader.h"

#include "IdentifierReader.h"
#include "NumberRules.h"

#include <string>
#include <string_view>

namespace ipp::lexer {
namespace {

// `isIdentifierPart` is true for exactly the letters, digits and `_` that a number literal is made of or must not be
// directly followed by (spec 2.4).
bool isNumberPart(char32_t codePoint) {
  return isIdentifierPart(codePoint) || codePoint == U'.';
}

void skipSign(SourceCursor& cursor) {
  if(cursor.startsWith("+") || cursor.startsWith("-")) {
    cursor.advance();
  }
}

} // namespace

Token readNumber(SourceCursor& cursor) {
  const diagnostics::SourcePosition start = cursor.position();
  const bool isHexadecimal = cursor.startsWith(HEXADECIMAL_PREFIX);
  while(!cursor.atEnd() && isNumberPart(cursor.current())) {
    const bool isExponentLetter = !isHexadecimal && cursor.current() == U'e';
    cursor.advance();
    if(isExponentLetter) {
      skipSign(cursor);
    }
  }
  const diagnostics::SourcePosition end = cursor.position();
  const std::string_view text = cursor.textBetween(start, end);
  return Token{numberKindOf(text), std::string(text), start, end};
}

} // namespace ipp::lexer
