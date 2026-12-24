#pragma once

#include <filesystem>
#include <optional>
#include <string>

namespace ipp::test {

/// Liest eine ganze Datei als Bytes; leer, wenn die Datei fehlt oder nicht lesbar ist.
[[nodiscard]] std::optional<std::string> readTextFile(const std::filesystem::path& path);

} // namespace ipp::test
