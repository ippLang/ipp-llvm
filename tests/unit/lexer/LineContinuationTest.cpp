// Tests of the lexer for a `\` outside comments and literals: directly before the line break of a directive line it
// continues the directive on the next line (docs/fragen.md, L6); everywhere else it is an error (spec 2). Which lines
// belong to a directive is tested in DirectivePartsTest.cpp.

#include "LexedText.h"
#include "LiteralChecks.h"
#include "QuotedLiteralChecks.h"
#include "RequireStage.h"
#include "SpecTables.h"

#include <gtest/gtest.h>

#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {
namespace {

using Texts = std::vector<std::string>;

/// A text without an error that ends with the token `last`, and whether this token stands on a line that continues a
/// directive.
///
/// **Sources:** docs/fragen.md, L6 and S8 (a tab before a directive name); spec 2.1 (block comments in a directive),
/// spec 16.1 (where a directive ends).
struct ContinuedLineCase {
  const std::string_view text;
  const bool lastTokenContinues;
};

TEST(LexerLineContinuation, backslashBeforeEachLineBreakContinuesADirective) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& lineBreak : LINE_BREAKS) {
    const auto lexed = lexText("#define X 1 \\" + lineBreak + "+ 2");
    EXPECT_TRUE(lexed.diagnostics.empty());
    EXPECT_EQ(textsOf(lexed.tokens), (Texts{"#define", "X", "1", "+", "2"}));
    EXPECT_EQ(lexed.tokens[3].start.line, 2);
    EXPECT_TRUE(lexed.tokens[3].line.continuesDirective);
  }
}

// L6: this holds for every directive.
TEST(LexerLineContinuation, everyDirectiveCanBeContinued) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [name, kind] : SPEC_DIRECTIVE_NAMES) {
    const auto lexed = lexText(std::string(name) + "\\\nx");
    EXPECT_TRUE(lexed.diagnostics.empty()) << name;
    EXPECT_TRUE(lexed.tokens[1].line.continuesDirective) << name;
  }
}

TEST(LexerLineContinuation, everyTokenOfAContinuedLineRecordsIt) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("#define X \\\na + 'b'\nc");
  const std::vector<bool> expected = {false, false, true, true, true, false, false};
  ASSERT_EQ(lexed.tokens.size(), expected.size());
  for(std::size_t i = 0; i < expected.size(); ++i) {
    EXPECT_EQ(lexed.tokens[i].line.continuesDirective, expected[i]) << i;
  }
}

TEST(LexerLineContinuation, directiveGoesOnOverSeveralLines) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("#define X \\\na \\\r\n\\\rb \\\n// c\nd");
  EXPECT_TRUE(lexed.diagnostics.empty());
  EXPECT_EQ(textsOf(lexed.tokens), (Texts{"#define", "X", "a", "b", "d"}));
  EXPECT_TRUE(lexed.tokens[3].line.continuesDirective);
  EXPECT_EQ(lexed.tokens[3].start.line, 4);
  EXPECT_FALSE(lexed.tokens[4].line.continuesDirective);
}

TEST(LexerLineContinuation, onlyTheLineDirectlyBehindTheBackslashIsContinued) {
  IPP_REQUIRE_STAGE(M1);
  const std::vector<ContinuedLineCase> cases = {
      {"#define X\nz", false},
      {"#define X \\\nz", true},
      {"#define X\\\nz", true},
      {"#define X \\\n\nz", false},
      {"#define X \\\n\\\nz", true},
      {"#define X \\\n a\nz", false},
      {"#define X \\\n /* c */ z", true},
      {"/* c */ #define X \\\nz", true},
      {"/* c\n */ #define X \\\nz", true},
      {"  #define X /* c */\\\nz", true},
      {"\t#define X \\\nz", true},
      {"#define X \\\n#define z", true},
      {"#define X \"\\\\\" \\\nz", true},
      {"#define X\n#undef X \\\nz", true},
  };
  for(const auto& [text, lastTokenContinues] : cases) {
    const auto lexed = lexText(text);
    EXPECT_TRUE(lexed.diagnostics.empty()) << text;
    ASSERT_GE(lexed.tokens.size(), 2U) << text;
    EXPECT_EQ(lexed.tokens[lexed.tokens.size() - 2].line.continuesDirective, lastTokenContinues) << text;
  }
}

