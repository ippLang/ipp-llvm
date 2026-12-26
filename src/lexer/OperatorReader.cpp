#include "OperatorReader.h"

#include "BrokenPrecondition.h"
#include "OperatorTable.h"

#include <string>

namespace ipp::lexer {
namespace {

const TokenTableEntry* longestOperatorAt(const SourceCursor& cursor) {
  const TokenTableEntry* longest = nullptr;
  for(const auto& entry : OPERATORS) {
    const bool isLonger = longest == nullptr || entry.text.size() > longest->text.size();
    if(isLonger && cursor.startsWith(entry.text)) {
      longest = &entry;
    }
  }
  return longest;
}

} // namespace

bool atOperator(const SourceCursor& cursor) {
  return longestOperatorAt(cursor) != nullptr;
}

Token readOperator(SourceCursor& cursor) {
  const TokenTableEntry* const entry = longestOperatorAt(cursor);
  if(entry == nullptr) {
    stopAtBrokenPrecondition("an operator or punctuation token is read where none begins");
  }
  const diagnostics::SourcePosition start = cursor.position();
  cursor.skip(entry->text);
  return Token{entry->kind, std::string(entry->text), start, cursor.position()};
}

} // namespace ipp::lexer
