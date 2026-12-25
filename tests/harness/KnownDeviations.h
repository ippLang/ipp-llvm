#pragma once

#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {

/// An entry of the file `tests/known-deviations.txt`: test name, reason and reference to the work plan.
///
/// **Sources:** docs/entwurf.md, section 7, "Bekannte Test-Abweichungen" (format with TAB, reference
/// `Arbeitsplan 2.5, Nr. <n>`, `Arbeitsplan 2.1, L<n>` or `Arbeitsplan 2.1, S<n>`); docs/entwurf.md, section 3.1,
/// item 3.
struct KnownDeviation {
  const std::string testName;
  const std::string reason;
  const std::string reference;
};

/// The file `tests/known-deviations.txt` after reading: the entries and one message per line in a wrong format.
///
/// **Sources:** docs/entwurf.md, section 7, "Bekannte Test-Abweichungen" (empty lines and lines that start with `#` are
/// ignored; a line in a wrong format makes the test `known-deviations` fail).
struct KnownDeviations {
  const std::vector<KnownDeviation> entries;
  const std::vector<std::string> formatErrors;
};

/// Reads the content of tests/known-deviations.txt.
[[nodiscard]] KnownDeviations parseKnownDeviations(std::string_view fileContent);

/// The entry for `testName` or nullptr. Lines in a wrong format are never entries.
[[nodiscard]] const KnownDeviation* findKnownDeviation(const KnownDeviations& knownDeviations,
                                                       std::string_view testName);

/// Every problem of the file for the CTest test known-deviations: the format errors, every entry whose test is not in
/// `registeredTests`, and every second entry for the same test. Empty if the file is correct.
[[nodiscard]] std::vector<std::string> checkKnownDeviations(const KnownDeviations& knownDeviations,
                                                            const std::set<std::string>& registeredTests);

} // namespace ipp::test
