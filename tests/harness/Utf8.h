#pragma once

#include <cstddef>
#include <optional>
#include <string_view>

namespace ipp::test {

/// A Unicode character that was read from UTF-8 bytes, together with the number of its bytes.
///
/// **Sources:** RFC 3629, sections 3 and 4 (valid byte sequences: no overlong forms, no surrogates, at most U+10FFFF);
/// spec 1 (a `.ipp` file must be valid UTF-8).
struct CodePoint {
  const char32_t value;
  const std::size_t byteCount;
};

/// Reads the character that starts at byte `offset` of `text`; empty if the bytes there are not valid UTF-8.
[[nodiscard]] std::optional<CodePoint> decodeCodePoint(std::string_view text, std::size_t offset);

/// Tells whether `text` consists only of valid UTF-8 sequences.
[[nodiscard]] bool isValidUtf8(std::string_view text);

} // namespace ipp::test
