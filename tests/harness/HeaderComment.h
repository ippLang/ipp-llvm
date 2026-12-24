#pragma once

#include "Expected.h"
#include "Stage.h"

#include <string>
#include <vector>

namespace ipp::test {

/// Reads the stage of a .ipp file from the `// stage: M<n>` line of its header comment (Test-README, *The stage of a
/// `.ipp` file*). Fails if the line is missing, appears twice or its rest is not a stage.
[[nodiscard]] Expected<Stage> stageOfFile(const std::vector<std::string>& lines);

} // namespace ipp::test
