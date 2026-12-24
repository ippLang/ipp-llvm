#include "TestFolder.h"

#include <string>

namespace ipp::test {
namespace {

constexpr std::string_view VALID_FOLDER = "valid/";
constexpr std::string_view INVALID_FOLDER = "invalid/";
constexpr std::string_view FILE_EXTENSION = ".ipp";

Expected<TestFolder> notATestFile(std::string_view relativePath) {
  return Expected<TestFolder>::failure("'" + std::string(relativePath) +
                                       "' is not a .ipp file under valid/ or invalid/<phase>/");
}

} // namespace

Expected<TestFolder> testFolderOf(std::string_view relativePath) {
  if(!relativePath.ends_with(FILE_EXTENSION)) {
    return notATestFile(relativePath);
  }
  if(relativePath.starts_with(VALID_FOLDER)) {
    return Expected<TestFolder>::success(TestFolder{std::nullopt});
  }
  if(!relativePath.starts_with(INVALID_FOLDER)) {
    return notATestFile(relativePath);
  }
  const std::string_view belowInvalid = relativePath.substr(INVALID_FOLDER.size());
  const std::size_t slash = belowInvalid.find('/');
  const auto phase = parsePhase(belowInvalid.substr(0, slash));
  if(slash == std::string_view::npos || !phase) {
    return notATestFile(relativePath);
  }
  return Expected<TestFolder>::success(TestFolder{phase});
}

Phase markerPhaseOf(const TestFolder& folder) {
  return folder.invalidPhase.value_or(Phase::Analyzer);
}

} // namespace ipp::test
