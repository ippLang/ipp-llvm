// Tests of the folders valid/ and invalid/<phase>/ (test README, table of the folders) and of the test names
// (docs/entwurf.md, section 7).

#include "TestFolder.h"
#include "PhaseTest.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

TEST(TestFolder, validFileHasNoInvalidPhase) {
  const auto folder = testFolderOf("valid/arrays.ipp");
  ASSERT_TRUE(folder.hasValue()) << folder.error();
  EXPECT_FALSE(folder.value().invalidPhase.has_value());
}

// docs/entwurf.md, section 7, difference 9 (g9): a subfolder of valid/ counts as valid/ itself.
TEST(TestFolder, fileInSubfolderOfValidIsAccepted) {
  const auto folder = testFolderOf("valid/more/x.ipp");
  ASSERT_TRUE(folder.hasValue()) << folder.error();
  EXPECT_FALSE(folder.value().invalidPhase.has_value());
}

TEST(TestFolder, invalidFileHasThePhaseOfItsFolder) {
  const auto folder = testFolderOf("invalid/preprocessor/unclosed_ifdef.ipp");
  ASSERT_TRUE(folder.hasValue()) << folder.error();
  EXPECT_EQ(folder.value().invalidPhase, Phase::Preprocessor);
}

TEST(TestFolder, unknownPhaseFolderIsNoTestFile) {
  EXPECT_FALSE(testFolderOf("invalid/codegen/x.ipp").hasValue());
}

TEST(TestFolder, fileDirectlyUnderInvalidIsNoTestFile) {
  EXPECT_FALSE(testFolderOf("invalid/x.ipp").hasValue());
}

TEST(TestFolder, fileInSubfolderOfInvalidPhaseHasThatPhase) {
  const auto folder = testFolderOf("invalid/lexer/more/x.ipp");
  ASSERT_TRUE(folder.hasValue()) << folder.error();
  EXPECT_EQ(folder.value().invalidPhase, Phase::Lexer);
}

TEST(TestFolder, fileUnderRunIsNoPhaseTestFile) {
  EXPECT_FALSE(testFolderOf("run/defer.ipp").hasValue());
}

TEST(TestFolder, fileWithOtherExtensionIsNoTestFile) {
  EXPECT_FALSE(testFolderOf("valid/README.md").hasValue());
}

TEST(PhaseTestName, nameIsPhaseColonRelativePath) {
  EXPECT_EQ(phaseTestName(Phase::Lexer, "valid/arrays.ipp"), "lexer:valid/arrays.ipp");
  EXPECT_EQ(phaseTestName(Phase::Preprocessor, "invalid/parser/x.ipp"), "preprocessor:invalid/parser/x.ipp");
}

TEST(Phase, phasesRunInTheOrderOfTheReadme) {
  EXPECT_EQ(ALL_PHASES, (std::array<Phase, 4>{Phase::Lexer, Phase::Preprocessor, Phase::Parser, Phase::Analyzer}));
}

TEST(Phase, lowerCaseNameIsAPhase) {
  EXPECT_EQ(parsePhase("analyzer"), Phase::Analyzer);
}

TEST(Phase, capitalizedNameIsNoPhase) {
  EXPECT_FALSE(parsePhase("Lexer").has_value());
}

} // namespace
} // namespace ipp::test
