#pragma once

#include "CurrentLine.h"
#include "ImportPathContext.h"
#include "LexerErrors.h"
#include "SourceCursor.h"
#include "Token.h"

#include <string_view>
#include <vector>

namespace ipp::lexer {

/// Reads the text of a module from its start to its end into tokens: looks at what begins at the cursor, lets the
/// reader of this kind read it, and hands the result to the tokens or to the errors.
///
/// After an error it reads on behind what was reported: a character, a `#` with its name, a comment, a literal or a
/// path. In the open cases of the spec one of the functions that it calls ends the compiler (`stopAtOpenQuestion`).
///
/// **Sources:** spec 2 (tokens, longest match, errors); docs/entwurf.md, section 6.2 (a `switch` over the first
/// character with a helper per token kind); docs/fragen.md, S4, S5 and S15 (where it reads on behind a malformed
/// literal), S14 (`'''` is an empty literal and the start of another one), S7 and S17 (the path of an import, and
/// reading on behind one without `>`), S18 (a `#` without a directive name can begin a directive), L6 and S19 (a `\`
/// that continues a directive); work plan, stage M1 (a malformed literal gives no token).
class ModuleReader final {
public:
  /// A reader for `moduleText`, which must be valid UTF-8 without the byte order mark of the file; the text and
  /// `errors` must outlive it.
  ModuleReader(std::string_view moduleText, const LexerErrors& errors);

  /// Reads all tokens of the module in their order; the last one has the kind `EndOfFile`. To be called once.
  [[nodiscard]] std::vector<Token> readTokens();

private:
  void readNext();

  // One function per case of `readNext` except whitespace; the cursor stands where the case begins.
  void readComment();
  void readWord();
  void readNumberLiteral();
  void readLiteralBetweenQuotes();
  void readOperatorOrPunctuation();
  void readHash();
  void readBackslash();
  void readCharacterOfNoToken();

  // The `<` at the cursor begins the path of an import.
  void readPathOfImport();

  // `token` comes from `currentLine`, so it knows its line.
  void addToken(const Token& token);

  // For a number literal, a character or a `#` that was reported as an error, gives no token and begins no directive.
  void noteError();

  const LexerErrors& errors;
  SourceCursor cursor;
  CurrentLine currentLine;
  ImportPathContext importPathContext;
  std::vector<Token> tokens;
};

} // namespace ipp::lexer
