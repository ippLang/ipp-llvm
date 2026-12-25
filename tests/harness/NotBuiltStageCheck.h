#pragma once

#include "StageCheck.h"

namespace ipp::test {

/// Check interface of a compiler stage that is not built yet: always reports `StageStatus::NotBuilt`.
///
/// **Sources:** docs/entwurf.md, section 7, difference 3 and reason (c); work plan, task M0.2, item 3 (a compiler stage
/// that is not built yet reports that through `StageCheck`).
class NotBuiltStageCheck final : public StageCheck {
public:
  [[nodiscard]] StageReport check(const SourceFile& file) const override;
};

} // namespace ipp::test
