#pragma once

#include <compare>
#include <optional>
#include <string>
#include <string_view>

namespace ipp::test {

/// A stage of the test harness, `M0` to `M12`, as a number.
///
/// **Sources:** test README, section *Stages* (notation, no leading zeros, `M13` is not a stage); docs/entwurf.md,
/// section 5 (table of the stages M0 to M12).
struct Stage {
  const int number;

  friend auto operator<=>(const Stage&, const Stage&) = default;
};

constexpr int LAST_STAGE_NUMBER = 12;

/// Reads exactly `M0` to `M12` (without leading zeros, without whitespace); empty for any other text.
[[nodiscard]] std::optional<Stage> parseStage(std::string_view text);

/// Writes a stage as `M<n>`.
[[nodiscard]] std::string stageName(Stage stage);

/// The reason `stage M<d> is later than current stage M<c>` (test README, *Which phase tests run*).
[[nodiscard]] std::string laterStageReason(Stage laterStage, Stage currentStage);

} // namespace ipp::test
