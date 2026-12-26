#include "QuotedLiteralRules.h"

#include <llvm/Support/ErrorHandling.h>

#include <algorithm>
#include <optional>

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

// Tells whether something else than spaces and tabs stands between the opening `"""` and the end of that line (spec
// 2.7); closing quotes on that line count as well.
bool hasTextBehindOpeningQuotes(const QuotedLiteral& textBlock) {
  const int openingLine = textBlock.token.start.line;
  const bool closesOnTheOpeningLine = textBlock.end == QuotedEnd::Closed && textBlock.token.end.line == openingLine;
  const bool hasOtherPartOnTheOpeningLine =
      std::any_of(textBlock.parts.begin(), textBlock.parts.end(), [openingLine](const QuotedPart& part) {
        return part.line == openingLine && SPACES_AND_LINE_BREAKS.find(part.codePoint) == std::u32string_view::npos;
      });
  return closesOnTheOpeningLine || hasOtherPartOnTheOpeningLine;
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

std::optional<std::string_view> findBrokenTextBlockRule(const QuotedLiteral& literal) {
  if(hasTextBehindOpeningQuotes(literal)) {
    return TEXT_BEHIND_OPENING_QUOTES;
  }
  if(literal.end == QuotedEnd::Unclosed) {
    return TEXT_BLOCK_NOT_CLOSED;
  }
  return std::nullopt;
}

// The rule whose error stands on the line of the opening quotes, at most one for each literal; empty if `literal`
// breaks none. A `\` that begins no escape sequence breaks such a rule in a closed character literal and, as text
// behind an opening `"""`, in a text block (docs/fragen.md, S5). `findQuotedLiteralErrors` finds every other one that
// is an error.
std::optional<std::string_view> findRuleBrokenAtTheOpeningQuotes(const QuotedLiteral& literal) {
  switch(literal.form) {
    case QuotedForm::Character: return findBrokenCharacterRule(literal);
    case QuotedForm::RegularString:
      return literal.end == QuotedEnd::Unclosed ? std::optional(STRING_NOT_CLOSED) : std::nullopt;
    case QuotedForm::TextBlock: return findBrokenTextBlockRule(literal);
  }
  llvm_unreachable("every QuotedForm has its rules");
}

} // namespace

std::vector<QuotedLiteralError> findQuotedLiteralErrors(const QuotedLiteral& literal) {
  const int openingLine = literal.token.start.line;
  std::vector<QuotedLiteralError> errors;
  if(const auto brokenRule = findRuleBrokenAtTheOpeningQuotes(literal)) {
    errors.push_back(QuotedLiteralError{openingLine, *brokenRule});
  }
  if(literal.end == QuotedEnd::Unclosed) {
    return errors;
  }
  // An error at the opening quotes stands for everything wrong on their line (docs/fragen.md, S5 for a text block, the
  // consequence under S16 for a character literal).
  const int lastReportedLine = errors.empty() ? 0 : openingLine;
  for(const QuotedPart& part : literal.parts) {
    if(part.isMalformedEscape && part.line > lastReportedLine) {
      errors.push_back(QuotedLiteralError{part.line, MALFORMED_ESCAPE});
    }
  }
  return errors;
}

} // namespace ipp::lexer
