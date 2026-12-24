#pragma once

#include "Phase.h"
#include "Stage.h"

#include <optional>
#include <string>

namespace ipp::test {

/// Grund (a) für das Überspringen eines Phasen-Tests: Die Lexer-Phase läuft ab der aktuellen Etappe M1 für jede Datei,
/// die Präprozessor-Phase ab M2; in jedem anderen Fall wird eine Datei übersprungen, deren Etappe später ist als die
/// aktuelle (Test-README, *Which phase tests run*). Leer, wenn der Test aus diesem Grund nicht übersprungen wird.
[[nodiscard]] std::optional<std::string> phaseStageSkipReason(Phase phase, Stage fileStage, Stage currentStage);

} // namespace ipp::test
