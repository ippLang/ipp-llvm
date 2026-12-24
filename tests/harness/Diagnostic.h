#pragma once

#include <string>

namespace ipp::test {

/// Art einer Meldung, die eine Stufe dem Testgerüst gibt.
///
/// **Recherche:** Test-README, Abschnitt *Markers* (`// expect-error`, `// expect-warning`).
enum class Severity { Error, Warning };

/// Eine Meldung einer Stufe zu einer Datei: Zeile (ab 1), Art und Text.
///
/// **Recherche:** Arbeitsplan, Aufgabe M0.2, Nr. 3 (Meldungen mit Zeile, Fehler oder Warnung); Test-README,
/// Abschnitt *Markers* (verglichen wird die Menge der Zeilen).
struct Diagnostic {
  const int line;
  const Severity severity;
  const std::string message;
};

} // namespace ipp::test
