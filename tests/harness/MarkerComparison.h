#pragma once

#include "Diagnostic.h"
#include "Markers.h"
#include "Phase.h"
#include "PhaseTest.h"
#include "TestFolder.h"

#include <string>
#include <vector>

namespace ipp::test {

/// Was der Vergleich der Meldungen mit den Markierungen braucht.
///
/// **Recherche:** Test-README, Abschnitt *Markers* (Menge der Zeilen; mehrere Fehler auf einer Zeile zählen als
/// einer; Warnungen nur in Dateien mit `// expect-warning`).
struct MarkerComparisonInput {
  const Phase testedPhase;
  const TestFolder& folder;
  const MarkedLines markedLines;
  /// The diagnostics of every phase from the lexer up to the tested phase.
  const std::vector<Diagnostic>& diagnostics;
};

/// Compares the lines of the diagnostics with the marked lines (see `runStagesAndCompare`).
[[nodiscard]] PhaseTestOutcome compareWithMarkers(const MarkerComparisonInput& input, const std::string& relativePath);

/// One line per diagnostic, e.g. `line 4 error: unknown character`, or `no diagnostics`.
[[nodiscard]] std::string describeDiagnostics(const std::vector<Diagnostic>& diagnostics);

} // namespace ipp::test
