#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {

/// Teilt einen Text in Zeilen ohne ihre Zeilenumbrüche. Ein Zeilenumbruch ist U+000A, U+000D U+000A oder ein U+000D,
/// auf das kein U+000A folgt (Spec 1, wie Javas `BufferedReader.readLine` in `Files.readAllLines`). Ein Zeilenumbruch
/// ganz am Ende beginnt keine weitere Zeile.
[[nodiscard]] std::vector<std::string> splitLines(std::string_view text);

} // namespace ipp::test
