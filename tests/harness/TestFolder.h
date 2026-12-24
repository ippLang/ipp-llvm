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
  /// Empty for a file under valid/, otherwise the phase that must report the marked errors.
  const std::optional<Phase> invalidPhase;
};

/// The folder of a file from its path relative to ipp/, e.g. `invalid/parser/x.ipp`.
[[nodiscard]] Expected<TestFolder> testFolderOf(std::string_view relativePath);

/// The phase whose test compares the markers: the phase of `invalid/<phase>/`, the analyzer for `valid/`.
[[nodiscard]] Phase markerPhaseOf(const TestFolder& folder);

} // namespace ipp::test
