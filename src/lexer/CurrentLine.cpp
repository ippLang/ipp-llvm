#include "CurrentLine.h"

#include <string_view>

namespace ipp::lexer {
namespace {

constexpr std::string_view LINE_BREAK_CHARACTERS = "\n\r";

bool isOnOneLine(const Token& literal) {
  return literal.start.line == literal.end.line;
}

// Without a line break in `text`, npos + 1 is 0, so this is the whole text.
std::string_view lastLineOf(std::string_view text) {
  return text.substr(text.find_last_of(LINE_BREAK_CHARACTERS) + 1);
}

} // namespace

void CurrentLine::enter(int line) {
  if(line != state.line) {
    state = State{.line = line};
  }
}

void CurrentLine::continueDirective(int line) {
  state = State{.line = line, .continuesDirective = true, .directiveStart = state.directiveStart};
}

Token CurrentLine::withLine(const Token& token) const {
  const bool hasErrorBefore = state.hasError || state.endsMalformedLiteral;
  return Token{token.kind, token.text, token.start, token.end,
               TokenLine{state.continuesDirective, state.hasTab, hasErrorBefore, state.endsMalformedLiteral}};
}

void CurrentLine::noteTab() {
  state.hasTab = true;
}

void CurrentLine::noteError() {
  state.hasError = true;
}

void CurrentLine::noteUnknownDirectiveName() {
  if(state.directiveStart == DirectiveStart::None && !state.hasToken) {
    state.directiveStart = DirectiveStart::UnknownName;
  }
  state.hasError = true;
}

void CurrentLine::noteToken() {
  state.hasToken = true;
}

void CurrentLine::noteDirectiveName() {
  const bool belongsToDirective =
      state.directiveStart != DirectiveStart::None && state.directiveStart != DirectiveStart::UnknownName;
  if(!belongsToDirective && !state.hasToken) {
    state.directiveStart = startOfDirectiveNameHere();
  }
  state.hasToken = true;
}

void CurrentLine::noteLiteral(const Token& literal) {
  enterLineOfLiteralEnd(literal);
  if(isOnOneLine(literal)) {
    state.hasToken = true;
  }
}

void CurrentLine::noteMalformedLiteral(const Token& literal) {
  enterLineOfLiteralEnd(literal);
  if(isOnOneLine(literal)) {
    state.hasError = true;
  }
  else {
    state.endsMalformedLiteral = true;
  }
}

int CurrentLine::number() const {
  return state.line;
}

DirectiveStart CurrentLine::directiveStart() const {
  return state.directiveStart;
}

bool CurrentLine::endsLiteralOfEarlierLine() const {
  return state.endsLiteral;
}

DirectiveStart CurrentLine::startOfDirectiveNameHere() const {
  if(state.hasError) {
    return DirectiveStart::BehindError;
  }
  return state.endsLiteral ? DirectiveStart::BehindLiteralEnd : DirectiveStart::FirstOnItsLine;
}

void CurrentLine::enterLineOfLiteralEnd(const Token& literal) {
  if(!isOnOneLine(literal)) {
    state = State{.line = literal.end.line, .endsLiteral = true, .directiveStart = state.directiveStart};
  }
  if(lastLineOf(literal.text).find('\t') != std::string_view::npos) {
    state.hasTab = true;
  }
}

} // namespace ipp::lexer
