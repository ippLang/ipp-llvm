#include "SourceCursor.h"

#include "Utf8Decoder.h"

#include "diagnostics/MessageOrigin.h"

#include <llvm/ADT/Twine.h>
#include <llvm/Support/ErrorHandling.h>

namespace ipp::lexer {
namespace {

constexpr std::string_view CARRIAGE_RETURN_LINE_FEED = "\r\n";

// Invalid UTF-8 or the end of the text here breaks the precondition of the class: that is a bug of the compiler, so
// report_fatal_error keeps its crash diagnostics (unlike the stops in LexerStop.cpp).
DecodedCharacter decodeValidCharacter(std::string_view text, std::size_t offset) {
  const auto character = decodeUtf8(text, offset);
  if(!character) {
    llvm::report_fatal_error(llvm::Twine(diagnostics::messagePrefix(diagnostics::MessageOrigin::Lexer)) +
                             "the cursor reached invalid UTF-8 or the end of the text, which the lexer must rule out "
                             "before");
  }
  return *character;
}

} // namespace

SourceCursor::SourceCursor(std::string_view moduleText) : text(moduleText) {}

bool SourceCursor::atEnd() const {
  return offset >= text.size();
}

char32_t SourceCursor::current() const {
  return decodeValidCharacter(text, offset).codePoint;
}

bool SourceCursor::startsWith(std::string_view bytes) const {
  return text.substr(offset).starts_with(bytes);
}

std::string_view SourceCursor::upcomingBytes(std::size_t count) const {
  return text.substr(offset, count);
}

bool SourceCursor::atLineBreak() const {
  return startsWith("\n") || startsWith("\r");
}

void SourceCursor::advance() {
  if(startsWith(CARRIAGE_RETURN_LINE_FEED)) {
    offset += CARRIAGE_RETURN_LINE_FEED.size();
    ++line;
    return;
  }
  const bool isLineBreak = atLineBreak();
  offset += decodeValidCharacter(text, offset).byteCount;
  if(isLineBreak) {
    ++line;
  }
}

void SourceCursor::skip(std::string_view bytes) {
  offset += bytes.size();
}

diagnostics::SourcePosition SourceCursor::position() const {
  return diagnostics::SourcePosition{line, offset};
}

std::string_view SourceCursor::textBetween(const diagnostics::SourcePosition& start,
                                           const diagnostics::SourcePosition& end) const {
  return text.substr(start.offset, end.offset - start.offset);
}

} // namespace ipp::lexer
