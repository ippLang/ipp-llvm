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

/// Finds the marked lines (1-based numbers). A line is a marker when, after stripping whitespace, it starts with
/// `// expect-error` or `// expect-warning`; it marks the line after it.
[[nodiscard]] MarkedLines findMarkedLines(const std::vector<std::string>& lines);

} // namespace ipp::test
