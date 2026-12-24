#include "Phase.h"

#include <llvm/Support/ErrorHandling.h>

#include <algorithm>

namespace ipp::test {

std::string_view phaseName(Phase phase) {
  switch(phase) {
    case Phase::Lexer: return "lexer";
    case Phase::Preprocessor: return "preprocessor";
    case Phase::Parser: return "parser";
    case Phase::Analyzer: return "analyzer";
  }
  llvm_unreachable("every Phase has a name");
}

std::optional<Phase> parsePhase(std::string_view name) {
  const auto* const found =
      std::find_if(ALL_PHASES.begin(), ALL_PHASES.end(), [name](Phase phase) { return phaseName(phase) == name; });
  if(found == ALL_PHASES.end()) {
    return std::nullopt;
  }
  return *found;
}

} // namespace ipp::test
