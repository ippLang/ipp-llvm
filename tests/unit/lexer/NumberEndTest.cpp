// Tests of the lexer for the end of a number literal (spec 2.4, *End of a number literal*; spec 2, *Longest match*) and
// for the reading behind a malformed one: one error on its line, no token, and the lexer reads on.

#include "LexedText.h"
#include "NumberLiteralChecks.h"
#include "RequireStage.h"

#include "lexer/NumberReader.h"
#include "lexer/SourceCursor.h"

#include <gtest/gtest.h>

#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {
namespace {

using lexer::TokenKind;

constexpr std::string_view ASCII_LETTERS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";

// The literals of the marked lines of invalid/lexer/number_literals.ipp, in their order.
const std::vector<std::string> LITERALS_OF_THE_INVALID_TEST_FILE = {
    "100_",   "0x_FF",   "0x",     "0b",   "0b2",  "0o8",      "1e",      "1__000",   "0xFF_",
    "0xF__F", "10_0",    "1_0000", "0._1", "3._",  "1_000_.5", "0.00_01", "0.0000_1", "1e1_00",
    "1_e5",   "1_000_f", "2fast",  "3.x",  "0b12", "0o78",     "0xFFg",   "1.5.3",    "1fx",
    "0b1f",   "0XFF",    "0B1",    "0O7",  "1E5",  "1F",       "1e+",
};

/// A text that begins with a number literal, and the literal.
///
/// **Sources:** spec 2 (*Longest match*), spec 2.4 (*End of a number literal*), spec 2.5 (the sign of the exponent).
struct LiteralAtTheStart {
  const std::string_view text;
  const std::string_view literal;
};

// The first characters of the tokens of spec 2.9, in the order of its table, without `.`, which is an error directly
// behind a literal (spec 2.4).
constexpr std::string_view OPERATOR_AND_PUNCTUATION_STARTS = "+-*/%=!<>&|^~@(){}[],;:?$";

// Reads only the literal, so the text may go on with a token that a later task of stage M1 builds.
std::string numberAtTheStartOf(std::string_view text) {
  lexer::SourceCursor cursor(text);
  return lexer::readNumber(cursor).text;
}

TEST(LexerNumberEnd, letterDirectlyBehindALiteralIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"2fast", "3.x", "0xFFg", "1fx", "0b1f", "1.5x", ".5x", "1e5x", "1ff", "1e5e5"}) {
    EXPECT_TRUE(isOneErrorOf(literal, CHARACTER_BEHIND_LITERAL));
  }
}

// Behind `1`, `e` begins an exponent and `f` is the suffix.
TEST(LexerNumberEnd, everyOtherAsciiLetterBehindADecimalIntegerIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char letter : ASCII_LETTERS) {
    if(letter != 'e' && letter != 'f') {
      EXPECT_TRUE(isOneErrorOf(std::string("1") + letter, CHARACTER_BEHIND_LITERAL));
    }
  }
}

TEST(LexerNumberEnd, everyAsciiLetterThatIsNoHexadecimalDigitIsErrorBehindAHexadecimalLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char letter : std::string("ghijklmnopqrstuvwxyzGHIJKLMNOPQRSTUVWXYZ")) {
    EXPECT_TRUE(isOneErrorOf(std::string("0x1") + letter, CHARACTER_BEHIND_LITERAL));
  }
}

TEST(LexerNumberEnd, everyAsciiLetterBehindABinaryOrOctalLiteralIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char letter : ASCII_LETTERS) {
    EXPECT_TRUE(isOneErrorOf(std::string("0b1") + letter, CHARACTER_BEHIND_LITERAL));
    EXPECT_TRUE(isOneErrorOf(std::string("0o7") + letter, CHARACTER_BEHIND_LITERAL));
  }
}

TEST(LexerNumberEnd, everyAsciiLetterBehindTheSuffixIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char letter : ASCII_LETTERS) {
    EXPECT_TRUE(isOneErrorOf(std::string("1f") + letter, CHARACTER_BEHIND_LITERAL));
  }
}

