#include "QuotedLiteralStops.h"

#include "ImportPathStops.h"
#include "LexerStop.h"
#include "QuotedLiteralRules.h"

#include <string_view>

namespace ipp::lexer {
namespace {

constexpr std::string_view TEXT_BLOCK_QUOTES = "\"\"\"";
constexpr std::string_view BLOCK_COMMENT_START = "/*";
constexpr std::string_view BLOCK_COMMENT_END = "*/";
constexpr std::string_view IMPORT = "import";
constexpr std::string_view FROM = "from";
constexpr std::string_view IMPORT_PATH_START = "<";

// `''` directly followed by a third `'`.
bool isStartOfThreeSingleQuotes(const QuotedLiteral& literal, const SourceCursor& behindLiteral) {
  return literal.form == QuotedForm::Character && literal.end == QuotedEnd::Closed && literal.parts.empty() &&
         behindLiteral.startsWith("'");
}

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

// If the last `/*` has a `*/` behind it on the line, every earlier one has it as well.
bool lastBlockCommentStartIsOpen(std::string_view restOfLine) {
  const std::size_t start = restOfLine.rfind(BLOCK_COMMENT_START);
  return start != std::string_view::npos &&
         restOfLine.find(BLOCK_COMMENT_END, start + BLOCK_COMMENT_START.size()) == std::string_view::npos;
}

// Only a text block, a block comment and a `\` before the line break (line continuation, continued directive) go beyond
// the end of a line. Without their characters nothing does; with them something may, but need not: they can also stand
// in a comment or a closed literal.
bool hasCharactersThatCanGoBeyondTheLine(std::string_view restOfLine) {
  return restOfLine.find(TEXT_BLOCK_QUOTES) != std::string_view::npos || lastBlockCommentStartIsOpen(restOfLine) ||
         restOfLine.ends_with('\\');
}

// A path of an import needs `import` or `from` and a `<` (questions S7 and S17). As above, only the characters count,
// also in a longer word, a comment or a closed literal.
bool hasCharactersOfAnImportPath(std::string_view restOfLine, const std::vector<Token>& tokensBefore) {
  return restOfLine.find(IMPORT) != std::string_view::npos || restOfLine.find(FROM) != std::string_view::npos ||
         (endsWithImportOrFrom(tokensBefore) && restOfLine.find(IMPORT_PATH_START) != std::string_view::npos);
}

// The text from the cursor to the line break that ends its line; empty if the file ends before, because then no other
// line can be read differently.
std::string_view restOfLineBeforeLineBreak(SourceCursor cursor) {
  const diagnostics::SourcePosition start = cursor.position();
  while(!cursor.atEnd() && !cursor.atLineBreak()) {
    cursor.advance();
  }
  return cursor.atEnd() ? "" : cursor.textBetween(start, cursor.position());
}

} // namespace

void noteOpenLines(const QuotedLiteral& literal, const SourceCursor& behindLiteral, OpenLines& lines) {
  const int nextLine = literal.token.end.line + 1;
  if(literal.end == QuotedEnd::Unclosed) {
    lines.behindUnclosedLiteral = nextLine;
  }
  if(isStartOfThreeSingleQuotes(literal, behindLiteral)) {
    lines.behindThreeSingleQuotes.insert(nextLine);
  }
  if(hasTextBehindOpeningQuotes(literal)) {
    lines.ofTextBehindOpeningQuotes = literal.token.start.line;
  }
}

void stopIfItLeavesTheLineOfTextBehindOpeningQuotes(int startLine, int endLine, const OpenLines& lines) {
  if(startLine == lines.ofTextBehindOpeningQuotes && endLine > startLine) {
    stopAtOpenQuestion("S5", "behind the text block with text behind its opening \"\"\" on line " +
                                 llvm::Twine(startLine) +
                                 ", a comment, a literal or a directive goes beyond the end of this line");
  }
}

void stopIfTextBehindOpeningQuotesIsNotClosedOnItsLine(const QuotedLiteral& literal) {
  const bool closesOnTheOpeningLine =
      literal.end == QuotedEnd::Closed && literal.token.end.line == literal.token.start.line;
  if(hasTextBehindOpeningQuotes(literal) && !closesOnTheOpeningLine) {
    stopAtOpenQuestion("S5", "the text block on line " + llvm::Twine(literal.token.start.line) +
                                 " has text behind its opening \"\"\" and no closing \"\"\" on this line");
  }
}

void stopIfUnclosedDirectlyBehindUnclosed(const QuotedLiteral& literal, const OpenLines& lines) {
  const int line = literal.token.start.line;
  const bool isBehindOpenLine = line == lines.behindUnclosedLiteral || lines.behindThreeSingleQuotes.contains(line);
  if(literal.end == QuotedEnd::Unclosed && isBehindOpenLine) {
    stopAtOpenQuestion("S4", "the literal on line " + llvm::Twine(line) +
                                 " is not closed, directly behind a line with an unclosed literal or with '''");
  }
}

void stopIfCharacterLiteralHasBackslashBeforeLineBreak(const QuotedLiteral& literal,
                                                       const SourceCursor& behindLiteral) {
  if(isCharacterLiteralWithBackslashAtItsEnd(literal) && isLineBreakWithTextBehindIt(behindLiteral)) {
    stopAtOpenQuestion("S15", "the character literal on line " + llvm::Twine(literal.token.start.line) +
                                  " has a \\ directly before the line break");
  }
}

void stopIfClosedLiteralHasErrorOnALaterLine(const QuotedLiteral& literal) {
  if(literal.end == QuotedEnd::Closed && hasMalformedEscapeOnALaterLine(literal)) {
    stopAtOpenQuestion("S2", "the literal that begins on line " + llvm::Twine(literal.token.start.line) +
                                 " has an error on a later line");
  }
}

void stopIfUnclosedLiteralHasErrorOnALaterLine(const QuotedLiteral& literal) {
  if(literal.end == QuotedEnd::Unclosed && hasMalformedEscapeOnALaterLine(literal)) {
    stopAtOpenQuestion("S13", "the literal that begins on line " + llvm::Twine(literal.token.start.line) +
                                  " is not closed and has a further error on a later line");
  }
}

// The rest of the line behind a later `'''` is the end of the rest behind the first `'''` of this line. So it contains
// `"""`, a last `/*` without a `*/` behind it, a `\` at its end, `import` or `from` only if the longer rest does. If
// `import` or `from` is the last token before the later `'''`, it stands in the longer rest or is the last token before
// the first `'''` as well. In each case the compiler has already stopped at the first `'''`. Searching only there keeps
// the time for a long line with many `'''` linear.
void stopIfThreeSingleQuotesDecideOverLaterLines(const QuotedLiteral& literal, const SourceCursor& behindLiteral,
                                                 const OpenLines& lines, const std::vector<Token>& tokensBefore) {
  const bool isBehindThreeSingleQuotesOfItsLine = lines.behindThreeSingleQuotes.contains(literal.token.start.line + 1);
  if(!isStartOfThreeSingleQuotes(literal, behindLiteral) || isBehindThreeSingleQuotesOfItsLine) {
    return;
  }
  const std::string_view restOfLine = restOfLineBeforeLineBreak(behindLiteral);
  if(hasCharactersThatCanGoBeyondTheLine(restOfLine) || hasCharactersOfAnImportPath(restOfLine, tokensBefore)) {
    stopAtOpenQuestion("S14", "behind ''' on line " + llvm::Twine(literal.token.start.line) +
                                  " there are characters that can change how later lines are read");
  }
}

} // namespace ipp::lexer
