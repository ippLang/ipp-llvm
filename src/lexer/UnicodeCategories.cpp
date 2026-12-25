#include "UnicodeCategories.h"

#include "UnicodeTables.h"

#include <algorithm>
#include <iterator>
#include <span>

namespace ipp::lexer {
namespace {

// The ranges are sorted and do not overlap (scripts/generate-unicode-tables.py merges them), so a binary search finds
// the only range that can contain the code point: the last one that starts at or before it.
bool containsCodePoint(std::span<const CodePointRange> ranges, char32_t codePoint) {
  const auto rangeAfter =
      std::upper_bound(ranges.begin(), ranges.end(), codePoint,
                       [](char32_t value, const CodePointRange& range) { return value < range.first; });
  return rangeAfter != ranges.begin() && codePoint <= std::prev(rangeAfter)->last;
}

} // namespace

bool isLetter(char32_t codePoint) {
  return containsCodePoint(LETTER_RANGES, codePoint);
}

bool isUnassigned(char32_t codePoint) {
  return containsCodePoint(UNASSIGNED_RANGES, codePoint);
}

} // namespace ipp::lexer
