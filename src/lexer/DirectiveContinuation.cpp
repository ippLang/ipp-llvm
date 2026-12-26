#include "DirectiveContinuation.h"

#include "LexerStop.h"

#include <cstddef>

namespace ipp::lexer {
namespace {

constexpr char BACKSLASH = '\\';
// The two `\` of the escape sequence `\\` (spec 2.8).
constexpr std::size_t ESCAPED_BACKSLASH_LENGTH = 2;

std::size_t backslashCountAtTheEndOf(std::string_view text) {
  // Without another character in `text`, npos + 1 is 0, so the whole text counts.
  return text.size() - (text.find_last_not_of(BACKSLASH) + 1);
}

// Moves behind the line break at the cursor; the directive goes on there.
void continueOnTheNextLine(SourceCursor& cursor, CurrentLine& currentLine) {
  cursor.advance();
  currentLine.continueDirective(cursor.position().line);
}

} // namespace

bool continueDirectiveAtBackslash(SourceCursor& cursor, CurrentLine& currentLine) {
  SourceCursor behindBackslash = cursor;
  behindBackslash.advance();
  if(currentLine.directivePart() == DirectivePart::None || !behindBackslash.atLineBreak()) {
    return false;
  }
  cursor.advance();
  continueOnTheNextLine(cursor, currentLine);
  return true;
}

void continueDirectiveBehindUnclosedText(std::string_view unclosedText, SourceCursor& cursor,
                                         CurrentLine& currentLine) {
  const std::size_t backslashCount = backslashCountAtTheEndOf(unclosedText);
  if(currentLine.directivePart() == DirectivePart::None || !cursor.atLineBreak() || backslashCount == 0) {
    return;
  }
  if(backslashCount % ESCAPED_BACKSLASH_LENGTH == 0) {
    stopAtOpenQuestion("S44", "line " + llvm::Twine(cursor.position().line) +
                                  " belongs to a directive and ends with \\\\ in an unclosed literal or path");
  }
  continueOnTheNextLine(cursor, currentLine);
}

} // namespace ipp::lexer
