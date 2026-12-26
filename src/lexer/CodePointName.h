#pragma once

#include <string>

namespace ipp::lexer {

/// The name of a character in messages: `U+` and its code point in upper-case hexadecimal digits, at least four, for
/// example `U+20AC`.
[[nodiscard]] std::string codePointName(char32_t codePoint);

} // namespace ipp::lexer
