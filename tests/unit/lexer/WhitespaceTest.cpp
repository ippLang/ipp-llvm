// Tests of the lexer for whitespace (spec 2.1): exactly space, tab and line break; other space characters are errors
// outside comments and literals.

#include "LexedText.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <array>
#include <string>
#include <string_view>

namespace ipp::test {
namespace {

TEST(LexerWhitespace, spaceTabAndLineBreaksSeparateTokens) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a b\tc\nd\r\ne\rf");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", "b", "c", "d", "e", "f"}));
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerWhitespace, whitespaceBeforeTheFirstAndAfterTheLastTokenIsAllowed) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText(" \t\n  a  \t\r\n");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"a"});
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerWhitespace, fileOfOnlyWhitespaceHasOnlyTheEndOfFileToken) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText(" \t\r\n\n\r");
  ASSERT_EQ(lexed.tokens.size(), 1U);
  EXPECT_EQ(lexed.tokens.front().kind, lexer::TokenKind::EndOfFile);
  EXPECT_TRUE(lexed.diagnostics.empty());
}

// Spec 2.1: the no-break space U+00A0 is not whitespace.
TEST(LexerWhitespace, noBreakSpaceIsError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\nb\u00A0c");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2});
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", "b", "c"}));
}

// U+000B (line tabulation), U+2003 (em space), U+3000 (ideographic space), U+202F (narrow no-break space).
TEST(LexerWhitespace, otherSpaceCharactersAreErrors) {
  IPP_REQUIRE_STAGE(M1);
  constexpr std::array<std::string_view, 4> NO_WHITESPACE = {"\x0B", "\u2003", "\u3000", "\u202F"};
  for(const std::string_view character : NO_WHITESPACE) {
    const auto lexed = lexText("a" + std::string(character) + "b");
    EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1}) << character;
    EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", "b"})) << character;
  }
}

} // namespace
} // namespace ipp::test
