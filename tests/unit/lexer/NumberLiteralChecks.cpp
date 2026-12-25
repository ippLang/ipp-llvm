#include "NumberLiteralChecks.h"

#include "LexedText.h"

#include <string>
#include <vector>

namespace ipp::test {
namespace {

constexpr int LINE_OF_THE_LITERAL = 2;

LexedText lexBetweenTwoLines(std::string_view literal) {
  return lexText("before\n" + std::string(literal) + "\nbehind");
}

} // namespace

testing::AssertionResult isOneToken(std::string_view literal, lexer::TokenKind kind) {
  const auto lexed = lexText(literal);
  if(!lexed.diagnostics.empty()) {
    return testing::AssertionFailure() << literal << " gives the diagnostic " << lexed.diagnostics.front().message;
  }
  if(textsOf(lexed.tokens) != std::vector<std::string>{std::string(literal)}) {
    return testing::AssertionFailure() << literal << " is not one token with this text";
  }
  if(lexed.tokens.front().kind != kind) {
    return testing::AssertionFailure() << literal << " has another token kind";
  }
  return testing::AssertionSuccess();
}

testing::AssertionResult isOneError(std::string_view literal) {
  const auto lexed = lexBetweenTwoLines(literal);
  if(lexed.diagnostics.size() != 1) {
    return testing::AssertionFailure() << literal << " gives " << lexed.diagnostics.size() << " diagnostics";
  }
  if(errorLinesOf(lexed.diagnostics) != std::set<int>{LINE_OF_THE_LITERAL}) {
    return testing::AssertionFailure() << literal << " gives no error on its line";
  }
  if(textsOf(lexed.tokens) != std::vector<std::string>{"before", "behind"}) {
    return testing::AssertionFailure() << literal << " changes the tokens around it or gives a token";
  }
  return testing::AssertionSuccess();
}

testing::AssertionResult isOneErrorOf(std::string_view literal, std::string_view brokenRule) {
  auto oneError = isOneError(literal);
  if(!oneError) {
    return oneError;
  }
  const std::string message = lexBetweenTwoLines(literal).diagnostics.front().message;
  if(message != "[Lexer] : malformed number literal " + std::string(literal) + ": " + std::string(brokenRule)) {
    return testing::AssertionFailure() << literal << " gives the message " << message;
  }
  return testing::AssertionSuccess();
}

} // namespace ipp::test
