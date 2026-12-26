#include "QuotedLiteralChecks.h"

#include "lexer/QuotedLiteralReader.h"
#include "lexer/QuotedLiteralRules.h"
#include "lexer/SourceCursor.h"

namespace ipp::test {

std::string QuotedKind::literalWith(std::string_view content) const {
  return opening + std::string(content) + closing;
}

testing::AssertionResult isMalformedCharacter(std::string_view literal, std::string_view brokenRule) {
  return isOneErrorWithMessage(literal, "malformed character literal: " + std::string(brokenRule));
}

testing::AssertionResult isMalformedString(std::string_view literal, std::string_view brokenRule) {
  return isOneErrorWithMessage(literal, "malformed regular string literal: " + std::string(brokenRule));
}

testing::AssertionResult isMalformedTextBlock(std::string_view literal, std::string_view brokenRule) {
  return isOneErrorWithMessage(literal, "malformed text block: " + std::string(brokenRule));
}

std::optional<std::string_view> brokenRuleAtTheStartOf(std::string_view text) {
  lexer::SourceCursor cursor(text);
  while(cursor.atLineBreak()) {
    cursor.advance();
  }
  const std::vector<lexer::QuotedLiteralError> errors =
      lexer::findQuotedLiteralErrors(lexer::readQuotedLiteral(cursor));
  return errors.empty() ? std::nullopt : std::optional(errors.front().brokenRule);
}

} // namespace ipp::test
