#pragma once

#include "Diagnostic.h"
#include "SourceFile.h"

#include <vector>

namespace ipp::test {

/// Whether a compiler stage is already built.
///
/// **Sources:** docs/entwurf.md, section 7, difference 3 (a compiler stage that is not built yet reports that to the
/// test harness).
enum class StageStatus { Built, NotBuilt };

/// What a compiler stage reports about a file: whether it is built, and its diagnostics.
///
/// **Sources:** work plan, task M0.2, item 3; docs/entwurf.md, section 7, difference 3.
struct StageReport {
  const StageStatus status;
  const std::vector<Diagnostic> diagnostics;
};

/// Interface through which the test harness lets a compiler stage (lexer, preprocessor, parser, analyzer) check a file.
///
/// **Sources:** work plan, task M0.2, item 3 (one interface per compiler stage, diagnostics with line and kind, "not
/// built" through this interface); docs/entwurf.md, section 7, difference 3; docs/entwurf.md, section 9.1, rule 12 (a
/// compiler stage that is built is added as a new class behind this interface).
class StageCheck {
public:
  StageCheck() = default;
  StageCheck(const StageCheck&) = delete;
  StageCheck(StageCheck&&) = delete;
  StageCheck& operator=(const StageCheck&) = delete;
  StageCheck& operator=(StageCheck&&) = delete;
  virtual ~StageCheck() = default;

  /// Lets the compiler stage check `file` for the target `Target` = `win`, `Arch` = `x86_64` (docs/entwurf.md,
  /// section 7).
  [[nodiscard]] virtual StageReport check(const SourceFile& file) const = 0;
};

} // namespace ipp::test
