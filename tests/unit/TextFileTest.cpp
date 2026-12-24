// Tests des Lesens einer ganzen Datei als Bytes.

#include "TextFile.h"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>

namespace ipp::test {
namespace {

TEST(TextFile, existingFileIsReadAsBytes) {
  const std::filesystem::path folder(IPP_TEST_SCRATCH_DIR);
  std::filesystem::create_directories(folder);
  const auto path = folder / "existing-file.txt";
  std::ofstream(path, std::ios::binary) << "M0\r\n";
  EXPECT_EQ(readTextFile(path), std::optional<std::string>("M0\r\n"));
}

TEST(TextFile, missingFileIsEmpty) {
  EXPECT_FALSE(readTextFile(std::filesystem::path(IPP_TEST_SCRATCH_DIR) / "missing-file.txt").has_value());
}

} // namespace
} // namespace ipp::test
