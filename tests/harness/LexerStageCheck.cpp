#include "LexerStageCheck.h"

#include "diagnostics/DiagnosticReporter.h"
#include "lexer/Lexer.h"

#include <llvm/Support/ErrorHandling.h>

namespace ipp::test {
namespace {

Severity severityOf(diagnostics::Severity severity) {
  switch(severity) {
    case diagnostics::Severity::Error: return Severity::Error;
    case diagnostics::Severity::Warning: return Severity::Warning;
  }
  llvm_unreachable("every severity of the compiler has one in the test harness");
}

std::vector<Diagnostic> diagnosticsOf(const diagnostics::DiagnosticReporter& reporter) {
  std::vector<Diagnostic> converted;
  for(const auto& diagnostic : reporter.diagnostics()) {
    converted.push_back(Diagnostic{diagnostic.line, severityOf(diagnostic.severity), diagnostic.message});
  }
  return converted;
}

} // namespace

StageReport LexerStageCheck::check(const SourceFile& file) const {
  diagnostics::DiagnosticReporter reporter;
  // Only the diagnostics count here; the tokens are tested in tests/unit/lexer/.
  static_cast<void>(lexer::Lexer(file.relativePath, file.text, reporter).readTokens());
  return StageReport{StageStatus::Built, diagnosticsOf(reporter)};
}

} // namespace ipp::test
