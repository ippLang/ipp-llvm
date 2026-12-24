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
/// einer) und Tabelle der Ordner (in `valid/` sind Warnungen erlaubt); `IppSourceFileTest.java` (`assertValid`,
/// `assertInvalid`); Entwurf 7, Unterschied 9.
struct MarkerComparisonInput {
  const Phase testedPhase;
  const TestFolder& folder;
  const MarkedLines& markedLines;
  /// Die Meldungen aller Phasen vom Lexer bis zur getesteten Phase.
  const std::vector<Diagnostic>& diagnostics;
};

/// Vergleicht die Zeilen der Meldungen mit den markierten Zeilen. Fehler: im Test der Phase des Ordners
/// `invalid/<Phase>/` genau auf den mit `// expect-error` markierten Zeilen, in jedem anderen Test keine. Warnungen:
/// nur im Test der Phase des Ordners `invalid/<Phase>/` und nur, wenn die Datei `// expect-warning` enthält; in
/// `valid/` nie, wie in `IppSourceFileTest.java` (Entwurf 7, Unterschied 9 (g5)).
[[nodiscard]] PhaseTestOutcome compareWithMarkers(const MarkerComparisonInput& input, const std::string& relativePath);

/// Beschreibt jede Meldung in einer eigenen Zeile, z.B. `line 4 error: unknown character`, oder `no diagnostics`.
[[nodiscard]] std::string describeDiagnostics(const std::vector<Diagnostic>& diagnostics);

} // namespace ipp::test
