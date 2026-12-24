#pragma once

#include "PhaseTest.h"
#include "TestFolder.h"

#include <string>
#include <vector>

namespace ipp::test {

/// Runs the stages from the lexer up to the tested phase and compares the diagnostics with the markers. Reasons (b)
/// and (c) are checked here, in this order, phase by phase (docs/entwurf.md, section 7, difference 7):
/// - a stage that is not built skips the test with `phase <name> is not built yet`;
/// - an earlier phase with errors skips the test of a file under invalid/ (reason (b)) and fails the test of a file
///   under valid/ (no phase may report an error there, Test-README, folder table).
/// The tested phase must report errors exactly on the lines marked with `// expect-error` if the file is under
/// invalid/<tested phase>/, and no error otherwise. Warnings are compared only in a file with an
/// `// expect-warning` marker, in the test of its marker phase (see `markerPhaseOf`).
[[nodiscard]] PhaseTestOutcome runStagesAndCompare(const PhaseTestRequest& request, const TestFolder& folder,
                                                   const std::vector<std::string>& lines);

} // namespace ipp::test
