// Tests of the lexer for the path of an import between `<` and `>` (spec 12.3; docs/fragen.md, S7 and S17): which `<`
// begins a path, how far the path goes and what a path without `>` gives. No test expects anything where the lexer
// stops at an open question: S43 (a directive or an error between `import` and `<`), S44 (`\\` at the end of a path
// without `>` in a directive) and S45 (a `\` in a path with its `>`).
//
// In the comments, `/` stands for a line break.

#include "LexedText.h"
#include "LiteralChecks.h"
#include "QuotedLiteralChecks.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {
namespace {

using lexer::TokenKind;
using Texts = std::vector<std::string>;

// The texts of the import paths of `text`, which the lexer must read without an error.
Texts pathsIn(std::string_view text) {
  const auto lexed = lexText(text);
  EXPECT_TRUE(lexed.diagnostics.empty()) << text;
  Texts paths;
  for(const auto& token : lexed.tokens) {
    if(token.kind == TokenKind::ImportPath) {
      paths.push_back(token.text);
    }
  }
  return paths;
}

// Spec 12.3: `import <std.ipp>` and `import … from <std.ipp>`.
TEST(LexerImportPath, pathBehindImportOrFromIsOneToken) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string_view word : {"import", "from"}) {
    const auto lexed = lexText(std::string(word) + " <std.ipp>;");
    EXPECT_EQ(textsOf(lexed.tokens), (Texts{std::string(word), "<std.ipp>", ";"}));
    EXPECT_EQ(lexed.tokens[1].kind, TokenKind::ImportPath);
    EXPECT_TRUE(lexed.diagnostics.empty());
  }
}

TEST(LexerImportPath, pathCarriesItsStartAndItsEnd) {
  IPP_REQUIRE_STAGE(M2);
  const auto lexed = lexText("import\n  <\u20AC.ipp>;");
  EXPECT_EQ(lexed.tokens[1].start.line, 2);
  EXPECT_EQ(lexed.tokens[1].start.offset, 9U);
  EXPECT_EQ(lexed.tokens[1].end.line, 2);
  EXPECT_EQ(lexed.tokens[1].end.offset, 18U);
}

// The example of S7: for the lexer, the three paths are right.
TEST(LexerImportPath, everythingBetweenTheSignsIsText) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(pathsIn("import <geometry/3D.ipp> as geo;\nimport < std.ipp >;\nimport <my lib/x.ipp> as x;"),
            (Texts{"<geometry/3D.ipp>", "< std.ipp >", "<my lib/x.ipp>"}));
}

TEST(LexerImportPath, nothingInAPathBeginsATokenACommentOrALiteral) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string path : {"<>", "<//>", "</*>", "<'>", "<\">", "<\"\"\">", "<#define>", "<#foo>", "<\u20AC`>",
                                "<\t>", "<100_>", "<1e999>", "<a<b>", "<import <a>", "<\u2028>"}) {
    EXPECT_EQ(pathsIn("import " + path + ";\n"), Texts{path});
  }
}

// `<=`, `<<`, `<<=`, `<<<` and `<<<=` are no operators where a path begins.
TEST(LexerImportPath, pathMayBeginWithTheCharactersOfALongerOperator) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string path : {"<=a>", "<<a>", "<<=a>", "<<<a>", "<<<=a>"}) {
    EXPECT_EQ(pathsIn("import " + path), Texts{path});
  }
}

TEST(LexerImportPath, pathEndsAtTheNextGreaterSign) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(textsOf(lexText("import <a>> 'b' // c >\nimport <a>`").tokens),
            (Texts{"import", "<a>", ">", "'b'", "import", "<a>"}));
  EXPECT_EQ(textsOf(lexText("import <a>= b").tokens), (Texts{"import", "<a>", "=", "b"}));
}

