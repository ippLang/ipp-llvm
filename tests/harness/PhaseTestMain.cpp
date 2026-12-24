// ipp-phase-test <phase> <file>: ein Phasen-Test einer .ipp-Datei (Entwurf 7). <file> ist der Pfad relativ zum Ordner
// ipp/ des Submoduls, z.B. valid/arrays.ipp. Schreibt den Grund des Überspringens oder die Meldung des Fehlschlags auf
// die Standardausgabe; endet mit 0 (bestanden), 77 (übersprungen) oder 1 (fehlgeschlagen).

#include "ExitCode.h"
#include "PhaseTest.h"
#include "TextFile.h"

#include <filesystem>
#include <iostream>
#include <string_view>
#include <vector>

namespace {

constexpr std::size_t ARGUMENT_COUNT = 2;

int runTest(ipp::test::Phase phase, const std::string& relativePath) {
  const auto fileContent = ipp::test::readTextFile(std::filesystem::path(IPP_TEST_FILES_ROOT) / relativePath);
  if(!fileContent) {
    std::cout << "cannot read " << relativePath << " under " << IPP_TEST_FILES_ROOT << "\n";
    return ipp::test::EXIT_FAILED;
  }
  const ipp::test::SourceFile file{relativePath, *fileContent};
  const auto currentStageFileContent = ipp::test::readTextFile(IPP_CURRENT_STAGE_FILE);
  // Fehlt tests/known-deviations.txt, gibt es keine Einträge; das meldet der Test known-deviations.
  const auto knownDeviationsContent = ipp::test::readTextFile(IPP_KNOWN_DEVIATIONS_FILE).value_or("");
  const auto knownDeviations = ipp::test::parseKnownDeviations(knownDeviationsContent);
  const auto stageChecks = ipp::test::createStageChecks();
  const auto outcome = ipp::test::runPhaseTest({phase, file, currentStageFileContent, knownDeviations, stageChecks});
  std::cout << outcome.message << "\n";
  return ipp::test::exitCodeFor(outcome.verdict);
}

} // namespace

int main(int argc, char** argv) {
  const std::vector<std::string_view> arguments(argv + 1, argv + argc);
  const auto phase = arguments.size() == ARGUMENT_COUNT ? ipp::test::parsePhase(arguments.front()) : std::nullopt;
  if(!phase) {
    std::cout << "usage: ipp-phase-test lexer|preprocessor|parser|analyzer <file relative to ipp/>\n";
    return ipp::test::EXIT_FAILED;
  }
  return runTest(*phase, std::string(arguments.back()));
}
