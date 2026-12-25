// Tests of the order of the checks of a phase test (docs/entwurf.md, section 7, differences 7 and 9): reason (e),
// header comment, reason (a), required marker, reason (b), reason (c).

#include "PhaseTestCase.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

constexpr std::string_view INVALID_HEADER = "fn f() { }\n";
constexpr std::string_view STAGE_M5_FILE = "// stage: M5\n// expect-error\nfn f() { }\n";
constexpr std::string_view STAGE_M1_FILE = "// stage: M1\nfn f() { }\n";
constexpr std::string_view MARKED_M1_FILE = "// stage: M1\n// expect-error\nfn f() { }\n";

StageChecks noStageBuilt() {
  return fixedStageChecks(notBuiltStage(), notBuiltStage(), notBuiltStage(), notBuiltStage());
}

StageChecks lexerWithError() {
  const Diagnostic error{3, Severity::Error, "unknown character"};
  return fixedStageChecks(builtStage({error}), notBuiltStage(), notBuiltStage(), notBuiltStage());
}

void expectWrongFolderFailsEveryPhaseTest(const std::string& relativePath) {
  const std::string expectedMessage =
      relativePath + ": '" + relativePath + "' is not a .ipp file under valid/ or invalid/<phase>/";
  for(const Phase phase : ALL_PHASES) {
    const PhaseTestCase testCase{phase, relativePath, std::string(STAGE_M5_FILE), "M1\n"};
    const auto outcome = runPhaseTestCase(testCase, noStageBuilt());
    EXPECT_EQ(outcome.verdict, Verdict::Failed) << phaseName(phase);
    EXPECT_EQ(outcome.message, expectedMessage) << phaseName(phase);
  }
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

// docs/entwurf.md, section 7, difference 9 (g4), like Java: `Files.readAllLines` throws a `MalformedInputException` for
// invalid UTF-8; the test fails at the place of the header comment, also in a phase that would be skipped because of
// the stage.
TEST(PhaseTestOrder, javaFileThatIsNotUtf8Fails) {
  const PhaseTestCase testCase{Phase::Analyzer, "valid/x.ipp", "// stage: M5\n\xFF\n"};
  const auto outcome = runPhaseTestCase(testCase, noStageBuilt());
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
  EXPECT_EQ(outcome.message, "valid/x.ipp: the file is not valid UTF-8");
}

// docs/entwurf.md, section 7, difference 9 (g3), like Java: with a BOM `Stages.ofFile` does not find the stage line,
// the test fails as for every invalid header comment.
TEST(PhaseTestOrder, javaFileWithByteOrderMarkFails) {
  const PhaseTestCase testCase{Phase::Lexer, "valid/x.ipp", "\xEF\xBB\xBF// stage: M1\nfn f() { }\n"};
  const auto outcome = runPhaseTestCase(testCase, noStageBuilt());
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
  EXPECT_EQ(outcome.message, "valid/x.ipp: no '// stage: M<n>' line in the header comment");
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

// docs/entwurf.md, section 7, difference 7, like Java: `assertInvalid` checks the markers after the stage (reason (a)).
TEST(PhaseTestOrder, javaLaterStageSkipsBeforeMissingMarker) {
  const PhaseTestCase testCase{Phase::Lexer, "invalid/lexer/x.ipp", "// stage: M5\nfn f() { }\n", "M0\n"};
  EXPECT_EQ(runPhaseTestCase(testCase, noStageBuilt()).verdict, Verdict::Skipped);
}

// docs/entwurf.md, section 7, difference 9 (g6), like Java: `assertInvalid` makes a file under invalid/ without a
// marker fail before a phase runs (before the reasons (b) and (c)).
TEST(PhaseTestOrder, javaMissingMarkerFailsBeforeNotBuiltPhase) {
  const PhaseTestCase testCase{Phase::Lexer, "invalid/lexer/x.ipp", std::string(STAGE_M1_FILE), "M1\n"};
  const auto outcome = runPhaseTestCase(testCase, noStageBuilt());
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
  EXPECT_EQ(outcome.message, "invalid/lexer/x.ipp: the file has no // expect-error or // expect-warning marker");
}

// docs/entwurf.md, section 7, difference 9 (g6) and (g7): unlike in Java there are four tests per file under invalid/;
// without a marker each of them fails, also that of a phase other than the one of the folder.
TEST(PhaseTestOrder, missingMarkerFailsEveryPhaseTest) {
  for(const Phase phase : ALL_PHASES) {
    const PhaseTestCase testCase{phase, "invalid/parser/x.ipp", std::string(STAGE_M1_FILE), "M1\n"};
    const auto outcome = runPhaseTestCase(testCase, lexerWithError());
    EXPECT_EQ(outcome.verdict, Verdict::Failed) << phaseName(phase);
  }
}

TEST(PhaseTestOrder, validFileWithoutMarkerIsNotFailedForIt) {
  const PhaseTestCase testCase{Phase::Lexer, "valid/x.ipp", std::string(STAGE_M1_FILE), "M1\n"};
  EXPECT_EQ(runPhaseTestCase(testCase, noStageBuilt()).verdict, Verdict::Skipped);
}

TEST(PhaseTestOrder, earlierPhaseErrorsSkipBeforeNotBuiltPhase) {
  const PhaseTestCase testCase{Phase::Parser, "invalid/parser/x.ipp", std::string(MARKED_M1_FILE), "M1\n"};
  const auto outcome = runPhaseTestCase(testCase, lexerWithError());
  EXPECT_EQ(outcome.verdict, Verdict::Skipped);
  EXPECT_EQ(outcome.message, "phase lexer reports errors, see test lexer:invalid/parser/x.ipp");
}

// docs/entwurf.md, section 7, difference 9 (g7): reason (b) also applies in the test of a phase after the one of the
// folder.
TEST(PhaseTestOrder, folderPhaseErrorsSkipLaterPhaseTest) {
  const PhaseTestCase testCase{Phase::Parser, "invalid/lexer/x.ipp", std::string(MARKED_M1_FILE), "M1\n"};
  const auto outcome = runPhaseTestCase(testCase, lexerWithError());
  EXPECT_EQ(outcome.verdict, Verdict::Skipped);
  EXPECT_EQ(outcome.message, "phase lexer reports errors, see test lexer:invalid/lexer/x.ipp");
}

// docs/entwurf.md, section 7, difference 9 (g8): under valid/ the test fails at the place of reason (b), so before
// reason (c).
TEST(PhaseTestOrder, earlierPhaseErrorsFailValidFileBeforeNotBuiltPhase) {
  const PhaseTestCase testCase{Phase::Parser, "valid/x.ipp", std::string(STAGE_M1_FILE), "M1\n"};
  EXPECT_EQ(runPhaseTestCase(testCase, lexerWithError()).verdict, Verdict::Failed);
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

// docs/entwurf.md, section 7, difference 9 (g9): the wrong folder is noticed at the place of the header comment, so
// before reason (a).
TEST(PhaseTestOrder, fileDirectlyUnderInvalidFailsEveryPhaseTestBeforeLaterStage) {
  expectWrongFolderFailsEveryPhaseTest("invalid/x.ipp");
}

// docs/entwurf.md, section 7, difference 9 (g9), likewise for a folder under invalid/ that does not name a phase.
TEST(PhaseTestOrder, fileInUnknownInvalidFolderFailsEveryPhaseTestBeforeLaterStage) {
  expectWrongFolderFailsEveryPhaseTest("invalid/codegen/x.ipp");
}

TEST(PhaseTestOrder, fileOutsideThePhaseFoldersFails) {
  const PhaseTestCase testCase{Phase::Lexer, "run/x.ipp", std::string(STAGE_M1_FILE), "M1\n"};
  EXPECT_EQ(runPhaseTestCase(testCase, noStageBuilt()).verdict, Verdict::Failed);
}

} // namespace
} // namespace ipp::test