TEST(LexerImportPath, whitespaceAndCommentsMayStandBeforeThePath) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string_view between : {"", " ", "\t", "\n\r\n\r", "/* < */", "// <a\n", "/*\n*/"}) {
    EXPECT_EQ(pathsIn("import" + std::string(between) + "<a b>"), Texts{"<a b>"}) << between;
  }
}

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

TEST(LexerImportPath, lessBehindAPathIsAnOperator) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(textsOf(lexText("import <a> <b>").tokens), (Texts{"import", "<a>", "<", "b", ">"}));
}

TEST(LexerImportPath, anotherTokenBehindImportBeginsNoPath) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(lexText("import \"a b.ipp\"; from > 'a'").diagnostics.empty());
}

// The example of S17 without its `const`: the path ends at the end of line 1, and lines 2 and 3 are code.
TEST(LexerImportPath, pathWithoutAGreaterSignOnItsLineIsOneError) {
  IPP_REQUIRE_STAGE(M2);
  const std::string text = "import <std.ipp;\ni32 a = 100_;\ni32 b = 5 > 4 ? 1 : 2;";
  EXPECT_TRUE(hasErrorsOnLines(text, {1, 2}));
  EXPECT_EQ(textsOf(lexText(text).tokens),
            (Texts{"import", "i32", "a", "=", ";", "i32", "b", "=", "5", ">", "4", "?", "1", ":", "2", ";"}));
}

TEST(LexerImportPath, eachLineBreakEndsAPath) {
  IPP_REQUIRE_STAGE(M2);
  for(const auto& lineBreak : LINE_BREAKS) {
    EXPECT_EQ(textsOf(lexText("import <a 'b" + lineBreak + "> c").tokens), (Texts{"import", ">", "c"}));
    EXPECT_TRUE(hasErrorsOnLines("import <a 'b" + lineBreak + "> c", {1}));
  }
}

TEST(LexerImportPath, endOfTheFileEndsAPath) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("import\n<", {2}));
  EXPECT_TRUE(hasErrorsOnLines("import <a", {1}));
}

TEST(LexerImportPath, messageForAPathWithoutAGreaterSignNamesTheRule) {
  IPP_REQUIRE_STAGE(M2);
  const auto lexed = lexText("import <a");
  ASSERT_EQ(lexed.diagnostics.size(), 1U);
  EXPECT_EQ(lexed.diagnostics.front().message,
            "[Lexer] : the path of an import is not closed by > before the end of its line");
}

// Outside a directive, a `\` in a path without `>` is a part of it like everything else.
TEST(LexerImportPath, backslashInAPathWithoutAGreaterSignIsNoFurtherError) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string_view path : {"<a\\b", "<a\\", "<a\\\\", "<\\q \\"}) {
    EXPECT_TRUE(hasErrorsOnLines("import " + std::string(path) + "\nz \\\nz", {1, 2})) << path;
  }
}

// The `import` has had its path, so `3D` is code.
TEST(LexerImportPath, lessBehindAPathWithoutAGreaterSignIsAnOperator) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("import <a\n<b> 3D", {1, 2}));
  EXPECT_EQ(textsOf(lexText("import <a\n` <b>").tokens), (Texts{"import", "<", "b", ">"}));
}

TEST(LexerImportPath, nextImportBehindAPathWithoutAGreaterSignHasItsOwnPath) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(textsOf(lexText("import <a\nimport <b c>").tokens), (Texts{"import", "import", "<b c>"}));
}

TEST(LexerImportPath, importInADirectiveHasAPath) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(pathsIn("#define X import <a b>"), Texts{"<a b>"});
  EXPECT_EQ(pathsIn("#define X import \\\n<a b>"), Texts{"<a b>"});
  EXPECT_EQ(pathsIn("#define X from /* c */ <a b>\n#define Y"), Texts{"<a b>"});
  EXPECT_EQ(textsOf(lexText("#foo import <a b>").tokens), (Texts{"import", "<a b>"}));
}

