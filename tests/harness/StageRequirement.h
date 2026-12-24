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

/// Entscheidet über einen Einheitentest der Etappe `requiredStageText` (z.B. `M1`) beim Inhalt von
/// tests/current-stage.txt (leer: die Datei fehlt).
[[nodiscard]] StageRequirement checkStageRequirement(std::string_view requiredStageText,
                                                     const std::optional<std::string>& currentStageFileContent);

} // namespace ipp::test
