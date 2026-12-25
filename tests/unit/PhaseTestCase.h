#pragma once

#include "PhaseTest.h"
#include "StageChecks.h"

#include <optional>
#include <string>
#include <vector>

namespace ipp::test {

/// A phase test as the tests of the test harness set it up without files.
///
/// **Sources:** work plan, task M0.2, item 4; docs/entwurf.md, section 7.
struct PhaseTestCase {
  const Phase phase;
  const std::string relativePath;
  const std::string text;
  const std::optional<std::string> currentStageFileContent = "M0\n";
  const std::string knownDeviationsContent{};
};

/// The answer of a built compiler stage with these diagnostics.
[[nodiscard]] StageReport builtStage(const std::vector<Diagnostic>& diagnostics = {});

/// The answer of a compiler stage that is not built yet.
[[nodiscard]] StageReport notBuiltStage();

/// Check interfaces that give fixed answers, one per phase.
[[nodiscard]] StageChecks fixedStageChecks(const StageReport& lexer, const StageReport& preprocessor,
                                           const StageReport& parser, const StageReport& analyzer);

/// Runs the phase test `testCase` with the check interfaces `stageChecks`.
[[nodiscard]] PhaseTestOutcome runPhaseTestCase(const PhaseTestCase& testCase, const StageChecks& stageChecks);

} // namespace ipp::test
