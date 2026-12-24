#pragma once

#include "Expected.h"
#include "Phase.h"

#include <optional>
#include <string_view>

namespace ipp::test {

/// Der Ordner einer `.ipp`-Datei: `valid/` oder `invalid/<Phase>/`.
///
/// **Recherche:** Test-README, Tabelle der Ordner (`valid/`, `invalid/lexer/` … `invalid/analyzer/`); Entwurf 7,
/// *Phasen-Tests*.
struct TestFolder {
  /// Leer für eine Datei unter `valid/`, sonst die Phase, die die markierten Fehler melden muss.
  const std::optional<Phase> invalidPhase;
};

/// Liest den Ordner einer Datei aus ihrem Pfad relativ zu `ipp/`, z.B. `invalid/parser/x.ipp`. Eine Datei in einem
/// Unterordner von `valid/` oder `invalid/<Phase>/` gehört zu diesem Ordner.
[[nodiscard]] Expected<TestFolder> testFolderOf(std::string_view relativePath);

} // namespace ipp::test
