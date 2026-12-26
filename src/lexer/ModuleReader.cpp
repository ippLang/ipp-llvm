#include "ModuleReader.h"

#include "CodePointName.h"
#include "Comments.h"
#include "ContinuationStops.h"
#include "DirectiveNameReader.h"
#include "IdentifierReader.h"
#include "ImportPathStops.h"
#include "LexerStop.h"
#include "NumberReader.h"
#include "NumberRules.h"
#include "OperatorReader.h"
#include "QuotedLiteralReader.h"
#include "QuotedLiteralRules.h"
#include "TokenStart.h"

#include <string>
#include <utility>

namespace ipp::lexer {
namespace {

[[noreturn]] void stopAtUnassigned(const SourceCursor& cursor) {
  stopAtOpenQuestion("S6", "the character " + codePointName(cursor.current()) + " on line " +
                               llvm::Twine(cursor.position().line) + " is unassigned in Unicode 15.0.0");
}

void stopIfSeparatorIsBehindSuffix(const Token& number) {
  if(hasSeparatorBehindSuffix(number.text)) {
    stopAtOpenQuestion("S10", "the _ in " + llvm::Twine(number.text) + " on line " + llvm::Twine(number.start.line) +
                                  " stands directly behind the suffix f of a number literal");
  }
}

bool atBackslashBeforeLineBreak(const SourceCursor& cursor) {
  SourceCursor behindBackslash = cursor;
  behindBackslash.advance();
  return behindBackslash.atLineBreak();
}

} // namespace

ModuleReader::ModuleReader(std::string_view moduleText, const LexerErrors& errors)
    : errors(errors), cursor(moduleText) {}

std::vector<Token> ModuleReader::readTokens() {
  while(!cursor.atEnd()) {
    readNext();
  }
  const diagnostics::SourcePosition end = cursor.position();
  currentLine.enter(end.line);
  addToken(Token{TokenKind::EndOfFile, "", end, end});
  return std::move(tokens);
}

void ModuleReader::readNext() {
  currentLine.enter(cursor.position().line);
  switch(classifyTokenStart(cursor)) {
    case TokenStart::Whitespace: readWhitespace(); return;
    case TokenStart::Comment: readComment(); return;
    case TokenStart::IdentifierOrKeyword: readWord(); return;
    case TokenStart::Number: readNumberLiteral(); return;
    case TokenStart::CharacterOrString: readLiteralBetweenQuotes(); return;
    case TokenStart::OperatorOrPunctuation: readOperatorOrPunctuation(); return;
    case TokenStart::Hash: readHash(); return;
    case TokenStart::Backslash: readBackslash(); return;
    case TokenStart::Unassigned: stopAtUnassigned(cursor);
    case TokenStart::NotPartOfAnyToken: readCharacterOfNoToken(); return;
  }
}

void ModuleReader::readWhitespace() {
  if(cursor.startsWith("\t")) {
    currentLine.noteTab();
  }
  cursor.advance();
}

void ModuleReader::readComment() {
  const int startLine = cursor.position().line;
  const CommentEnd end = skipComment(cursor);
  stopIfItLeavesTheLineOfTextBehindOpeningQuotes(startLine, cursor.position().line, openLines);
  if(end == CommentEnd::Unclosed) {
    errors.reportUnclosedBlockComment(startLine);
  }
}

void ModuleReader::readWord() {
  addToken(readIdentifierOrKeyword(cursor));
  currentLine.noteToken();
}

void ModuleReader::readNumberLiteral() {
  const Token number = readNumber(cursor);
  if(const auto brokenRule = findBrokenNumberRule(number.text)) {
    errors.reportMalformedNumber(number, *brokenRule);
    currentLine.noteError();
    return;
  }
  stopIfSeparatorIsBehindSuffix(number);
  addToken(number);
  currentLine.noteToken();
}

void ModuleReader::readLiteralBetweenQuotes() {
  const QuotedLiteral literal = readQuotedLiteral(cursor);
  stopIfLiteralIsOpenQuestion(literal);
  noteOpenLines(literal, cursor, openLines);
  if(const auto brokenRule = findBrokenQuotedRule(literal)) {
    errors.reportMalformedQuotedLiteral(literal, *brokenRule);
    currentLine.noteMalformedLiteral(literal.token);
    return;
  }
  addToken(literal.token);
  currentLine.noteLiteral(literal.token);
}

void ModuleReader::readOperatorOrPunctuation() {
  stopIfImportPathIsOpenQuestion();
  addToken(readOperator(cursor));
  currentLine.noteToken();
}

void ModuleReader::readHash() {
  const diagnostics::SourcePosition start = cursor.position();
  const std::string_view hashAndName = readHashAndName(cursor);
  const auto kind = directiveKindOf(hashAndName);
  if(!kind) {
    errors.reportUnknownDirectiveName(start.line, hashAndName);
    currentLine.noteUnknownDirectiveName();
    return;
  }
  addToken(Token{*kind, std::string(hashAndName), start, cursor.position()});
  currentLine.noteDirectiveName();
}

void ModuleReader::readBackslash() {
  if(currentLine.directiveStart() != DirectiveStart::None && atBackslashBeforeLineBreak(cursor)) {
    stopIfContinuationIsOpenQuestion();
    continueDirective();
    return;
  }
  errors.reportBackslash(cursor.position().line);
  currentLine.noteError();
  cursor.advance();
}

void ModuleReader::readCharacterOfNoToken() {
  errors.reportNotPartOfAnyToken(cursor.position().line, cursor.current());
  currentLine.noteError();
  cursor.advance();
}

void ModuleReader::continueDirective() {
  cursor.advance();
  cursor.advance();
  currentLine.continueDirective(cursor.position().line);
}

void ModuleReader::addToken(const Token& token) {
  tokens.push_back(currentLine.withLine(token));
}

// If several cases hold for one literal, the first one counts (work plan, stage M1, *Offene Fragen*).
void ModuleReader::stopIfLiteralIsOpenQuestion(const QuotedLiteral& literal) const {
  stopIfItLeavesTheLineOfTextBehindOpeningQuotes(literal.token.start.line, literal.token.end.line, openLines);
  stopIfTextBehindOpeningQuotesIsNotClosedOnItsLine(literal);
  stopIfUnclosedDirectlyBehindUnclosed(literal, openLines);
  stopIfCharacterLiteralHasBackslashBeforeLineBreak(literal, cursor);
  stopIfClosedLiteralHasErrorOnALaterLine(literal);
  stopIfUnclosedLiteralHasErrorOnALaterLine(literal);
  stopIfThreeSingleQuotesDecideOverLaterLines(literal, cursor, openLines, tokens);
}

// A `<` behind `import` or `from` inside a path that has been checked needs no check of its own: its path ends at the
// same `>`, so it is the end of the checked path and consists of tokens only as well. Without this, the time for a long
// `import<import<import<…>` would grow with the square of its length.
void ModuleReader::stopIfImportPathIsOpenQuestion() {
  const diagnostics::SourcePosition start = cursor.position();
  const bool beginsPath = cursor.startsWith("<") && endsWithImportOrFrom(tokens);
  if(!beginsPath || start.offset < endOfCheckedImportPath) {
    return;
  }
  const auto path = importPathAt(cursor);
  stopIfImportPathIsNotClosed(path, start.line);
  stopIfImportPathIsNotOnlyTokens(*path, start.line);
  endOfCheckedImportPath = start.offset + 1 + path->size();
}

// If several cases hold for one `\`, the first one counts (work plan, stage M1, *Offene Fragen*).
void ModuleReader::stopIfContinuationIsOpenQuestion() const {
  stopIfItLeavesTheLineOfTextBehindOpeningQuotes(currentLine.number(), currentLine.number() + 1, openLines);
  stopIfContinuedDirectiveNameIsBehindError(currentLine);
  stopIfContinuedDirectiveNameIsBehindLiteralEnd(currentLine);
  stopIfContinuedLineBeginsWithUnknownDirectiveName(currentLine);
  stopIfContinuedDirectiveEndsLiteralOfEarlierLine(currentLine);
}

} // namespace ipp::lexer
