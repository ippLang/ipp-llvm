#include "Utf8.h"

#include <algorithm>
#include <array>

namespace ipp::test {
namespace {

constexpr char32_t LARGEST_CODE_POINT = 0x10FFFF;
constexpr char32_t FIRST_SURROGATE = 0xD800;
constexpr char32_t LAST_SURROGATE = 0xDFFF;
constexpr unsigned char CONTINUATION_MASK = 0xC0;
constexpr unsigned char CONTINUATION_TAG = 0x80;
constexpr unsigned char CONTINUATION_PAYLOAD = 0x3F;
constexpr unsigned CONTINUATION_PAYLOAD_BITS = 6;

/// Form eines ersten Bytes einer UTF-8-Folge: Maske, Kennung, Länge der Folge und kleinster erlaubter Wert.
///
/// **Recherche:** RFC 3629, Abschnitt 3 (Tabelle der Byte-Folgen) und Abschnitt 10 (überlange Formen).
struct LeadByteForm {
  const unsigned char mask;
  const unsigned char tag;
  const std::size_t byteCount;
  const char32_t smallestValue;
};

constexpr std::array<LeadByteForm, 4> LEAD_BYTE_FORMS = {{
    {0x80, 0x00, 1, 0x0},
    {0xE0, 0xC0, 2, 0x80},
    {0xF0, 0xE0, 3, 0x800},
    {0xF8, 0xF0, 4, 0x10000},
}};

const LeadByteForm* leadByteFormOf(unsigned char leadByte) {
  const auto* const form =
      std::find_if(LEAD_BYTE_FORMS.begin(), LEAD_BYTE_FORMS.end(),
                   [leadByte](const LeadByteForm& candidate) { return (leadByte & candidate.mask) == candidate.tag; });
  return form == LEAD_BYTE_FORMS.end() ? nullptr : form;
}

bool isAllowedValue(char32_t value, const LeadByteForm& form) {
  const bool isSurrogate = value >= FIRST_SURROGATE && value <= LAST_SURROGATE;
  return value >= form.smallestValue && value <= LARGEST_CODE_POINT && !isSurrogate;
}

} // namespace

std::optional<CodePoint> decodeCodePoint(std::string_view text, std::size_t offset) {
  if(offset >= text.size()) {
    return std::nullopt;
  }
  const auto leadByte = static_cast<unsigned char>(text[offset]);
  const LeadByteForm* const form = leadByteFormOf(leadByte);
  if(form == nullptr || offset + form->byteCount > text.size()) {
    return std::nullopt;
  }
  char32_t value = leadByte & static_cast<unsigned char>(~form->mask);
  for(std::size_t i = 1; i < form->byteCount; ++i) {
    const auto nextByte = static_cast<unsigned char>(text[offset + i]);
    if((nextByte & CONTINUATION_MASK) != CONTINUATION_TAG) {
      return std::nullopt;
    }
    value = (value << CONTINUATION_PAYLOAD_BITS) | (nextByte & CONTINUATION_PAYLOAD);
  }
  if(!isAllowedValue(value, *form)) {
    return std::nullopt;
  }
  return CodePoint{value, form->byteCount};
}

bool isValidUtf8(std::string_view text) {
  std::size_t offset = 0;
  while(offset < text.size()) {
    const auto codePoint = decodeCodePoint(text, offset);
    if(!codePoint) {
      return false;
    }
    offset += codePoint->byteCount;
  }
  return true;
}

} // namespace ipp::test
