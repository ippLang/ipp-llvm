// Tests of the check interfaces of the compiler stages in this build (work plan, stage M1, item 4: the lexer is built,
// the other three compiler stages are not).

#include "StageChecks.h"

#include "RequireStage.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

StageStatus statusOf(Phase phase) {
  const auto stageChecks = createStageChecks();
  return stageCheckFor(stageChecks, phase).check(SourceFile{"valid/x.ipp", "// stage: M1\n"}).status;
}

TEST(StageChecks, lexerIsBuilt) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(statusOf(Phase::Lexer), StageStatus::Built);
}

TEST(StageChecks, preprocessorParserAndAnalyzerAreNotBuilt) {
  IPP_REQUIRE_STAGE(M1);
  for(const Phase phase : {Phase::Preprocessor, Phase::Parser, Phase::Analyzer}) {
    EXPECT_EQ(statusOf(phase), StageStatus::NotBuilt) << phaseName(phase);
  }
}

} // namespace
} // namespace ipp::test
