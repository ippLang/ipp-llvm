// Tests of the exit codes of the test programs (docs/entwurf.md, section 7: a skipped test ends with 77).

#include "ExitCode.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

TEST(ExitCode, skippedTestExitsWith77) {
  EXPECT_EQ(exitCodeFor(Verdict::Skipped), 77);
}

TEST(ExitCode, passedTestExitsWith0) {
  EXPECT_EQ(exitCodeFor(Verdict::Passed), 0);
}

TEST(ExitCode, failedTestExitsWithNeither0Nor77) {
  EXPECT_NE(exitCodeFor(Verdict::Failed), 0);
  EXPECT_NE(exitCodeFor(Verdict::Failed), 77);
}

TEST(StageChecks, noStageIsBuiltInM0) {
  const auto stageChecks = createStageChecks();
  const SourceFile file{"valid/x.ipp", "// stage: M1\n"};
  for(const Phase phase : ALL_PHASES) {
    EXPECT_EQ(stageCheckFor(stageChecks, phase).check(file).status, StageStatus::NotBuilt) << phaseName(phase);
  }
}

} // namespace
} // namespace ipp::test
