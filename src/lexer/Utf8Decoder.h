#pragma once

#include <cstddef>
#include <optional>
#include <string_view>

namespace ipp::lexer {

/// A Unicode character read from UTF-8 bytes, with the number of its bytes.
///
/// **Sources:** The Unicode Standard 15.0, section 3.9, table 3-7 (well-formed UTF-8 byte sequences: no overlong
/// forms, no surrogates, nothing above U+10FFFF); spec 1 (a module is valid UTF-8).
struct DecodedCharacter {
  const char32_t codePoint;
  const std::size_t byteCount;
};

/// Reads the character that starts at byte `offset` of `bytes`; empty if no well-formed UTF-8 sequence starts there
/// (also at the end of `bytes`).
[[nodiscard]] std::optional<DecodedCharacter> decodeUtf8(std::string_view bytes, std::size_t offset);

/// The byte offset of the first byte of `bytes` that does not start a well-formed UTF-8 sequence; empty if `bytes` is
/// valid UTF-8.
[[nodiscard]] std::optional<std::size_t> findInvalidUtf8(std::string_view bytes);

} // namespace ipp::lexer
