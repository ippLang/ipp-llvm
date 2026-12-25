#include "CurrentStage.h"

#include "Utf8.h"
#include "Whitespace.h"

namespace ipp::test {
namespace {

constexpr std::string_view CURRENT_STAGE_FILE_NAME = "tests/current-stage.txt";

} // namespace

Expected<Stage> parseCurrentStage(const std::optional<std::string>& fileContent) {
  const std::string fileName(CURRENT_STAGE_FILE_NAME);
  if(!fileContent) {
    return Expected<Stage>::failure(fileName + " is missing");
  }
  if(!isValidUtf8(*fileContent)) {
    return Expected<Stage>::failure(fileName + " is not valid UTF-8");
  }
  const std::string_view stageText = stripJavaWhitespace(*fileContent);
  const auto stage = parseStage(stageText);
  if(!stage) {
    return Expected<Stage>::failure(fileName + " does not hold a stage (M0 to M12): '" + std::string(stageText) + "'");
  }
  return Expected<Stage>::success(*stage);
}

} // namespace ipp::test
