// Tests des Laufs der Stufen eines Phasen-Tests: Gründe (b) und (c) und der Vergleich mit den Markierungen
// (Test-README, Tabelle der Ordner, "Markers" und "Reasons for skipping a test"; Entwurf 7, Unterschied 9).

#include "PhaseTestCase.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

// Die Beispiele der Test-README, Abschnitt "Markers", mit einem Kopfkommentar.
constexpr std::string_view MARKED_ERROR_FILE = "// stage: M1\n"
                                               "fn f() {\n"
                                               "// expect-error\n"
                                               "  i32 e = 1 \xE2\x82\xAC 2;\n"
                                               "}\n";
constexpr std::string_view UNMARKED_FILE = "// stage: M1\n"
                                           "fn f() {\n"
                                           "  i32 e = 1 \xE2\x82\xAC 2;\n"
                                           "}\n";
constexpr std::string_view MARKED_WARNING_FILE = "// stage: M1\n"
                                                 "fn f() {\n"
                                                 "// expect-warning\n"
                                                 "  i32 unused = 1;\n"
                                                 "}\n";

Diagnostic errorOnLine(int line) {
  return Diagnostic{line, Severity::Error, "unknown character"};
}

Diagnostic warningOnLine(int line) {
  return Diagnostic{line, Severity::Warning, "unused variable"};
}

PhaseTestOutcome runLexerTest(std::string_view relativePath, std::string_view text, const StageReport& lexer) {
  const PhaseTestCase testCase{Phase::Lexer, std::string(relativePath), std::string(text), "M1\n"};
  return runPhaseTestCase(testCase, fixedStageChecks(lexer, notBuiltStage(), notBuiltStage(), notBuiltStage()));
}

PhaseTestOutcome runAnalyzerTest(std::string_view relativePath, std::string_view text, const StageReport& analyzer) {
  const PhaseTestCase testCase{Phase::Analyzer, std::string(relativePath), std::string(text), "M1\n"};
  return runPhaseTestCase(testCase, fixedStageChecks(builtStage(), builtStage(), builtStage(), analyzer));
}

TEST(PhaseTestStages, readmeErrorOnMarkedLinePasses) {
  const auto outcome = runLexerTest("invalid/lexer/x.ipp", MARKED_ERROR_FILE, builtStage({errorOnLine(4)}));
  EXPECT_EQ(outcome.verdict, Verdict::Passed) << outcome.message;
}

TEST(PhaseTestStages, errorOnUnmarkedLineFails) {
  const auto outcome = runLexerTest("invalid/lexer/x.ipp", MARKED_ERROR_FILE, builtStage({errorOnLine(3)}));
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
}

TEST(PhaseTestStages, missingErrorOnMarkedLineFails) {
  const auto outcome = runLexerTest("invalid/lexer/x.ipp", MARKED_ERROR_FILE, builtStage());
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
}

TEST(PhaseTestStages, severalErrorsOnOneLineCountAsOne) {
  const auto outcome =
      runLexerTest("invalid/lexer/x.ipp", MARKED_ERROR_FILE, builtStage({errorOnLine(4), errorOnLine(4)}));
  EXPECT_EQ(outcome.verdict, Verdict::Passed) << outcome.message;
}

TEST(PhaseTestStages, validFileWithoutErrorsPasses) {
  const auto outcome = runLexerTest("valid/x.ipp", UNMARKED_FILE, builtStage());
  EXPECT_EQ(outcome.verdict, Verdict::Passed) << outcome.message;
}

TEST(PhaseTestStages, validFileWithErrorFails) {
  const auto outcome = runLexerTest("valid/x.ipp", UNMARKED_FILE, builtStage({errorOnLine(3)}));
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
}

TEST(PhaseTestStages, fileOfLaterPhaseFolderMustPassEarlierPhase) {
  const auto outcome = runLexerTest("invalid/parser/x.ipp", MARKED_ERROR_FILE, builtStage({errorOnLine(4)}));
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
}

TEST(PhaseTestStages, fileOfLaterPhaseFolderPassesEarlierPhaseWithoutErrors) {
  const auto outcome = runLexerTest("invalid/parser/x.ipp", MARKED_ERROR_FILE, builtStage());
  EXPECT_EQ(outcome.verdict, Verdict::Passed) << outcome.message;
}

// Entwurf 7, Unterschied 9 (g6): Auch der Lexer-Test einer Datei unter invalid/parser/ ohne Markierung schlägt fehl.
TEST(PhaseTestStages, unmarkedFileOfLaterPhaseFolderFailsEarlierPhase) {
  const auto outcome = runLexerTest("invalid/parser/x.ipp", UNMARKED_FILE, builtStage());
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
}

