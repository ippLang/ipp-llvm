#pragma once

#include "Diagnostic.h"
#include "MessageOrigin.h"

#include <string_view>
#include <vector>

namespace ipp::diagnostics {

/// Collects the errors and warnings about an i++ program; errors in the program are collected, never thrown.
///
/// **Sources:** docs/entwurf.md, section 9 (errors in the i++ program are collected as messages in a
/// `DiagnosticReporter`, not thrown; English messages with the prefix of the stage); docs/entwurf.md, section 6.1
/// (`ipp::diagnostics` is shared by every stage); work plan, stage M1, item 2.
class DiagnosticReporter final {
public:
  /// Records an error of `origin` on `line` (from 1) of `file`; `text` is the message without its prefix.
  void reportError(MessageOrigin origin, std::string_view file, int line, std::string_view text);

  /// Records a warning of `origin` on `line` (from 1) of `file`; `text` is the message without its prefix.
  void reportWarning(MessageOrigin origin, std::string_view file, int line, std::string_view text);

  /// Every diagnostic recorded so far, in the order of reporting.
  [[nodiscard]] const std::vector<Diagnostic>& diagnostics() const;

  /// Tells whether at least one error was recorded (warnings do not count).
  [[nodiscard]] bool hasErrors() const;

private:
  std::vector<Diagnostic> recorded;
};

} // namespace ipp::diagnostics
