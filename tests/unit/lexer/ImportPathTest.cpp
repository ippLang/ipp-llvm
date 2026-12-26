// Tests of the lexer for the path of an import between `<` and `>` (spec 12.3): a path of tokens with nothing between
// them gives these tokens until question S7 is in the spec (provisional; work plan, stage M1, *Offene Fragen*, S7), and
// a `<` that begins no path is a normal token. No test expects anything for an open case.

#include "LexedText.h"
#include "RequireStage.h"

#include "lexer/ImportPathStops.h"
#include "lexer/NumberRules.h"

#include <gtest/gtest.h>

#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {
namespace {

using Texts = std::vector<std::string>;

// Spec 12.3: `import <std.ipp>` and `import … from <std.ipp>`.
TEST(LexerImportPath, pathOfTokensGivesTheseTokens) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view word : {"import", "from"}) {
    const auto lexed = lexText(std::string(word) + " <std.ipp>;");
    EXPECT_EQ(textsOf(lexed.tokens), (Texts{std::string(word), "<", "std", ".", "ipp", ">", ";"}));
    EXPECT_TRUE(lexed.diagnostics.empty());
  }
}

TEST(LexerImportPath, everyKindOfTokenThatIsNoLiteralBetweenQuotesMayStandInAPath) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("import <a/b-1.5e3+0x1F=class.b#define:_>");
  EXPECT_EQ(textsOf(lexed.tokens), (Texts{"import", "<", "a", "/", "b", "-", "1.5e3", "+", "0x1F", "=", "class", ".",
                                          "b", "#define", ":", "_", ">"}));
}

TEST(LexerImportPath, emptyPathGivesNoOpenCase) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(textsOf(lexText("import <>").tokens), (Texts{"import", "<", ">"}));
}

// Behind another token than `import` or `from`, `<` begins no path, so whitespace, literals and errors may follow.
TEST(LexerImportPath, lessBehindAnotherTokenBeginsNoPath) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view before :
      {"a", "import a", "from a", "important", "import_from", "import (", "import \"a\""}) {
    const auto lexed = lexText(std::string(before) + " < 'b' > c");
    EXPECT_TRUE(lexed.diagnostics.empty()) << before;
  }
  EXPECT_TRUE(lexText("< a").diagnostics.empty());
  EXPECT_EQ(lexText("a < 3D > b").diagnostics.size(), 1U);
}

TEST(LexerImportPath, anotherTokenBehindImportBeginsNoPath) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(lexText("import \"a b.ipp\"; from > 'a'").diagnostics.empty());
}

// The path ends at the first `>`; what stands behind it is read as everywhere.
TEST(LexerImportPath, textBehindThePathDoesNotBelongToIt) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("import <a> 'b' // c >\nimport <a>`");
  EXPECT_EQ(lexed.diagnostics.size(), 1U);
}

TEST(LexerImportPath, importInsideACheckedPathIsAToken) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("import<import<a>");
  EXPECT_EQ(textsOf(lexed.tokens), (Texts{"import", "<", "import", "<", "a", ">"}));
  EXPECT_TRUE(lexed.diagnostics.empty());
}

// Under both options of S14 the errors stand on the line of `'''`, because no path of an import can begin behind it:
// without `import` or `from` before it, a `<` is a normal token, and without a `<` there is no path.
TEST(LexerImportPath, threeSingleQuotesWithoutAPathBehindThemHaveErrorsOnlyOnTheirLine) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {"a ''' < b\nc", "import ''' b\nc", "from '''\nc", "from a ''' < b\nc"}) {
    EXPECT_EQ(errorLinesOf(lexText(text).diagnostics), std::set<int>{1}) << text;
  }
}

TEST(LexerImportPath, pathIsTheTextUpToTheNextGreaterSignOfTheLine) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(lexer::importPathAt(lexer::SourceCursor("<a b> c>")), std::optional<std::string_view>("a b"));
  EXPECT_EQ(lexer::importPathAt(lexer::SourceCursor("<>")), std::optional<std::string_view>(""));
  EXPECT_EQ(lexer::importPathAt(lexer::SourceCursor("<= '>' >")), std::optional<std::string_view>("= '"));
}

TEST(LexerImportPath, pathWithoutAGreaterSignOnItsLineIsNotFound) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {"<", "<a", "<a\n>", "<a\r>", "<a\r\n>"}) {
    EXPECT_EQ(lexer::importPathAt(lexer::SourceCursor(text)), std::nullopt) << text;
  }
}

// Spec 2.5: the value rounds to the nearest one, half to even. The largest finite f64 is 2^1024 - 2^971 and the largest
// finite f32 is 2^128 - 2^104; from the middle between it and the next power of two on, a value rounds to infinity.
TEST(LexerImportPath, literalBeyondTheLargestFiniteValueRoundsToInfinity) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view literal :
      {"1e999", "1.7976931348623159e308", "1_000.0e400", "1e39f", "3.40282356779733661638e38f", "1e999f"}) {
    EXPECT_TRUE(lexer::roundsToInfinity(literal)) << literal;
  }
}

TEST(LexerImportPath, literalUpToTheLargestFiniteValueDoesNotRoundToInfinity) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view literal :
      {"1.7976931348623158e308", "1e39", "3.40282356779733661637e38f", "1e38f", "0e999", "1e-999", "1_000.5", "1f"}) {
    EXPECT_FALSE(lexer::roundsToInfinity(literal)) << literal;
  }
}

// The range of an integer literal is not a matter of spec 2.5, however long the literal is.
TEST(LexerImportPath, integerLiteralDoesNotRoundToInfinity) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_FALSE(lexer::roundsToInfinity("1" + std::string(400, '0')));
  EXPECT_FALSE(lexer::roundsToInfinity("0x" + std::string(400, 'F')));
}

} // namespace
} // namespace ipp::test
