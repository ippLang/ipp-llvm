#pragma once

#include "QuotedLiteral.h"
#include "QuotedLiteralRules.h"
#include "Token.h"

#include "diagnostics/DiagnosticReporter.h"

#include <string>
#include <string_view>
#include <vector>

namespace ipp::lexer {

/// Reports the errors that the lexer finds in one file to a `DiagnosticReporter`, with the prefix `[Lexer] : `; one
/// function per kind of error.
///
/// **Sources:** docs/entwurf.md, section 9 (errors in the i++ program are collected, not thrown; prefix `[Lexer]`);
/// spec 1 (valid UTF-8), spec 2 (a character that is no part of a token, `\`), spec 2.1 (block comments), spec 2.4 to
/// 2.8 (literals), spec 2.10 (directive names), spec 12.3 (the path of an import); docs/fragen.md, S3 (invalid UTF-8)
/// and S17 (a path without `>`); test README, sections *Markers* (an error belongs to a line) and *Where an error is
/// reported*.
class LexerErrors final {
public:
  /// Reports to `reporter`, which must outlive this object; `fileName` names the file in every diagnostic.
  LexerErrors(std::string fileName, diagnostics::DiagnosticReporter& reporter);

  /// The file is not valid UTF-8; its first invalid byte is on `line` (docs/fragen.md, S3).
  void reportInvalidUtf8(int line) const;

  /// The character `codePoint` on `line` is neither whitespace nor part of a token.
  void reportNotPartOfAnyToken(int line, char32_t codePoint) const;

  /// A `\` on `line`, outside comments, literals and paths of imports, does not continue a directive.
  void reportBackslash(int line) const;

  /// `hashAndName`, a `#` and the name directly behind it, is on `line` and no directive name.
  void reportUnknownDirectiveName(int line, std::string_view hashAndName) const;

  /// The block comment whose `/*` stands on `line` is not closed.
  void reportUnclosedBlockComment(int line) const;

  /// The number literal `number` breaks `brokenRule` (`findBrokenNumberRule`).
  void reportMalformedNumber(const Token& number, std::string_view brokenRule) const;

  /// A literal of the form `form` has the errors `errors` (`findQuotedLiteralErrors`), each on its line.
  void reportMalformedQuotedLiteral(QuotedForm form, const std::vector<QuotedLiteralError>& errors) const;

  /// The path of an import whose `<` stands on `line` has no `>` on this line (docs/fragen.md, S17).
  void reportUnclosedImportPath(int line) const;

private:
  void report(int line, std::string_view text) const;

  const std::string fileName;
  diagnostics::DiagnosticReporter& reporter;
};

} // namespace ipp::lexer
