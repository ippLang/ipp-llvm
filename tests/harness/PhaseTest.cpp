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

/// A test file after reading: its stage, its folder and its marked lines.
///
/// **Sources:** test README, *The stage of a `.ipp` file* and *Markers*; docs/entwurf.md, section 7, difference 9.
struct ReadTestFile {
  const Stage stage;
  const TestFolder folder;
  const MarkedLines markedLines;
};

PhaseTestOutcome failedFor(const SourceFile& file, const std::string& message) {
  return PhaseTestOutcome{Verdict::Failed, file.relativePath + ": " + message};
}

// Like `Files.readAllLines` in IppSourceFileTest.java: invalid UTF-8 makes the test fail at the place of the header
// comment (docs/entwurf.md, section 7, difference 9 (g4)), and a BOM stays as U+FEFF at the start of the first line
// (g3).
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

// Like `assertInvalid` in IppSourceFileTest.java: a file under invalid/ needs at least one marker, otherwise each of
// its phase tests fails (docs/entwurf.md, section 7, difference 9 (g6)).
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
