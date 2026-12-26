#include "DiagnosticReporter.h"

#include <algorithm>
#include <string>

namespace ipp::diagnostics {
namespace {

std::string prefixedMessage(MessageOrigin origin, std::string_view text) {
  return std::string(messagePrefix(origin)).append(text);
}

} // namespace

void DiagnosticReporter::reportError(MessageOrigin origin, std::string_view file, int line, std::string_view text) {
  recorded.push_back(Diagnostic{std::string(file), line, Severity::Error, prefixedMessage(origin, text)});
}

void DiagnosticReporter::reportWarning(MessageOrigin origin, std::string_view file, int line, std::string_view text) {
  recorded.push_back(Diagnostic{std::string(file), line, Severity::Warning, prefixedMessage(origin, text)});
}

const std::vector<Diagnostic>& DiagnosticReporter::diagnostics() const {
  return recorded;
}

bool DiagnosticReporter::hasErrors() const {
  return std::any_of(recorded.begin(), recorded.end(),
                     [](const Diagnostic& diagnostic) { return diagnostic.severity == Severity::Error; });
}

} // namespace ipp::diagnostics
