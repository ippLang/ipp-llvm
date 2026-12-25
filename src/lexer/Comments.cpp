#include "Comments.h"

#include <string_view>

namespace ipp::lexer {
namespace {

constexpr std::string_view LINE_COMMENT_START = "//";
constexpr std::string_view BLOCK_COMMENT_START = "/*";
constexpr std::string_view BLOCK_COMMENT_END = "*/";

void skipLineComment(SourceCursor& cursor) {
  cursor.skip(LINE_COMMENT_START);
  while(!cursor.atEnd() && !cursor.atLineBreak()) {
    cursor.advance();
  }
}

// The search for `*/` starts behind the whole `/*`, so in `/*/` the `*` cannot be part of a `*/` (spec 2.1).
CommentEnd skipBlockComment(SourceCursor& cursor) {
  cursor.skip(BLOCK_COMMENT_START);
  while(!cursor.atEnd()) {
    if(cursor.startsWith(BLOCK_COMMENT_END)) {
      cursor.skip(BLOCK_COMMENT_END);
      return CommentEnd::Closed;
    }
    cursor.advance();
  }
  return CommentEnd::Unclosed;
}

} // namespace

bool atCommentStart(const SourceCursor& cursor) {
  return cursor.startsWith(LINE_COMMENT_START) || cursor.startsWith(BLOCK_COMMENT_START);
}

CommentEnd skipComment(SourceCursor& cursor) {
  if(cursor.startsWith(LINE_COMMENT_START)) {
    skipLineComment(cursor);
    return CommentEnd::Closed;
  }
  return skipBlockComment(cursor);
}

} // namespace ipp::lexer
