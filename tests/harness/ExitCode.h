#pragma once

#include "PhaseTest.h"

namespace ipp::test {

constexpr int EXIT_PASSED = 0;
constexpr int EXIT_FAILED = 1;
/// Die CTest-Eigenschaft SKIP_RETURN_CODE jedes Phasen-Tests (Entwurf 7).
constexpr int EXIT_SKIPPED = 77;

/// Der Exit-Code eines Testprogramms für einen Ausgang.
[[nodiscard]] int exitCodeFor(Verdict verdict);

} // namespace ipp::test
