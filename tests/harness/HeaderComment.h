#pragma once

#include "Expected.h"
#include "Stage.h"

#include <string>
#include <vector>

namespace ipp::test {

/// Reads the stage of a `.ipp` file from the line `// stage: M<n>` of its header comment (test README, *The stage of a
/// `.ipp` file*; like `Stages.ofFile` in Java, docs/entwurf.md, section 7, difference 9). Fails if the line is missing,
/// appears twice or its rest is not a stage.
[[nodiscard]] Expected<Stage> stageOfFile(const std::vector<std::string>& lines);

} // namespace ipp::test
