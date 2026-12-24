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
  const std::string knownDeviationsContent{};
};

/// Die Antwort einer gebauten Stufe mit diesen Meldungen.
[[nodiscard]] StageReport builtStage(const std::vector<Diagnostic>& diagnostics = {});

/// Die Antwort einer Stufe, die noch nicht gebaut ist.
[[nodiscard]] StageReport notBuiltStage();

/// Prüf-Schnittstellen, die mit festen Antworten antworten, eine je Phase.
[[nodiscard]] StageChecks fixedStageChecks(const StageReport& lexer, const StageReport& preprocessor,
                                           const StageReport& parser, const StageReport& analyzer);

/// Führt den Phasen-Test `testCase` mit den Prüf-Schnittstellen `stageChecks` aus.
[[nodiscard]] PhaseTestOutcome runPhaseTestCase(const PhaseTestCase& testCase, const StageChecks& stageChecks);

} // namespace ipp::test
