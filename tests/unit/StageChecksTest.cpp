// Tests of the check interfaces of the compiler stages in this build (work plan, task M0.2, item 3: no compiler stage
// is built in M0).

#include "StageChecks.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

TEST(StageChecks, noStageIsBuiltInM0) {
  const auto stageChecks = createStageChecks();
  const SourceFile file{"valid/x.ipp", "// stage: M1\n"};
  for(const Phase phase : ALL_PHASES) {
    EXPECT_EQ(stageCheckFor(stageChecks, phase).check(file).status, StageStatus::NotBuilt) << phaseName(phase);
  }
}

} // namespace
} // namespace ipp::test
