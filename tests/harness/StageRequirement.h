#pragma once

#include <optional>
#include <string>
#include <string_view>

namespace ipp::test {

/// Was `IPP_REQUIRE_STAGE` mit einem Einheitentest macht.
///
/// **Recherche:** Entwurf 5, *Etappe eines Einheitentests*.
enum class RequirementVerdict { Run, Skip, Fail };

/// Ergebnis von `IPP_REQUIRE_STAGE`: laufen lassen, überspringen (mit Grund) oder fehlschlagen (mit Meldung).
///
/// **Recherche:** Entwurf 5, *Etappe eines Einheitentests* (Grund `stage M<n> is later than current stage M<c>`);
/// Test-README, *The current stage* (ein Test, der die aktuelle Etappe braucht, schlägt fehl, wenn sie fehlt).
struct StageRequirement {
  const RequirementVerdict verdict;
  const std::string message;
};

/// Decides about a unit test of stage `requiredStageText` (e.g. `M1`) for the content of tests/current-stage.txt
/// (empty: the file is missing).
[[nodiscard]] StageRequirement checkStageRequirement(std::string_view requiredStageText,
                                                     const std::optional<std::string>& currentStageFileContent);

} // namespace ipp::test
