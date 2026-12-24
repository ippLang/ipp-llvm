#pragma once

#include <cstddef>
#include <optional>
#include <string_view>

namespace ipp::test {

/// Ein Unicode-Zeichen, das aus UTF-8-Bytes gelesen wurde, zusammen mit der Zahl seiner Bytes.
///
/// **Recherche:** RFC 3629, Abschnitte 3 und 4 (gültige Byte-Folgen: keine überlangen Formen, keine Surrogate,
/// höchstens U+10FFFF); Spec 1 (eine `.ipp`-Datei muss gültiges UTF-8 sein).
struct CodePoint {
  const char32_t value;
  const std::size_t byteCount;
};

/// Reads the code point that starts at byte `offset` of `text`; empty if the bytes there are not valid UTF-8.
[[nodiscard]] std::optional<CodePoint> decodeCodePoint(std::string_view text, std::size_t offset);

/// Tells whether `text` consists of valid UTF-8 byte sequences only.
[[nodiscard]] bool isValidUtf8(std::string_view text);

} // namespace ipp::test
