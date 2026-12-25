#include "EscapeSequences.h"

#include <cstddef>
#include <string_view>

namespace ipp::lexer {
namespace {

// The characters that form an escape sequence together with the `\` before them (spec 2.8).
constexpr std::string_view SINGLE_CHARACTER_ESCAPES = "ntr0\\\"'";
constexpr char UNICODE_ESCAPE_LETTER = 'u';
// The digits of a hexadecimal literal, in upper and lower case (spec 2.4 and 2.8).
constexpr std::string_view HEXADECIMAL_DIGITS = "0123456789abcdefABCDEF";
// The `u` and exactly 4 hexadecimal digits (spec 2.8).
constexpr std::size_t UNICODE_ESCAPE_LENGTH = 5;

bool atSingleCharacterEscape(const SourceCursor& cursor) {
  const std::string_view upcoming = cursor.upcomingBytes(1);
  return !upcoming.empty() && SINGLE_CHARACTER_ESCAPES.find(upcoming.front()) != std::string_view::npos;
}

bool atUnicodeEscape(const SourceCursor& cursor) {
  const std::string_view upcoming = cursor.upcomingBytes(UNICODE_ESCAPE_LENGTH);
  return upcoming.size() == UNICODE_ESCAPE_LENGTH && upcoming.front() == UNICODE_ESCAPE_LETTER &&
         upcoming.find_first_not_of(HEXADECIMAL_DIGITS, 1) == std::string_view::npos;
}

} // namespace

EscapeForm readEscapeSequence(SourceCursor& cursor, QuotedForm form) {
  cursor.advance();
  if(atSingleCharacterEscape(cursor) || (cursor.atLineBreak() && form == QuotedForm::RegularString)) {
    cursor.advance();
    return EscapeForm::WellFormed;
  }
  if(atUnicodeEscape(cursor)) {
    cursor.skip(cursor.upcomingBytes(UNICODE_ESCAPE_LENGTH));
    return EscapeForm::WellFormed;
  }
  return EscapeForm::Malformed;
}

} // namespace ipp::lexer
