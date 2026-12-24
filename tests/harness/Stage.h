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

/// Liest genau `M0` bis `M12` (ohne führende Nullen, ohne Leerraum); leer für jeden anderen Text.
[[nodiscard]] std::optional<Stage> parseStage(std::string_view text);

/// Schreibt eine Etappe als `M<n>`.
[[nodiscard]] std::string stageName(Stage stage);

/// Der Grund `stage M<d> is later than current stage M<c>` (Test-README, *Which phase tests run*).
[[nodiscard]] std::string laterStageReason(Stage laterStage, Stage currentStage);

} // namespace ipp::test
