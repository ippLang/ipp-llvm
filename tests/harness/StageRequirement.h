#pragma once

#include <optional>
#include <string>
#include <string_view>

namespace ipp::test {

/// What `IPP_REQUIRE_STAGE` does with a unit test.
///
/// **Sources:** docs/entwurf.md, section 5, "Etappe eines Einheitentests".
enum class RequirementVerdict { Run, Skip, Fail };

/// Result of `IPP_REQUIRE_STAGE`: run, skip (with a reason) or fail (with a message).
///
/// **Sources:** docs/entwurf.md, section 5, "Etappe eines Einheitentests" (reason
/// `stage M<n> is later than current stage M<c>`); test README, *The current stage* (a test that needs the current
/// stage fails if it is missing).
struct StageRequirement {
  const RequirementVerdict verdict;
  const std::string message;
};

/// Decides about a unit test of the stage `requiredStageText` (e.g. `M1`) for the content of tests/current-stage.txt
/// (empty: the file is missing).
[[nodiscard]] StageRequirement checkStageRequirement(std::string_view requiredStageText,
                                                     const std::optional<std::string>& currentStageFileContent);

} // namespace ipp::test
