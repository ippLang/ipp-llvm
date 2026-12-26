#pragma once

#include "SourceCursor.h"
#include "Token.h"

#include <optional>
#include <string_view>
#include <vector>

namespace ipp::lexer {

/// Tells whether the last one of `tokens` is `import` or `from`, so that a `<` behind it begins the path of an import
/// (spec 12.3).
[[nodiscard]] bool endsWithImportOrFrom(const std::vector<Token>& tokens);

/// The text between the `<` at the cursor and the next `>` on the same line, also if this `>` stands in a comment or
/// literal; empty (`std::nullopt`) if there is no `>` behind the `<` on this line.
[[nodiscard]] std::optional<std::string_view> importPathAt(const SourceCursor& cursor);

// How the path of an import between `<` and `>` is read is open in the spec in the state `fe3eea1` (spec 12.3; work
// plan, stage M1, *Offene Fragen*, S7 and S17). Each function stops the compiler in one open case and does nothing in
// every other case. `path` is what `importPathAt` returns for a `<` on `line` directly behind which the path begins.

/// S17: the path is not closed by a `>` on its line.
void stopIfImportPathIsNotClosed(const std::optional<std::string_view>& path, int line);

/// S7: the path contains whitespace, the start of a comment or of a literal between quotes, or an error of spec 2 (also
/// the open cases S6 and S10, and a literal like `1e999`, which only the parser reports). Every other path consists of
/// tokens with nothing between them; the lexer delivers these tokens.
void stopIfImportPathIsNotOnlyTokens(std::string_view path, int line);

} // namespace ipp::lexer
