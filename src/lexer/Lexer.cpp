#include "Lexer.h"

#include "LexerErrors.h"
#include "ModuleReader.h"
#include "SourceCursor.h"
#include "Utf8Decoder.h"

#include <utility>

namespace ipp::lexer {
namespace {

// The byte order mark U+FEFF in UTF-8; at the start of a file it does not belong to the module text (spec 1).
constexpr std::string_view BYTE_ORDER_MARK = "\xEF\xBB\xBF";

std::string_view moduleTextOf(std::string_view fileContent) {
  if(fileContent.starts_with(BYTE_ORDER_MARK)) {
    return fileContent.substr(BYTE_ORDER_MARK.size());
  }
  return fileContent;
}

// The line on which the text goes on behind `text`, the start of a file. A byte order mark in it changes no line.
int lineBehind(std::string_view text) {
  SourceCursor cursor(text);
  while(!cursor.atEnd()) {
    cursor.advance();
  }
  return cursor.position().line;
}

} // namespace

Lexer::Lexer(std::string fileName, std::string_view fileContent, diagnostics::DiagnosticReporter& reporter)
    : fileName(std::move(fileName)), fileContent(fileContent), reporter(reporter) {}

std::optional<std::vector<Token>> Lexer::readTokens() const {
  const LexerErrors errors(fileName, reporter);
  if(const auto invalidOffset = findInvalidUtf8(fileContent)) {
    errors.reportInvalidUtf8(lineBehind(fileContent.substr(0, *invalidOffset)));
    return std::nullopt;
  }
  ModuleReader reader(moduleTextOf(fileContent), errors);
  return reader.readTokens();
}

} // namespace ipp::lexer
