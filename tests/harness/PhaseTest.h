#pragma once

#include "KnownDeviations.h"
#include "Phase.h"
#include "SourceFile.h"
#include "StageChecks.h"

#include <optional>
#include <string>
#include <string_view>

namespace ipp::test {

/// Ausgang eines Phasen-Tests.
///
/// **Recherche:** Entwurf 7, *Jede Prüfung ist ein CTest-Test* (übersprungen = Exit-Code 77).
enum class Verdict { Passed, Skipped, Failed };

/// Ausgang eines Phasen-Tests mit dem Grund (übersprungen) oder der Meldung (fehlgeschlagen).
///
/// **Recherche:** Entwurf 7 (Grund auf der Standardausgabe); Test-README, *Reasons for skipping a test*.
struct PhaseTestOutcome {
  const Verdict verdict;
  const std::string message;
};

/// Alles, was ein Phasen-Test braucht: Phase, Datei, Inhalt von `tests/current-stage.txt` (leer: Datei fehlt), die
/// bekannten Test-Abweichungen und die Prüf-Schnittstellen der Stufen.
///
/// **Recherche:** Arbeitsplan, Aufgabe M0.2, Nr. 3; Entwurf 7.
struct PhaseTestRequest {
  const Phase phase;
  const SourceFile& file;
  const std::optional<std::string>& currentStageFileContent;
  const KnownDeviations& knownDeviations;
  const StageChecks& stageChecks;
};

/// The CTest name `<phase>:<path relative to ipp/>`, e.g. `lexer:valid/arrays.ipp` (docs/entwurf.md, section 7).
[[nodiscard]] std::string phaseTestName(Phase phase, std::string_view relativePath);

/// Runs one phase test. Order of the checks (docs/entwurf.md, section 7, difference 7): reason (e), the header
/// comment (invalid: failed), reason (a), reason (b), reason (c); then the markers are compared.
[[nodiscard]] PhaseTestOutcome runPhaseTest(const PhaseTestRequest& request);

} // namespace ipp::test
