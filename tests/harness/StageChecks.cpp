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

// Jede Stufe ersetzt hier ihren NotBuiltStageCheck in der Etappe, die sie baut (Lexer M1, Präprozessor M2, Parser und
// Analyzer M3, Entwurf 5).
StageChecks createStageChecks() {
  return StageChecks{
      std::make_unique<NotBuiltStageCheck>(),
      std::make_unique<NotBuiltStageCheck>(),
      std::make_unique<NotBuiltStageCheck>(),
      std::make_unique<NotBuiltStageCheck>(),
  };
}

} // namespace ipp::test