// Spec 2.2: letters of the categories Ll (ä, ß), Lu (Ä), Lt (U+01C5), Lm (U+02B0) and Lo (U+4E2D, U+31350).
TEST(LexerNumberEnd, letterOutsideAsciiDirectlyBehindALiteralIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal :
      {"1\u00E4", "0xFF\u00DF", "1.5\u00C4", "3.\u01C5", "1f\u02B0", "1e5\u4E2D", "0b1\U00031350", "0o7\u00E4"}) {
    EXPECT_TRUE(isOneErrorOf(literal, CHARACTER_BEHIND_LITERAL));
  }
}

TEST(LexerNumberEnd, digitThatIsNotBinaryIsErrorBehindABinaryLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0b12", "0b03", "0b14", "0b15", "0b16", "0b17", "0b18", "0b19"}) {
    EXPECT_TRUE(isOneErrorOf(literal, CHARACTER_BEHIND_LITERAL));
  }
}

TEST(LexerNumberEnd, digitThatIsNotOctalIsErrorBehindAnOctalLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"0o78", "0o79"}) {
    EXPECT_TRUE(isOneErrorOf(literal, CHARACTER_BEHIND_LITERAL));
  }
}

TEST(LexerNumberEnd, everyDigitBehindTheSuffixIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char digit : std::string("0123456789")) {
    EXPECT_TRUE(isOneErrorOf(std::string("1f") + digit, CHARACTER_BEHIND_LITERAL));
  }
}

TEST(LexerNumberEnd, pointDirectlyBehindALiteralIsError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal :
      {"1.5.3", "1.5.", ".5.", ".5.5", "1f.", "3.f.5", "1e5.", "1e5.5", "0x1.", "0b1.", "0o7.", "0xFF.x"}) {
    EXPECT_TRUE(isOneErrorOf(literal, CHARACTER_BEHIND_LITERAL));
  }
}

// Longest match: `1.` is the literal, so the next `.` stands directly behind it.
TEST(LexerNumberEnd, twoOrMorePointsBehindDigitsAreError) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1..", "1...", "1..2", "1....", "1..x"}) {
    EXPECT_TRUE(isOneErrorOf(literal, CHARACTER_BEHIND_LITERAL));
  }
}

// `/` and `:` are the neighbours of `0` and `9` in ASCII, `@` and `[` those of `A` and `Z`, `` ` `` and `{` those of
// `a` and `z`; `^` and `` ` `` are the neighbours of `_`, `-` and `/` those of `.`. All of them except `` ` `` begin a
// token of spec 2.9.
TEST(LexerNumberEnd, characterThatIsNoLetterDigitSeparatorOrPointEndsALiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1", "1.", "1.5", "1f", "1e5", "0x1", "0b1", "0o7"}) {
    for(const char character : std::string(OPERATOR_AND_PUNCTUATION_STARTS) + "`\"'#\\ \t\n\r") {
      EXPECT_EQ(numberAtTheStartOf(std::string(literal) + character + "1"), literal) << character;
    }
  }
}

TEST(LexerNumberEnd, signBelongsToTheLiteralOnlyDirectlyBehindTheExponentLetter) {
  IPP_REQUIRE_STAGE(M1);
  const std::vector<LiteralAtTheStart> cases = {
      {"1e+5+3", "1e+5"}, {"1e-5-3", "1e-5"}, {"1e++5", "1e+"}, {"1e--5", "1e-"}, {"1+5", "1"}, {".5-3", ".5"},
  };
  for(const auto& [text, literal] : cases) {
    EXPECT_EQ(numberAtTheStartOf(text), literal) << text;
  }
}

