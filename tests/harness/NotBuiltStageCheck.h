#pragma once

#include "StageCheck.h"

namespace ipp::test {

/// Prüf-Schnittstelle einer Stufe, die noch nicht gebaut ist: meldet immer `StageStatus::NotBuilt`.
///
/// **Recherche:** Entwurf 7, Unterschied 3 und Grund (c); Arbeitsplan, Aufgabe M0.2, Nr. 3 (in M0 ist keine Stufe
/// gebaut).
class NotBuiltStageCheck final : public StageCheck {
public:
  [[nodiscard]] StageReport check(const SourceFile& file) const override;
};

} // namespace ipp::test
