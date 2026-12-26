// Tests of the lexer for identifiers (spec 2.2): letters of the categories Lu, Ll, Lt, Lm and Lo of Unicode 15.0, `_`
// and the ASCII digits; no normalization. A character outside comments and literals that is unassigned in Unicode
// 15.0 is open question S6 (work plan, stage M1, *Offene Fragen*), so no test here expects anything for it; the
// Unicode tables themselves are tested in UnicodeCategoriesTest.cpp.

#include "LexedText.h"
#include "RequireStage.h"

#include "lexer/IdentifierReader.h"
#include "lexer/SourceCursor.h"

#include <gtest/gtest.h>

#include <string>

namespace ipp::test {
namespace {

using lexer::TokenKind;

// The identifiers of the example of spec 2.2.
TEST(LexerIdentifiers, identifiersOfTheSpecExampleAreIdentifiers) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("counter _tmp2 gr\u00F6\u00DFe _ _1000 classic");
  const std::vector<std::string> expectedTexts = {"counter", "_tmp2", "gr\u00F6\u00DFe", "_", "_1000", "classic"};
  EXPECT_EQ(textsOf(lexed.tokens), expectedTexts);
  EXPECT_EQ(kindsOf(lexed.tokens), std::vector<TokenKind>(expectedTexts.size(), TokenKind::Identifier));
  EXPECT_TRUE(lexed.diagnostics.empty());
}

// Spec 2.2: letters of every subcategory of L: a (Ll), Z (Lu), U+01C5 (Lt), U+02B0 (Lm), U+4E2D (Lo).
TEST(LexerIdentifiers, lettersOfEveryLetterCategoryFormAnIdentifier) {
  IPP_REQUIRE_STAGE(M1);
  const std::string word = "aZ\u01C5\u02B0\u4E2D";
  const auto lexed = lexText(word);
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{word});
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerIdentifiers, letterOutsideAsciiMayBeginAnIdentifier) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("\u00E9t\u00E9");
  EXPECT_EQ(kindsOf(lexed.tokens), std::vector<TokenKind>{TokenKind::Identifier});
}

// U+31350 belongs to CJK Unified Ideographs Extension H, which Unicode 15.0 added (category Lo).
TEST(LexerIdentifiers, letterAddedInUnicode15IsALetter) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("x\U00031350");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"x\U00031350"});
  EXPECT_TRUE(lexed.diagnostics.empty());
}

// Spec 2.2: in `größe` with o followed by U+0308, U+0308 (category Mn) is not a letter.
TEST(LexerIdentifiers, combiningMarkEndsAnIdentifier) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("gro\u0308\u00DFe");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"gro", "\u00DFe"}));
}

// Spec 2.2: `größe` with o followed by U+0308 is an error.
TEST(LexerIdentifiers, combiningMarkIsError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("x\ngro\u0308\u00DFe");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2});
}

// Spec 2.2: the precomposed ö (U+00F6) is a letter, and the lexer does not normalize.
TEST(LexerIdentifiers, precomposedAndDecomposedSpellingsAreDifferentTexts) {
  IPP_REQUIRE_STAGE(M1);
  const auto precomposed = lexText("gr\u00F6\u00DFe");
  const auto decomposed = lexText("gro\u0308\u00DFe");
  ASSERT_EQ(textsOf(precomposed.tokens).size(), 1U);
  EXPECT_NE(textsOf(precomposed.tokens), textsOf(decomposed.tokens));
}

TEST(LexerIdentifiers, asciiDigitsMayFollowTheFirstCharacter) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("x0123456789");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"x0123456789"});
}

// Spec 2.2: the digits of an identifier are exactly 0 to 9; `:` follows `9` in ASCII and is no part of the identifier.
TEST(LexerIdentifiers, colonDirectlyBehindADigitEndsAnIdentifier) {
  IPP_REQUIRE_STAGE(M1);
  lexer::SourceCursor cursor("x9:");
  EXPECT_EQ(lexer::readIdentifierOrKeyword(cursor).text, "x9");
}

// Spec 2.2: U+0663 (Arabic-Indic digit three) is not a digit of an identifier.
TEST(LexerIdentifiers, nonAsciiDigitEndsAnIdentifier) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("x\u0663");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"x"});
}

TEST(LexerIdentifiers, nonAsciiDigitCannotBeginAnIdentifier) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("\u0663x");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"x"});
}

TEST(LexerIdentifiers, nonAsciiDigitIsError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("x\nx\u0663");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2});
}

// Spec 2.2: `price€` is an error, because € is not a letter (the error itself: LexerNotPartOfAnyToken.euroSignIsError).
TEST(LexerIdentifiers, euroSignEndsAnIdentifier) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("price\u20AC");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"price"});
}

// Spec 2.1: every character of a comment is ignored, whatever its Unicode category.
TEST(LexerIdentifiers, unassignedCharacterInACommentIsIgnored) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("// \U0002EBF0\na");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"a"});
  EXPECT_TRUE(lexed.diagnostics.empty());
}

} // namespace
} // namespace ipp::test
