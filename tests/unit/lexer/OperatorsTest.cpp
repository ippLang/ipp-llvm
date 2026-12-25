// Tests of the lexer for operators and punctuation (spec 2.9) and for their longest match (spec 2): every token of the
// table alone, directly next to every other one, and next to every other kind of token, comments and the end of the
// file.

#include "LexedText.h"
#include "LiteralChecks.h"
#include "RequireStage.h"
#include "SpecTables.h"

#include "lexer/OperatorTable.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {
namespace {

using lexer::TokenKind;
using Texts = std::vector<std::string>;

/// A text of operators and punctuation, and the texts of its tokens.
///
/// **Sources:** spec 2 (*Longest match*), spec 2.9 (clarifications).
struct OperatorTextCase {
  const std::string_view text;
  const Texts tokens;
};

bool beginsAComment(std::string_view text) {
  return text.find("//") != std::string_view::npos || text.find("/*") != std::string_view::npos;
}

// Tells whether no token of spec 2.9 that begins like `text` is longer than `token`.
bool isLongestTokenAtTheStartOf(std::string_view text, std::string_view token) {
  return std::none_of(SPEC_OPERATORS.begin(), SPEC_OPERATORS.end(), [&](const SpecToken& other) {
    return other.text.size() > token.size() && text.starts_with(other.text);
  });
}

// Tells whether the tokens of `text`, which consists only of tokens of spec 2.9, follow each other without a gap and
// each of them is the longest one at its position.
testing::AssertionResult isReadByLongestMatch(std::string_view text) {
  const auto lexed = lexText(text);
  std::string_view rest = text;
  for(const auto& token : textsOf(lexed.tokens)) {
    if(!rest.starts_with(token) || !isLongestTokenAtTheStartOf(rest, token)) {
      return testing::AssertionFailure() << text << " has the token " << token << " before " << rest;
    }
    rest.remove_prefix(token.size());
  }
  if(!rest.empty() || !lexed.diagnostics.empty()) {
    return testing::AssertionFailure() << text << " is not read completely or has an error";
  }
  return testing::AssertionSuccess();
}

// everyTokenOfTheSpecIsOneTokenOfItsKind finds every token of spec 2.9, so an equal count leaves no room for another
// entry.
TEST(LexerOperators, operatorTableHasOneEntryPerTokenOfTheSpec) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(lexer::OPERATORS.size(), SPEC_OPERATORS.size());
}

TEST(LexerOperators, everyTokenOfTheSpecIsOneTokenOfItsKind) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [text, kind] : SPEC_OPERATORS) {
    EXPECT_TRUE(isOneToken(text, kind));
  }
}

TEST(LexerOperators, twoAdjacentTokensAreReadByLongestMatch) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& first : SPEC_OPERATORS) {
    for(const auto& second : SPEC_OPERATORS) {
      const std::string text = std::string(first.text) + std::string(second.text);
      if(!beginsAComment(text)) {
        EXPECT_TRUE(isReadByLongestMatch(text));
      }
    }
  }
}

TEST(LexerOperators, whitespaceSeparatesEveryTwoTokens) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& first : SPEC_OPERATORS) {
    for(const auto& second : SPEC_OPERATORS) {
      const auto lexed = lexText(std::string(first.text) + " " + std::string(second.text));
      EXPECT_EQ(kindsOf(lexed.tokens), (std::vector<TokenKind>{first.kind, second.kind})) << first.text << second.text;
    }
  }
}

// The examples of spec 2 and 2.9, and `<` repeated up to and beyond the longest token.
TEST(LexerOperators, examplesOfTheSpecAreReadByLongestMatch) {
  IPP_REQUIRE_STAGE(M1);
  const std::vector<OperatorTextCase> cases = {
      {"a+++b", {"a", "++", "+", "b"}},
      {"&&&b", {"&&", "&", "b"}},
      {"x-->0", {"x", "--", ">", "0"}},
      {"....", {"...", "."}},
      {"..", {".", "."}},
      {"<<<<", {"<<<", "<"}},
      {"<<<<=", {"<<<", "<="}},
      {"<<<==", {"<<<=", "="}},
      {"===", {"==", "="}},
      {"!==", {"!=", "="}},
      {"->>", {"->", ">"}},
      {"--->", {"--", "->"}},
      {"-->", {"--", ">"}},
      {"/=/", {"/=", "/"}},
      {"*/", {"*", "/"}},
      {"|||", {"||", "|"}},
      {"^==", {"^=", "="}},
      {"~=", {"~", "="}},
      {"%=", {"%", "="}},
      {"&&=", {"&&", "="}},
      {"||=", {"||", "="}},
      {"::", {":", ":"}},
      {"??", {"?", "?"}},
      {".....", {"...", ".", "."}},
  };
  for(const auto& [text, tokens] : cases) {
    EXPECT_EQ(textsOf(lexText(text).tokens), tokens) << text;
  }
}

