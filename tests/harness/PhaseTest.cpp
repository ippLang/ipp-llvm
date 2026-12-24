#include "PhaseTest.h"

#include "CurrentStage.h"
#include "Expected.h"
#include "HeaderComment.h"
#include "MarkerComparison.h"
#include "Markers.h"
#include "PhaseStageRule.h"
#include "StagePipeline.h"
#include "TestFolder.h"
#include "TextLines.h"
#include "Utf8.h"

namespace ipp::test {
namespace {

/// Eine gelesene Testdatei: ihre Etappe, ihr Ordner und ihre markierten Zeilen.
///
/// **Recherche:** Test-README, *The stage of a `.ipp` file* und *Markers*; Entwurf 7, Unterschied 9.
struct ReadTestFile {
  const Stage stage;
  const TestFolder folder;
  const MarkedLines markedLines;
};

PhaseTestOutcome failedFor(const SourceFile& file, const std::string& message) {
  return PhaseTestOutcome{Verdict::Failed, file.relativePath + ": " + message};
}

// Wie `Files.readAllLines` in IppSourceFileTest.java: Ungültiges UTF-8 lässt den Test an der Stelle des Kopfkommentars
// fehlschlagen (Entwurf 7, Unterschied 9 (g4)), und ein BOM bleibt als U+FEFF am Anfang der ersten Zeile stehen (g3).
Expected<ReadTestFile> readTestFile(const SourceFile& file) {
  if(!isValidUtf8(file.text)) {
    return Expected<ReadTestFile>::failure("the file is not valid UTF-8");
  }
  const auto lines = splitLines(file.text);
  const auto stage = stageOfFile(lines);
  if(!stage.hasValue()) {
    return Expected<ReadTestFile>::failure(stage.error());
  }
  const auto folder = testFolderOf(file.relativePath);
  if(!folder.hasValue()) {
    return Expected<ReadTestFile>::failure(folder.error());
  }
  return Expected<ReadTestFile>::success(ReadTestFile{stage.value(), folder.value(), findMarkedLines(lines)});
}

// Wie `assertInvalid` in IppSourceFileTest.java: Eine Datei unter invalid/ braucht mindestens eine Markierung, sonst
// schlägt jeder ihrer Phasen-Tests fehl (Entwurf 7, Unterschied 9 (g6)).
bool lacksRequiredMarker(const ReadTestFile& testFile) {
  return testFile.folder.invalidPhase.has_value() && !hasAnyMarker(testFile.markedLines);
}

} // namespace

std::string phaseTestName(Phase phase, std::string_view relativePath) {
  return std::string(phaseName(phase)) + ":" + std::string(relativePath);
}

PhaseTestOutcome runPhaseTest(const PhaseTestRequest& request) {
  const SourceFile& file = request.file;
  const auto* const deviation =
      findKnownDeviation(request.knownDeviations, phaseTestName(request.phase, file.relativePath));
  if(deviation != nullptr) {
    return PhaseTestOutcome{Verdict::Skipped, "known deviation: " + deviation->reason};
  }
  const auto testFile = readTestFile(file);
  if(!testFile.hasValue()) {
    return failedFor(file, testFile.error());
  }
  const auto currentStage = parseCurrentStage(request.currentStageFileContent);
  if(!currentStage.hasValue()) {
    return PhaseTestOutcome{Verdict::Failed, currentStage.error()};
  }
  const auto stageSkipReason = phaseStageSkipReason(request.phase, testFile.value().stage, currentStage.value());
  if(stageSkipReason) {
    return PhaseTestOutcome{Verdict::Skipped, *stageSkipReason};
  }
  if(lacksRequiredMarker(testFile.value())) {
    return failedFor(file, "the file has no // expect-error or // expect-warning marker");
  }
  const StageRun stageRun = runStagesUpTo(request, testFile.value().folder);
  if(stageRun.earlyOutcome) {
    return *stageRun.earlyOutcome;
  }
  return compareWithMarkers(
      MarkerComparisonInput{request.phase, testFile.value().folder, testFile.value().markedLines, stageRun.diagnostics},
      file.relativePath);
}

} // namespace ipp::test
