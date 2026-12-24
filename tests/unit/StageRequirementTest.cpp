// Tests of IPP_REQUIRE_STAGE (docs/entwurf.md, section 5, "Etappe eines Einheitentests").

#include "StageRequirement.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

// The example of docs/entwurf.md, section 5: a test of stage M1 is skipped in M0.
TEST(StageRequirement, laterRequiredStageIsSkipped) {
  const auto requirement = checkStageRequirement("M1", "M0\n");
  EXPECT_EQ(requirement.verdict, RequirementVerdict::Skip);
  EXPECT_EQ(requirement.message, "stage M1 is later than current stage M0");
}

TEST(StageRequirement, requiredStageEqualToCurrentRuns) {
  EXPECT_EQ(checkStageRequirement("M1", "M1\n").verdict, RequirementVerdict::Run);
}

TEST(StageRequirement, earlierRequiredStageRuns) {
  EXPECT_EQ(checkStageRequirement("M1", "M12\n").verdict, RequirementVerdict::Run);
}

TEST(StageRequirement, requiredTextThatIsNotAStageFails) {
  EXPECT_EQ(checkStageRequirement("M13", "M0\n").verdict, RequirementVerdict::Fail);
}

TEST(StageRequirement, missingCurrentStageFails) {
  EXPECT_EQ(checkStageRequirement("M0", std::nullopt).verdict, RequirementVerdict::Fail);
}

// The macro with the stage M0 runs in every stage, so the test body is reached.
TEST(StageRequirement, macroWithStageM0RunsTheTest) {
  IPP_REQUIRE_STAGE(M0);
  SUCCEED();
}

} // namespace
} // namespace ipp::test
