#pragma once

#include <array>
#include <optional>
#include <string_view>

namespace ipp::test {

/// One of the four phases of the phase tests, in the order in which they run.
///
/// **Sources:** test README, introduction (order lexer, preprocessor, parser, analyzer) and table of the folders;
/// docs/entwurf.md, header (term *Phase*) and section 7 (test names `<phase>:<path>`).
enum class Phase { Lexer, Preprocessor, Parser, Analyzer };

constexpr std::array<Phase, 4> ALL_PHASES = {Phase::Lexer, Phase::Preprocessor, Phase::Parser, Phase::Analyzer};

/// The lower-case name in test names and folder names, e.g. `preprocessor`.
[[nodiscard]] std::string_view phaseName(Phase phase);

/// The phase with this lower-case name; empty for any other text.
[[nodiscard]] std::optional<Phase> parsePhase(std::string_view name);

} // namespace ipp::test
