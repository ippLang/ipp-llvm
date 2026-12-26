#pragma once

#include "Token.h"

#include "diagnostics/DiagnosticReporter.h"

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace ipp::lexer {

/// Reads the tokens of one source file.
///
/// Errors in the file are reported to the `DiagnosticReporter`, and reading goes on behind them; only in a file that is
/// not valid UTF-8 nothing else is checked. Where neither the spec in the state `fe3eea1` nor an answer of the owner
/// decides a case, the lexer stops the compiler with `llvm::report_fatal_error` and the text `open question S<n>`
/// (docs/fragen.md, S43, S44 and S45).
///
/// **Sources:** spec 1 (UTF-8, byte order mark, line breaks), spec 2 (tokens, longest match, characters that are not
/// part of any token), spec 2.1 (whitespace and comments), spec 2.2 (identifiers), spec 2.3 (keywords), spec 2.4
/// (integer literals), spec 2.5 (floating-point literals), spec 2.6 (character literals), spec 2.7 (string literals),
/// spec 2.8 (escape sequences), spec 2.9 (operators and punctuation), spec 2.10 (directive names), spec 12.3 (the path
/// of an import); docs/fragen.md, L6 (a `\` at the end of a directive line), S2 to S7 and S9 to S19 (answers that the
/// spec does not contain yet); test README, section *Where an error is reported* (an
/// unterminated block comment on the line of its `/*`, an unterminated string, text block or character literal on the
/// line of the opening quote); docs/entwurf.md, section 6.2 (the lexer works on UTF-8 text and delivers tokens with
/// their position) and section 9; work plan, stage M1.
class Lexer final {
public:
  /// A lexer for the file `fileName` with the bytes `fileContent`; `fileContent` and `reporter` must outlive it.
  Lexer(std::string fileName, std::string_view fileContent, diagnostics::DiagnosticReporter& reporter);

  /// All tokens of the module in their order; the last one has the kind `EndOfFile`. Empty (`std::nullopt`) exactly if
  /// the file is not valid UTF-8: that is one error, and no later stage may check the file (docs/fragen.md, S3, and the
  /// consequence under S24).
  [[nodiscard]] std::optional<std::vector<Token>> readTokens() const;

private:
  const std::string fileName;
  const std::string_view fileContent;
  diagnostics::DiagnosticReporter& reporter;
};

} // namespace ipp::lexer
