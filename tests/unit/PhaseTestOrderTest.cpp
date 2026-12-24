// Tests der Reihenfolge der Prüfungen eines Phasen-Tests (Entwurf 7, Unterschiede 7 und 9): Grund (e), Kopfkommentar,
// Grund (a), Pflicht zu einer Markierung, Grund (b), Grund (c).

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

// Entwurf 7, Unterschied 9 (g4), wie Java: `Files.readAllLines` wirft bei ungültigem UTF-8 eine
// `MalformedInputException`; der Test schlägt an der Stelle des Kopfkommentars fehl, auch in einer Phase, die wegen der
// Etappe übersprungen würde.
TEST(PhaseTestOrder, javaFileThatIsNotUtf8Fails) {
  const PhaseTestCase testCase{Phase::Analyzer, "valid/x.ipp", "// stage: M5\n\xFF\n"};
  const auto outcome = runPhaseTestCase(testCase, noStageBuilt());
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
  EXPECT_EQ(outcome.message, "valid/x.ipp: the file is not valid UTF-8");
}

// Entwurf 7, Unterschied 9 (g3), wie Java: Mit BOM findet `Stages.ofFile` die Etappenzeile nicht, der Test schlägt
// fehl wie bei jedem ungültigen Kopfkommentar.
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

// Entwurf 7, Unterschied 7, wie Java: `assertInvalid` prüft die Markierungen nach der Etappe (Grund (a)).
TEST(PhaseTestOrder, javaLaterStageSkipsBeforeMissingMarker) {
  const PhaseTestCase testCase{Phase::Lexer, "invalid/lexer/x.ipp", "// stage: M5\nfn f() { }\n", "M0\n"};
  EXPECT_EQ(runPhaseTestCase(testCase, noStageBuilt()).verdict, Verdict::Skipped);
}

// Entwurf 7, Unterschied 9 (g6), wie Java: `assertInvalid` lässt eine Datei unter invalid/ ohne Markierung
// fehlschlagen, bevor eine Phase läuft (vor den Gründen (b) und (c)).
TEST(PhaseTestOrder, javaMissingMarkerFailsBeforeNotBuiltPhase) {
  const PhaseTestCase testCase{Phase::Lexer, "invalid/lexer/x.ipp", std::string(STAGE_M1_FILE), "M1\n"};
  const auto outcome = runPhaseTestCase(testCase, noStageBuilt());
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
  EXPECT_EQ(outcome.message, "invalid/lexer/x.ipp: the file has no // expect-error or // expect-warning marker");
}

// Entwurf 7, Unterschied 9 (g6) und (g7): Anders als in Java gibt es vier Tests je Datei unter invalid/; jeder schlägt
// ohne Markierung fehl, auch der einer anderen Phase als der des Ordners.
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

// Entwurf 7, Unterschied 9 (g7): Grund (b) gilt auch im Test einer Phase hinter der des Ordners.
TEST(PhaseTestOrder, folderPhaseErrorsSkipLaterPhaseTest) {
  const PhaseTestCase testCase{Phase::Parser, "invalid/lexer/x.ipp", std::string(MARKED_M1_FILE), "M1\n"};
  const auto outcome = runPhaseTestCase(testCase, lexerWithError());
  EXPECT_EQ(outcome.verdict, Verdict::Skipped);
  EXPECT_EQ(outcome.message, "phase lexer reports errors, see test lexer:invalid/lexer/x.ipp");
}

// Entwurf 7, Unterschied 9 (g8): Unter valid/ schlägt der Test an der Stelle von Grund (b) fehl, also vor Grund (c).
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

// Entwurf 7, Unterschied 9 (g9): Der falsche Ordner fällt an der Stelle des Kopfkommentars auf, also vor Grund (a).
TEST(PhaseTestOrder, fileDirectlyUnderInvalidFailsEveryPhaseTestBeforeLaterStage) {
  expectWrongFolderFailsEveryPhaseTest("invalid/x.ipp");
}

// Entwurf 7, Unterschied 9 (g9), ebenso für einen Ordner unter invalid/, der keine Phase nennt.
TEST(PhaseTestOrder, fileInUnknownInvalidFolderFailsEveryPhaseTestBeforeLaterStage) {
  expectWrongFolderFailsEveryPhaseTest("invalid/codegen/x.ipp");
}

TEST(PhaseTestOrder, fileOutsideThePhaseFoldersFails) {
  const PhaseTestCase testCase{Phase::Lexer, "run/x.ipp", std::string(STAGE_M1_FILE), "M1\n"};
  EXPECT_EQ(runPhaseTestCase(testCase, noStageBuilt()).verdict, Verdict::Failed);
}

} // namespace
} // namespace ipp::test