TEST(PhaseTestStages, earlierPhaseErrorsInValidFileFail) {
  const PhaseTestCase testCase{Phase::Parser, "valid/x.ipp", std::string(UNMARKED_FILE), "M1\n"};
  const auto stageChecks = fixedStageChecks(builtStage({errorOnLine(3)}), builtStage(), builtStage(), builtStage());
  EXPECT_EQ(runPhaseTestCase(testCase, stageChecks).verdict, Verdict::Failed);
}

TEST(PhaseTestStages, earlierPhaseWarningsDoNotSkip) {
  const PhaseTestCase testCase{Phase::Parser, "invalid/parser/x.ipp", std::string(MARKED_ERROR_FILE), "M1\n"};
  const auto stageChecks =
      fixedStageChecks(builtStage({warningOnLine(2)}), builtStage(), builtStage({errorOnLine(4)}), builtStage());
  const auto outcome = runPhaseTestCase(testCase, stageChecks);
  EXPECT_EQ(outcome.verdict, Verdict::Passed) << outcome.message;
}

TEST(PhaseTestStages, notBuiltEarlierPhaseSkipsWithItsName) {
  const PhaseTestCase testCase{Phase::Analyzer, "valid/x.ipp", std::string(UNMARKED_FILE), "M1\n"};
  const auto stageChecks = fixedStageChecks(builtStage(), notBuiltStage(), builtStage(), builtStage());
  const auto outcome = runPhaseTestCase(testCase, stageChecks);
  EXPECT_EQ(outcome.verdict, Verdict::Skipped);
  EXPECT_EQ(outcome.message, "phase preprocessor is not built yet");
}

TEST(PhaseTestStages, warningsAreNotComparedWithoutWarningMarker) {
  const auto outcome =
      runAnalyzerTest("invalid/analyzer/x.ipp", MARKED_ERROR_FILE, builtStage({errorOnLine(4), warningOnLine(2)}));
  EXPECT_EQ(outcome.verdict, Verdict::Passed) << outcome.message;
}

TEST(PhaseTestStages, warningOnMarkedLinePasses) {
  const auto outcome = runAnalyzerTest("invalid/analyzer/x.ipp", MARKED_WARNING_FILE, builtStage({warningOnLine(4)}));
  EXPECT_EQ(outcome.verdict, Verdict::Passed) << outcome.message;
}

TEST(PhaseTestStages, warningOnUnmarkedLineFailsInFileWithWarningMarker) {
  const auto outcome =
      runAnalyzerTest("invalid/analyzer/x.ipp", MARKED_WARNING_FILE, builtStage({warningOnLine(4), warningOnLine(2)}));
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
}

// Entwurf 7, Unterschied 9 (g5), wie Java: `assertValid` prüft nur, dass keine Phase einen Fehler meldet; Warnungen in
// valid/ werden nie verglichen, auch nicht mit `// expect-warning`.
TEST(PhaseTestStages, javaWarningMarkerOfValidFileIsNotCompared) {
  const auto outcome = runAnalyzerTest("valid/x.ipp", MARKED_WARNING_FILE, builtStage());
  EXPECT_EQ(outcome.verdict, Verdict::Passed) << outcome.message;
}

// Entwurf 7, Unterschied 9 (g5): auch eine Warnung auf einer nicht markierten Zeile einer Datei unter valid/ ist
// erlaubt.
TEST(PhaseTestStages, javaWarningInValidFileIsAllowed) {
  const auto outcome = runAnalyzerTest("valid/x.ipp", UNMARKED_FILE, builtStage({warningOnLine(3)}));
  EXPECT_EQ(outcome.verdict, Verdict::Passed) << outcome.message;
}

TEST(PhaseTestStages, warningMarkerIsNotComparedInEarlierPhaseTest) {
  const auto outcome = runLexerTest("invalid/analyzer/x.ipp", MARKED_WARNING_FILE, builtStage());
  EXPECT_EQ(outcome.verdict, Verdict::Passed) << outcome.message;
}

// Wie Java: `assertInvalid` nimmt eine Datei unter invalid/ mit nur einer Warnungs-Markierung an; sie darf keinen
// Fehler melden.
TEST(PhaseTestStages, javaInvalidFileWithOnlyWarningMarkerMustReportNoError) {
  const auto outcome =
      runAnalyzerTest("invalid/analyzer/x.ipp", MARKED_WARNING_FILE, builtStage({warningOnLine(4), errorOnLine(4)}));
  EXPECT_EQ(outcome.verdict, Verdict::Failed);
}

} // namespace
} // namespace ipp::test
