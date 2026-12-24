#pragma once

#include "Diagnostic.h"
#include "PhaseTest.h"
#include "TestFolder.h"

#include <optional>
#include <vector>

namespace ipp::test {

/// Ergebnis des Laufs der Stufen bis zur getesteten Phase: ein vorzeitiger Ausgang nach Grund (b) oder (c), oder die
/// gesammelten Meldungen.
///
/// **Recherche:** Entwurf 7, Unterschied 7 (Reihenfolge der Gründe) und Gründe (b) und (c); Test-README, Tabelle der
/// Ordner und *Reasons for skipping a test*.
struct StageRun {
  const std::optional<PhaseTestOutcome> earlyOutcome;
  /// Die Meldungen aller Phasen vom Lexer bis zur getesteten Phase; leer bei einem vorzeitigen Ausgang.
  const std::vector<Diagnostic> diagnostics;
};

/// Lässt die Stufen vom Lexer bis zur getesteten Phase die Datei prüfen, Phase für Phase. Eine Stufe, die noch nicht
/// gebaut ist, überspringt den Test mit `phase <name> is not built yet` (Grund (c)). Meldet eine frühere Phase Fehler,
/// wird der Test einer Datei unter `invalid/` übersprungen (Grund (b)); der Test einer Datei unter `valid/` schlägt
/// fehl, weil dort keine Phase einen Fehler melden darf (Test-README, Tabelle der Ordner).
[[nodiscard]] StageRun runStagesUpTo(const PhaseTestRequest& request, const TestFolder& folder);

} // namespace ipp::test
