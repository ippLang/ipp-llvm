#pragma once

#include "StageRequirement.h"
#include "TextFile.h"

#include <gtest/gtest.h>

// IPP_REQUIRE_STAGE(M<n>); as the first statement of a GoogleTest test gives the test the stage M<n>: it is skipped
// with the reason "stage M<n> is later than current stage M<c>" as long as M<n> is later than the current stage in
// tests/current-stage.txt (docs/entwurf.md, section 5, "Etappe eines Einheitentests"). A macro is necessary because
// GTEST_SKIP has to return from the body of the test itself. tests/CMakeLists.txt sets IPP_CURRENT_STAGE_FILE.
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
