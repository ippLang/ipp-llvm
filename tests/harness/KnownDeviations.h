#pragma once

#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {

/// Ein Eintrag der Datei `tests/known-deviations.txt`: Testname, Grund und Verweis auf den Arbeitsplan.
///
/// **Recherche:** Entwurf 7, *Bekannte Test-Abweichungen* (Format mit TAB, Verweis `Arbeitsplan 2.5, Nr. <n>` oder
/// `Arbeitsplan 2.1, L<n>`); Entwurf 3.1, Punkt 3.
struct KnownDeviation {
  const std::string testName;
  const std::string reason;
  const std::string reference;
};

/// Die gelesene Datei `tests/known-deviations.txt`: die Einträge und eine Meldung je Zeile im falschen Format.
///
/// **Recherche:** Entwurf 7, *Bekannte Test-Abweichungen* (leere Zeilen und Zeilen mit `#` am Anfang werden
/// ignoriert; eine Zeile im falschen Format lässt den Test `known-deviations` fehlschlagen).
struct KnownDeviations {
  const std::vector<KnownDeviation> entries;
  const std::vector<std::string> formatErrors;
};

/// Reads the content of tests/known-deviations.txt.
[[nodiscard]] KnownDeviations parseKnownDeviations(std::string_view fileContent);

/// The entry for `testName`, or nullptr. Lines in a wrong format are never entries.
[[nodiscard]] const KnownDeviation* findKnownDeviation(const KnownDeviations& knownDeviations,
                                                       std::string_view testName);

/// Every problem of the file for the CTest test known-deviations: the format errors, every entry whose test is not
/// in `registeredTests`, and every second entry for the same test. Empty if the file is correct.
[[nodiscard]] std::vector<std::string> checkKnownDeviations(const KnownDeviations& knownDeviations,
                                                            const std::set<std::string>& registeredTests);

} // namespace ipp::test
