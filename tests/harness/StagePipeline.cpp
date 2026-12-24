#include "StagePipeline.h"

#include "MarkerComparison.h"

#include <llvm/Support/ErrorHandling.h>

#include <algorithm>

namespace ipp::test {
namespace {

bool hasErrors(const std::vector<Diagnostic>& diagnostics) {
  return std::any_of(diagnostics.begin(), diagnostics.end(),
                     [](const Diagnostic& diagnostic) { return diagnostic.severity == Severity::Error; });
}

PhaseTestOutcome earlierPhaseReportedErrors(const PhaseTestRequest& request, const TestFolder& folder,
                                            Phase earlierPhase, const std::vector<Diagnostic>& diagnostics) {
  const std::string earlierName(phaseName(earlierPhase));
  if(folder.invalidPhase) {
    return PhaseTestOutcome{Verdict::Skipped, "phase " + earlierName + " reports errors, see test " +
                                                  phaseTestName(earlierPhase, request.file.relativePath)};
  }
  return PhaseTestOutcome{Verdict::Failed,
                          request.file.relativePath + ": phase " + earlierName +
                              " reports errors in a file under valid/: " + describeDiagnostics(diagnostics)};
}

} // namespace

PhaseTestOutcome runStagesAndCompare(const PhaseTestRequest& request, const TestFolder& folder,
                                     const std::vector<std::string>& lines) {
  std::vector<Diagnostic> collected;
  for(const Phase phase : ALL_PHASES) {
    const StageReport report = stageCheckFor(request.stageChecks, phase).check(request.file);
    if(report.status == StageStatus::NotBuilt) {
      return PhaseTestOutcome{Verdict::Skipped, "phase " + std::string(phaseName(phase)) + " is not built yet"};
    }
    std::copy(report.diagnostics.begin(), report.diagnostics.end(), std::back_inserter(collected));
    if(phase == request.phase) {
      return compareWithMarkers(MarkerComparisonInput{request.phase, folder, findMarkedLines(lines), collected},
                                request.file.relativePath);
    }
    if(hasErrors(report.diagnostics)) {
      return earlierPhaseReportedErrors(request, folder, phase, report.diagnostics);
    }
  }
  llvm_unreachable("the tested phase is one of ALL_PHASES");
}

} // namespace ipp::test
