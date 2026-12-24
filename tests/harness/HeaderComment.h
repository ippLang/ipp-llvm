#pragma once

#include "Expected.h"
#include "Stage.h"

#include <string>
#include <vector>

namespace ipp::test {

/// Liest die Etappe einer `.ipp`-Datei aus der Zeile `// stage: M<n>` ihres Kopfkommentars (Test-README, *The stage
/// of a `.ipp` file*; wie `Stages.ofFile` in Java, Entwurf 7, Unterschied 9). Schlägt fehl, wenn die Zeile fehlt,
/// zweimal steht oder ihr Rest keine Etappe ist.
[[nodiscard]] Expected<Stage> stageOfFile(const std::vector<std::string>& lines);

} // namespace ipp::test
