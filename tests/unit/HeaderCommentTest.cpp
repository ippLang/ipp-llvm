// Tests of the stage of a .ipp file (test README, "The stage of a .ipp file"); the files are the examples of the test
// README. Where the test README leaves something open, the behavior of `Stages.ofFile` in Java applies
// (docs/entwurf.md, section 7, difference 9).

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

// docs/entwurf.md, section 7, difference 9 (g1), like Java: `Stages.ofFile` strips every line before `isEmpty()`, so a
// line of whitespace only does not end the header comment.
TEST(HeaderComment, javaWhitespaceOnlyLineDoesNotEndHeader) {
  const auto stage = stageOfText("// a comment\n   \n\t\n\xE3\x80\x80\n// stage: M2\nfn f() { }\n");
  ASSERT_TRUE(stage.hasValue()) << stage.error();
  EXPECT_EQ(stage.value().number, 2);
}

// Opposite case to the whitespace line: U+00A0 is not whitespace (docs/entwurf.md, section 7, difference 2), the line
// ends the header.
TEST(HeaderComment, noBreakSpaceOnlyLineEndsHeader) {
  EXPECT_FALSE(stageOfText("// a comment\n\xC2\xA0\n// stage: M2\n").hasValue());
}

// docs/entwurf.md, section 7, difference 9 (g2), like Java: `Stages.ofFile` takes the rest of the stripped line, so
// whitespace after the stage is removed.
TEST(HeaderComment, javaWhitespaceAfterStageIsRemoved) {
  const auto stage = stageOfText("// stage: M4 \t\xE2\x80\x80\n");
  ASSERT_TRUE(stage.hasValue()) << stage.error();
  EXPECT_EQ(stage.value().number, 4);
}

// Opposite case: U+00A0 after the stage is not whitespace and stays part of the rest, which then is not a stage.
TEST(HeaderComment, noBreakSpaceAfterStageFails) {
  EXPECT_FALSE(stageOfText("// stage: M4\xC2\xA0\n").hasValue());
}

// docs/entwurf.md, section 7, difference 9 (g3), like Java: `Files.readAllLines` leaves a BOM as U+FEFF at the start of
// the first line; `strip()` does not remove it, so the header comment ends in line 1 and the stage line is missing.
TEST(HeaderComment, javaByteOrderMarkHidesStageLine) {
  const auto stage = stageOfText("\xEF\xBB\xBF// stage: M1\nfn f() { }\n");
  ASSERT_FALSE(stage.hasValue());
  EXPECT_EQ(stage.error(), "no '// stage: M<n>' line in the header comment");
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
