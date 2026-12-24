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

/// Liest das Zeichen, das bei Byte `offset` von `text` beginnt; leer, wenn die Bytes dort kein gültiges UTF-8 sind.
[[nodiscard]] std::optional<CodePoint> decodeCodePoint(std::string_view text, std::size_t offset);

/// Sagt, ob `text` nur aus gültigen UTF-8-Folgen besteht.
[[nodiscard]] bool isValidUtf8(std::string_view text);

} // namespace ipp::test
