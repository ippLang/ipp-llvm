#pragma once

#include "Diagnostic.h"
#include "PhaseTest.h"
#include "TestFolder.h"

#include <optional>
#include <vector>

namespace ipp::test {

/// Result of running the compiler stages up to the tested phase: an early outcome for reason (b) or (c), or the
/// collected diagnostics.
///
/// **Sources:** docs/entwurf.md, section 7, difference 7 (order of the reasons) and reasons (b) and (c); test README,
/// table of the folders and *Reasons for skipping a test*.
struct StageRun {
  const std::optional<PhaseTestOutcome> earlyOutcome;
  /// The diagnostics of all phases from the lexer up to the tested phase; empty for an early outcome.
  const std::vector<Diagnostic> diagnostics;
};

/// Lets the compiler stages from the lexer up to the tested phase check the file, phase by phase. A compiler stage that
/// is not built yet skips the test with `phase <name> is not built yet` (reason (c)). If an earlier phase reports
/// errors, the test of a file under `invalid/` is skipped (reason (b)); the test of a file under `valid/` fails,
/// because no phase may report an error there (test README, table of the folders).
[[nodiscard]] StageRun runStagesUpTo(const PhaseTestRequest& request, const TestFolder& folder);

} // namespace ipp::test
