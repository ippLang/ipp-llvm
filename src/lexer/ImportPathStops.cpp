#include "ImportPathStops.h"

#include "DirectiveNameReader.h"
#include "IdentifierReader.h"
#include "LexerStop.h"
#include "NumberReader.h"
#include "NumberRules.h"
#include "OperatorReader.h"
#include "TokenStart.h"

#include <llvm/Support/ErrorHandling.h>

namespace ipp::lexer {
namespace {

constexpr std::string_view PATH_START = "<";
constexpr std::string_view PATH_END = ">";

bool isWellFormedNumber(const Token& number) {
  return !findBrokenNumberRule(number.text) && !hasSeparatorBehindSuffix(number.text) && !roundsToInfinity(number.text);
}

// Reads what begins at the cursor and tells whether it is a token that may stand in a path. Where it is not, the
// cursor stays where it is or stands behind the malformed token.
bool skipTokenOfPath(SourceCursor& cursor) {
  switch(classifyTokenStart(cursor)) {
    case TokenStart::IdentifierOrKeyword: static_cast<void>(readIdentifierOrKeyword(cursor)); return true;
    case TokenStart::OperatorOrPunctuation: static_cast<void>(readOperator(cursor)); return true;
    case TokenStart::Number: return isWellFormedNumber(readNumber(cursor));
    case TokenStart::Hash: return directiveKindOf(readHashAndName(cursor)).has_value();
    case TokenStart::Whitespace:
    case TokenStart::Comment:
    case TokenStart::CharacterOrString:
    case TokenStart::Backslash:
    case TokenStart::Unassigned:
    case TokenStart::NotPartOfAnyToken: return false;
  }
  llvm_unreachable("every TokenStart may or may not stand in a path");
}

bool consistsOnlyOfTokens(std::string_view path) {
  SourceCursor cursor(path);
  while(!cursor.atEnd()) {
    if(!skipTokenOfPath(cursor)) {
      return false;
    }
  }
  return true;
}

} // namespace

bool endsWithImportOrFrom(const std::vector<Token>& tokens) {
  return !tokens.empty() && (tokens.back().kind == TokenKind::Import || tokens.back().kind == TokenKind::From);
}

std::optional<std::string_view> importPathAt(const SourceCursor& cursor) {
  SourceCursor pathEnd = cursor;
  pathEnd.skip(PATH_START);
  const diagnostics::SourcePosition start = pathEnd.position();
  while(!pathEnd.atEnd() && !pathEnd.atLineBreak()) {
    if(pathEnd.startsWith(PATH_END)) {
      return pathEnd.textBetween(start, pathEnd.position());
    }
    pathEnd.advance();
  }
  return std::nullopt;
}

void stopIfImportPathIsNotClosed(const std::optional<std::string_view>& path, int line) {
  if(!path) {
    stopAtOpenQuestion("S17", "the path of the import that begins with < on line " + llvm::Twine(line) +
                                  " has no > on this line");
  }
}

void stopIfImportPathIsNotOnlyTokens(std::string_view path, int line) {
  if(!consistsOnlyOfTokens(path)) {
    stopAtOpenQuestion("S7", "the path <" + llvm::Twine(path) + "> of the import on line " + llvm::Twine(line) +
                                 " contains whitespace, a comment, a literal between quotes or an error");
  }
}

} // namespace ipp::lexer
