#pragma once

#include <set>
#include <string>
#include <vector>

namespace ipp::test {

/// Die Zeilen einer `.ipp`-Datei, die eine Markierung `// expect-error` oder `// expect-warning` kennzeichnet.
///
/// **Recherche:** Test-README, Abschnitt *Markers* (eine Markierung gilt für die nächste Zeile, auch in einem
/// Block-Kommentar); Entwurf 7, Unterschied 2 (Leerraum).
struct MarkedLines {
  const std::set<int> errorLines;
  const std::set<int> warningLines;
};

/// Findet die markierten Zeilen (Nummern ab 1). Eine Zeile ist eine Markierung, wenn sie nach dem Entfernen des
/// Leerraums an Anfang und Ende mit `// expect-error` oder `// expect-warning` beginnt; sie markiert die Zeile danach.
[[nodiscard]] MarkedLines findMarkedLines(const std::vector<std::string>& lines);

/// Sagt, ob eine Datei mindestens eine Markierung hat. Eine Datei unter `invalid/` ohne Markierung lässt jeden ihrer
/// Phasen-Tests fehlschlagen wie in `IppSourceFileTest.java` (`assertInvalid`, Entwurf 7, Unterschied 9 (g6)).
[[nodiscard]] bool hasAnyMarker(const MarkedLines& markedLines);

} // namespace ipp::test
