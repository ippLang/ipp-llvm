#pragma once

#include "Expected.h"
#include "Phase.h"

#include <optional>
#include <string_view>

namespace ipp::test {

/// The folder of a `.ipp` file: `valid/` or `invalid/<phase>/`.
///
/// **Sources:** test README, table of the folders (`valid/`, `invalid/lexer/` … `invalid/analyzer/`); docs/entwurf.md,
/// section 7, "Phasen-Tests".
struct TestFolder {
  /// Empty for a file under `valid/`, otherwise the phase that must report the marked errors.
  const std::optional<Phase> invalidPhase;
};

/// Reads the folder of a file from its path relative to `ipp/`, e.g. `invalid/parser/x.ipp`. A file in a subfolder of
/// `valid/` or `invalid/<phase>/` belongs to that folder.
[[nodiscard]] Expected<TestFolder> testFolderOf(std::string_view relativePath);

} // namespace ipp::test
