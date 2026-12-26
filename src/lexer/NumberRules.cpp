#include "NumberRules.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <string>

namespace ipp::lexer {
namespace {

/// A form of integer literals with a prefix: the prefix and the digits that may follow it.
///
/// **Sources:** spec 2.4 (table of the forms).
struct PrefixedForm {
  const std::string_view prefix;
  const std::string_view digits;
};

constexpr auto PREFIXED_FORMS = std::to_array<PrefixedForm>({
    {HEXADECIMAL_PREFIX, "0123456789abcdefABCDEF"},
    {"0b", "01"},
    {"0o", "01234567"},
});
constexpr auto UPPER_CASE_PREFIXES = std::to_array<std::string_view>({"0X", "0B", "0O"});
constexpr std::string_view DECIMAL_DIGITS = "0123456789";
constexpr char SEPARATOR = '_';
constexpr std::string_view TWO_SEPARATORS = "__";
constexpr std::size_t DIGITS_PER_GROUP = 3;

constexpr std::string_view UPPER_CASE_PREFIX = "the prefixes 0x, 0b and 0o are written in lower case only";
constexpr std::string_view NO_DIGIT_BEHIND_PREFIX = "a prefix must be followed by at least one digit of its form";
constexpr std::string_view NO_DIGIT_IN_EXPONENT = "the e of an exponent and its sign must be followed by a digit";
constexpr std::string_view SEPARATOR_NOT_BETWEEN_DIGITS = "_ stands only directly between two digits";
constexpr std::string_view SEPARATOR_OFF_GROUP_BOUNDARY =
    "in a decimal literal _ stands only between groups of three digits, counted from the point or, before the point "
    "and in the exponent, from the last digit of that part";
constexpr std::string_view CHARACTER_BEHIND_LITERAL =
    "a letter, a digit or . must not stand directly behind a number literal";

/// The parts of a decimal literal: its three digit parts (each with its `_`; empty if the literal does not have it),
/// whether it has the `e` of an exponent, and everything behind the last character that can belong to the literal.
///
/// **Sources:** spec 2.4 (*Decimal literals*: the three digit parts), spec 2.5 (forms 1 and 2, exponent, suffix `f`).
struct DecimalParts {
  const std::string_view beforePoint;
  const std::string_view afterPoint;
  const bool hasExponent;
  const std::string_view exponent;
  const std::string_view behindLiteral;
};

const PrefixedForm* prefixedFormOf(std::string_view text) {
  const auto* const form = std::find_if(PREFIXED_FORMS.begin(), PREFIXED_FORMS.end(),
                                        [text](const auto& candidate) { return text.starts_with(candidate.prefix); });
  return form == PREFIXED_FORMS.end() ? nullptr : form;
}

bool hasUpperCasePrefix(std::string_view text) {
  return std::any_of(UPPER_CASE_PREFIXES.begin(), UPPER_CASE_PREFIXES.end(),
                     [text](std::string_view prefix) { return text.starts_with(prefix); });
}

// Removes the longest sequence of `digits` and `_` at the start of `rest` and returns it.
std::string_view takeDigitPart(std::string_view& rest, std::string_view digits) {
  const auto* const end = std::find_if_not(rest.begin(), rest.end(), [digits](char character) {
    return character == SEPARATOR || digits.find(character) != std::string_view::npos;
  });
  const std::string_view digitPart = rest.substr(0, static_cast<std::size_t>(end - rest.begin()));
  rest.remove_prefix(digitPart.size());
  return digitPart;
}

// Removes the first character of `rest` if it is one of `characters`, and tells whether it was.
bool takeOneOf(std::string_view& rest, std::string_view characters) {
  if(rest.empty() || characters.find(rest.front()) == std::string_view::npos) {
    return false;
  }
  rest.remove_prefix(1);
  return true;
}

DecimalParts splitDecimal(std::string_view rest) {
  const std::string_view beforePoint = takeDigitPart(rest, DECIMAL_DIGITS);
  const std::string_view afterPoint = takeOneOf(rest, ".") ? takeDigitPart(rest, DECIMAL_DIGITS) : "";
  const bool hasExponent = takeOneOf(rest, "e");
  if(hasExponent) {
    takeOneOf(rest, "+-");
  }
  const std::string_view exponent = hasExponent ? takeDigitPart(rest, DECIMAL_DIGITS) : "";
  takeOneOf(rest, "f");
  return DecimalParts{beforePoint, afterPoint, hasExponent, exponent, rest};
}

bool everySeparatorIsBetweenDigits(std::string_view digitPart) {
  return !digitPart.starts_with(SEPARATOR) && !digitPart.ends_with(SEPARATOR) &&
         digitPart.find(TWO_SEPARATORS) == std::string_view::npos;
}

// The groups are counted from the first character of `digitPart`.
bool everySeparatorIsBehindWholeGroups(std::string_view digitPart) {
  std::size_t digitCount = 0;
  for(const char character : digitPart) {
    if(character != SEPARATOR) {
      ++digitCount;
    }
    else if(digitCount % DIGITS_PER_GROUP != 0) {
      return false;
    }
  }
  return true;
}

// Behind the point the groups are counted from the point, in the other two digit parts from their last digit.
bool everySeparatorIsAtAGroupBoundary(const DecimalParts& parts) {
  const std::string beforePointFromItsEnd(parts.beforePoint.rbegin(), parts.beforePoint.rend());
  const std::string exponentFromItsEnd(parts.exponent.rbegin(), parts.exponent.rend());
  return everySeparatorIsBehindWholeGroups(beforePointFromItsEnd) &&
         everySeparatorIsBehindWholeGroups(parts.afterPoint) && everySeparatorIsBehindWholeGroups(exponentFromItsEnd);
}

std::optional<std::string_view> findBrokenPrefixedRule(std::string_view text, const PrefixedForm& form) {
  std::string_view rest = text.substr(form.prefix.size());
  const std::string_view digitPart = takeDigitPart(rest, form.digits);
  if(digitPart.empty()) {
    return NO_DIGIT_BEHIND_PREFIX;
  }
  if(!everySeparatorIsBetweenDigits(digitPart)) {
    return SEPARATOR_NOT_BETWEEN_DIGITS;
  }
  if(!rest.empty()) {
    return CHARACTER_BEHIND_LITERAL;
  }
  return std::nullopt;
}

std::optional<std::string_view> findBrokenDecimalRule(const DecimalParts& parts) {
  if(!everySeparatorIsBetweenDigits(parts.beforePoint) || !everySeparatorIsBetweenDigits(parts.afterPoint) ||
     !everySeparatorIsBetweenDigits(parts.exponent)) {
    return SEPARATOR_NOT_BETWEEN_DIGITS;
  }
  if(!everySeparatorIsAtAGroupBoundary(parts)) {
    return SEPARATOR_OFF_GROUP_BOUNDARY;
  }
  if(parts.hasExponent && parts.exponent.empty()) {
    return NO_DIGIT_IN_EXPONENT;
  }
  if(!parts.behindLiteral.empty() && !parts.behindLiteral.starts_with(SEPARATOR)) {
    return CHARACTER_BEHIND_LITERAL;
  }
  return std::nullopt;
}

} // namespace

TokenKind numberKindOf(std::string_view text) {
  // Without a prefix, only a floating-point literal has a point, an exponent or the suffix `f` (spec 2.5, form 1).
  const bool isInteger = prefixedFormOf(text) != nullptr || text.find_first_of(".ef") == std::string_view::npos;
  return isInteger ? TokenKind::IntegerLiteral : TokenKind::FloatingPointLiteral;
}

std::optional<std::string_view> findBrokenNumberRule(std::string_view text) {
  if(hasUpperCasePrefix(text)) {
    return UPPER_CASE_PREFIX;
  }
  if(const PrefixedForm* const form = prefixedFormOf(text)) {
    return findBrokenPrefixedRule(text, *form);
  }
  return findBrokenDecimalRule(splitDecimal(text));
}

bool hasSeparatorBehindSuffix(std::string_view text) {
  // If `splitDecimal` takes no suffix `f`, `behindLiteral` begins where a digit part (maybe an empty one) ends, and a
  // digit part never ends before a `_`. So a `_` at the start of `behindLiteral` stands directly behind the suffix `f`.
  // In a literal with a prefix, `behindLiteral` begins with the letter of the prefix.
  return splitDecimal(text).behindLiteral.starts_with(SEPARATOR);
}

// strtod and strtof round as spec 2.5 says (to the nearest value, half to even), read the point `.` because the
// compiler never changes the locale, and stop before the suffix `f`. Their time grows linearly with the literal.
bool roundsToInfinity(std::string_view text) {
  if(numberKindOf(text) != TokenKind::FloatingPointLiteral) {
    return false;
  }
  std::string digits(text);
  std::erase(digits, SEPARATOR);
  const bool isSinglePrecision = digits.ends_with('f');
  return isSinglePrecision ? std::isinf(std::strtof(digits.c_str(), nullptr))
                           : std::isinf(std::strtod(digits.c_str(), nullptr));
}

} // namespace ipp::lexer
