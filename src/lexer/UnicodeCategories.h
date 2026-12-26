#pragma once

namespace ipp::lexer {

/// Tells whether `codePoint` is a letter of spec 2.2: general category Lu, Ll, Lt, Lm or Lo in Unicode 15.0.0.
[[nodiscard]] bool isLetter(char32_t codePoint);

/// Tells whether `codePoint` is unassigned (general category Cn) in Unicode 15.0.0.
[[nodiscard]] bool isUnassigned(char32_t codePoint);

} // namespace ipp::lexer
