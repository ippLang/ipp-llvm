#pragma once

#include <array>
#include <optional>
#include <string_view>

namespace ipp::test {

/// Eine der vier Phasen der Phasen-Tests, in der Reihenfolge, in der sie laufen.
///
/// **Recherche:** Test-README, Einleitung (Reihenfolge Lexer, Präprozessor, Parser, Analyzer) und Tabelle der
/// Ordner; Entwurf, Kopf (Begriff *Phase*) und Abschnitt 7 (Testnamen `<Phase>:<Pfad>`).
enum class Phase { Lexer, Preprocessor, Parser, Analyzer };

constexpr std::array<Phase, 4> ALL_PHASES = {Phase::Lexer, Phase::Preprocessor, Phase::Parser, Phase::Analyzer};

/// Der kleingeschriebene Name in Testnamen und Ordnernamen, z.B. `preprocessor`.
[[nodiscard]] std::string_view phaseName(Phase phase);

/// Die Phase mit diesem kleingeschriebenen Namen; leer für jeden anderen Text.
[[nodiscard]] std::optional<Phase> parsePhase(std::string_view name);

} // namespace ipp::test
