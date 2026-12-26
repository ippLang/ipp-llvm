#pragma once

namespace ipp::lexer {

/// Tells whether `codePoint` is a letter of spec 2.2: general category Lu, Ll, Lt, Lm or Lo in Unicode 15.0.0, also if
/// a later version of Unicode has more letters (docs/fragen.md, S6).
[[nodiscard]] bool isLetter(char32_t codePoint);

} // namespace ipp::lexer
