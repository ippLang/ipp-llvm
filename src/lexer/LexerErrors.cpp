#include "LexerErrors.h"

#include <utility>

namespace ipp::lexer {

LexerErrors::LexerErrors(std::string fileName, diagnostics::DiagnosticReporter& reporter)
    : fileName(std::move(fileName)), reporter(reporter) {}

void LexerErrors::report(int line, std::string_view text) const {
  reporter.reportError(diagnostics::MessageOrigin::Lexer, fileName, line, text);
}

} // namespace ipp::lexer
