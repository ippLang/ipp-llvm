#include "HeaderComment.h"

#include "Whitespace.h"

#include <string_view>

namespace ipp::test {
namespace {

constexpr std::string_view STAGE_LINE_START = "// stage: ";
constexpr std::string_view LINE_COMMENT_START = "//";

// Like `Stages.ofFile` in Java: the line is stripped before it is checked for being empty, so a line of whitespace only
// does not end the header comment (docs/entwurf.md, section 7, difference 9 (g1)). The rest of the stage line is
// stripped as well, so whitespace after the stage is removed (g2).
bool endsHeaderComment(std::string_view strippedLine) {
  return !strippedLine.empty() && !strippedLine.starts_with(LINE_COMMENT_START);
}

std::vector<std::string> stageTextsInHeader(const std::vector<std::string>& lines) {
  std::vector<std::string> stageTexts;
  for(const auto& line : lines) {
    const std::string_view strippedLine = stripJavaWhitespace(line);
    if(endsHeaderComment(strippedLine)) {
      break;
    }
    if(strippedLine.starts_with(STAGE_LINE_START)) {
      stageTexts.emplace_back(strippedLine.substr(STAGE_LINE_START.size()));
    }
  }
  return stageTexts;
}

} // namespace

Expected<Stage> stageOfFile(const std::vector<std::string>& lines) {
  const auto stageTexts = stageTextsInHeader(lines);
  if(stageTexts.empty()) {
    return Expected<Stage>::failure("no '// stage: M<n>' line in the header comment");
  }
  if(stageTexts.size() > 1) {
    return Expected<Stage>::failure("more than one '// stage:' line in the header comment");
  }
  const auto stage = parseStage(stageTexts.front());
  if(!stage) {
    return Expected<Stage>::failure("the '// stage:' line of the header comment names '" + stageTexts.front() +
                                    "', which is not a stage (M0 to M12)");
  }
  return Expected<Stage>::success(*stage);
}

} // namespace ipp::test
