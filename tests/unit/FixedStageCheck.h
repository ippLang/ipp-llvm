#pragma once

#include "StageCheck.h"

namespace ipp::test {

/// Check interface with a fixed answer, so that the tests of the test harness can imitate a compiler stage that is
/// built.
///
/// **Sources:** work plan, task M0.2, items 3 and 4 (interface per compiler stage; tests without content of the
/// submodule).
class FixedStageCheck final : public StageCheck {
public:
  explicit FixedStageCheck(StageReport report);

  [[nodiscard]] StageReport check(const SourceFile& file) const override;

private:
  const StageReport report;
};

} // namespace ipp::test
