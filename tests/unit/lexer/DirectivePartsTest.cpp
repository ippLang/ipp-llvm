// Tests of what a token records about directives (spec 16.1; docs/fragen.md, L6, S8, S9, S11, S12, S18 and S19): which
// line begins a directive and how far the directive goes. In the comments, `/` stands for a line break.

#include "LexedText.h"
#include "LiteralChecks.h"
#include "QuotedLiteralChecks.h"
#include "RequireStage.h"
#include "SpecTables.h"

#include <gtest/gtest.h>

#include <llvm/Support/ErrorHandling.h>

#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {
namespace {

using lexer::DirectivePart;

char letterOf(DirectivePart part) {
  switch(part) {
    case DirectivePart::None: return '-';
    case DirectivePart::Name: return 'N';
    case DirectivePart::Content: return 'C';
    case DirectivePart::UnknownDirective: return 'U';
  }
  llvm_unreachable("every DirectivePart has a letter");
}

// One letter per token of `text`, also for the last token `EndOfFile`: `-` None, `N` Name, `C` Content, `U`
// UnknownDirective.
std::string partsIn(std::string_view text) {
  std::string parts;
  for(const auto& token : lexText(text).tokens) {
    parts += letterOf(token.line.directivePart);
  }
  return parts;
}

TEST(LexerDirectiveParts, everyDirectiveNameAtTheStartOfItsLineBeginsADirective) {
  IPP_REQUIRE_STAGE(M2);
  for(const auto& [name, kind] : SPEC_DIRECTIVE_NAMES) {
    EXPECT_EQ(partsIn("a\n" + std::string(name) + " b c\nd"), "-NCC--") << name;
  }
}

TEST(LexerDirectiveParts, whitespaceAndCommentsMayStandBeforeADirective) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string_view before : {"", "  ", "\t", " \t ", "/* c */", "/* ` */ /**/", "/* a\nb */", "\n", "\r"}) {
    EXPECT_EQ(partsIn(std::string(before) + "#define X"), "NC-") << before;
    EXPECT_EQ(partsIn(std::string(before) + "#foo X"), "U-") << before;
  }
}

TEST(LexerDirectiveParts, directiveNameBehindATokenBeginsNoDirective) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string_view before : {"a ", "+", "1 ", "'a' ", "\"a\" "}) {
    EXPECT_EQ(partsIn(std::string(before) + "#define X"), "----") << before;
    EXPECT_EQ(partsIn(std::string(before) + "#foo X"), "---") << before;
  }
}

// S11 and its consequence: everything that is reported as an error counts, except the `#` of S18.
TEST(LexerDirectiveParts, directiveNameBehindAnErrorBeginsNoDirective) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string_view before :
      {"100_ ", "\u20AC", "`", "\\", "\\ ", "''", "'ab' ", "\"\\q\" ", "\"\"\"x\"\"\" "}) {
    EXPECT_EQ(partsIn(std::string(before) + "#define X"), "---") << before;
    EXPECT_EQ(partsIn(std::string(before) + "#foo X"), "--") << before;
  }
}

// The example of S11.
TEST(LexerDirectiveParts, backslashBehindADirectiveNameThatFollowsAnErrorIsError) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("100_ #define X 5 \\\n+ 1 \\\n+ 2", {1, 1, 2}));
  EXPECT_TRUE(hasErrorsOnLines("100_ #foo X \\\n+ 1", {1, 1, 1}));
}

// The example of S12, also with an error in the literal.
TEST(LexerDirectiveParts, directiveNameBehindTheEndOfALiteralFromAnEarlierLineBeginsNoDirective) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(partsIn("str t = \"\"\"\n    Hallo\n    \"\"\" #define X 5\n;"), "---------");
  EXPECT_EQ(partsIn("str t = \"\"\"\n    \\q\n    \"\"\" #define X 5\n;"), "--------");
  EXPECT_EQ(partsIn("\"a \\\nb\" #define X"), "----");
  EXPECT_EQ(partsIn("\"\\q \\\nb\" #foo X"), "--");
}

