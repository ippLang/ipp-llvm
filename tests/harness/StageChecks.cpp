#include "StageChecks.h"

#include "NotBuiltStageCheck.h"

#include <llvm/Support/ErrorHandling.h>

namespace ipp::test {

const StageCheck& stageCheckFor(const StageChecks& stageChecks, Phase phase) {
  switch(phase) {
    case Phase::Lexer: return *stageChecks.lexer;
    case Phase::Preprocessor: return *stageChecks.preprocessor;
    case Phase::Parser: return *stageChecks.parser;
    case Phase::Analyzer: return *stageChecks.analyzer;
  }
  llvm_unreachable("every Phase has a stage check");
}

// Every compiler stage replaces its NotBuiltStageCheck here in the stage M<n> that builds it (lexer M1, preprocessor
// M2, parser and analyzer M3, docs/entwurf.md, section 5).
StageChecks createStageChecks() {
  return StageChecks{
      std::make_unique<NotBuiltStageCheck>(),
      std::make_unique<NotBuiltStageCheck>(),
      std::make_unique<NotBuiltStageCheck>(),
      std::make_unique<NotBuiltStageCheck>(),
  };
}

} // namespace ipp::test