// The line break counts as whitespace between tokens (L6).
TEST(LexerLineContinuation, continuationSeparatesTokens) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(textsOf(lexText("#define X a\\\nb +\\\n+").tokens), (Texts{"#define", "X", "a", "b", "+", "+"}));
}

TEST(LexerLineContinuation, continuedLineMayBeEmptyAtTheEndOfTheFile) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("#define X \\\n");
  EXPECT_TRUE(lexed.diagnostics.empty());
  EXPECT_TRUE(lexed.tokens.back().line.continuesDirective);
}

// L6: the `\` is the last character of the line, directly before the line break.
TEST(LexerLineContinuation, whitespaceOrCommentBehindTheBackslashIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view behind : {" ", "\t", "// c", "/* c */", " // c"}) {
    const std::string text = "#define X \\" + std::string(behind) + "\nz";
    EXPECT_TRUE(hasErrorsOnLines(text, {1}));
    EXPECT_FALSE(lexText(text).tokens.back().line.continuesDirective) << text;
  }
}

TEST(LexerLineContinuation, backslashBeforeAContinuingBackslashIsError) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(hasErrorsOnLines("#define X \\\\\nz", {1}));
  EXPECT_TRUE(lexText("#define X \\\\\nz").tokens[2].line.continuesDirective);
}

TEST(LexerLineContinuation, backslashInsideADirectiveLineIsError) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(hasErrorsOnLines("#define X \\ 1", {1}));
  EXPECT_TRUE(hasErrorsOnLines("#define X \\x\nz", {1}));
  EXPECT_TRUE(hasErrorsOnLines("#define X \\\n1 \\ 2 \\\n3", {2}));
}

// Without a line break behind it, the `\` stands not directly before a line break (L6).
TEST(LexerLineContinuation, backslashAtTheEndOfTheFileIsError) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(hasErrorsOnLines("#define X \\", {1}));
  EXPECT_TRUE(hasErrorsOnLines("#define X \\\n\\", {2}));
  EXPECT_TRUE(hasErrorsOnLines("\\", {1}));
}

TEST(LexerLineContinuation, backslashOutsideADirectiveLineIsOneError) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view line : {"\\", " \\", "\\ ", "\\ // c", "\\n"}) {
    EXPECT_TRUE(hasErrorsOnLines("a\n" + std::string(line) + "\nb", {2}));
  }
}

TEST(LexerLineContinuation, backslashBeforeEachLineBreakOutsideADirectiveIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& lineBreak : LINE_BREAKS) {
    EXPECT_TRUE(hasErrorsOnLines("i32 a = 1 + \\" + lineBreak + "2;", {1}));
  }
}

TEST(LexerLineContinuation, everyBackslashOutsideADirectiveIsAnErrorOfItsOwn) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(lexText("\\\\\\").diagnostics.size(), 3U);
}

TEST(LexerLineContinuation, tokensAroundAnErroneousBackslashAreRead) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(textsOf(lexText("a\\b \\\nc").tokens), (Texts{"a", "b", "c"}));
}

// Spec 16.1: a directive is the first token on its line, so `a #define X` is none.
TEST(LexerLineContinuation, backslashBehindADirectiveNameThatIsNotTheFirstTokenIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view before : {"a ", "+", "1 ", "\"s\" ", "'c' "}) {
    EXPECT_TRUE(hasErrorsOnLines(std::string(before) + "#define X \\\nz", {1}));
  }
}

TEST(LexerLineContinuation, backslashOnTheLineBehindADirectiveIsError) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(hasErrorsOnLines("#define X 1\n\\\nz", {2}));
  EXPECT_TRUE(hasErrorsOnLines("#define X \\\n1\n2 \\\nz", {3}));
}