TEST(LexerDirectiveParts, backslashBehindADirectiveNameThatFollowsTheEndOfALiteralIsError) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("\"a \\\nb\" #define X \\\nz", {2}));
  EXPECT_TRUE(hasErrorsOnLines("\"\"\"\n\\q\n\"\"\" #define X \\\nz", {2, 3}));
  EXPECT_TRUE(hasErrorsOnLines("\"a \\\nb\" #foo X \\\nz", {2, 2}));
}

TEST(LexerDirectiveParts, directiveMayBeginOnTheLineBehindALiteralOfSeveralLines) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(partsIn("\"a \\\nb\"\n#define X"), "-NC-");
  EXPECT_EQ(partsIn("\"a\n#define X"), "NC-");
}

TEST(LexerDirectiveParts, directiveEndsAtTheEndOfItsLine) {
  IPP_REQUIRE_STAGE(M2);
  for(const auto& lineBreak : LINE_BREAKS) {
    EXPECT_EQ(partsIn("#define X" + lineBreak + "z"), "NC--");
    EXPECT_EQ(partsIn("#foo X" + lineBreak + "z"), "U--");
    EXPECT_EQ(partsIn("#define X /*" + lineBreak + "*/ z"), "NC--");
    EXPECT_EQ(partsIn("#foo X /*" + lineBreak + "*/ z"), "U--");
  }
}

TEST(LexerDirectiveParts, directiveBehindABlockCommentThatEndedAnotherOneBegins) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(partsIn("#define X /*\n*/ #undef Y"), "NCNC-");
}

TEST(LexerDirectiveParts, directiveGoesOnBehindABackslash) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(partsIn("#define X \\\na \\\nb\nz"), "NCCC--");
  EXPECT_EQ(partsIn("#foo X \\\na \\\nb\nz"), "UUU--");
}

// Also a directive name, a `#` with another name or an error begins nothing new there.
TEST(LexerDirectiveParts, furtherHashInADirectiveBeginsNothing) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(partsIn("#define X #undef Y"), "NCCC-");
  EXPECT_EQ(partsIn("#define X \\\n#undef Y"), "NCCC-");
  EXPECT_EQ(partsIn("#define X 100_ #foo Y"), "NCC-");
  EXPECT_EQ(partsIn("#define X \\\n#foo Y"), "NCC-");
  EXPECT_EQ(partsIn("#foo X \\\n#define Y"), "UUU-");
}

// The consequence of S18: `#foo` begins the line, so the line is a directive with a wrong name.
TEST(LexerDirectiveParts, furtherHashBehindAnUnknownNameChangesNothing) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(partsIn("#foo #define X 5 \\\n1"), "UUUU-");
  EXPECT_EQ(partsIn("#foo #bar X \\\n1"), "UU-");
}

// The example of S18.
TEST(LexerDirectiveParts, directiveWithAnUnknownNameIsOneErrorOverAllItsLines) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("#defin X 5 \\\n+ 1 \\\n+ 2", {1}));
  EXPECT_TRUE(hasErrorsOnLines("# define X 5 \\\n+ 1 \\\n+ 2", {1}));
}

TEST(LexerDirectiveParts, backslashBehindADirectiveWithAnUnknownNameIsError) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("#foo X\n1 \\\n2", {1, 2}));
}

// The two examples of S9.
TEST(LexerDirectiveParts, literalOfSeveralLinesBelongsToItsDirective) {
  IPP_REQUIRE_STAGE(M2);
  const std::string textBlock = "#define TEXT \"\"\"\n    Hallo\n    \"\"\"\nstr s = TEXT;";
  EXPECT_EQ(partsIn(textBlock), "NCC------");
  EXPECT_TRUE(hasErrorsOnLines(textBlock, {}));
  EXPECT_EQ(partsIn("#define S \"a \\\n  b\"\nz"), "NCC--");
  EXPECT_EQ(partsIn("#foo S \"a \\\n  b\"\nz"), "UU--");
}

TEST(LexerDirectiveParts, restOfTheLineBehindALiteralOfSeveralLinesBelongsToTheDirective) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(partsIn("#define X \"a \\\nb\" y #undef\nz"), "NCCCC--");
  EXPECT_EQ(partsIn("#define X \"\\q \\\nb\" y #undef\nz"), "NCCC--");
  EXPECT_EQ(partsIn("#foo \"\"\"\nb\"\"\" y\nz"), "UU--");
}

