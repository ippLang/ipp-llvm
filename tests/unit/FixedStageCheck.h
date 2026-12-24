#pragma once

#include "StageCheck.h"

namespace ipp::test {

/// Prüf-Schnittstelle mit einer festen Antwort, damit die Tests des Testgerüsts eine gebaute Stufe nachstellen.
///
/// **Recherche:** Arbeitsplan, Aufgabe M0.2, Nr. 3 und 4 (Schnittstelle je Stufe; Tests ohne Inhalt des Submoduls).
class FixedStageCheck final : public StageCheck {
public:
  explicit FixedStageCheck(StageReport report);

  [[nodiscard]] StageReport check(const SourceFile& file) const override;

private:
  const StageReport report;
};

} // namespace ipp::test
