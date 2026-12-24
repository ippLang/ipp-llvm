#include "HeaderComment.h"

#include "Whitespace.h"

#include <string_view>

namespace ipp::test {
namespace {

constexpr std::string_view STAGE_LINE_START = "// stage: ";
constexpr std::string_view LINE_COMMENT_START = "//";

// Wie `Stages.ofFile` in Java: Die Zeile wird vor der Prüfung auf "leer" gestrippt, also beendet eine Zeile nur aus
// Leerraum den Kopfkommentar nicht (Entwurf 7, Unterschied 9 (g1)). Der Rest der Etappenzeile ist ebenfalls gestrippt,
// so dass Leerraum hinter der Etappe entfernt wird (g2).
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
