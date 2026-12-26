#include "LexerErrors.h"

#include "CodePointName.h"

#include <llvm/Support/ErrorHandling.h>

#include <utility>

namespace ipp::lexer {
namespace {

// The name that the spec gives a literal of `form` (spec 2.6 and 2.7).
std::string_view quotedFormName(QuotedForm form) {
  switch(form) {
    case QuotedForm::Character: return "character literal";
    case QuotedForm::RegularString: return "regular string literal";
    case QuotedForm::TextBlock: return "text block";
  }
  llvm_unreachable("every QuotedForm has a name");
}

} // namespace

LexerErrors::LexerErrors(std::string fileName, diagnostics::DiagnosticReporter& reporter)
    : fileName(std::move(fileName)), reporter(reporter) {}

void LexerErrors::reportInvalidUtf8(int line) const {
  report(line, "the file is not valid UTF-8; nothing else in it is checked");
}

void LexerErrors::reportNotPartOfAnyToken(int line, char32_t codePoint) const {
  report(line, "the character " + codePointName(codePoint) + " is not whitespace and not part of any token");
}

void LexerErrors::reportBackslash(int line) const {
  report(line, "outside comments and literals a \\ may stand only directly before the line break of a directive line");
}

void LexerErrors::reportUnknownDirectiveName(int line, std::string_view hashAndName) const {
  report(line, std::string(hashAndName) + " is not the name of a directive");
}

void LexerErrors::reportUnclosedBlockComment(int line) const {
  report(line, "block comment is not closed by */ before the end of the file");
}

void LexerErrors::reportMalformedNumber(const Token& number, std::string_view brokenRule) const {
  report(number.start.line, "malformed number literal " + number.text + ": " + std::string(brokenRule));
}

// The messages do not repeat the text of the literal, which may contain line breaks.
void LexerErrors::reportMalformedQuotedLiteral(QuotedForm form, const std::vector<QuotedLiteralError>& errors) const {
  for(const QuotedLiteralError& error : errors) {
    report(error.line, "malformed " + std::string(quotedFormName(form)) + ": " + std::string(error.brokenRule));
  }
}

void LexerErrors::reportUnclosedImportPath(int line) const {
  report(line, "the path of an import is not closed by > before the end of its line");
}

void LexerErrors::report(int line, std::string_view text) const {
  reporter.reportError(diagnostics::MessageOrigin::Lexer, fileName, line, text);
}

} // namespace ipp::lexer
