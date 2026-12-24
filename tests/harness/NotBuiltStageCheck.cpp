#include "NotBuiltStageCheck.h"

namespace ipp::test {

StageReport NotBuiltStageCheck::check([[maybe_unused]] const SourceFile& file) const {
  return StageReport{StageStatus::NotBuilt, {}};
}

} // namespace ipp::test
