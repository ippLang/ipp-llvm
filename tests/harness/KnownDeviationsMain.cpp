// ipp-known-deviations <known-deviations.txt> <registered-tests.txt>: the CTest test known-deviations (docs/entwurf.md,
// section 7). Fails for a line in a wrong format, for an entry without a registered test and for a second entry for the
// same test. <registered-tests.txt> names every phase test and end-to-end test, one per line (written by CMake).

#include "ExitCode.h"
#include "KnownDeviations.h"
#include "TextFile.h"
#include "TextLines.h"

#include <iostream>
#include <set>
#include <string_view>
#include <vector>

namespace {

constexpr std::size_t ARGUMENT_COUNT = 2;

int checkFiles(const std::string& knownDeviationsPath, const std::string& registeredTestsPath) {
  const auto knownDeviationsContent = ipp::test::readTextFile(knownDeviationsPath);
  const auto registeredTestsContent = ipp::test::readTextFile(registeredTestsPath);
  if(!knownDeviationsContent || !registeredTestsContent) {
    std::cout << "cannot read " << knownDeviationsPath << " or " << registeredTestsPath << "\n";
    return ipp::test::EXIT_FAILED;
  }
  const auto registeredTestLines = ipp::test::splitLines(*registeredTestsContent);
  const std::set<std::string> registeredTests(registeredTestLines.begin(), registeredTestLines.end());
  const auto knownDeviations = ipp::test::parseKnownDeviations(*knownDeviationsContent);
  const auto problems = ipp::test::checkKnownDeviations(knownDeviations, registeredTests);
  for(const auto& problem : problems) {
    std::cout << knownDeviationsPath << ": " << problem << "\n";
  }
  std::cout << knownDeviations.entries.size() << " entries, " << problems.size() << " problems\n";
  return problems.empty() ? ipp::test::EXIT_PASSED : ipp::test::EXIT_FAILED;
}

} // namespace

int main(int argc, char** argv) {
  const std::vector<std::string_view> arguments(argv + 1, argv + argc);
  if(arguments.size() != ARGUMENT_COUNT) {
    std::cout << "usage: ipp-known-deviations <known-deviations.txt> <registered-tests.txt>\n";
    return ipp::test::EXIT_FAILED;
  }
  return checkFiles(std::string(arguments.front()), std::string(arguments.back()));
}
