// Tests of reading tests/current-stage.txt (Test-README, "The current stage"; docs/entwurf.md, section 7,
// differences 1 and 2).

#include "CurrentStage.h"
#include "TextFile.h"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>

namespace ipp::test {
namespace {

TEST(CurrentStage, stageOnItsOwnLineIsRead) {
  const auto stage = parseCurrentStage("M0\n");
  ASSERT_TRUE(stage.hasValue()) << stage.error();
  EXPECT_EQ(stage.value().number, 0);
}

TEST(CurrentStage, whitespaceAroundStageIsIgnored) {
  const auto stage = parseCurrentStage(" \t\r\nM3\xE3\x80\x80\n\n");
  ASSERT_TRUE(stage.hasValue()) << stage.error();
  EXPECT_EQ(stage.value().number, 3);
}

TEST(CurrentStage, noBreakSpaceAroundStageIsNotIgnored) {
  EXPECT_FALSE(parseCurrentStage("\xC2\xA0M3\n").hasValue());
}

TEST(CurrentStage, missingFileFails) {
  const auto stage = parseCurrentStage(std::nullopt);
  ASSERT_FALSE(stage.hasValue());
  EXPECT_EQ(stage.error(), "tests/current-stage.txt is missing");
}

TEST(CurrentStage, fileWithoutAStageFails) {
  EXPECT_FALSE(parseCurrentStage("M13\n").hasValue());
  EXPECT_FALSE(parseCurrentStage("").hasValue());
  EXPECT_FALSE(parseCurrentStage("M0\nM1\n").hasValue());
}

TEST(CurrentStage, fileThatIsNotUtf8Fails) {
  EXPECT_FALSE(parseCurrentStage("M0\xFF").hasValue());
}

TEST(TextFile, existingFileIsRead) {
  const std::filesystem::path folder(IPP_TEST_SCRATCH_DIR);
  std::filesystem::create_directories(folder);
  const auto path = folder / "existing-file.txt";
  std::ofstream(path, std::ios::binary) << "M0\r\n";
  EXPECT_EQ(readTextFile(path), std::optional<std::string>("M0\r\n"));
}

TEST(TextFile, missingFileIsEmpty) {
  EXPECT_FALSE(readTextFile(std::filesystem::path(IPP_TEST_SCRATCH_DIR) / "missing-file.txt").has_value());
}

} // namespace
} // namespace ipp::test
