#pragma once

#include <string_view>

namespace ipp::test {

/// Tells whether `codePoint` is whitespace in the sense of docs/entwurf.md, section 7, difference 2 (the characters for
/// which Java's `Character.isWhitespace` is true).
[[nodiscard]] bool isJavaWhitespace(char32_t codePoint);

/// Removes the whitespace (as in `isJavaWhitespace`) at the start and end of a UTF-8 line, like Java's
/// `String.strip()`. A byte that is not valid UTF-8 counts as a character that is not whitespace.
[[nodiscard]] std::string_view stripJavaWhitespace(std::string_view line);

} // namespace ipp::test
