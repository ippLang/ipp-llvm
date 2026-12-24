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

/// Der CTest-Name `<Phase>:<Pfad relativ zu ipp/>`, z.B. `lexer:valid/arrays.ipp` (Entwurf 7).
[[nodiscard]] std::string phaseTestName(Phase phase, std::string_view relativePath);

/// Führt einen Phasen-Test aus. Reihenfolge der Prüfungen (Entwurf 7, Unterschiede 7 und 9): Grund (e), Kopfkommentar
/// (ungültig: fehlgeschlagen), Grund (a), bei einer Datei unter `invalid/` die Pflicht zu einer Markierung (wie
/// `IppSourceFileTest.java`), Gründe (b) und (c), zuletzt der Vergleich mit den Markierungen.
[[nodiscard]] PhaseTestOutcome runPhaseTest(const PhaseTestRequest& request);

} // namespace ipp::test
