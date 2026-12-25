#include "Lexer.h"

#include "Comments.h"
#include "IdentifierReader.h"
#include "LexerErrors.h"
#include "LexerStop.h"
#include "NumberReader.h"
#include "NumberRules.h"
#include "SourceCursor.h"
#include "TokenStart.h"
#include "Utf8Decoder.h"

#include <llvm/Support/Format.h>
#include <llvm/Support/raw_ostream.h>

#include <utility>

namespace ipp::lexer {
namespace {

// The byte order mark U+FEFF in UTF-8; at the start of a file it does not belong to the module text (spec 1).
constexpr std::string_view BYTE_ORDER_MARK = "\xEF\xBB\xBF";
constexpr unsigned CODE_POINT_MIN_HEX_DIGITS = 4;

std::string codePointName(char32_t codePoint) {
  std::string name;
  llvm::raw_string_ostream stream(name);
  stream << "U+" << llvm::format_hex_no_prefix(codePoint, CODE_POINT_MIN_HEX_DIGITS, /*Upper=*/true);
  return stream.str();
}

std::string_view moduleTextOf(std::string_view fileContent) {
  if(fileContent.starts_with(BYTE_ORDER_MARK)) {
    return fileContent.substr(BYTE_ORDER_MARK.size());
  }
  return fileContent;
}

// Question S3 leaves open where and how often invalid UTF-8 is reported, so the whole file is checked before anything
// else, also inside comments.
void stopIfNotUtf8(std::string_view fileName, std::string_view fileContent) {
  if(const auto invalidOffset = findInvalidUtf8(fileContent)) {
    stopAtOpenQuestion("S3", "the file " + llvm::Twine(fileName) +
                                 " is not valid UTF-8 (first invalid byte at offset " + llvm::Twine(*invalidOffset) +
                                 ")");
  }
}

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

// One error per character, on its line (spec 2).
void reportNotPartOfAnyToken(const SourceCursor& cursor, const LexerErrors& errors) {
  errors.report(cursor.position().line,
                "the character " + codePointName(cursor.current()) + " is not whitespace and not part of any token");
}

// The error stands on the line of the `/*` (test README, *Where an error is reported*).
void reportUnclosedBlockComment(int startLine, const LexerErrors& errors) {
  errors.report(startLine, "block comment is not closed by */ before the end of the file");
}

void reportMalformedNumber(const Token& number, std::string_view brokenRule, const LexerErrors& errors) {
  errors.report(number.start.line, "malformed number literal " + number.text + ": " + std::string(brokenRule));
}

// A malformed number literal gives one error, on its line, and no token, like a character that is part of no token.
void addNumber(const Token& number, const LexerErrors& errors, std::vector<Token>& tokens) {
  if(const auto brokenRule = findBrokenNumberRule(number.text)) {
    reportMalformedNumber(number, *brokenRule, errors);
    return;
  }
  stopIfSeparatorIsBehindSuffix(number);
  tokens.push_back(number);
}

// After an error the lexer reads on behind the character, comment or number literal (spec 2).
void readNext(SourceCursor& cursor, const LexerErrors& errors, std::vector<Token>& tokens) {
  const int line = cursor.position().line;
  switch(classifyTokenStart(cursor)) {
    case TokenStart::Whitespace: cursor.advance(); return;
    case TokenStart::Comment:
      if(skipComment(cursor) == CommentEnd::Unclosed) {
        reportUnclosedBlockComment(line, errors);
      }
      return;
    case TokenStart::IdentifierOrKeyword: tokens.push_back(readIdentifierOrKeyword(cursor)); return;
    case TokenStart::Number: addNumber(readNumber(cursor), errors, tokens); return;
    case TokenStart::CharacterOrString: stopAtLaterTask(LaterLexerTask::CharacterAndStringLiterals, line);
    case TokenStart::OperatorOrPunctuation: stopAtLaterTask(LaterLexerTask::OperatorsAndPunctuation, line);
    case TokenStart::DirectiveName: stopAtLaterTask(LaterLexerTask::DirectiveNames, line);
    case TokenStart::Backslash: stopAtLaterTask(LaterLexerTask::Backslash, line);
    case TokenStart::Unassigned: stopAtUnassigned(cursor);
    case TokenStart::NotPartOfAnyToken:
      reportNotPartOfAnyToken(cursor, errors);
      cursor.advance();
      return;
  }
}

} // namespace

Lexer::Lexer(std::string fileName, std::string_view fileContent, diagnostics::DiagnosticReporter& reporter)
    : fileName(std::move(fileName)), fileContent(fileContent), reporter(reporter) {}

std::vector<Token> Lexer::readTokens() const {
  stopIfNotUtf8(fileName, fileContent);
  const LexerErrors errors(fileName, reporter);
  SourceCursor cursor(moduleTextOf(fileContent));
  std::vector<Token> tokens;
  while(!cursor.atEnd()) {
    readNext(cursor, errors, tokens);
  }
  const diagnostics::SourcePosition end = cursor.position();
  tokens.push_back(Token{TokenKind::EndOfFile, "", end, end});
  return tokens;
}

} // namespace ipp::lexer
