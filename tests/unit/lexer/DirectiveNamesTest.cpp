// Tests of the lexer for directive names (spec 2.10): every name of the table is one token of its own kind, and every
// other `#` is one error on its line together with the name directly behind it (work plan, stage M1, task M1.4).

#include "LexedText.h"
#include "LiteralChecks.h"
#include "RequireStage.h"
#include "SpecTables.h"

#include "lexer/DirectiveNameTable.h"

#include <gtest/gtest.h>

#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {
namespace {

using lexer::TokenKind;
using Texts = std::vector<std::string>;

constexpr char ASCII_CASE_DISTANCE = 'a' - 'A';

// `text` with the letter at `index` in upper case.
std::string withUpperCaseAt(std::string_view text, std::size_t index) {
  std::string changed(text);
  changed[index] = static_cast<char>(changed[index] - ASCII_CASE_DISTANCE);
  return changed;
}

// everyNameOfTheSpecIsOneTokenOfItsKind finds every name of spec 2.10, so an equal count leaves no room for another
// entry.
TEST(LexerDirectiveNames, directiveNameTableHasOneEntryPerNameOfTheSpec) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(lexer::DIRECTIVE_NAMES.size(), SPEC_DIRECTIVE_NAMES.size());
}

TEST(LexerDirectiveNames, everyNameOfTheSpecIsOneTokenOfItsKind) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [name, kind] : SPEC_DIRECTIVE_NAMES) {
    EXPECT_TRUE(isOneToken(name, kind));
  }
}

TEST(LexerDirectiveNames, nameWithOneMoreLetterIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [name, kind] : SPEC_DIRECTIVE_NAMES) {
    EXPECT_TRUE(isOneError(std::string(name) + "x"));
  }
}

TEST(LexerDirectiveNames, nameWithOneLetterFewerIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [name, kind] : SPEC_DIRECTIVE_NAMES) {
    EXPECT_TRUE(isOneError(name.substr(0, name.size() - 1)));
  }
}

// Spec 2.10: names are case-sensitive.
TEST(LexerDirectiveNames, nameWithAnUpperCaseLetterIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [name, kind] : SPEC_DIRECTIVE_NAMES) {
    EXPECT_TRUE(isOneError(withUpperCaseAt(name, 1)));
    EXPECT_TRUE(isOneError(withUpperCaseAt(name, name.size() - 1)));
  }
}

// Spec 2.10: `-` belongs to the name.
TEST(LexerDirectiveNames, nameWithAHyphenBehindItIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [name, kind] : SPEC_DIRECTIVE_NAMES) {
    EXPECT_TRUE(isOneError(std::string(name) + "-"));
  }
}

TEST(LexerDirectiveNames, hyphenBehindANameBeginsNoOperator) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("#define->x");
  EXPECT_EQ(textsOf(lexed.tokens), (Texts{">", "x"}));
  EXPECT_EQ(lexed.diagnostics.size(), 1U);
}

// Spec 2.2: letters of the categories Ll (U+00E4), Lu (U+00C4), Lt (U+01C5), Lm (U+02B0) and Lo (U+4E2D).
TEST(LexerDirectiveNames, nameWithALetterOutsideAsciiBehindItIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [name, kind] : SPEC_DIRECTIVE_NAMES) {
    for(const std::string_view letter : {"\u00E4", "\u00C4", "\u01C5", "\u02B0", "\u4E2D"}) {
      EXPECT_TRUE(isOneError(std::string(name) + std::string(letter)));
    }
  }
}

// Spec 2.10: only letters and `-` belong to the name, so a digit and `_` begin the next token.
TEST(LexerDirectiveNames, digitOrUnderscoreBehindANameBeginsTheNextToken) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [name, kind] : SPEC_DIRECTIVE_NAMES) {
    for(const std::string_view behind : {"1", "0x1F", "_", "_x"}) {
      const auto lexed = lexText(std::string(name) + std::string(behind));
      EXPECT_EQ(textsOf(lexed.tokens), (Texts{std::string(name), std::string(behind)}));
      EXPECT_TRUE(lexed.diagnostics.empty()) << name << behind;
    }
  }
}

