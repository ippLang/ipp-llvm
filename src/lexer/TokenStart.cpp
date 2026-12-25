#include "TokenStart.h"

#include "Comments.h"
#include "IdentifierReader.h"
#include "UnicodeCategories.h"

#include <string_view>

namespace ipp::lexer {
namespace {

constexpr std::size_t FULL_STOP_AND_DIGIT_LENGTH = 2;
// `u8` directly followed by `"` begins a string literal, not the keyword `u8` (spec 2.7).
constexpr std::string_view UTF8_STRING_START = "u8\"";

bool isAsciiDigit(char character) {
  return character >= '0' && character <= '9';
}

// `.` directly followed by a digit begins a floating-point literal of form 2 (spec 2.5, clarification).
bool atFullStopAndDigit(const SourceCursor& cursor) {
  const std::string_view upcoming = cursor.upcomingBytes(FULL_STOP_AND_DIGIT_LENGTH);
  return upcoming.size() == FULL_STOP_AND_DIGIT_LENGTH && upcoming.front() == '.' && isAsciiDigit(upcoming.back());
}

// Every character that is not a letter, `_`, unassigned or the start of a comment. `/` and `.` stand in the list of
// operators and punctuation: they begin one whenever they begin no comment and no number.
// NOLINTNEXTLINE(readability-function-size): dispatcher
TokenStart classifyCharacter(char32_t character) {
  switch(character) {
    case U' ':
    case U'\t':
    case U'\n':
    case U'\r': return TokenStart::Whitespace;
    case U'0':
    case U'1':
    case U'2':
    case U'3':
    case U'4':
    case U'5':
    case U'6':
    case U'7':
    case U'8':
    case U'9': return TokenStart::Number;
    case U'\'':
    case U'"': return TokenStart::CharacterOrString;
    case U'+':
    case U'-':
    case U'*':
    case U'/':
    case U'%':
    case U'=':
    case U'!':
    case U'<':
    case U'>':
    case U'&':
    case U'|':
    case U'^':
    case U'~':
    case U'@':
    case U'(':
    case U')':
    case U'{':
    case U'}':
    case U'[':
    case U']':
    case U',':
    case U';':
    case U'.':
    case U':':
    case U'?':
    case U'$': return TokenStart::OperatorOrPunctuation;
    case U'#': return TokenStart::DirectiveName;
    case U'\\': return TokenStart::Backslash;
    default: return TokenStart::NotPartOfAnyToken;
  }
}

} // namespace

TokenStart classifyTokenStart(const SourceCursor& cursor) {
  const char32_t character = cursor.current();
  if(cursor.startsWith(UTF8_STRING_START)) {
    return TokenStart::CharacterOrString;
  }
  if(isIdentifierStart(character)) {
    return TokenStart::IdentifierOrKeyword;
  }
  if(isUnassigned(character)) {
    return TokenStart::Unassigned;
  }
  if(atCommentStart(cursor)) {
    return TokenStart::Comment;
  }
  if(atFullStopAndDigit(cursor)) {
    return TokenStart::Number;
  }
  return classifyCharacter(character);
}

} // namespace ipp::lexer
