#include "Comments.h"

#include <string_view>

namespace ipp::lexer {
namespace {

constexpr std::string_view LINE_COMMENT_START = "//";
constexpr std::string_view BLOCK_COMMENT_START = "/*";
constexpr std::string_view BLOCK_COMMENT_END = "*/";

// Moves behind the ASCII characters of `marker`, which stand at the cursor and contain no line break.
void skipMarker(SourceCursor& cursor, std::string_view marker) {
  for(std::size_t i = 0; i < marker.size(); ++i) {
    cursor.advance();
  }
}

void skipLineComment(SourceCursor& cursor) {
  skipMarker(cursor, LINE_COMMENT_START);
  while(!cursor.atEnd() && !cursor.atLineBreak()) {
    cursor.advance();
  }
}

// The search for `*/` starts behind the whole `/*`, so in `/*/` the `*` cannot be part of a `*/` (spec 2.1).
void skipBlockComment(SourceCursor& cursor, const LexerErrors& errors) {
  const int startLine = cursor.position().line;
  skipMarker(cursor, BLOCK_COMMENT_START);
  while(!cursor.atEnd()) {
    if(cursor.startsWith(BLOCK_COMMENT_END)) {
      skipMarker(cursor, BLOCK_COMMENT_END);
      return;
    }
    cursor.advance();
  }
  errors.report(startLine, "block comment is not closed by */ before the end of the file");
}

} // namespace

bool atCommentStart(const SourceCursor& cursor) {
  return cursor.startsWith(LINE_COMMENT_START) || cursor.startsWith(BLOCK_COMMENT_START);
}

void skipComment(SourceCursor& cursor, const LexerErrors& errors) {
  if(cursor.startsWith(LINE_COMMENT_START)) {
    skipLineComment(cursor);
    return;
  }
  skipBlockComment(cursor, errors);
}

} // namespace ipp::lexer
