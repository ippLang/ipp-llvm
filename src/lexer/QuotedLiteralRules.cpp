#include "QuotedLiteralRules.h"

#include <llvm/Support/ErrorHandling.h>

#include <algorithm>

namespace ipp::lexer {
namespace {

// The highest character that is a single UTF-16 code unit (spec 2.6).
constexpr char32_t HIGHEST_SINGLE_CODE_UNIT = 0xFFFF;
// What may stand between the opening quotes of a text block and the end of their line, and the characters that begin a
// line break (spec 1 and 2.7).
constexpr std::u32string_view SPACES_AND_LINE_BREAKS = U" \t\n\r";

constexpr std::string_view CHARACTER_NOT_CLOSED = "it is not closed by ' before the end of its line";
constexpr std::string_view STRING_NOT_CLOSED = "it is not closed by \" before the end of its line";
constexpr std::string_view TEXT_BLOCK_NOT_CLOSED = "it is not closed by \"\"\" before the end of the file";
constexpr std::string_view NO_CHARACTER = "there must be one character or one escape sequence between the quotes";
constexpr std::string_view SEVERAL_CHARACTERS =
    "there must be only one character or one escape sequence between the quotes";
constexpr std::string_view SEVERAL_CODE_UNITS = "a character above U+FFFF is not a single UTF-16 code unit";
constexpr std::string_view TEXT_BEHIND_OPENING_QUOTES =
    "only spaces and tabs may stand between the opening \"\"\" and the end of its line";
constexpr std::string_view MALFORMED_ESCAPE =
    "a \\ must be followed by n, t, r, 0, \\, \", ', by u and 4 hexadecimal digits or, only in a regular string "
    "literal, by a line break";

bool hasMalformedEscape(const QuotedLiteral& literal) {
  return std::any_of(literal.parts.begin(), literal.parts.end(),
                     [](const QuotedPart& part) { return part.isMalformedEscape; });
}

std::optional<std::string_view> findBrokenCharacterRule(const QuotedLiteral& literal) {
  if(literal.end == QuotedEnd::Unclosed) {
    return CHARACTER_NOT_CLOSED;
  }
  if(literal.parts.empty()) {
    return NO_CHARACTER;
  }
  if(hasMalformedEscape(literal)) {
    return MALFORMED_ESCAPE;
  }
  if(literal.parts.size() > 1) {
    return SEVERAL_CHARACTERS;
  }
  if(literal.parts.front().codePoint > HIGHEST_SINGLE_CODE_UNIT) {
    return SEVERAL_CODE_UNITS;
  }
  return std::nullopt;
}

std::optional<std::string_view> findBrokenStringRule(const QuotedLiteral& literal) {
  if(literal.end == QuotedEnd::Unclosed) {
    return STRING_NOT_CLOSED;
  }
  if(hasMalformedEscape(literal)) {
    return MALFORMED_ESCAPE;
  }
  return std::nullopt;
}

std::optional<std::string_view> findBrokenTextBlockRule(const QuotedLiteral& literal) {
  if(hasTextBehindOpeningQuotes(literal)) {
    return TEXT_BEHIND_OPENING_QUOTES;
  }
  if(literal.end == QuotedEnd::Unclosed) {
    return TEXT_BLOCK_NOT_CLOSED;
  }
  if(hasMalformedEscape(literal)) {
    return MALFORMED_ESCAPE;
  }
  return std::nullopt;
}

} // namespace

// NOLINTNEXTLINE(readability-function-size): dispatcher
std::optional<std::string_view> findBrokenQuotedRule(const QuotedLiteral& literal) {
  switch(literal.form) {
    case QuotedForm::Character: return findBrokenCharacterRule(literal);
    case QuotedForm::RegularString: return findBrokenStringRule(literal);
    case QuotedForm::TextBlock: return findBrokenTextBlockRule(literal);
  }
  llvm_unreachable("every QuotedForm has its rules");
}

bool hasTextBehindOpeningQuotes(const QuotedLiteral& literal) {
  const int openingLine = literal.token.start.line;
  const bool closesOnTheOpeningLine = literal.end == QuotedEnd::Closed && literal.token.end.line == openingLine;
  const bool hasOtherPartOnTheOpeningLine =
      std::any_of(literal.parts.begin(), literal.parts.end(), [openingLine](const QuotedPart& part) {
        return part.line == openingLine && SPACES_AND_LINE_BREAKS.find(part.codePoint) == std::u32string_view::npos;
      });
  return literal.form == QuotedForm::TextBlock && (closesOnTheOpeningLine || hasOtherPartOnTheOpeningLine);
}

bool hasMalformedEscapeOnALaterLine(const QuotedLiteral& literal) {
  const int openingLine = literal.token.start.line;
  return std::any_of(literal.parts.begin(), literal.parts.end(), [openingLine](const QuotedPart& part) {
    return part.isMalformedEscape && part.line > openingLine;
  });
}

} // namespace ipp::lexer
