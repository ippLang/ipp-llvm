#pragma once

#include "SourceCursor.h"
#include "Token.h"

namespace ipp::lexer {

/// Tells whether the path of an import has its `>`, or the end of its line or of the file has ended it.
///
/// **Sources:** docs/fragen.md, S17 (a path ends at the latest at the end of its line).
enum class PathEnd { Closed, Unclosed };

/// The path of an import as it stands in the module: the token `ImportPath` that it is, or would be if it had its `>`.
///
/// **Sources:** spec 12.3 (`import <path>`); docs/fragen.md, S7 and S17.
struct ImportPath {
  const Token token;
  const PathEnd end;
};

/// Reads the path of an import that begins with the `<` at the cursor and moves behind it. It goes up to and including
/// the next `>` on the same line; without one, up to the end of the line. Everything between is text: whitespace,
/// comments, quotes, `#` and characters that are part of no token have no meaning there (docs/fragen.md, S7).
[[nodiscard]] ImportPath readImportPath(SourceCursor& cursor);

/// Stops the compiler if the closed path `path` contains a `\`: whether it is text or begins an escape sequence as in
/// `"…"` is an open question (docs/fragen.md, S45).
void stopIfPathContainsBackslash(const Token& path);

} // namespace ipp::lexer
