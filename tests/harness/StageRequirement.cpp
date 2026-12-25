#include "StageRequirement.h"

#include "CurrentStage.h"
#include "Stage.h"

namespace ipp::test {

StageRequirement checkStageRequirement(std::string_view requiredStageText,
                                       const std::optional<std::string>& currentStageFileContent) {
  const auto requiredStage = parseStage(requiredStageText);
  if(!requiredStage) {
    return StageRequirement{RequirementVerdict::Fail,
                            "IPP_REQUIRE_STAGE: '" + std::string(requiredStageText) + "' is not a stage (M0 to M12)"};
  }
  const auto currentStage = parseCurrentStage(currentStageFileContent);
  if(!currentStage.hasValue()) {
    return StageRequirement{RequirementVerdict::Fail, "IPP_REQUIRE_STAGE: " + currentStage.error()};
  }
  if(*requiredStage > currentStage.value()) {
    return StageRequirement{RequirementVerdict::Skip, laterStageReason(*requiredStage, currentStage.value())};
  }
  return StageRequirement{RequirementVerdict::Run, ""};
}

} // namespace ipp::test