// Spec 2.1: a line break inside a block comment ends the directive.
TEST(LexerLineContinuation, backslashBehindABlockCommentThatEndedTheDirectiveIsError) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(hasErrorsOnLines("#define X 1 /* a\n b */ + 2 \\\nz", {2}));
  EXPECT_TRUE(hasErrorsOnLines("#define X \\\n1 /* a\n b */ \\\nz", {3}));
}

TEST(LexerLineContinuation, backslashAtTheEndOfALineInACommentDoesNotContinueADirective) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {"#define X // c \\\nz", "#define X /* c \\\n */ z"}) {
    const auto lexed = lexText(text);
    EXPECT_TRUE(lexed.diagnostics.empty()) << text;
    EXPECT_FALSE(lexed.tokens[2].line.continuesDirective) << text;
  }
}

// The line on which a string of several lines ends belongs to the directive (docs/fragen.md, S9), but the `\` inside
// the string is not recorded as the continuation of the directive.
TEST(LexerLineContinuation, continuationInsideAStringIsNotRecorded) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {"#define X \"a \\\nb\" z", "#define X \\\n\"a \\\nb\" z"}) {
    const auto lexed = lexText(text);
    EXPECT_TRUE(lexed.diagnostics.empty()) << text;
    EXPECT_FALSE(lexed.tokens[3].line.continuesDirective) << text;
  }
}

// An error in a directive that has begun does not end it (for `#foo`: docs/fragen.md, consequence under S18).
TEST(LexerLineContinuation, errorBehindTheDirectiveNameDoesNotEndTheDirective) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view error : {"`", "1_", "#foo", "\\ ", "''"}) {
    const std::string text = "#define X " + std::string(error) + " \\\nz";
    EXPECT_TRUE(hasErrorsOnLines(text, {1}));
    EXPECT_TRUE(lexText(text).tokens[2].line.continuesDirective) << text;
  }
}

// On a continued line, a directive name behind an error or another token begins no new directive.
TEST(LexerLineContinuation, directiveNameOnAContinuedLineBelongsToTheDirective) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(hasErrorsOnLines("#define X \\\n` #undef Y \\\nz", {2}));
  EXPECT_TRUE(hasErrorsOnLines("#define X \\\na #undef Y \\\n` \\\nz", {3}));
}

// An unknown name on a continued line does not change that the line belongs to the directive (docs/fragen.md,
// consequence under S18).
TEST(LexerLineContinuation, unknownDirectiveNameOnAContinuedLineDoesNotEndTheDirective) {
  IPP_REQUIRE_STAGE(M1);
  const std::string_view text = "#define X \\\n#foo \\\nz";
  EXPECT_TRUE(hasErrorsOnLines(text, {2}));
  EXPECT_TRUE(lexText(text).tokens[2].line.continuesDirective);
}

// Behind a token, a `#` with an unknown name begins no directive, just like a directive name there (spec 16.1).
TEST(LexerLineContinuation, backslashBehindAnUnknownNameThatIsNotAtTheStartOfTheLineIsError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a #foo \\\nz");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1});
  EXPECT_EQ(lexed.diagnostics.size(), 2U);
  EXPECT_FALSE(lexed.tokens[1].line.continuesDirective);
}

// The line behind the `\` of an unclosed character literal is a continued line (docs/fragen.md, S19).
TEST(LexerLineContinuation, backslashOfAnUnclosedCharacterLiteralIsRecorded) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(lexText("#define X 'a \\\nz").tokens[2].line.continuesDirective);
}

TEST(LexerLineContinuation, backslashBehindALiteralOfSeveralLinesOutsideADirectiveIsError) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(hasErrorsOnLines("\"a \\\nb\" \\\nz", {2}));
  EXPECT_TRUE(hasErrorsOnLines("x = \"\"\"\nb\"\"\" \\\nz", {2}));
}

TEST(LexerLineContinuation, messageSaysWhereABackslashMayStand) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_TRUE(isOneErrorWithMessage(
      "\\", "outside comments and literals a \\ may stand only directly before the line break of a directive line"));
}

} // namespace
} // namespace ipp::test
