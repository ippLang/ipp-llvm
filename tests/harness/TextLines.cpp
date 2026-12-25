#include "TextLines.h"

#include <cstddef>

namespace ipp::test {
namespace {

constexpr std::size_t CARRIAGE_RETURN_LINE_FEED_LENGTH = 2;

std::size_t lineBreakLength(std::string_view text, std::size_t offset) {
  const bool isCarriageReturnLineFeed = text.substr(offset).starts_with("\r\n");
  if(isCarriageReturnLineFeed) {
    return CARRIAGE_RETURN_LINE_FEED_LENGTH;
  }
  return text[offset] == '\n' || text[offset] == '\r' ? 1 : 0;
}

} // namespace

std::vector<std::string> splitLines(std::string_view text) {
  std::vector<std::string> lines;
  std::size_t lineStart = 0;
  std::size_t offset = 0;
  while(offset < text.size()) {
    const std::size_t breakLength = lineBreakLength(text, offset);
    if(breakLength == 0) {
      ++offset;
      continue;
    }
    lines.emplace_back(text.substr(lineStart, offset - lineStart));
    offset += breakLength;
    lineStart = offset;
  }
  if(lineStart < text.size()) {
    lines.emplace_back(text.substr(lineStart));
  }
  return lines;
}

} // namespace ipp::test
