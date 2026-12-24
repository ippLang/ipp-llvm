#pragma once

#include <string>

namespace ipp::test {

/// Eine `.ipp`-Testdatei: ihr Pfad relativ zum Ordner `ipp/` des Submoduls und ihr Inhalt als Bytes.
///
/// **Recherche:** Entwurf 7 (Testname `<Phase>:<Pfad relativ zu ipp/>`); Spec 1 (eine Datei ist UTF-8).
struct SourceFile {
  const std::string relativePath;
  const std::string text;
};

} // namespace ipp::test
