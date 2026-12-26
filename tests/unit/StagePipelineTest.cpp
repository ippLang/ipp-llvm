// Test of the stage pipeline of the test harness for a phase that is none of ALL_PHASES. The normal cases are tested
// through runPhaseTest in PhaseTestStagesTest.cpp and PhaseTestOrderTest.cpp.

#include "StagePipeline.h"

#include "PhaseTestCase.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

// Only a bug of the test harness can give such a phase; it must not end in undefined behaviour (docs/entwurf.md,
// section 9). Only llvm::report_fatal_error prints `LLVM ERROR: `; llvm_unreachable, which is undefined behaviour in
// Release, prints the bare text in Debug and ends the process as well.
TEST(StagePipelineDeathTest, phaseOutsideAllPhasesIsAFatalError) {
  const auto unknownPhase = static_cast<Phase>(ALL_PHASES.size());
  const SourceFile file{"valid/x.ipp", "// stage: M1\n"};
  const std::optional<std::string> currentStageFileContent = "M1\n";
  const KnownDeviations knownDeviations{};
  const auto stageChecks = fixedStageChecks(builtStage(), builtStage(), builtStage(), builtStage());
  const PhaseTestRequest request{unknownPhase, file, currentStageFileContent, knownDeviations, stageChecks};
  EXPECT_DEATH(static_cast<void>(runStagesUpTo(request, TestFolder{})),
               "LLVM ERROR: the tested phase is not one of ALL_PHASES");
}

} // namespace
} // namespace ipp::test