// Spec 2.5: the exponent is written with a lower case `e`, so the `E` does not make the sign a part of the literal.
TEST(LexerNumberEnd, signBehindAnUpperCaseEDoesNotBelongToTheLiteral) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(numberAtTheStartOf("1E+5"), "1E");
  EXPECT_EQ(numberAtTheStartOf("1E-5"), "1E");
}

// In a hexadecimal literal `e` is a digit: `0x1e+5` is 30 + 5.
TEST(LexerNumberEnd, signBehindTheHexadecimalDigitEEndsTheLiteral) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(numberAtTheStartOf("0x1e+5"), "0x1e");
  EXPECT_EQ(numberAtTheStartOf("0xe-1"), "0xe");
}

// € is not a letter, U+0308 (category Mn) is not a letter and U+0663 is not a digit (spec 2.2).
TEST(LexerNumberEnd, characterThatIsPartOfNoTokenLeavesTheLiteralBeforeItWellFormed) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const character : {"\u20AC", "\u0308", "\u0663", "`"}) {
    const auto lexed = lexText("1" + std::string(character) + "2");
    EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"1", "2"})) << character;
    EXPECT_EQ(lexed.diagnostics.size(), 1U) << character;
  }
}

TEST(LexerNumberEnd, whitespaceAndCommentsSeparateLiterals) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("1 2\t0x3\n4.5\r\n1e5/**/.5//\n6f");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"1", "2", "0x3", "4.5", "1e5", ".5", "6f"}));
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerNumberEnd, whitespaceInsideAnExponentEndsTheLiteral) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("1e\n5");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"5"});
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1});
}

// Spec 2: `a.5` is the longest token `a` and then the longest token `.5`.
TEST(LexerNumberEnd, literalMayBeginDirectlyBehindAnIdentifier) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a.5");
  EXPECT_EQ(kindsOf(lexed.tokens), (std::vector<TokenKind>{TokenKind::Identifier, TokenKind::FloatingPointLiteral}));
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", ".5"}));
}

TEST(LexerMalformedNumbers, everyLiteralOfTheInvalidTestFileIsOneError) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& literal : LITERALS_OF_THE_INVALID_TEST_FILE) {
    EXPECT_TRUE(isOneError(literal));
  }
}

TEST(LexerMalformedNumbers, eachMalformedLiteralIsReportedOnItsOwnLine) {
  IPP_REQUIRE_STAGE(M1);
  std::string text;
  std::set<int> lines;
  for(const auto& literal : LITERALS_OF_THE_INVALID_TEST_FILE) {
    text += literal + "\n1\n";
    lines.insert(static_cast<int>(2 * lines.size() + 1));
  }
  const auto lexed = lexText(text);
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), lines);
  EXPECT_EQ(lexed.diagnostics.size(), lines.size());
}

TEST(LexerMalformedNumbers, eachMalformedLiteralOfALineIsReported) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("100_ 2fast 1e");
  EXPECT_EQ(lexed.diagnostics.size(), 3U);
}

TEST(LexerMalformedNumbers, tokensOnTheSameLineAreRead) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a 2fast 17 0b2 b 1e+/**/0x1f");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", "17", "b", "0x1f"}));
}

// The rule of src/lexer/NumberReader.h for how far a malformed literal goes.
TEST(LexerMalformedNumbers, wholeSequenceOfLettersDigitsSeparatorsAndPointsIsOneLiteral) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1_0f_x.5.y", "0b12_\u00E4.9e+5z", "1.5.3e-7", "0x1g_.F", "0XeF._"}) {
    EXPECT_TRUE(isOneError(literal));
  }
}

TEST(LexerMalformedNumbers, malformedLiteralMayEndTheFile) {
  IPP_REQUIRE_STAGE(M1);
  for(const char* const literal : {"1e", "1e+", "0x", "100_", "1.."}) {
    const auto lexed = lexText(literal);
    EXPECT_EQ(lexed.diagnostics.size(), 1U) << literal;
    EXPECT_EQ(lexed.tokens.size(), 1U) << literal;
  }
}

} // namespace
} // namespace ipp::test
