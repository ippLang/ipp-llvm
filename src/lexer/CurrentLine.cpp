#include "CurrentLine.h"

namespace ipp::lexer {

void CurrentLine::enter(int line) {
  if(line != state.line) {
    state = State{.line = line};
  }
}

void CurrentLine::continueDirective(int line) {
  state = State{.line = line, .directivePart = state.directivePart, .continuesDirective = true};
}

Token CurrentLine::record(const Token& token) {
  const DirectivePart part = token.kind == TokenKind::EndOfFile ? DirectivePart::None : state.directivePart;
  const TokenLine line{part, state.continuesDirective, state.hasError};
  enterLineOfTokenEnd(token);
  state.isOccupied = true;
  return Token{token.kind, token.text, token.start, token.end, line};
}

Token CurrentLine::recordDirectiveName(const Token& name) {
  if(!canBeginDirective()) {
    return record(name);
  }
  state.directivePart = DirectivePart::Content;
  state.isOccupied = true;
  return Token{name.kind, name.text, name.start, name.end, TokenLine{DirectivePart::Name}};
}

void CurrentLine::noteError() {
  state.isOccupied = true;
  state.hasError = true;
}

void CurrentLine::noteUnknownDirectiveName() {
  if(canBeginDirective()) {
    state.directivePart = DirectivePart::UnknownDirective;
  }
  noteError();
}

void CurrentLine::noteMalformedLiteral(const Token& literal) {
  enterLineOfTokenEnd(literal);
  noteError();
}

bool CurrentLine::canBeginDirective() const {
  return !belongsToDirective() && !state.isOccupied;
}

bool CurrentLine::belongsToDirective() const {
  return state.directivePart != DirectivePart::None;
}

void CurrentLine::enterLineOfTokenEnd(const Token& token) {
  if(token.end.line != state.line) {
    state = State{.line = token.end.line, .directivePart = state.directivePart};
  }
}

} // namespace ipp::lexer
