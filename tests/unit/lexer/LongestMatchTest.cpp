// Tests of the general rules of spec 2: longest match, and characters that are not part of any token (one error per
// character, on its line; the lexer reads on behind it).

#include "LexedText.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <set>
#include <string>

namespace ipp::test {
namespace {

using lexer::TokenKind;

// Spec 2: `classic` is one identifier and not the keyword `class` followed by `ic`.
TEST(LexerLongestMatch, wordWithAKeywordAsPrefixIsOneIdentifier) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("classic");
  EXPECT_EQ(kindsOf(lexed.tokens), std::vector<TokenKind>{TokenKind::Identifier});
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"classic"});
}

TEST(LexerLongestMatch, whitespaceSplitsAKeywordFromTheRestOfAWord) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("class ic");
  EXPECT_EQ(kindsOf(lexed.tokens), (std::vector<TokenKind>{TokenKind::Class, TokenKind::Identifier}));
}

TEST(LexerLongestMatch, commentSplitsAKeywordFromTheRestOfAWord) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("class/**/ic");
  EXPECT_EQ(kindsOf(lexed.tokens), (std::vector<TokenKind>{TokenKind::Class, TokenKind::Identifier}));
}

// Spec 2: `` ` `` is not part of any token.
TEST(LexerNotPartOfAnyToken, backtickIsError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("i32 b\nb ` c");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2});
}

// Spec 2: `€` is not part of any token.
TEST(LexerNotPartOfAnyToken, euroSignIsError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a \u20AC b");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1});
}

// Spec 2.9, clarification: `…` (U+2026) is not a token.
TEST(LexerNotPartOfAnyToken, horizontalEllipsisIsError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a \u2026 b");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1});
}

TEST(LexerNotPartOfAnyToken, privateUseCharacterIsError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a \uE000 b");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1});
}

TEST(LexerNotPartOfAnyToken, asciiControlCharactersAreErrors) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText(std::string("a ") + '\0' + "\nb\x7F");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), (std::set<int>{1, 2}));
}

TEST(LexerNotPartOfAnyToken, lexerReadsTokensBehindTheCharacter) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a`b\n` c");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", "b", "c"}));
}

TEST(LexerNotPartOfAnyToken, everyCharacterGetsItsOwnError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("``\u20AC");
  EXPECT_EQ(lexed.diagnostics.size(), 3U);
}

TEST(LexerNotPartOfAnyToken, errorNamesTheFile) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("`");
  ASSERT_EQ(lexed.diagnostics.size(), 1U);
  EXPECT_EQ(lexed.diagnostics.front().file, LEXED_FILE_NAME);
}

TEST(LexerNotPartOfAnyToken, messageNamesTheCodePoint) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("\u20AC");
  ASSERT_EQ(lexed.diagnostics.size(), 1U);
  EXPECT_EQ(lexed.diagnostics.front().message,
            "[Lexer] : the character U+20AC is not whitespace and not part of any token");
}

TEST(LexerNotPartOfAnyToken, messageNamesACodePointAboveUFFFFWithAllItsDigits) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("\U0001F600");
  ASSERT_EQ(lexed.diagnostics.size(), 1U);
  EXPECT_EQ(lexed.diagnostics.front().message,
            "[Lexer] : the character U+1F600 is not whitespace and not part of any token");
}

TEST(LexerNotPartOfAnyToken, messageNamesASmallCodePointWithFourDigits) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("`");
  ASSERT_EQ(lexed.diagnostics.size(), 1U);
  EXPECT_EQ(lexed.diagnostics.front().message,
            "[Lexer] : the character U+0060 is not whitespace and not part of any token");
}

TEST(LexerNotPartOfAnyToken, textOfLettersAndWhitespaceHasNoError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("fn i32 add\n  return\n");
  EXPECT_TRUE(lexed.diagnostics.empty());
}

} // namespace
} // namespace ipp::test
