#pragma once

#include <string_view>

namespace ipp::test {

/// Sagt, ob `codePoint` Leerraum im Sinn von Entwurf 7, Unterschied 2 ist (die Zeichen, für die Javas
/// `Character.isWhitespace` wahr ist).
[[nodiscard]] bool isJavaWhitespace(char32_t codePoint);

/// Entfernt den Leerraum (wie `isJavaWhitespace`) am Anfang und Ende einer UTF-8-Zeile, wie Javas `String.strip()`.
/// Ein Byte, das kein gültiges UTF-8 ist, zählt als Zeichen, das kein Leerraum ist.
[[nodiscard]] std::string_view stripJavaWhitespace(std::string_view line);

} // namespace ipp::test
