#include "PhaseTest.h"

#include "CurrentStage.h"
#include "HeaderComment.h"
#include "PhaseStageRule.h"
#include "StagePipeline.h"
#include "TestFolder.h"
#include "TextLines.h"
#include "Utf8.h"

namespace ipp::test {
namespace {

PhaseTestOutcome failedFor(const SourceFile& file, const std::string& message) {
  return PhaseTestOutcome{Verdict::Failed, file.relativePath + ": " + message};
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
  if(!isValidUtf8(file.text)) {
    return failedFor(file, "the file is not valid UTF-8");
  }
  const auto lines = splitLines(file.text);
  const auto fileStage = stageOfFile(lines);
  if(!fileStage.hasValue()) {
    return failedFor(file, fileStage.error());
  }
  const auto folder = testFolderOf(file.relativePath);
  if(!folder.hasValue()) {
    return failedFor(file, folder.error());
  }
  const auto currentStage = parseCurrentStage(request.currentStageFileContent);
  if(!currentStage.hasValue()) {
    return PhaseTestOutcome{Verdict::Failed, currentStage.error()};
  }
  const auto stageSkipReason = phaseStageSkipReason(request.phase, fileStage.value(), currentStage.value());
  if(stageSkipReason) {
    return PhaseTestOutcome{Verdict::Skipped, *stageSkipReason};
  }
  return runStagesAndCompare(request, folder.value(), lines);
}

} // namespace ipp::test
