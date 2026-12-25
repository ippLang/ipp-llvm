#pragma once

#include "KnownDeviations.h"
#include "Phase.h"
#include "SourceFile.h"
#include "StageChecks.h"

#include <optional>
#include <string>
#include <string_view>

namespace ipp::test {

/// Verdict of a phase test.
///
/// **Sources:** docs/entwurf.md, section 7, "Jede Prüfung ist ein CTest-Test" (skipped = exit code 77).
enum class Verdict { Passed, Skipped, Failed };

/// Outcome of a phase test with the reason (skipped) or the message (failed).
///
/// **Sources:** docs/entwurf.md, section 7 (reason on standard output); test README, *Reasons for skipping a test*.
struct PhaseTestOutcome {
  const Verdict verdict;
  const std::string message;
};

/// Everything a phase test needs: phase, file, content of `tests/current-stage.txt` (empty: the file is missing), the
/// known test deviations and the check interfaces of the compiler stages.
///
/// **Sources:** work plan, task M0.2, item 3; docs/entwurf.md, section 7.
struct PhaseTestRequest {
  const Phase phase;
  const SourceFile& file;
  const std::optional<std::string>& currentStageFileContent;
  const KnownDeviations& knownDeviations;
  const StageChecks& stageChecks;
};

/// The CTest name `<phase>:<path relative to ipp/>`, e.g. `lexer:valid/arrays.ipp` (docs/entwurf.md, section 7).
[[nodiscard]] std::string phaseTestName(Phase phase, std::string_view relativePath);

/// Runs a phase test. Order of the checks (docs/entwurf.md, section 7, differences 7 and 9): reason (e), header comment
/// (invalid: failed), reason (a), for a file under `invalid/` the required marker (like `IppSourceFileTest.java`),
/// reasons (b) and (c), last the comparison with the markers.
[[nodiscard]] PhaseTestOutcome runPhaseTest(const PhaseTestRequest& request);

} // namespace ipp::test
