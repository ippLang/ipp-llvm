#include "LexedText.h"

#include "diagnostics/DiagnosticReporter.h"
#include "lexer/Lexer.h"

namespace ipp::test {

LexedText lexText(std::string_view fileContent) {
  diagnostics::DiagnosticReporter reporter;
  const lexer::Lexer lexer(std::string(LEXED_FILE_NAME), fileContent, reporter);
  // The elements of a braced initializer are evaluated in order, so the diagnostics are copied after the reading.
  return LexedText{lexer.readTokens().value(), reporter.diagnostics()};
}

std::vector<lexer::TokenKind> kindsOf(const std::vector<lexer::Token>& tokens) {
  std::vector<lexer::TokenKind> kinds;
  for(std::size_t i = 0; i + 1 < tokens.size(); ++i) {
    kinds.push_back(tokens[i].kind);
  }
  return kinds;
}

std::vector<std::string> textsOf(const std::vector<lexer::Token>& tokens) {
  std::vector<std::string> texts;
  for(std::size_t i = 0; i + 1 < tokens.size(); ++i) {
    texts.push_back(tokens[i].text);
  }
  return texts;
}

std::set<int> errorLinesOf(const std::vector<diagnostics::Diagnostic>& diagnostics) {
  std::set<int> lines;
  for(const auto& diagnostic : diagnostics) {
    if(diagnostic.severity == diagnostics::Severity::Error) {
      lines.insert(diagnostic.line);
    }
  }
  return lines;
}

} // namespace ipp::test
