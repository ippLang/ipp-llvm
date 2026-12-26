#pragma once

namespace ipp::lexer {

/// A range of Unicode code points from `first` to `last`, both included.
///
/// **Sources:** Unicode Character Database 15.0.0, DerivedGeneralCategory.txt (its lines name ranges
/// `<first>..<last>`); docs/fragen.md, S6 (letters are those of Unicode 15.0).
struct CodePointRange {
  const char32_t first;
  const char32_t last;
};

} // namespace ipp::lexer
