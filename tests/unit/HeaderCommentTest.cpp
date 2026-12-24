// Tests der Etappe einer .ipp-Datei (Test-README, "The stage of a .ipp file"); die Dateien sind die Beispiele der
// Test-README. Wo die Test-README offen ist, gilt das Verhalten von `Stages.ofFile` in Java (Entwurf 7,
// Unterschied 9).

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

// Entwurf 7, Unterschied 9 (g1), wie Java: `Stages.ofFile` strippt jede Zeile vor `isEmpty()`, also beendet eine Zeile
// nur aus Leerraum den Kopfkommentar nicht.
TEST(HeaderComment, javaWhitespaceOnlyLineDoesNotEndHeader) {
  const auto stage = stageOfText("// a comment\n   \n\t\n\xE3\x80\x80\n// stage: M2\nfn f() { }\n");
  ASSERT_TRUE(stage.hasValue()) << stage.error();
  EXPECT_EQ(stage.value().number, 2);
}

// Gegenfall zur Leerraum-Zeile: U+00A0 ist kein Leerraum (Entwurf 7, Unterschied 2), die Zeile beendet den Kopf.
TEST(HeaderComment, noBreakSpaceOnlyLineEndsHeader) {
  EXPECT_FALSE(stageOfText("// a comment\n\xC2\xA0\n// stage: M2\n").hasValue());
}

// Entwurf 7, Unterschied 9 (g2), wie Java: `Stages.ofFile` nimmt den Rest der gestrippten Zeile, also wird Leerraum
// hinter der Etappe entfernt.
TEST(HeaderComment, javaWhitespaceAfterStageIsRemoved) {
  const auto stage = stageOfText("// stage: M4 \t\xE2\x80\x80\n");
  ASSERT_TRUE(stage.hasValue()) << stage.error();
  EXPECT_EQ(stage.value().number, 4);
}

// Gegenfall: U+00A0 hinter der Etappe ist kein Leerraum und bleibt Teil des Rests, der dann keine Etappe ist.
TEST(HeaderComment, noBreakSpaceAfterStageFails) {
  EXPECT_FALSE(stageOfText("// stage: M4\xC2\xA0\n").hasValue());
}

// Entwurf 7, Unterschied 9 (g3), wie Java: `Files.readAllLines` lässt ein BOM als U+FEFF am Anfang der ersten Zeile
// stehen; `strip()` entfernt es nicht, also endet der Kopfkommentar in Zeile 1 und die Etappenzeile fehlt.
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
