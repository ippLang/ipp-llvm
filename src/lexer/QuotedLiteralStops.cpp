#include "QuotedLiteralStops.h"

#include "LexerStop.h"

namespace ipp::lexer {
namespace {

// A `\` directly before the line break is the last part of the literal, and it begins no escape sequence there.
bool isCharacterLiteralWithBackslashAtItsEnd(const QuotedLiteral& literal) {
  return literal.form == QuotedForm::Character && literal.end == QuotedEnd::Unclosed && !literal.parts.empty() &&
         literal.parts.back().isMalformedEscape;
}

bool isLineBreakWithTextBehindIt(SourceCursor cursor) {
  if(!cursor.atLineBreak()) {
    return false;
  }
  cursor.advance();
  return !cursor.atEnd();
}

} // namespace

void stopIfCharacterLiteralHasBackslashBeforeLineBreak(const QuotedLiteral& literal,
                                                       const SourceCursor& behindLiteral) {
  if(isCharacterLiteralWithBackslashAtItsEnd(literal) && isLineBreakWithTextBehindIt(behindLiteral)) {
    stopAtOpenQuestion("S15", "the character literal on line " + llvm::Twine(literal.token.start.line) +
                                  " has a \\ directly before the line break");
  }
}

} // namespace ipp::lexer
