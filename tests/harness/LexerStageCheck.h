#pragma once

#include "StageCheck.h"

namespace ipp::test {

/// Check interface of the lexer: lets the lexer of the compiler read the file and passes on its diagnostics.
///
/// In an open case of the spec the lexer ends the process with `llvm::report_fatal_error`; the phase test then fails
/// with the message of the stop.
///
/// **Sources:** docs/entwurf.md, section 7 (phase tests) and section 9.1, rule 12 (a compiler stage is a class behind
/// `StageCheck`); work plan, stage M1, item 4.
class LexerStageCheck final : public StageCheck {
public:
  [[nodiscard]] StageReport check(const SourceFile& file) const override;
};

} // namespace ipp::test
