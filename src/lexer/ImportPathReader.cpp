#include "ImportPathReader.h"

#include "LexerStop.h"

#include <string>
#include <string_view>

namespace ipp::lexer {
namespace {

constexpr std::string_view PATH_END = ">";
constexpr char BACKSLASH = '\\';

} // namespace

ImportPath readImportPath(SourceCursor& cursor) {
  const diagnostics::SourcePosition start = cursor.position();
  PathEnd end = PathEnd::Unclosed;
  while(end == PathEnd::Unclosed && !cursor.atEnd() && !cursor.atLineBreak()) {
    end = cursor.startsWith(PATH_END) ? PathEnd::Closed : PathEnd::Unclosed;
    cursor.advance();
  }
  const std::string_view text = cursor.textBetween(start, cursor.position());
  return ImportPath{Token{TokenKind::ImportPath, std::string(text), start, cursor.position()}, end};
}

void stopIfPathContainsBackslash(const Token& path) {
  if(path.text.find(BACKSLASH) != std::string::npos) {
    stopAtOpenQuestion("S45", "the path " + llvm::Twine(path.text) + " on line " + llvm::Twine(path.start.line) +
                                  " contains a \\");
  }
}

} // namespace ipp::lexer
