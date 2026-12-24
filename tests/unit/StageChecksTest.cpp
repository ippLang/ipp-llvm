// Tests der Prüf-Schnittstellen der Stufen in diesem Build (Arbeitsplan, Aufgabe M0.2, Nr. 3: in M0 ist keine Stufe
// gebaut).

#include "StageChecks.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

TEST(StageChecks, noStageIsBuiltInM0) {
  const auto stageChecks = createStageChecks();
  const SourceFile file{"valid/x.ipp", "// stage: M1\n"};
  for(const Phase phase : ALL_PHASES) {
    EXPECT_EQ(stageCheckFor(stageChecks, phase).check(file).status, StageStatus::NotBuilt) << phaseName(phase);
  }
}

} // namespace
} // namespace ipp::test
