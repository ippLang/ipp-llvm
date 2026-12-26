#include "ModuleReader.h"

#include "Comments.h"
#include "DirectiveContinuation.h"
#include "DirectiveNameReader.h"
#include "IdentifierReader.h"
#include "ImportPathReader.h"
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

// Also the first character of `<=`, `<<` and the other operators that begin with it.
constexpr std::string_view PATH_START = "<";

} // namespace

ModuleReader::ModuleReader(std::string_view moduleText, const LexerErrors& errors)
    : errors(errors), cursor(moduleText) {}

std::vector<Token> ModuleReader::readTokens() {
  while(!cursor.atEnd()) {
    readNext();
  }
  const diagnostics::SourcePosition end = cursor.position();
  currentLine.enter(end.line);
  addToken(currentLine.record(Token{TokenKind::EndOfFile, "", end, end}));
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
  addToken(currentLine.record(readIdentifierOrKeyword(cursor)));
}

void ModuleReader::readNumberLiteral() {
  const Token number = readNumber(cursor);
  if(const auto brokenRule = findBrokenNumberRule(number.text)) {
    errors.reportMalformedNumber(number, *brokenRule);
    noteError();
    return;
  }
  addToken(currentLine.record(number));
}

void ModuleReader::readLiteralBetweenQuotes() {
  const QuotedLiteral literal = readQuotedLiteral(cursor);
  const std::vector<QuotedLiteralError> literalErrors = findQuotedLiteralErrors(literal);
  if(literalErrors.empty()) {
    addToken(currentLine.record(literal.token));
    return;
  }
  errors.reportMalformedQuotedLiteral(literal.form, literalErrors);
  currentLine.noteMalformedLiteral(literal.token);
  importPathContext.noteError(currentLine.directivePart());
  if(literal.end == QuotedEnd::Unclosed) {
    continueDirectiveBehindUnclosedText(literal.token.text, cursor, currentLine);
  }
}

void ModuleReader::readOperatorOrPunctuation() {
  if(cursor.startsWith(PATH_START) &&
     importPathContext.lessBeginsPath(currentLine.directivePart(), cursor.position().line)) {
    readPathOfImport();
    return;
  }
  addToken(currentLine.record(readOperator(cursor)));
}

void ModuleReader::readHash() {
  const diagnostics::SourcePosition start = cursor.position();
  const std::string_view hashAndName = readHashAndName(cursor);
  if(const auto kind = directiveKindOf(hashAndName)) {
    addToken(currentLine.recordDirectiveName(Token{*kind, std::string(hashAndName), start, cursor.position()}));
    return;
  }
  errors.reportUnknownDirectiveName(start.line, hashAndName);
  if(!currentLine.canBeginDirective()) {
    noteError();
    return;
  }
  currentLine.beginUnknownDirective();
  importPathContext.noteUnknownDirective();
}

void ModuleReader::readBackslash() {
  if(continueDirectiveAtBackslash(cursor, currentLine)) {
    return;
  }
  errors.reportBackslash(cursor.position().line);
  noteError();
  cursor.advance();
}

void ModuleReader::readCharacterOfNoToken() {
  errors.reportNotPartOfAnyToken(cursor.position().line, cursor.current());
  noteError();
  cursor.advance();
}

void ModuleReader::readPathOfImport() {
  const ImportPath path = readImportPath(cursor);
  if(path.end == PathEnd::Closed) {
    stopIfPathContainsBackslash(path.token);
    addToken(currentLine.record(path.token));
    return;
  }
  errors.reportUnclosedImportPath(path.token.start.line);
  currentLine.noteError();
  importPathContext.noteUnclosedPath(currentLine.directivePart());
  continueDirectiveBehindUnclosedText(path.token.text, cursor, currentLine);
}

void ModuleReader::addToken(const Token& token) {
  tokens.push_back(token);
  importPathContext.noteToken(token);
}

void ModuleReader::noteError() {
  currentLine.noteError();
  importPathContext.noteError(currentLine.directivePart());
}

} // namespace ipp::lexer