TEST(LexerDirectiveParts, backslashBehindALiteralOfSeveralLinesContinuesTheDirective) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(partsIn("#define X \"a \\\nb\" \\\nz"), "NCCC-");
  EXPECT_TRUE(hasErrorsOnLines("#define X \"a \\\nb\" \\\nz", {}));
  EXPECT_EQ(partsIn("#define X \"\"\"\nb\"\"\" \\\nz"), "NCCC-");
}

// Demanded by the work plan for S9: the malformed literal gives no token, and `z` still belongs to the directive.
TEST(LexerDirectiveParts, backslashBehindAMalformedLiteralOfSeveralLinesContinuesTheDirective) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(partsIn("#define X \"\\q \\\nb\" \\\nz"), "NCC-");
  EXPECT_TRUE(hasErrorsOnLines("#define X \"\\q \\\nb\" \\\nz", {1}));
}

// The two texts differ only in where the malformed literal begins (work plan, part 2.8, no. 16).
TEST(LexerDirectiveParts, tokenBehindAMalformedLiteralTellsWhetherTheLiteralBeganInTheDirective) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(partsIn("#define S \"\\q \\\n\\\nb\" z"), "NCC-");
  EXPECT_EQ(partsIn("#define S\n\"\\q \\\nbbb\" z"), "NC--");
}

// The example of S19 and its consequence for `'''`.
TEST(LexerDirectiveParts, backslashAtTheEndOfAnUnclosedCharacterLiteralContinuesTheDirective) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("#define X 'a \\\n+ 1 \\\n+ 2", {1}));
  EXPECT_EQ(partsIn("#define X 'a \\\n+ 1 \\\n+ 2\nz"), "NCCCCC--");
  EXPECT_TRUE(hasErrorsOnLines("#define X ''' \\\n+ 1", {1, 1}));
  EXPECT_EQ(partsIn("#define X ''' \\\n+ 1\nz"), "NCCC--");
  EXPECT_EQ(partsIn("#foo 'a \\\n+ 1\nz"), "UU--");
}

// The last `\` stands behind the escape sequence `\\`, so it is a single one.
TEST(LexerDirectiveParts, singleBackslashBehindAnEscapedOneContinuesTheDirective) {
  IPP_REQUIRE_STAGE(M2);
  for(const auto& lineBreak : LINE_BREAKS) {
    EXPECT_EQ(partsIn("#define X 'a\\\\\\" + lineBreak + "z"), "NCC-");
    EXPECT_EQ(partsIn("#define X '\\" + lineBreak + "z"), "NCC-");
  }
}

TEST(LexerDirectiveParts, unclosedLiteralWithoutABackslashAtItsEndEndsTheDirective) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_EQ(partsIn("#define X 'a\nz"), "NC--");
  EXPECT_EQ(partsIn("#define X 'a\\ \nz"), "NC--");
  EXPECT_EQ(partsIn("#define X \"a\nz"), "NC--");
  EXPECT_EQ(partsIn("#define X \"a \\\nb\nz"), "NC--");
}

// Without a line break behind it, the `\` continues nothing (L6).
TEST(LexerDirectiveParts, unclosedCharacterLiteralWithABackslashAtTheEndOfTheFileIsOneError) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("#define X 'a\\", {1}));
  EXPECT_FALSE(lexText("#define X 'a\\").tokens.back().line.continuesDirective);
}

TEST(LexerDirectiveParts, unclosedCharacterLiteralOutsideADirectiveContinuesNothing) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(hasErrorsOnLines("'a \\\n+ 1 \\\n+ 2", {1, 2}));
  EXPECT_FALSE(lexText("'a \\\nz").tokens.front().line.continuesDirective);
  EXPECT_EQ(partsIn("'a\\\\\n#define X"), "NC-");
}

TEST(LexerDirectiveParts, endOfFileBelongsToNoDirective) {
  IPP_REQUIRE_STAGE(M2);
  for(const std::string_view text : {"#define", "#define X \\\n", "#define X \"a \\\nb\"", "#foo"}) {
    EXPECT_EQ(partsIn(text).back(), '-') << text;
  }
}

} // namespace
} // namespace ipp::test
