#include "StagePipeline.h"

#include "MarkerComparison.h"

#include <llvm/Support/ErrorHandling.h>

#include <algorithm>
#include <iterator>
#include <string>

namespace ipp::test {
namespace {

bool hasErrors(const std::vector<Diagnostic>& diagnostics) {
  return std::any_of(diagnostics.begin(), diagnostics.end(),
                     [](const Diagnostic& diagnostic) { return diagnostic.severity == Severity::Error; });
}

PhaseTestOutcome notBuilt(Phase phase) {
  return PhaseTestOutcome{Verdict::Skipped, "phase " + std::string(phaseName(phase)) + " is not built yet"};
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

StageRun runStagesUpTo(const PhaseTestRequest& request, const TestFolder& folder) {
  std::vector<Diagnostic> collected;
  for(const Phase phase : ALL_PHASES) {
    const StageReport report = stageCheckFor(request.stageChecks, phase).check(request.file);
    if(report.status == StageStatus::NotBuilt) {
      return StageRun{notBuilt(phase), {}};
    }
    std::copy(report.diagnostics.begin(), report.diagnostics.end(), std::back_inserter(collected));
    if(phase == request.phase) {
      return StageRun{std::nullopt, collected};
    }
    if(hasErrors(report.diagnostics)) {
      return StageRun{earlierPhaseReportedErrors(request, folder, phase, report.diagnostics), {}};
    }
  }
  // ALL_PHASES has every value of Phase, so this is a bug of the test harness.
  llvm::report_fatal_error("the tested phase is not one of ALL_PHASES");
}

} // namespace ipp::test
