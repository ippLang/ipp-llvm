#include "FixedStageCheck.h"

#include <utility>

namespace ipp::test {

FixedStageCheck::FixedStageCheck(StageReport report) : report(std::move(report)) {}

StageReport FixedStageCheck::check([[maybe_unused]] const SourceFile& file) const {
  return report;
}

} // namespace ipp::test
