// Tests of reason (a) (Test-README, "Which phase tests run" and "Reasons for skipping a test"); the cases are the
// examples and counterexamples of the Test-README.

#include "PhaseStageRule.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

constexpr Stage M0{0};
constexpr Stage M1{1};
constexpr Stage M2{2};
constexpr Stage M3{3};
constexpr Stage M5{5};
constexpr Stage M12{12};

TEST(PhaseStageRule, readmeLexerRunsInM1ForFileOfStageM12) {
  EXPECT_EQ(phaseStageSkipReason(Phase::Lexer, M12, M1), std::nullopt);
}

TEST(PhaseStageRule, readmeLaterPhasesAreSkippedInM1ForFileOfStageM12) {
  const std::string reason = "stage M12 is later than current stage M1";
  EXPECT_EQ(phaseStageSkipReason(Phase::Preprocessor, M12, M1), reason);
  EXPECT_EQ(phaseStageSkipReason(Phase::Parser, M12, M1), reason);
  EXPECT_EQ(phaseStageSkipReason(Phase::Analyzer, M12, M1), reason);
}

TEST(PhaseStageRule, readmePreprocessorRunsInM2ForFileOfStageM12) {
  EXPECT_EQ(phaseStageSkipReason(Phase::Preprocessor, M12, M2), std::nullopt);
}

TEST(PhaseStageRule, everyPhaseIsSkippedInM0) {
  for(const Phase phase : ALL_PHASES) {
    EXPECT_EQ(phaseStageSkipReason(phase, M1, M0), "stage M1 is later than current stage M0") << phaseName(phase);
  }
}

TEST(PhaseStageRule, readmeParserIsSkippedInM3ForFileOfStageM5) {
  EXPECT_EQ(phaseStageSkipReason(Phase::Parser, M5, M3), "stage M5 is later than current stage M3");
}

TEST(PhaseStageRule, readmeParserIsNotSkippedInM5ForFileOfStageM5) {
  EXPECT_EQ(phaseStageSkipReason(Phase::Parser, M5, M5), std::nullopt);
}

TEST(PhaseStageRule, analyzerRunsForFileOfEarlierStage) {
  EXPECT_EQ(phaseStageSkipReason(Phase::Analyzer, M3, M12), std::nullopt);
}

} // namespace
} // namespace ipp::test
