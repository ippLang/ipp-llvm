#include "Whitespace.h"

#include "Utf8.h"

#include <algorithm>
#include <array>

namespace ipp::test {
namespace {

/// Ein Bereich von Unicode-Zeichen, beide Grenzen eingeschlossen.
///
/// **Recherche:** Entwurf 7, Unterschied 2 (die Liste ist in Bereichen angegeben).
struct CodePointRange {
  const char32_t first;
  const char32_t last;
};

// The list of docs/entwurf.md, section 7, difference 2; U+00A0, U+2007 and U+202F are deliberately missing.
constexpr std::array<CodePointRange, 9> WHITESPACE_RANGES = {{
    {0x0009, 0x000D},
    {0x001C, 0x001F},
    {0x0020, 0x0020},
    {0x1680, 0x1680},
    {0x2000, 0x2006},
    {0x2008, 0x200A},
    {0x2028, 0x2029},
    {0x205F, 0x205F},
    {0x3000, 0x3000},
}};

} // namespace

bool isJavaWhitespace(char32_t codePoint) {
  return std::any_of(WHITESPACE_RANGES.begin(), WHITESPACE_RANGES.end(), [codePoint](const CodePointRange& range) {
    return codePoint >= range.first && codePoint <= range.last;
  });
}

std::string_view stripJavaWhitespace(std::string_view line) {
  std::size_t offset = 0;
  std::size_t keptStart = line.size();
  std::size_t keptEnd = 0;
  while(offset < line.size()) {
    const auto codePoint = decodeCodePoint(line, offset);
    const std::size_t byteCount = codePoint ? codePoint->byteCount : 1;
    if(!codePoint || !isJavaWhitespace(codePoint->value)) {
      keptStart = std::min(keptStart, offset);
      keptEnd = offset + byteCount;
    }
    offset += byteCount;
  }
  if(keptStart >= keptEnd) {
    return {};
  }
  return line.substr(keptStart, keptEnd - keptStart);
}

} // namespace ipp::test