// Spec 2.9: there are no tokens `>>`, `>>=`, `>>>` and `>>>=`.
TEST(LexerOperators, severalGreaterSignsAreSeveralTokens) {
  IPP_REQUIRE_STAGE(M1);
  const std::vector<OperatorTextCase> cases = {
      {">>", {">", ">"}},
      {">>=", {">", ">="}},
      {">>>", {">", ">", ">"}},
      {">>>=", {">", ">", ">="}},
  };
  for(const auto& [text, tokens] : cases) {
    EXPECT_EQ(textsOf(lexText(text).tokens), tokens) << text;
  }
}

// Spec 7.5 needs to know whether anything stands between the tokens.
TEST(LexerOperators, adjacentGreaterSignsTouchEachOther) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText(">>=");
  EXPECT_EQ(lexed.tokens[0].end.offset, lexed.tokens[1].start.offset);
}

TEST(LexerOperators, separatedGreaterSignsDoNotTouchEachOther) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {"> >", ">/**/>", ">\n>"}) {
    const auto lexed = lexText(text);
    ASSERT_EQ(lexed.tokens.size(), 3U) << text;
    EXPECT_LT(lexed.tokens[0].end.offset, lexed.tokens[1].start.offset) << text;
  }
}

TEST(LexerOperators, everyTokenEndsAnIdentifierAndLetsOneBeginBehindIt) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [text, kind] : SPEC_OPERATORS) {
    const auto lexed = lexText("a" + std::string(text) + "b");
    EXPECT_EQ(textsOf(lexed.tokens), (Texts{"a", std::string(text), "b"})) << text;
    EXPECT_TRUE(lexed.diagnostics.empty()) << text;
  }
}

// `1.` and `.2` are number literals (spec 2.5), so `.` and `...` are tested on their own below.
TEST(LexerOperators, everyTokenWithoutAPointMayStandBetweenTwoNumbers) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [text, kind] : SPEC_OPERATORS) {
    if(!text.starts_with('.')) {
      const auto lexed = lexText("1" + std::string(text) + "2");
      EXPECT_EQ(textsOf(lexed.tokens), (Texts{"1", std::string(text), "2"})) << text;
    }
  }
}

TEST(LexerOperators, ellipsisDirectlyBeforeADigitIsOneToken) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(textsOf(lexText("...5").tokens), (Texts{"...", "5"}));
}

TEST(LexerOperators, twoPointsBeforeADigitAreAPointAndANumber) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(textsOf(lexText("..5").tokens), (Texts{".", ".5"}));
}

TEST(LexerOperators, everyTokenMayStandBetweenTwoLiteralsBetweenQuotes) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [text, kind] : SPEC_OPERATORS) {
    const auto lexed = lexText("'a'" + std::string(text) + "\"b\"");
    EXPECT_EQ(textsOf(lexed.tokens), (Texts{"'a'", std::string(text), "\"b\""})) << text;
    EXPECT_TRUE(lexed.diagnostics.empty()) << text;
  }
}

// Directly behind `/`, a `/` or a `*` begins a comment (spec 2).
TEST(LexerOperators, everyTokenExceptSlashMayStandBetweenTwoComments) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [text, kind] : SPEC_OPERATORS) {
    if(kind != TokenKind::Slash) {
      const auto lexed = lexText("/**/" + std::string(text) + "// c");
      EXPECT_EQ(kindsOf(lexed.tokens), std::vector<TokenKind>{kind}) << text;
    }
  }
}

// Spec 2: where `//` or `/*` stands, a comment begins, although `/` and `/=` are tokens.
TEST(LexerOperators, slashBeforeASlashOrAStarBeginsAComment) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {"//= +", "/*= +*/", "//", "/**/"}) {
    EXPECT_TRUE(textsOf(lexText(text).tokens).empty()) << text;
  }
}

// Spec 2.1: `+/* c */=` is the token `+` followed by the token `=`.
TEST(LexerOperators, commentSeparatesTwoTokens) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(kindsOf(lexText("+/* c */=").tokens), (std::vector<TokenKind>{TokenKind::Plus, TokenKind::Equal}));
}

TEST(LexerOperators, tokenCarriesItsStartAndItsEnd) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\n <<<=b");
  EXPECT_EQ(lexed.tokens[1].start.line, 2);
  EXPECT_EQ(lexed.tokens[1].start.offset, 3U);
  EXPECT_EQ(lexed.tokens[1].end.line, 2);
  EXPECT_EQ(lexed.tokens[1].end.offset, 7U);
}

// `` ` `` and U+2026 are no tokens (spec 2 and 2.9); the characters around them are read as if they were not there.
TEST(LexerOperators, characterOfNoTokenSeparatesTwoTokens) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {"+`+", "+\u2026+"}) {
    const auto lexed = lexText(text);
    EXPECT_EQ(textsOf(lexed.tokens), (Texts{"+", "+"})) << text;
    EXPECT_EQ(lexed.diagnostics.size(), 1U) << text;
  }
}

} // namespace
} // namespace ipp::test
