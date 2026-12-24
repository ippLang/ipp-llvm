#pragma once

#include "Diagnostic.h"
#include "Markers.h"
#include "Phase.h"
#include "PhaseTest.h"
#include "TestFolder.h"

#include <string>
#include <vector>

namespace ipp::test {

/// What the comparison of the diagnostics with the markers needs.
///
/// **Sources:** test README, section *Markers* (set of lines; several errors on one line count as one) and table of the
/// folders (warnings are allowed in `valid/`); `IppSourceFileTest.java` (`assertValid`, `assertInvalid`);
/// docs/entwurf.md, section 7, difference 9.
struct MarkerComparisonInput {
  const Phase testedPhase;
  const TestFolder& folder;
  const MarkedLines& markedLines;
  /// The diagnostics of all phases from the lexer up to the tested phase.
  const std::vector<Diagnostic>& diagnostics;
};

/// Compares the lines of the diagnostics with the marked lines. Errors: in the test of the phase of the folder
/// `invalid/<phase>/` exactly on the lines marked with `// expect-error`, in every other test none. Warnings: only in
/// the test of the phase of the folder `invalid/<phase>/` and only if the file contains `// expect-warning`; never in
/// `valid/`, like in `IppSourceFileTest.java` (docs/entwurf.md, section 7, difference 9 (g5)).
[[nodiscard]] PhaseTestOutcome compareWithMarkers(const MarkerComparisonInput& input, const std::string& relativePath);

/// Describes every diagnostic on a line of its own, e.g. `line 4 error: unknown character`, or `no diagnostics`.
[[nodiscard]] std::string describeDiagnostics(const std::vector<Diagnostic>& diagnostics);

} // namespace ipp::test
