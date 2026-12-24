#pragma once

#include "Expected.h"
#include "Stage.h"

#include <optional>
#include <string>

namespace ipp::test {

/// Reads the current stage from the content of tests/current-stage.txt (empty: the file is missing). Whitespace
/// around the stage is ignored (Test-README, *The current stage*; docs/entwurf.md, section 7, difference 2).
[[nodiscard]] Expected<Stage> parseCurrentStage(const std::optional<std::string>& fileContent);

} // namespace ipp::test
