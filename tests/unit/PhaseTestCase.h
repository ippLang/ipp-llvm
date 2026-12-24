#pragma once

#include "PhaseTest.h"
#include "StageChecks.h"

#include <optional>
#include <string>
#include <vector>

namespace ipp::test {

/// Ein Phasen-Test, wie ihn die Tests des Testgerüsts ohne Dateien aufbauen.
///
/// **Recherche:** Arbeitsplan, Aufgabe M0.2, Nr. 4; Entwurf 7.
struct PhaseTestCase {
  const Phase phase;
  const std::string relativePath;
  const std::string text;
  const std::optional<std::string> currentStageFileContent = "M0\n";
  const std::string knownDeviationsContent;
};

/// A report of a built stage with these diagnostics.
[[nodiscard]] StageReport builtStage(const std::vector<Diagnostic>& diagnostics = {});

/// The report of a stage that is not built.
[[nodiscard]] StageReport notBuiltStage();

/// Stage checks that answer with fixed reports, one per phase.
[[nodiscard]] StageChecks fixedStageChecks(const StageReport& lexer, const StageReport& preprocessor,
                                           const StageReport& parser, const StageReport& analyzer);

/// Runs the phase test of `testCase` against `stageChecks`.
[[nodiscard]] PhaseTestOutcome runPhaseTestCase(const PhaseTestCase& testCase, const StageChecks& stageChecks);

} // namespace ipp::test
