#include "QuotedLiteralReader.h"

#include "EscapeSequences.h"

#include <llvm/Support/ErrorHandling.h>

#include <array>
#include <string>
#include <string_view>
#include <utility>

namespace ipp::lexer {
namespace {

/// The quotes that begin and end a literal, its form and its token kind.
///
/// **Sources:** spec 2.6 (character literals), spec 2.7 (table of the string literals).
struct QuotedLiteralQuotes {
  const std::string_view opening;
  const std::string_view closing;
  const QuotedForm form;
  const TokenKind kind;
};

// Where two openings begin alike, the longer one stands first.
constexpr auto QUOTES = std::to_array<QuotedLiteralQuotes>({
    {"u8\"\"\"", "\"\"\"", QuotedForm::TextBlock, TokenKind::Utf8TextBlock},
    {"\"\"\"", "\"\"\"", QuotedForm::TextBlock, TokenKind::TextBlock},
    {"u8\"", "\"", QuotedForm::RegularString, TokenKind::Utf8StringLiteral},
    {"\"", "\"", QuotedForm::RegularString, TokenKind::StringLiteral},
    {"'", "'", QuotedForm::Character, TokenKind::CharacterLiteral},
});

const QuotedLiteralQuotes& quotesAt(const SourceCursor& cursor) {
  for(const auto& quotes : QUOTES) {
    if(cursor.startsWith(quotes.opening)) {
      return quotes;
    }
  }
  llvm_unreachable("the cursor must stand on the opening quotes of a literal");
}

bool atEndOfParts(const SourceCursor& cursor, const QuotedLiteralQuotes& quotes) {
  const bool atEndOfItsLine = quotes.form != QuotedForm::TextBlock && cursor.atLineBreak();
  return cursor.atEnd() || atEndOfItsLine || cursor.startsWith(quotes.closing);
}

QuotedPart readPart(SourceCursor& cursor, QuotedForm form) {
  const int line = cursor.position().line;
  const char32_t codePoint = cursor.current();
  if(codePoint == U'\\') {
    const bool isMalformedEscape = readEscapeSequence(cursor, form) == EscapeForm::Malformed;
    return QuotedPart{codePoint, line, isMalformedEscape};
  }
  cursor.advance();
  return QuotedPart{codePoint, line, /*isMalformedEscape=*/false};
}

QuotedEnd readEnd(SourceCursor& cursor, std::string_view closing) {
  if(!cursor.startsWith(closing)) {
    return QuotedEnd::Unclosed;
  }
  cursor.skip(closing);
  return QuotedEnd::Closed;
}

} // namespace

QuotedLiteral readQuotedLiteral(SourceCursor& cursor) {
  const QuotedLiteralQuotes& quotes = quotesAt(cursor);
  const diagnostics::SourcePosition start = cursor.position();
  cursor.skip(quotes.opening);
  std::vector<QuotedPart> parts;
  while(!atEndOfParts(cursor, quotes)) {
    parts.push_back(readPart(cursor, quotes.form));
  }
  const QuotedEnd quotedEnd = readEnd(cursor, quotes.closing);
  const diagnostics::SourcePosition end = cursor.position();
  return QuotedLiteral{quotes.form, quotedEnd, std::move(parts),
                       Token{quotes.kind, std::string(cursor.textBetween(start, end)), start, end}};
}

} // namespace ipp::lexer
