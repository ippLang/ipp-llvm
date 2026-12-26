#include "ModuleReader.h"

#include "Comments.h"
#include "DirectiveContinuation.h"
#include "DirectiveNameReader.h"
#include "IdentifierReader.h"
#include "ImportPathStops.h"
#include "NumberReader.h"
#include "NumberRules.h"
#include "OperatorReader.h"
#include "QuotedLiteralReader.h"
#include "QuotedLiteralRules.h"
#include "TokenStart.h"

#include <string>
#include <utility>

namespace ipp::lexer {

ModuleReader::ModuleReader(std::string_view moduleText, const LexerErrors& errors)
    : errors(errors), cursor(moduleText) {}

std::vector<Token> ModuleReader::readTokens() {
  while(!cursor.atEnd()) {
    readNext();
  }
  const diagnostics::SourcePosition end = cursor.position();
  currentLine.enter(end.line);
  tokens.push_back(currentLine.record(Token{TokenKind::EndOfFile, "", end, end}));
  return std::move(tokens);
}

void ModuleReader::readNext() {
  currentLine.enter(cursor.position().line);
  switch(classifyTokenStart(cursor)) {
    case TokenStart::Whitespace: cursor.advance(); return;
    case TokenStart::Comment: readComment(); return;
    case TokenStart::IdentifierOrKeyword: readWord(); return;
    case TokenStart::Number: readNumberLiteral(); return;
    case TokenStart::CharacterOrString: readLiteralBetweenQuotes(); return;
    case TokenStart::OperatorOrPunctuation: readOperatorOrPunctuation(); return;
    case TokenStart::Hash: readHash(); return;
    case TokenStart::Backslash: readBackslash(); return;
    case TokenStart::NotPartOfAnyToken: readCharacterOfNoToken(); return;
  }
}

void ModuleReader::readComment() {
  const int startLine = cursor.position().line;
  if(skipComment(cursor) == CommentEnd::Unclosed) {
    errors.reportUnclosedBlockComment(startLine);
  }
}

void ModuleReader::readWord() {
  tokens.push_back(currentLine.record(readIdentifierOrKeyword(cursor)));
}

void ModuleReader::readNumberLiteral() {
  const Token number = readNumber(cursor);
  if(const auto brokenRule = findBrokenNumberRule(number.text)) {
    errors.reportMalformedNumber(number, *brokenRule);
    currentLine.noteError();
    return;
  }
  tokens.push_back(currentLine.record(number));
}

void ModuleReader::readLiteralBetweenQuotes() {
  const QuotedLiteral literal = readQuotedLiteral(cursor);
  const std::vector<QuotedLiteralError> literalErrors = findQuotedLiteralErrors(literal);
  if(literalErrors.empty()) {
    tokens.push_back(currentLine.record(literal.token));
    return;
  }
  errors.reportMalformedQuotedLiteral(literal.form, literalErrors);
  currentLine.noteMalformedLiteral(literal.token);
  if(literal.end == QuotedEnd::Unclosed) {
    continueDirectiveBehindUnclosedText(literal.token.text, cursor, currentLine);
  }
}

void ModuleReader::readOperatorOrPunctuation() {
  stopIfImportPathIsOpenQuestion();
  tokens.push_back(currentLine.record(readOperator(cursor)));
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
  tokens.push_back(currentLine.recordDirectiveName(Token{*kind, std::string(hashAndName), start, cursor.position()}));
}

void ModuleReader::readBackslash() {
  if(continueDirectiveAtBackslash(cursor, currentLine)) {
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

} // namespace ipp::lexer
