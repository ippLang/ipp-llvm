#include "QuotedLiteralStops.h"

#include "LexerStop.h"
#include "QuotedLiteralRules.h"

#include <string_view>

namespace ipp::lexer {
namespace {

constexpr const char* NO_NUMBER_YET = "without a number";
constexpr std::string_view TEXT_BLOCK_QUOTES = "\"\"\"";
constexpr std::string_view BLOCK_COMMENT_START = "/*";
constexpr std::string_view BLOCK_COMMENT_END = "*/";

// `''` directly followed by a third `'`.
bool isStartOfThreeSingleQuotes(const QuotedLiteral& literal, const SourceCursor& behindLiteral) {
  return literal.form == QuotedForm::Character && literal.end == QuotedEnd::Closed && literal.parts.empty() &&
         behindLiteral.startsWith("'");
}

// If the last `/*` is closed on the line, every earlier one is closed there as well.
bool lastBlockCommentStartIsOpen(std::string_view restOfLine) {
  const std::size_t start = restOfLine.rfind(BLOCK_COMMENT_START);
  return start != std::string_view::npos &&
         restOfLine.find(BLOCK_COMMENT_END, start + BLOCK_COMMENT_START.size()) == std::string_view::npos;
}

// Only a text block, a block comment and a `\` before the line break (line continuation, continued directive) go beyond
// the end of a line. Behind the last line of the file nothing can be read differently.
bool restOfLineCanGoBeyondItsEnd(SourceCursor cursor) {
  const diagnostics::SourcePosition start = cursor.position();
  while(!cursor.atEnd() && !cursor.atLineBreak()) {
    cursor.advance();
  }
  const std::string_view restOfLine = cursor.textBetween(start, cursor.position());
  return !cursor.atEnd() && (restOfLine.find(TEXT_BLOCK_QUOTES) != std::string_view::npos ||
                             lastBlockCommentStartIsOpen(restOfLine) || restOfLine.ends_with('\\'));
}

} // namespace

void noteOpenLines(const QuotedLiteral& literal, const SourceCursor& behindLiteral, OpenLines& lines) {
  if(literal.end == QuotedEnd::Unclosed || isStartOfThreeSingleQuotes(literal, behindLiteral)) {
    lines.behindUnclosedLiteral = literal.token.end.line + 1;
  }
  if(hasTextBehindOpeningQuotes(literal)) {
    lines.ofTextBehindOpeningQuotes = literal.token.start.line;
  }
}

void stopIfItLeavesTheLineOfTextBehindOpeningQuotes(int startLine, int endLine, const OpenLines& lines) {
  if(startLine == lines.ofTextBehindOpeningQuotes && endLine > startLine) {
    stopAtOpenQuestion("S5", "behind the text block with text behind its opening \"\"\" on line " +
                                 llvm::Twine(startLine) + ", a comment or literal goes beyond the end of this line");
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
  if(literal.end == QuotedEnd::Unclosed && literal.token.start.line == lines.behindUnclosedLiteral) {
    stopAtOpenQuestion("S4", "the literal on line " + llvm::Twine(literal.token.start.line) +
                                 " is not closed, directly behind a line that ends in an unclosed literal");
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
    stopAtOpenQuestion(NO_NUMBER_YET, "the literal that begins on line " + llvm::Twine(literal.token.start.line) +
                                          " is not closed and has a further error on a later line");
  }
}

void stopIfThreeSingleQuotesDecideOverLaterLines(const QuotedLiteral& literal, const SourceCursor& behindLiteral) {
  if(isStartOfThreeSingleQuotes(literal, behindLiteral) && restOfLineCanGoBeyondItsEnd(behindLiteral)) {
    stopAtOpenQuestion(NO_NUMBER_YET, "what the lexer reads behind ''' on line " +
                                          llvm::Twine(literal.token.start.line) +
                                          " can go beyond the end of this line");
  }
}

} // namespace ipp::lexer
