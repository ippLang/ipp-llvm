#include "Utf8Decoder.h"

#include <algorithm>
#include <array>

namespace ipp::lexer {
namespace {

/// One row of table 3-7 of the Unicode Standard: the allowed first and second byte of a well-formed UTF-8 sequence,
/// the bits of the first byte that belong to the code point, and the length of the sequence.
///
/// **Sources:** The Unicode Standard 15.0, section 3.9, table 3-7 (well-formed UTF-8 byte sequences) and definition
/// D92 (UTF-8 encoding form, bit distribution).
struct WellFormedSequence {
  const unsigned char firstLow;
  const unsigned char firstHigh;
  const unsigned char secondLow;
  const unsigned char secondHigh;
  const unsigned char firstPayloadMask;
  const std::size_t byteCount;
};

constexpr std::size_t WELL_FORMED_SEQUENCE_COUNT = 9;
// The second byte of a one-byte sequence does not exist; its range is never read.
constexpr std::array<WellFormedSequence, WELL_FORMED_SEQUENCE_COUNT> WELL_FORMED_SEQUENCES = {{
    {0x00, 0x7F, 0x00, 0x00, 0x7F, 1},
    {0xC2, 0xDF, 0x80, 0xBF, 0x1F, 2},
    {0xE0, 0xE0, 0xA0, 0xBF, 0x0F, 3},
    {0xE1, 0xEC, 0x80, 0xBF, 0x0F, 3},
    {0xED, 0xED, 0x80, 0x9F, 0x0F, 3},
    {0xEE, 0xEF, 0x80, 0xBF, 0x0F, 3},
    {0xF0, 0xF0, 0x90, 0xBF, 0x07, 4},
    {0xF1, 0xF3, 0x80, 0xBF, 0x07, 4},
    {0xF4, 0xF4, 0x80, 0x8F, 0x07, 4},
}};

// The third and fourth byte of a sequence: 80..BF (table 3-7). Each contributes its low 6 bits to the code point.
constexpr unsigned char CONTINUATION_LOW = 0x80;
constexpr unsigned char CONTINUATION_HIGH = 0xBF;
constexpr unsigned char CONTINUATION_PAYLOAD_MASK = 0x3F;
constexpr unsigned CONTINUATION_PAYLOAD_BITS = 6;

unsigned char byteAt(std::string_view bytes, std::size_t offset) {
  return static_cast<unsigned char>(bytes[offset]);
}

const WellFormedSequence* sequenceStartingWith(unsigned char firstByte) {
  const auto* const sequence =
      std::find_if(WELL_FORMED_SEQUENCES.begin(), WELL_FORMED_SEQUENCES.end(), [firstByte](const auto& candidate) {
        return firstByte >= candidate.firstLow && firstByte <= candidate.firstHigh;
      });
  return sequence == WELL_FORMED_SEQUENCES.end() ? nullptr : sequence;
}

bool isAllowedFollowingByte(const WellFormedSequence& sequence, std::size_t index, unsigned char byte) {
  const bool isSecondByte = index == 1;
  const unsigned char low = isSecondByte ? sequence.secondLow : CONTINUATION_LOW;
  const unsigned char high = isSecondByte ? sequence.secondHigh : CONTINUATION_HIGH;
  return byte >= low && byte <= high;
}

} // namespace

std::optional<DecodedCharacter> decodeUtf8(std::string_view bytes, std::size_t offset) {
  if(offset >= bytes.size()) {
    return std::nullopt;
  }
  const WellFormedSequence* const sequence = sequenceStartingWith(byteAt(bytes, offset));
  if(sequence == nullptr || bytes.size() - offset < sequence->byteCount) {
    return std::nullopt;
  }
  char32_t codePoint = byteAt(bytes, offset) & sequence->firstPayloadMask;
  for(std::size_t index = 1; index < sequence->byteCount; ++index) {
    const unsigned char followingByte = byteAt(bytes, offset + index);
    if(!isAllowedFollowingByte(*sequence, index, followingByte)) {
      return std::nullopt;
    }
    codePoint = (codePoint << CONTINUATION_PAYLOAD_BITS) | (followingByte & CONTINUATION_PAYLOAD_MASK);
  }
  return DecodedCharacter{codePoint, sequence->byteCount};
}

std::optional<std::size_t> findInvalidUtf8(std::string_view bytes) {
  std::size_t offset = 0;
  while(offset < bytes.size()) {
    const auto character = decodeUtf8(bytes, offset);
    if(!character) {
      return offset;
    }
    offset += character->byteCount;
  }
  return std::nullopt;
}

} // namespace ipp::lexer
