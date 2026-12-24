#pragma once

#include "Expected.h"
#include "Stage.h"

#include <optional>
#include <string>

namespace ipp::test {

/// Liest die aktuelle Etappe aus dem Inhalt von tests/current-stage.txt (leer: die Datei fehlt). Leerraum um die Etappe
/// wird ignoriert (Test-README, *The current stage*; Entwurf 7, Unterschied 2; wie `Stages.current` in Java).
[[nodiscard]] Expected<Stage> parseCurrentStage(const std::optional<std::string>& fileContent);

} // namespace ipp::test
