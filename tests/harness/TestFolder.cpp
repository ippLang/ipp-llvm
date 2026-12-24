#include "TestFolder.h"

#include <string>

namespace ipp::test {
namespace {

constexpr std::string_view VALID_FOLDER = "valid/";
constexpr std::string_view INVALID_FOLDER = "invalid/";
constexpr std::string_view FILE_EXTENSION = ".ipp";
constexpr char PATH_SEPARATOR = '/';

Expected<TestFolder> notATestFile(std::string_view relativePath) {
  return Expected<TestFolder>::failure("'" + std::string(relativePath) +
                                       "' is not a .ipp file under valid/ or invalid/<phase>/");
}

Expected<TestFolder> invalidTestFolderOf(std::string_view relativePath) {
  const std::string_view belowInvalid = relativePath.substr(INVALID_FOLDER.size());
  const std::size_t separator = belowInvalid.find(PATH_SEPARATOR);
  const auto phase = parsePhase(belowInvalid.substr(0, separator));
  if(separator == std::string_view::npos || !phase) {
    return notATestFile(relativePath);
  }
  return Expected<TestFolder>::success(TestFolder{phase});
}

} // namespace

Expected<TestFolder> testFolderOf(std::string_view relativePath) {
  if(!relativePath.ends_with(FILE_EXTENSION)) {
    return notATestFile(relativePath);
  }
  if(relativePath.starts_with(INVALID_FOLDER)) {
    return invalidTestFolderOf(relativePath);
  }
  if(relativePath.starts_with(VALID_FOLDER)) {
    return Expected<TestFolder>::success(TestFolder{std::nullopt});
  }
  return notATestFile(relativePath);
}

} // namespace ipp::test
