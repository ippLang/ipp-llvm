#pragma once

#include "Phase.h"
#include "StageCheck.h"

#include <memory>

namespace ipp::test {

/// The check interfaces of the four compiler stages, one per phase.
///
/// **Sources:** work plan, task M0.2, item 3; docs/entwurf.md, section 9.1, rule 12 (one place where a compiler stage
/// is registered: `createStageChecks`).
struct StageChecks {
  const std::unique_ptr<const StageCheck> lexer;
  const std::unique_ptr<const StageCheck> preprocessor;
  const std::unique_ptr<const StageCheck> parser;
  const std::unique_ptr<const StageCheck> analyzer;
};

/// The check interface of the compiler stage of `phase`.
[[nodiscard]] const StageCheck& stageCheckFor(const StageChecks& stageChecks, Phase phase);

/// The check interfaces of this build: the lexer is built (work plan, stage M1, item 4), the other three compiler
/// stages are not.
[[nodiscard]] StageChecks createStageChecks();

} // namespace ipp::test
