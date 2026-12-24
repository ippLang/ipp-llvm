// Tests der Schreibweise von Etappen (Test-README, "Stages").

#include "Stage.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

TEST(Stage, m0IsStageZero) {
  ASSERT_TRUE(parseStage("M0").has_value());
  EXPECT_EQ(parseStage("M0")->number, 0);
}

TEST(Stage, m12IsTheLastStage) {
  ASSERT_TRUE(parseStage("M12").has_value());
  EXPECT_EQ(parseStage("M12")->number, 12);
}

TEST(Stage, m13IsNotAStage) {
  EXPECT_FALSE(parseStage("M13").has_value());
}

TEST(Stage, lowerCaseLetterIsNotAStage) {
  EXPECT_FALSE(parseStage("m1").has_value());
}

TEST(Stage, leadingZeroIsNotAStage) {
  EXPECT_FALSE(parseStage("M01").has_value());
}

TEST(Stage, spaceAroundStageIsNotAStage) {
  EXPECT_FALSE(parseStage(" M1").has_value());
  EXPECT_FALSE(parseStage("M1 ").has_value());
}

TEST(Stage, missingNumberIsNotAStage) {
  EXPECT_FALSE(parseStage("M").has_value());
}

TEST(Stage, signedNumberIsNotAStage) {
  EXPECT_FALSE(parseStage("M+1").has_value());
  EXPECT_FALSE(parseStage("M-1").has_value());
}

TEST(Stage, numberTooLargeForAnIntegerIsNotAStage) {
  EXPECT_FALSE(parseStage("M99999999999999999999").has_value());
}

TEST(Stage, laterStageReasonNamesBothStages) {
  EXPECT_EQ(laterStageReason(Stage{12}, Stage{1}), "stage M12 is later than current stage M1");
}

} // namespace
} // namespace ipp::test