TEST(LexerImportPath, pathInADirectiveBelongsToIt) {
  IPP_REQUIRE_STAGE(M2);
  const auto lexed = lexText("#define X import <a>");
  EXPECT_EQ(lexed.tokens[3].line.directivePart, lexer::DirectivePart::Content);
}

TEST(LexerImportPath, lessBehindAnotherTokenOfADirectiveBeginsNoPath) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(pathsIn("#define X < a > b"), Texts{});
  EXPECT_EQ(pathsIn("#define import x < a > b"), Texts{});
  EXPECT_EQ(textsOf(lexText("#foo < a >").tokens), (Texts{"<", "a", ">"}));
}

// The `import` before the directive does not belong to it.
TEST(LexerImportPath, lessInADirectiveDoesNotLookAtTheCodeBeforeIt) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(textsOf(lexText("import\n#define < 'a' >").tokens), (Texts{"import", "#define", "<", "'a'", ">"}));
  EXPECT_EQ(textsOf(lexText("import\n#foo < 'a' >").tokens), (Texts{"import", "<", "'a'", ">"}));
}

TEST(LexerImportPath, lessInADirectiveDoesNotLookAtTheDirectiveBeforeIt) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(pathsIn("#define import\n#define < 'a' > b"), Texts{});
  EXPECT_EQ(textsOf(lexText("#define import\n#foo < 'a' >").tokens), (Texts{"#define", "import", "<", "'a'", ">"}));
}

// The code outside directives never looks back into one: `i32 a = b` / `#define I import` / `< c;`.
TEST(LexerImportPath, lessOutsideDirectivesDoesNotLookIntoADirective) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(pathsIn("i32 a = b\n#define I import\n< c;"), Texts{});
  EXPECT_EQ(pathsIn("#define I import\n< c;"), Texts{});
  EXPECT_EQ(pathsIn("#define I import\n< 'c' >"), Texts{});
}

TEST(LexerImportPath, importBehindADirectiveHasAPath) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(pathsIn("#ifdef A\nimport <a b>;\n#else\nimport <c d>;\n#endif"), (Texts{"<a b>", "<c d>"}));
}

// The last token before the `<` stands behind the directive, so the `import` before the directive does not matter.
TEST(LexerImportPath, tokenBehindTheDirectiveDecidesAboutTheNextLess) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(pathsIn("import\n#define X\n\"a\"; b < 'c' > d"), Texts{});
  EXPECT_EQ(pathsIn("import\n#define X\nimport <a b>"), Texts{"<a b>"});
}

// A directive name in the middle of a line begins no directive, so it is a token like every other.
TEST(LexerImportPath, directiveNameThatBeginsNoDirectiveIsATokenBetweenImportAndLess) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(pathsIn("import #define < 'a' >"), Texts{});
}

// The consequence of S19: the `\` at the end of the path continues the directive.
TEST(LexerImportPath, backslashAtTheEndOfAPathWithoutAGreaterSignContinuesTheDirective) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string_view path : {"<a \\", "<\\", "<a\\\\\\"}) {
    const std::string text = "#define X import " + std::string(path) + "\n<b> \\\nz";
    const auto tokens = lexText(text).tokens;
    EXPECT_TRUE(hasErrorsOnLines(text, {1})) << path;
    EXPECT_EQ(textsOf(tokens), (Texts{"#define", "X", "import", "<", "b", ">", "z"})) << path;
    EXPECT_TRUE(tokens[3].line.continuesDirective) << path;
    EXPECT_FALSE(tokens[3].line.hasErrorBefore) << path;
  }
}

TEST(LexerImportPath, pathWithoutAGreaterSignAndWithoutABackslashAtItsEndEndsTheDirective) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(lexText("#define X import <a\nz").tokens[3].line.directivePart, lexer::DirectivePart::None);
}

// Without a line break behind it, the `\` continues nothing (L6).
TEST(LexerImportPath, pathInADirectiveWithABackslashAtTheEndOfTheFileIsOneError) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("#define X import <a\\", {1}));
}

} // namespace
} // namespace ipp::test
