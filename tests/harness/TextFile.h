#pragma once

#include <filesystem>
#include <optional>
#include <string>

namespace ipp::test {

/// Reads a whole file as bytes; empty if the file does not exist or cannot be read.
[[nodiscard]] std::optional<std::string> readTextFile(const std::filesystem::path& path);

} // namespace ipp::test
