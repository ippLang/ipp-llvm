#include "TextFile.h"

#include <fstream>
#include <sstream>

namespace ipp::test {

std::optional<std::string> readTextFile(const std::filesystem::path& path) {
  std::ifstream input(path, std::ios::binary);
  if(!input) {
    return std::nullopt;
  }
  std::ostringstream content;
  content << input.rdbuf();
  if(input.bad()) {
    return std::nullopt;
  }
  return content.str();
}

} // namespace ipp::test
