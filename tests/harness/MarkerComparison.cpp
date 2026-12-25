#include "MarkerComparison.h"

#include <set>

namespace ipp::test {
namespace {

std::set<int> linesWith(const std::vector<Diagnostic>& diagnostics, Severity severity) {
  std::set<int> lines;
  for(const auto& diagnostic : diagnostics) {
    if(diagnostic.severity == severity) {
      lines.insert(diagnostic.line);
    }
  }
  return lines;
}

std::string describeLines(const std::set<int>& lines) {
  std::string text = "[";
  for(const int line : lines) {
    text += (text.size() > 1 ? ", " : "") + std::to_string(line);
  }
  return text + "]";
}

std::string severityName(Severity severity) {
  return severity == Severity::Error ? "error" : "warning";
}

PhaseTestOutcome mismatch(const std::string& relativePath, Severity severity, const std::set<int>& expectedLines,
                          const std::vector<Diagnostic>& diagnostics) {
  return PhaseTestOutcome{Verdict::Failed, relativePath + ": expected " + severityName(severity) + "s on lines " +
                                               describeLines(expectedLines) + ", got " +
                                               describeLines(linesWith(diagnostics, severity)) + ": " +
                                               describeDiagnostics(diagnostics)};
}

} // namespace

PhaseTestOutcome compareWithMarkers(const MarkerComparisonInput& input, const std::string& relativePath) {
  const bool isTestOfFolderPhase = input.folder.invalidPhase == input.testedPhase;
  const std::set<int> expectedErrors = isTestOfFolderPhase ? input.markedLines.errorLines : std::set<int>();
  if(linesWith(input.diagnostics, Severity::Error) != expectedErrors) {
    return mismatch(relativePath, Severity::Error, expectedErrors, input.diagnostics);
  }
  const std::set<int>& expectedWarnings = input.markedLines.warningLines;
  const bool comparesWarnings = isTestOfFolderPhase && !expectedWarnings.empty();
  if(comparesWarnings && linesWith(input.diagnostics, Severity::Warning) != expectedWarnings) {
    return mismatch(relativePath, Severity::Warning, expectedWarnings, input.diagnostics);
  }
  return PhaseTestOutcome{Verdict::Passed, "passed"};
}

std::string describeDiagnostics(const std::vector<Diagnostic>& diagnostics) {
  if(diagnostics.empty()) {
    return "no diagnostics";
  }
  std::string text;
  for(const auto& diagnostic : diagnostics) {
    text += "\n  line " + std::to_string(diagnostic.line) + " " + severityName(diagnostic.severity) + ": " +
            diagnostic.message;
  }
  return text;
}

} // namespace ipp::test
