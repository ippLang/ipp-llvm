#pragma once

#include "diagnostics/Diagnostic.h"
#include "lexer/Token.h"

#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {

/// The tokens and diagnostics of a text that the lexer of the compiler has read in a unit test.
///
/// **Sources:** docs/entwurf.md, section 7, *Einheitentests* (token kinds and token texts of the lexer per rule of spec
/// 2); work plan, stage M1, item 6.
struct LexedText {
  const std::vector<lexer::Token> tokens;
  const std::vector<diagnostics::Diagnostic> diagnostics;
};

/// The file name that `lexText` gives the lexer.
inline constexpr std::string_view LEXED_FILE_NAME = "test.ipp";

/// Lets the lexer read `fileContent` (the bytes of a file named `LEXED_FILE_NAME`), which must be valid UTF-8: only
/// then the lexer delivers tokens (docs/fragen.md, S3).
[[nodiscard]] LexedText lexText(std::string_view fileContent);

/// The kinds of `tokens` in their order, without the last token `EndOfFile`.
[[nodiscard]] std::vector<lexer::TokenKind> kindsOf(const std::vector<lexer::Token>& tokens);

/// The texts of `tokens` in their order, without the last token `EndOfFile`.
[[nodiscard]] std::vector<std::string> textsOf(const std::vector<lexer::Token>& tokens);

/// The lines that have at least one error among `diagnostics` (the set that the test README, *Markers*, compares).
[[nodiscard]] std::set<int> errorLinesOf(const std::vector<diagnostics::Diagnostic>& diagnostics);

} // namespace ipp::test
