// Tests of the stage of a .ipp file (Test-README, "The stage of a .ipp file"); the files are the examples of the
// Test-README.

#include "HeaderComment.h"
#include "TextLines.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

Expected<Stage> stageOfText(std::string_view text) {
  return stageOfFile(splitLines(text));
}

TEST(HeaderComment, readmeValidHeaderHasStageM4) {
  const auto stage = stageOfText("// Feature: casts (spec 4.1)\n// stage: M4\n\nfn f() { }\n");
  ASSERT_TRUE(stage.hasValue()) << stage.error();
  EXPECT_EQ(stage.value().number, 4);
}

TEST(HeaderComment, readmeHeaderWithoutStageLineFails) {
  const auto stage = stageOfText("// Feature: casts (spec 4.1)\n\nfn f() { }\n");
  ASSERT_FALSE(stage.hasValue());
  EXPECT_EQ(stage.error(), "no '// stage: M<n>' line in the header comment");
}

TEST(HeaderComment, readmeStageLineBelowCodeFails) {
  EXPECT_FALSE(stageOfText("fn f() { }\n// stage: M4\n").hasValue());
}

TEST(HeaderComment, readmeTwoStageLinesFail) {
  const auto stage = stageOfText("// stage: M4\n// stage: M5\n");
  ASSERT_FALSE(stage.hasValue());
  EXPECT_EQ(stage.error(), "more than one '// stage:' line in the header comment");
}

TEST(HeaderComment, stageLineAfterEmptyAndWhitespaceLinesIsInHeader) {
  const auto stage = stageOfText("// a comment\n\n   \n\t// stage: M2 \nfn f() { }\n");
  ASSERT_TRUE(stage.hasValue()) << stage.error();
  EXPECT_EQ(stage.value().number, 2);
}

TEST(HeaderComment, secondStageLineBelowCodeIsNotCounted) {
  const auto stage = stageOfText("// stage: M4\nfn f() { }\n// stage: M5\n");
  ASSERT_TRUE(stage.hasValue()) << stage.error();
  EXPECT_EQ(stage.value().number, 4);
}

TEST(HeaderComment, twoSpacesAfterColonFail) {
  EXPECT_FALSE(stageOfText("// stage:  M4\n").hasValue());
}

TEST(HeaderComment, noSpaceAfterColonIsNoStageLine) {
  const auto stage = stageOfText("// stage:M4\n");
  ASSERT_FALSE(stage.hasValue());
  EXPECT_EQ(stage.error(), "no '// stage: M<n>' line in the header comment");
}

TEST(HeaderComment, restThatIsNotAStageFails) {
  EXPECT_FALSE(stageOfText("// stage: M13\n").hasValue());
  EXPECT_FALSE(stageOfText("// stage: M4 (functions)\n").hasValue());
}

TEST(HeaderComment, noBreakSpaceBeforeStageLineEndsHeader) {
  EXPECT_FALSE(stageOfText("\xC2\xA0// stage: M4\n").hasValue());
}

} // namespace
} // namespace ipp::test
