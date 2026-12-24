#pragma once

#include "PhaseTest.h"

namespace ipp::test {

constexpr int EXIT_PASSED = 0;
constexpr int EXIT_FAILED = 1;
/// The CTest property SKIP_RETURN_CODE of every phase test (docs/entwurf.md, section 7).
constexpr int EXIT_SKIPPED = 77;

/// The exit code of a test program for a verdict.
[[nodiscard]] int exitCodeFor(Verdict verdict);

} // namespace ipp::test
