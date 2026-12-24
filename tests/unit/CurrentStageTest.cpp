// Tests des Lesens von tests/current-stage.txt (Test-README, "The current stage"; Entwurf 7, Unterschiede 1 und 2).

#include "CurrentStage.h"

#include <gtest/gtest.h>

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

} // namespace
} // namespace ipp::test
