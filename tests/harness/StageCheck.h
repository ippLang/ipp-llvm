#pragma once

#include "Diagnostic.h"
#include "SourceFile.h"

#include <vector>

namespace ipp::test {

/// Ob eine Stufe schon gebaut ist.
///
/// **Recherche:** Entwurf 7, Unterschied 3 (eine Stufe, die noch nicht gebaut ist, meldet das dem Testgerüst).
enum class StageStatus { Built, NotBuilt };

/// Was eine Stufe zu einer Datei meldet: ob sie gebaut ist, und ihre Meldungen.
///
/// **Recherche:** Arbeitsplan, Aufgabe M0.2, Nr. 3; Entwurf 7, Unterschied 3.
struct StageReport {
  const StageStatus status;
  const std::vector<Diagnostic> diagnostics;
};

/// Schnittstelle, über die das Testgerüst eine Stufe (Lexer, Präprozessor, Parser, Analyzer) eine Datei prüfen lässt.
///
/// **Recherche:** Arbeitsplan, Aufgabe M0.2, Nr. 3 (eine Schnittstelle je Stufe, Meldungen mit Zeile und Art,
/// "nicht gebaut" über diese Schnittstelle); Entwurf 7, Unterschied 3; Entwurf 9.1, Regel 12 (eine gebaute Stufe
/// kommt als neue Klasse hinter diese Schnittstelle).
class StageCheck {
public:
  StageCheck() = default;
  StageCheck(const StageCheck&) = delete;
  StageCheck(StageCheck&&) = delete;
  StageCheck& operator=(const StageCheck&) = delete;
  StageCheck& operator=(StageCheck&&) = delete;
  virtual ~StageCheck() = default;

  /// Runs the stage on `file` for the target `Target` = `win`, `Arch` = `x86_64` (docs/entwurf.md, section 7).
  [[nodiscard]] virtual StageReport check(const SourceFile& file) const = 0;
};

} // namespace ipp::test
