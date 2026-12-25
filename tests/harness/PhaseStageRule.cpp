#include "PhaseStageRule.h"

#include <llvm/Support/ErrorHandling.h>

namespace ipp::test {
namespace {

constexpr Stage LEXER_RUNS_FOR_EVERY_FILE_FROM{1};
constexpr Stage PREPROCESSOR_RUNS_FOR_EVERY_FILE_FROM{2};

bool runsForEveryFile(Phase phase, Stage currentStage) {
  switch(phase) {
    case Phase::Lexer: return currentStage >= LEXER_RUNS_FOR_EVERY_FILE_FROM;
    case Phase::Preprocessor: return currentStage >= PREPROCESSOR_RUNS_FOR_EVERY_FILE_FROM;
    case Phase::Parser:
    case Phase::Analyzer: return false;
  }
  llvm_unreachable("every Phase has a stage rule");
}

} // namespace

std::optional<std::string> phaseStageSkipReason(Phase phase, Stage fileStage, Stage currentStage) {
  if(runsForEveryFile(phase, currentStage) || fileStage <= currentStage) {
    return std::nullopt;
  }
  return laterStageReason(fileStage, currentStage);
}

} // namespace ipp::test
