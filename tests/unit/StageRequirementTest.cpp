// Tests von IPP_REQUIRE_STAGE (Entwurf 5, "Etappe eines Einheitentests").

#include "StageRequirement.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

// Das Beispiel aus Entwurf 5: Ein Test der Etappe M1 wird in M0 übersprungen.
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

// Mit der Etappe M0 läuft der Test in jeder Etappe, der Rumpf wird erreicht.
TEST(StageRequirement, macroWithStageM0RunsTheTest) {
  IPP_REQUIRE_STAGE(M0);
  SUCCEED();
}

// Gegenfall: Mit der Etappe M12 wird der Test bis M12 übersprungen (Grund (a)); CTest zählt ihn als übersprungen.
TEST(StageRequirement, macroWithStageM12SkipsTheTestBeforeM12) {
  IPP_REQUIRE_STAGE(M12);
  SUCCEED();
}

} // namespace
} // namespace ipp::test
