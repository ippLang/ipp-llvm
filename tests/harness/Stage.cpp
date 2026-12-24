#include "Stage.h"

#include <charconv>
#include <system_error>

namespace ipp::test {
namespace {

constexpr char STAGE_LETTER = 'M';

bool startsWithDigit(std::string_view text) {
  return !text.empty() && text.front() >= '0' && text.front() <= '9';
}

bool hasLeadingZero(std::string_view digits) {
  return digits.size() > 1 && digits.front() == '0';
}

} // namespace

std::optional<Stage> parseStage(std::string_view text) {
  if(text.empty() || text.front() != STAGE_LETTER) {
    return std::nullopt;
  }
  const std::string_view digits = text.substr(1);
  if(!startsWithDigit(digits) || hasLeadingZero(digits)) {
    return std::nullopt;
  }
  unsigned number = 0;
  const char* const digitsEnd = digits.data() + digits.size();
  const auto [parsedEnd, error] = std::from_chars(digits.data(), digitsEnd, number);
  if(error != std::errc() || parsedEnd != digitsEnd || number > LAST_STAGE_NUMBER) {
    return std::nullopt;
  }
  return Stage{static_cast<int>(number)};
}

std::string stageName(Stage stage) {
  return STAGE_LETTER + std::to_string(stage.number);
}

std::string laterStageReason(Stage laterStage, Stage currentStage) {
  return "stage " + stageName(laterStage) + " is later than current stage " + stageName(currentStage);
}

} // namespace ipp::test
