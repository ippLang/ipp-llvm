#pragma once

#include "Phase.h"
#include "Stage.h"

#include <optional>
#include <string>

namespace ipp::test {

/// Reason (a) for skipping a phase test: the lexer phase runs for every file from the current stage M1 on, the
/// preprocessor phase from M2 on; in every other case a file whose stage is later than the current stage is skipped
/// (Test-README, *Which phase tests run*). Empty if the test is not skipped for this reason.
[[nodiscard]] std::optional<std::string> phaseStageSkipReason(Phase phase, Stage fileStage, Stage currentStage);

} // namespace ipp::test
