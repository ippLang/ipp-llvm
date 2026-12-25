#pragma once

#include "Token.h"

#include "diagnostics/DiagnosticReporter.h"

#include <string>
#include <string_view>
#include <vector>

namespace ipp::lexer {

/// Reads the tokens of one source file.
///
/// Errors in the file are reported to the `DiagnosticReporter`, and reading goes on behind them. Where the spec in the
/// state `fe3eea1` leaves a case open (work plan, stage M1, *Offene Fragen*: S2, S4 and S5 malformed character
/// literals, string literals and text blocks, S3 invalid UTF-8, S6 a character that is unassigned in Unicode 15.0, S10
/// a `_` directly behind the suffix `f` of a number literal; two further cases in QuotedLiteralStops.h) and where a
/// token begins that a later task of stage M1 builds, the lexer stops the compiler with `llvm::report_fatal_error`.
///
/// **Sources:** spec 1 (UTF-8, byte order mark, line breaks), spec 2 (tokens, longest match, characters that are not
/// part of any token), spec 2.1 (whitespace and comments), spec 2.2 (identifiers), spec 2.3 (keywords), spec 2.4
/// (integer literals), spec 2.5 (floating-point literals), spec 2.6 (character literals), spec 2.7 (string literals),
/// spec 2.8 (escape sequences); test README, section *Where an error is reported* (an unterminated block comment on the
/// line of its `/*`, an unterminated string, text block or character literal on the line of the opening quote);
/// docs/entwurf.md, section 6.2 (a `switch` over the first character with a helper per token kind) and section 9; work
/// plan, stage M1.
class Lexer final {
public:
  /// A lexer for the file `fileName` with the bytes `fileContent`; `fileContent` and `reporter` must outlive it.
  Lexer(std::string fileName, std::string_view fileContent, diagnostics::DiagnosticReporter& reporter);

  /// All tokens of the module in their order; the last one has the kind `EndOfFile`.
  [[nodiscard]] std::vector<Token> readTokens() const;

private:
  const std::string fileName;
  const std::string_view fileContent;
  diagnostics::DiagnosticReporter& reporter;
};

} // namespace ipp::lexer
