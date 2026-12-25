// Tests of the DiagnosticReporter (docs/entwurf.md, section 9: errors in the i++ program are collected, not thrown;
// messages carry the prefix of their stage).

#include "RequireStage.h"

#include "diagnostics/DiagnosticReporter.h"

#include <gtest/gtest.h>

namespace ipp::diagnostics {
namespace {

TEST(DiagnosticReporter, errorKeepsFileLineAndPrefixedMessage) {
  IPP_REQUIRE_STAGE(M1);
  DiagnosticReporter reporter;
  reporter.reportError(MessageOrigin::Lexer, "a.ipp", 3, "bad character");
  ASSERT_EQ(reporter.diagnostics().size(), 1U);
  const Diagnostic& diagnostic = reporter.diagnostics().front();
  EXPECT_EQ(diagnostic.file, "a.ipp");
  EXPECT_EQ(diagnostic.line, 3);
  EXPECT_EQ(diagnostic.severity, Severity::Error);
  EXPECT_EQ(diagnostic.message, "[Lexer] : bad character");
}

TEST(DiagnosticReporter, warningIsRecordedAsWarning) {
  IPP_REQUIRE_STAGE(M1);
  DiagnosticReporter reporter;
  reporter.reportWarning(MessageOrigin::Analyzer, "b.ipp", 7, "unused label");
  ASSERT_EQ(reporter.diagnostics().size(), 1U);
  EXPECT_EQ(reporter.diagnostics().front().severity, Severity::Warning);
}

TEST(DiagnosticReporter, warningMessageHasThePrefixOfItsOrigin) {
  IPP_REQUIRE_STAGE(M1);
  DiagnosticReporter reporter;
  reporter.reportWarning(MessageOrigin::Analyzer, "b.ipp", 7, "unused label");
  ASSERT_EQ(reporter.diagnostics().size(), 1U);
  EXPECT_EQ(reporter.diagnostics().front().message, "[Analyzer] : unused label");
}

TEST(DiagnosticReporter, warningKeepsFileAndLine) {
  IPP_REQUIRE_STAGE(M1);
  DiagnosticReporter reporter;
  reporter.reportWarning(MessageOrigin::Analyzer, "b.ipp", 7, "unused label");
  ASSERT_EQ(reporter.diagnostics().size(), 1U);
  EXPECT_EQ(reporter.diagnostics().front().file, "b.ipp");
  EXPECT_EQ(reporter.diagnostics().front().line, 7);
}

TEST(DiagnosticReporter, newReporterHasNoErrors) {
  IPP_REQUIRE_STAGE(M1);
  const DiagnosticReporter reporter;
  EXPECT_FALSE(reporter.hasErrors());
}

TEST(DiagnosticReporter, newReporterHasNoDiagnostics) {
  IPP_REQUIRE_STAGE(M1);
  const DiagnosticReporter reporter;
  EXPECT_TRUE(reporter.diagnostics().empty());
}

TEST(DiagnosticReporter, warningAloneIsNoError) {
  IPP_REQUIRE_STAGE(M1);
  DiagnosticReporter reporter;
  reporter.reportWarning(MessageOrigin::Analyzer, "b.ipp", 1, "unused label");
  EXPECT_FALSE(reporter.hasErrors());
}

TEST(DiagnosticReporter, oneErrorMakesHasErrorsTrue) {
  IPP_REQUIRE_STAGE(M1);
  DiagnosticReporter reporter;
  reporter.reportWarning(MessageOrigin::Analyzer, "b.ipp", 1, "unused label");
  reporter.reportError(MessageOrigin::Parser, "b.ipp", 2, "missing ;");
  EXPECT_TRUE(reporter.hasErrors());
}

TEST(DiagnosticReporter, hasErrorsStaysTrueWhenAWarningFollowsAnError) {
  IPP_REQUIRE_STAGE(M1);
  DiagnosticReporter reporter;
  reporter.reportError(MessageOrigin::Parser, "b.ipp", 2, "missing ;");
  reporter.reportWarning(MessageOrigin::Analyzer, "b.ipp", 3, "unused label");
  EXPECT_TRUE(reporter.hasErrors());
}

TEST(DiagnosticReporter, diagnosticsKeepTheOrderOfReporting) {
  IPP_REQUIRE_STAGE(M1);
  DiagnosticReporter reporter;
  reporter.reportError(MessageOrigin::Lexer, "c.ipp", 9, "first");
  reporter.reportError(MessageOrigin::Lexer, "c.ipp", 2, "second");
  ASSERT_EQ(reporter.diagnostics().size(), 2U);
  EXPECT_EQ(reporter.diagnostics()[0].line, 9);
  EXPECT_EQ(reporter.diagnostics()[1].line, 2);
}

} // namespace
} // namespace ipp::diagnostics
