#pragma once

#include "Phase.h"
#include "StageCheck.h"

#include <memory>

namespace ipp::test {

/// Die Prüf-Schnittstellen der vier Stufen, je Phase eine.
///
/// **Recherche:** Arbeitsplan, Aufgabe M0.2, Nr. 3; Entwurf 9.1, Regel 12 (eine Stelle, an der eine Stufe angemeldet
/// wird: `createStageChecks`).
struct StageChecks {
  const std::unique_ptr<const StageCheck> lexer;
  const std::unique_ptr<const StageCheck> preprocessor;
  const std::unique_ptr<const StageCheck> parser;
  const std::unique_ptr<const StageCheck> analyzer;
};

/// Die Prüf-Schnittstelle der Stufe von `phase`.
[[nodiscard]] const StageCheck& stageCheckFor(const StageChecks& stageChecks, Phase phase);

/// Die Prüf-Schnittstellen dieses Builds. In M0 ist keine Stufe gebaut (Arbeitsplan, Aufgabe M0.2, Nr. 3).
[[nodiscard]] StageChecks createStageChecks();

} // namespace ipp::test
