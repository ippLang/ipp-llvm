#pragma once

#include <compare>
#include <optional>
#include <string>
#include <string_view>

namespace ipp::test {

/// Eine Etappe des Testgerüsts, `M0` bis `M12`, als Zahl.
///
/// **Recherche:** Test-README, Abschnitt *Stages* (Schreibweise, keine führenden Nullen, `M13` ist keine Etappe);
/// Entwurf 5 (Tabelle der Etappen M0 bis M12).
struct Stage {
  const int number;

  friend auto operator<=>(const Stage&, const Stage&) = default;
};

constexpr int LAST_STAGE_NUMBER = 12;

/// Reads exactly `M0` to `M12` (no leading zeros, no whitespace); empty for every other text.
[[nodiscard]] std::optional<Stage> parseStage(std::string_view text);

/// Writes a stage as `M<n>`.
[[nodiscard]] std::string stageName(Stage stage);

/// The reason text `stage M<d> is later than current stage M<c>` (Test-README, *Which phase tests run*).
[[nodiscard]] std::string laterStageReason(Stage laterStage, Stage currentStage);

} // namespace ipp::test
