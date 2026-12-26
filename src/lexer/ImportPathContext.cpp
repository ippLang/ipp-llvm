#include "ImportPathContext.h"

#include "LexerStop.h"

#include <llvm/Support/ErrorHandling.h>

namespace ipp::lexer {
namespace {

BeforeLess behindToken(TokenKind kind) {
  return kind == TokenKind::Import || kind == TokenKind::From ? BeforeLess::Import : BeforeLess::NoImport;
}

bool lessBeginsPathBehind(BeforeLess before, int line) {
  switch(before) {
    case BeforeLess::NoImport:
    case BeforeLess::UnclosedPathBehindImport: return false;
    case BeforeLess::Import: return true;
    case BeforeLess::ErrorBehindImport:
      stopAtOpenQuestion("S43", "an error stands between import or from and the < on line " + llvm::Twine(line));
  }
  llvm_unreachable("every BeforeLess decides about a <");
}

} // namespace

void ImportPathContext::noteToken(const Token& token) {
  if(token.line.directivePart == DirectivePart::Name) {
    beginDirective();
    return;
  }
  if(token.line.directivePart == DirectivePart::None) {
    hasDirectiveBehindCode = false;
  }
  stateFor(token.line.directivePart) = behindToken(token.kind);
}

void ImportPathContext::noteUnknownDirective() {
  beginDirective();
}

void ImportPathContext::noteError(DirectivePart part) {
  BeforeLess& state = stateFor(part);
  if(state == BeforeLess::Import) {
    state = BeforeLess::ErrorBehindImport;
  }
}

void ImportPathContext::noteUnclosedPath(DirectivePart part) {
  stateFor(part) = BeforeLess::UnclosedPathBehindImport;
}

bool ImportPathContext::lessBeginsPath(DirectivePart part, int line) const {
  if(part != DirectivePart::None) {
    return lessBeginsPathBehind(inDirective, line);
  }
  if(!hasDirectiveBehindCode) {
    return lessBeginsPathBehind(inCode, line);
  }
  if(hasDirectiveBehindImport) {
    stopAtOpenQuestion("S43", "a directive stands between the < on line " + llvm::Twine(line) +
                                  " and the code before it, and a directive has begun behind import or from");
  }
  return false;
}

void ImportPathContext::beginDirective() {
  inDirective = BeforeLess::NoImport;
  hasDirectiveBehindCode = true;
  if(inCode != BeforeLess::NoImport) {
    hasDirectiveBehindImport = true;
  }
}

BeforeLess& ImportPathContext::stateFor(DirectivePart part) {
  return part == DirectivePart::None ? inCode : inDirective;
}

} // namespace ipp::lexer
