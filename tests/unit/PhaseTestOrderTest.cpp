// Tests of the order of the checks of a phase test (docs/entwurf.md, section 7, difference 7): reason (e), header
// comment, reason (a), reason (b), reason (c).

#include "PhaseTestCase.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

constexpr std::string_view INVALID_HEADER = "fn f() { }\n";
constexpr std::string_view STAGE_M5_FILE = "// stage: M5\nfn f() { }\n";
constexpr std::string_view STAGE_M1_FILE = "// stage: M1\nfn f() { }\n";

StageChecks noStageBuilt() {
  return fixedStageChecks(notBuiltStage(), notBuiltStage(), notBuiltStage(), notBuiltStage());
}

StageChecks lexerWithError() {
  const Diagnostic error{2, Severity::Error, "unknown character"};
  return fixedStageChecks(builtStage({error}), notBuiltStage(), notBuiltStage(), notBuiltStage());
}

TEST(PhaseTestOrder, knownDeviationSkipsFileWithInvalidHeader) {
  const PhaseTestCase testCase{Phase::Lexer, "valid/x.ipp", std::string(INVALID_HEADER), "M0\n",
                               "lexer:valid/x.ipp\tstage line missing\tArbeitsplan 2.5, Nr. 1\n"};
  const auto outcome = runPhaseTestCase(testCase, noStageBuilt());
  EXPECT_EQ(outcome.verdict, Verdict::Skipped);
  EXPECT_EQ(outcome.message, "known deviation: stage line missing");
}

TEST(PhaseTestOrder, knownDeviationOfAnotherPhaseDoesNotSkip) {
  const PhaseTestCase testCase{Phase::Parser, "valid/x.ipp", std::string(INVALID_HEADER), "M0\n",
                               "lexer:valid/x.ipp\tstage line missing\tArbeitsplan 2.5, Nr. 1\n"};
  EXPECT_EQ(runPhaseTestCase(testCase, noStageBuilt()).verdict, Verdict::Failed);
}

TEST(PhaseTestOrder, knownDeviationNeedsNoCurrentStage) {
  const PhaseTestCase testCase{Phase::Lexer, "valid/x.ipp", std::string(STAGE_M1_FILE), std::nullopt,
                               "lexer:valid/x.ipp\treason\tArbeitsplan 2.5, Nr. 1\n"};
  EXPECT_EQ(runPhaseTestCase(testCase, noStageBuilt()).verdict, Verdict::Skipped);
}

TEST(PhaseTestOrder, invalidHeaderFailsAlthoughStageWouldSkip) {
  const PhaseTestCase testCase{Phase::Analyzer, "valid/x.ipp", std::string(INVALID_HEADER)};
  const auto outcome = runPhaseTestCase(testCase, noStageBuilt());
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
  EXPECT_EQ(outcome.message, "valid/x.ipp: no '// stage: M<n>' line in the header comment");
}

TEST(PhaseTestOrder, fileThatIsNotUtf8Fails) {
  const PhaseTestCase testCase{Phase::Lexer, "valid/x.ipp", "// stage: M1\n\xFF\n"};
  EXPECT_EQ(runPhaseTestCase(testCase, noStageBuilt()).verdict, Verdict::Failed);
}

TEST(PhaseTestOrder, laterStageSkipsBeforeEarlierPhaseErrors) {
  const PhaseTestCase testCase{Phase::Parser, "invalid/parser/x.ipp", std::string(STAGE_M5_FILE), "M1\n"};
  const auto outcome = runPhaseTestCase(testCase, lexerWithError());
  EXPECT_EQ(outcome.verdict, Verdict::Skipped);
  EXPECT_EQ(outcome.message, "stage M5 is later than current stage M1");
}

TEST(PhaseTestOrder, missingCurrentStageFailsWhenItIsNeeded) {
  const PhaseTestCase testCase{Phase::Lexer, "valid/x.ipp", std::string(STAGE_M1_FILE), std::nullopt};
  const auto outcome = runPhaseTestCase(testCase, noStageBuilt());
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
  EXPECT_EQ(outcome.message, "tests/current-stage.txt is missing");
}

TEST(PhaseTestOrder, earlierPhaseErrorsSkipBeforeNotBuiltPhase) {
  const PhaseTestCase testCase{Phase::Parser, "invalid/parser/x.ipp", std::string(STAGE_M1_FILE), "M1\n"};
  const auto outcome = runPhaseTestCase(testCase, lexerWithError());
  EXPECT_EQ(outcome.verdict, Verdict::Skipped);
  EXPECT_EQ(outcome.message, "phase lexer reports errors, see test lexer:invalid/parser/x.ipp");
}

TEST(PhaseTestOrder, notBuiltPhaseIsSkipped) {
  const PhaseTestCase testCase{Phase::Parser, "valid/x.ipp", std::string(STAGE_M1_FILE), "M1\n"};
  const auto stageChecks = fixedStageChecks(builtStage(), builtStage(), notBuiltStage(), notBuiltStage());
  const auto outcome = runPhaseTestCase(testCase, stageChecks);
  EXPECT_EQ(outcome.verdict, Verdict::Skipped);
  EXPECT_EQ(outcome.message, "phase parser is not built yet");
}

TEST(PhaseTestOrder, everyPhaseTestIsSkippedInM0WithTheStageReason) {
  for(const Phase phase : ALL_PHASES) {
    const PhaseTestCase testCase{phase, "invalid/lexer/x.ipp", std::string(STAGE_M1_FILE)};
    const auto outcome = runPhaseTestCase(testCase, createStageChecks());
    EXPECT_EQ(outcome.verdict, Verdict::Skipped) << phaseName(phase);
    EXPECT_EQ(outcome.message, "stage M1 is later than current stage M0") << phaseName(phase);
  }
}

TEST(PhaseTestOrder, fileOutsideThePhaseFoldersFails) {
  const PhaseTestCase testCase{Phase::Lexer, "run/x.ipp", std::string(STAGE_M1_FILE), "M1\n"};
  EXPECT_EQ(runPhaseTestCase(testCase, noStageBuilt()).verdict, Verdict::Failed);
}

} // namespace
} // namespace ipp::test
