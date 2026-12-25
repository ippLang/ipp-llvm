// Tests of the lexer for keywords (spec 2.3): each keyword of the table is one token of its own kind, keywords are
// case-sensitive, and `when` has a token kind of its own until question S1 is in the spec.

#include "LexedText.h"
#include "RequireStage.h"

#include "lexer/KeywordTable.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace ipp::test {
namespace {

using lexer::TokenKind;

// The rows of the table of spec 2.3 (64 keywords), written out again here, independent of the lexer: the keywords of
// each row, separated by spaces, and their token kinds. With the tests below, a missing, wrong or additional entry in
// the lexer's table KEYWORDS makes a test fail.
const std::vector<std::pair<std::string_view, std::vector<TokenKind>>> SPEC_KEYWORD_ROWS = {
    {"fn const", {TokenKind::Fn, TokenKind::Const}},
    {"return if else while for break continue goto defer switch case default yield match",
     {TokenKind::Return, TokenKind::If, TokenKind::Else, TokenKind::While, TokenKind::For, TokenKind::Break,
      TokenKind::Continue, TokenKind::Goto, TokenKind::Defer, TokenKind::Switch, TokenKind::Case, TokenKind::Default,
      TokenKind::Yield, TokenKind::Match}},
    {"true false null", {TokenKind::True, TokenKind::False, TokenKind::Null}},
    {"class new delete this with as extends implements interface abstract final override super static unsafe_static "
     "unsynced",
     {TokenKind::Class, TokenKind::New, TokenKind::Delete, TokenKind::This, TokenKind::With, TokenKind::As,
      TokenKind::Extends, TokenKind::Implements, TokenKind::Interface, TokenKind::Abstract, TokenKind::Final,
      TokenKind::Override, TokenKind::Super, TokenKind::Static, TokenKind::UnsafeStatic, TokenKind::Unsynced}},
    {"cast unsafe_cast instanceof", {TokenKind::Cast, TokenKind::UnsafeCast, TokenKind::Instanceof}},
    {"import export protected from", {TokenKind::Import, TokenKind::Export, TokenKind::Protected, TokenKind::From}},
    {"ref lambda synchronized volatile threadlocker",
     {TokenKind::Ref, TokenKind::Lambda, TokenKind::Synchronized, TokenKind::Volatile, TokenKind::Threadlocker}},
    {"primitive_type primitive_num", {TokenKind::PrimitiveType, TokenKind::PrimitiveNum}},
    {"DLL_PATH import_from", {TokenKind::DllPath, TokenKind::ImportFrom}},
    {"i8 i16 i32 i64 u8 u16 u32 u64 f32 f64 chr bool str",
     {TokenKind::I8, TokenKind::I16, TokenKind::I32, TokenKind::I64, TokenKind::U8, TokenKind::U16, TokenKind::U32,
      TokenKind::U64, TokenKind::F32, TokenKind::F64, TokenKind::Chr, TokenKind::Bool, TokenKind::Str}},
};

// Every keyword of spec 2.3 is found by everyKeywordOfTheSpecIsOneTokenOfItsKind and `when` by
// whenHasATokenKindOfItsOwn, so an equal count leaves no room for another entry.
TEST(LexerKeywords, keywordTableHasOneEntryPerSpecKeywordPlusWhen) {
  IPP_REQUIRE_STAGE(M1);
  std::size_t specKeywordCount = 0;
  for(const auto& [words, kinds] : SPEC_KEYWORD_ROWS) {
    specKeywordCount += kinds.size();
  }
  EXPECT_EQ(lexer::KEYWORDS.size(), specKeywordCount + 1);
}

TEST(LexerKeywords, everyKeywordOfTheSpecIsOneTokenOfItsKind) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [words, kinds] : SPEC_KEYWORD_ROWS) {
    const auto lexed = lexText(words);
    EXPECT_EQ(kindsOf(lexed.tokens), kinds) << words;
    EXPECT_TRUE(lexed.diagnostics.empty()) << words;
  }
}

TEST(LexerKeywords, keywordTokenHasTheKeywordAsText) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("unsafe_static DLL_PATH");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"unsafe_static", "DLL_PATH"}));
}

// Spec 2.3: `DLL_PATH` and `delete` are keywords, `dll_path` and `Delete` are identifiers.
TEST(LexerKeywords, keywordsAreCaseSensitive) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("DLL_PATH delete dll_path Delete I32 Fn When");
  const std::vector<TokenKind> expected = {TokenKind::DllPath,    TokenKind::Delete,     TokenKind::Identifier,
                                           TokenKind::Identifier, TokenKind::Identifier, TokenKind::Identifier,
                                           TokenKind::Identifier};
  EXPECT_EQ(kindsOf(lexed.tokens), expected);
}

// Spec 2.2 and 2.3: a word that contains a keyword only as a part is an identifier.
TEST(LexerKeywords, wordContainingAKeywordIsAnIdentifier) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("classic deleted unsafe_casting matched i32x _fn whenever");
  EXPECT_EQ(kindsOf(lexed.tokens), std::vector<TokenKind>(7, TokenKind::Identifier));
}

TEST(LexerKeywords, whenHasATokenKindOfItsOwn) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("when");
  EXPECT_EQ(kindsOf(lexed.tokens), std::vector<TokenKind>{TokenKind::When});
}

// Spec 2.2 and 2.3: a word that is only the beginning of a keyword (of fn, class, DLL_PATH) is an identifier; so is the
// beginning of `when`, whatever the answer to question S1 is.
TEST(LexerKeywords, beginningOfAKeywordIsAnIdentifier) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("f clas DLL whe");
  EXPECT_EQ(kindsOf(lexed.tokens), std::vector<TokenKind>(4, TokenKind::Identifier));
}

// Spec 2.7: `u8 "…"` with whitespace in between is the keyword u8 followed by a string literal.
TEST(LexerKeywords, u8FollowedByWhitespaceIsTheKeyword) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("u8 x");
  EXPECT_EQ(kindsOf(lexed.tokens), (std::vector<TokenKind>{TokenKind::U8, TokenKind::Identifier}));
}

// Spec 2.3: `classic` is no keyword, so the keyword table has no token kind for it.
TEST(LexerKeywords, keywordTableHasNoKindForAWordThatIsNoKeyword) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_FALSE(lexer::keywordKindOf("classic").has_value());
}

} // namespace
} // namespace ipp::test
