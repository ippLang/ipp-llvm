#pragma once

#include "StageRequirement.h"
#include "TextFile.h"

#include <gtest/gtest.h>

// IPP_REQUIRE_STAGE(M<n>); als erste Anweisung eines GoogleTest-Tests gibt dem Test die Etappe M<n>: Er wird mit dem
// Grund "stage M<n> is later than current stage M<c>" übersprungen, solange M<n> später ist als die aktuelle Etappe in
// tests/current-stage.txt (Entwurf 5, "Etappe eines Einheitentests"). Ein Makro ist nötig, weil GTEST_SKIP aus dem
// Rumpf des Tests selbst zurückkehren muss. IPP_CURRENT_STAGE_FILE setzt tests/CMakeLists.txt.
#define IPP_REQUIRE_STAGE(stage)                                                                                       \
  do {                                                                                                                 \
    const auto ippStageRequirement =                                                                                   \
        ::ipp::test::checkStageRequirement(#stage, ::ipp::test::readTextFile(IPP_CURRENT_STAGE_FILE));                 \
    if(ippStageRequirement.verdict == ::ipp::test::RequirementVerdict::Fail) {                                         \
      GTEST_FAIL() << ippStageRequirement.message;                                                                     \
    }                                                                                                                  \
    if(ippStageRequirement.verdict == ::ipp::test::RequirementVerdict::Skip) {                                         \
      GTEST_SKIP() << ippStageRequirement.message;                                                                     \
    }                                                                                                                  \
  } while(false)