TEST(LexerDirectiveNames, operatorLiteralOrCommentMayStandDirectlyBehindAName) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view behind : {"(", ".", "+", "\"a\"", "'a'"}) {
    EXPECT_EQ(textsOf(lexText("#case" + std::string(behind)).tokens), (Texts{"#case", std::string(behind)}));
  }
  EXPECT_EQ(textsOf(lexText("#case/**/x").tokens), (Texts{"#case", "x"}));
}

// The examples of spec 2.10 and names that are only a part of a name of the table.
TEST(LexerDirectiveNames, otherNameIsOneErrorAndNoToken) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {"#foo", "#Define", "#definex", "#if", "#switch", "#switch-", "#start",
                                     "#switch-start-end", "#-define", "#-", "#when", "#DEFINE", "#\u00E4", "#elseif"}) {
    EXPECT_TRUE(isOneError(text));
  }
}

TEST(LexerDirectiveNames, hashWithoutANameIsOneError) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(isOneError("#"));
}

TEST(LexerDirectiveNames, hashMayEndTheFile) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\n#");
  EXPECT_EQ(textsOf(lexed.tokens), Texts{"a"});
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2});
}

// Spec 2.10: `# define A` is an error; `define` is then an identifier.
TEST(LexerDirectiveNames, whitespaceOrCommentBetweenHashAndNameIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {"# define", "#\tdefine", "#/**/define", "#\ndefine"}) {
    const auto lexed = lexText(text);
    EXPECT_EQ(lexed.diagnostics.size(), 1U) << text;
    EXPECT_EQ(kindsOf(lexed.tokens), std::vector<TokenKind>{TokenKind::Identifier}) << text;
  }
}

TEST(LexerDirectiveNames, tokensBehindAnUnknownNameAreRead) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(textsOf(lexText("#foo x + 1").tokens), (Texts{"x", "+", "1"}));
  EXPECT_EQ(textsOf(lexText("#foo_1").tokens), Texts{"_1"});
}

TEST(LexerDirectiveNames, everyHashWithoutADirectiveNameIsAnErrorOfItsOwn) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("##foo#\n#define X #x");
  EXPECT_EQ(lexed.diagnostics.size(), 4U);
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), (std::set<int>{1, 2}));
}

TEST(LexerDirectiveNames, hashDirectlyBeforeADirectiveNameIsItsOwnError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("##define");
  EXPECT_EQ(lexed.diagnostics.size(), 1U);
  EXPECT_EQ(textsOf(lexed.tokens), Texts{"#define"});
}

// A directive name that begins no directive is a token as well (DirectivePartsTest.cpp); whether it is an error is
// checked by the preprocessor (spec 16.1).
TEST(LexerDirectiveNames, nameBehindAnotherTokenIsATokenForTheLexer) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a#define #else");
  EXPECT_EQ(textsOf(lexed.tokens), (Texts{"a", "#define", "#else"}));
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerDirectiveNames, hashInACommentOrLiteralHasNoMeaning) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("// #foo\n/* #foo */ \"#foo\" '#'");
  EXPECT_EQ(textsOf(lexed.tokens), (Texts{"\"#foo\"", "'#'"}));
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerDirectiveNames, nameCarriesItsStartAndItsEnd) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\n  #switch-start Target");
  EXPECT_EQ(lexed.tokens[1].start.line, 2);
  EXPECT_EQ(lexed.tokens[1].start.offset, 4U);
  EXPECT_EQ(lexed.tokens[1].end.line, 2);
  EXPECT_EQ(lexed.tokens[1].end.offset, 17U);
}

TEST(LexerDirectiveNames, messageNamesTheHashAndTheName) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(isOneErrorWithMessage("#definex", "#definex is not the name of a directive"));
  EXPECT_TRUE(isOneErrorWithMessage("#", "# is not the name of a directive"));
}

} // namespace
} // namespace ipp::test
