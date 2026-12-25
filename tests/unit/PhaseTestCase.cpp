#include "PhaseTestCase.h"

#include "FixedStageCheck.h"

namespace ipp::test {

StageReport builtStage(const std::vector<Diagnostic>& diagnostics) {
  return StageReport{StageStatus::Built, diagnostics};
}

StageReport notBuiltStage() {
  return StageReport{StageStatus::NotBuilt, {}};
}

StageChecks fixedStageChecks(const StageReport& lexer, const StageReport& preprocessor, const StageReport& parser,
                             const StageReport& analyzer) {
  return StageChecks{
      std::make_unique<FixedStageCheck>(lexer),
      std::make_unique<FixedStageCheck>(preprocessor),
      std::make_unique<FixedStageCheck>(parser),
      std::make_unique<FixedStageCheck>(analyzer),
  };
}

PhaseTestOutcome runPhaseTestCase(const PhaseTestCase& testCase, const StageChecks& stageChecks) {
  const SourceFile file{testCase.relativePath, testCase.text};
  const auto knownDeviations = parseKnownDeviations(testCase.knownDeviationsContent);
  return runPhaseTest(
      PhaseTestRequest{testCase.phase, file, testCase.currentStageFileContent, knownDeviations, stageChecks});
}

} // namespace ipp::test
