// Tests of the check interface of the lexer (docs/entwurf.md, section 7): it lets the lexer of the compiler read the
// file and passes on the diagnostics that the phase tests compare with the markers.

#include "LexerStageCheck.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

TEST(LexerStageCheck, fileWithoutAnErrorHasNoDiagnostics) {
  IPP_REQUIRE_STAGE(M1);
  const LexerStageCheck lexerStage;
  EXPECT_TRUE(lexerStage.check(SourceFile{"valid/x.ipp", "// stage: M1\ni32 a = 1;\n"}).diagnostics.empty());
}

TEST(LexerStageCheck, everyErrorOfTheLexerIsPassedOnWithItsLine) {
  IPP_REQUIRE_STAGE(M1);
  const LexerStageCheck lexerStage;
  const auto report = lexerStage.check(SourceFile{"invalid/lexer/x.ipp", "#foo\na\n`\n"});
  ASSERT_EQ(report.diagnostics.size(), 2U);
  EXPECT_EQ(report.diagnostics[0].line, 1);
  EXPECT_EQ(report.diagnostics[0].severity, Severity::Error);
  EXPECT_EQ(report.diagnostics[0].message, "[Lexer] : #foo is not the name of a directive");
  EXPECT_EQ(report.diagnostics[1].line, 3);
}

} // namespace
} // namespace ipp::test
