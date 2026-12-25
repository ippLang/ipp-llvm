#pragma once

#include "CurrentLine.h"
#include "LexerErrors.h"
#include "QuotedLiteral.h"
#include "QuotedLiteralStops.h"
#include "SourceCursor.h"
#include "Token.h"

#include <cstddef>
#include <string_view>
#include <vector>

namespace ipp::lexer {

/// Reads the text of a module from its start to its end into tokens: looks at what begins at the cursor, lets the
/// reader of this kind read it, and hands the result to the tokens or to the errors.
///
/// After an error it reads on behind the character, comment or literal. In the open cases of the spec one of the stop
/// functions ends the compiler (`stopAtOpenQuestion`).
///
/// **Sources:** spec 2 (tokens, longest match, errors); docs/entwurf.md, section 6.2 (a `switch` over the first
/// character with a helper per token kind); docs/fragen.md, L6 (a `\` at the end of a directive line); work plan, stage
/// M1 (a malformed literal gives one error and no token; what a token records; *Offene Fragen*).
class ModuleReader final {
public:
  /// A reader for `moduleText`, which must be valid UTF-8 without the byte order mark of the file; the text and
  /// `errors` must outlive it.
  ModuleReader(std::string_view moduleText, const LexerErrors& errors);

  /// Reads all tokens of the module in their order; the last one has the kind `EndOfFile`. To be called once.
  [[nodiscard]] std::vector<Token> readTokens();

private:
  void readNext();

  // One function per case of `readNext`; the cursor stands where the case begins.
  void readWhitespace();
  void readComment();
  void readWord();
  void readNumberLiteral();
  void readLiteralBetweenQuotes();
  void readOperatorOrPunctuation();
  void readHash();
  void readBackslash();
  void readCharacterOfNoToken();

  // Continues the directive of the current line; the cursor stands on a `\` directly before a line break.
  void continueDirective();

  void addToken(const Token& token);
  void stopIfLiteralIsOpenQuestion(const QuotedLiteral& literal) const;
  void stopIfImportPathIsOpenQuestion();
  void stopIfContinuationIsOpenQuestion() const;

  const LexerErrors& errors;
  SourceCursor cursor;
  CurrentLine currentLine;
  OpenLines openLines;
  // Up to this offset the path of an import has been checked for the questions S7 and S17.
  std::size_t endOfCheckedImportPath = 0;
  std::vector<Token> tokens;
};

} // namespace ipp::lexer
