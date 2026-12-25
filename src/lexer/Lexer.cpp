#include "Lexer.h"

#include "LexerErrors.h"
#include "LexerStop.h"
#include "ModuleReader.h"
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

// Question S3 leaves open where and how often invalid UTF-8 is reported, so the whole file is checked before anything
// else, also inside comments.
void stopIfNotUtf8(std::string_view fileName, std::string_view fileContent) {
  if(const auto invalidOffset = findInvalidUtf8(fileContent)) {
    stopAtOpenQuestion("S3", "the file " + llvm::Twine(fileName) +
                                 " is not valid UTF-8 (first invalid byte at offset " + llvm::Twine(*invalidOffset) +
                                 ")");
  }
}

} // namespace

Lexer::Lexer(std::string fileName, std::string_view fileContent, diagnostics::DiagnosticReporter& reporter)
    : fileName(std::move(fileName)), fileContent(fileContent), reporter(reporter) {}

std::vector<Token> Lexer::readTokens() const {
  stopIfNotUtf8(fileName, fileContent);
  const LexerErrors errors(fileName, reporter);
  ModuleReader reader(moduleTextOf(fileContent), errors);
  return reader.readTokens();
}

} // namespace ipp::lexer
