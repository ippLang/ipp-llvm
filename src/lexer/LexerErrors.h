#pragma once

#include "diagnostics/DiagnosticReporter.h"

#include <string>
#include <string_view>

namespace ipp::lexer {

/// Reports the errors that the lexer finds in one file to a `DiagnosticReporter`, with the prefix `[Lexer] : `.
///
/// **Sources:** docs/entwurf.md, section 9 (errors in the i++ program are collected, not thrown; prefix `[Lexer]`);
/// test README, section *Markers* (an error belongs to a line).
class LexerErrors final {
public:
  /// Reports to `reporter`, which must outlive this object; `fileName` names the file in every diagnostic.
  LexerErrors(std::string fileName, diagnostics::DiagnosticReporter& reporter);

  /// Reports an error with the message `text` on `line` (from 1).
  void report(int line, std::string_view text) const;

private:
  const std::string fileName;
  diagnostics::DiagnosticReporter& reporter;
};

} // namespace ipp::lexer
