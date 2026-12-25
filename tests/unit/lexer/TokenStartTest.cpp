// Tests of the classification of the first character of a token (docs/entwurf.md, section 6.2): every character that
// begins a token must lead to the reader of that token. The lists come from the spec, not from the code: spec 2.4 and
// 2.5 (numbers), 2.6 and 2.7 (character and string literals, text blocks), 2.9 (operators and punctuation) and 2.10
// (`#`); a `\` has a reader of its own (docs/fragen.md, L6).

#include "RequireStage.h"
#include "SpecTables.h"

#include "lexer/SourceCursor.h"
#include "lexer/TokenStart.h"

#include <gtest/gtest.h>

#include <string_view>
#include <vector>

namespace ipp::lexer {
namespace {

// The beginnings of the literals of spec 2.6 and 2.7: a character literal, a string literal, a text block, and both
// with the prefix `u8` directly before the `"`.
const std::vector<std::string_view> SPEC_LITERAL_STARTS = {"'a'", "\"a\"", "\"\"\"\n", "u8\"a\"", "u8\"\"\"\n"};

TokenStart startOf(std::string_view text) {
  const SourceCursor cursor(text);
  return classifyTokenStart(cursor);
}

TEST(TokenStart, everyAsciiDigitBeginsANumber) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view digit : {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"}) {
    EXPECT_EQ(startOf(digit), TokenStart::Number) << digit;
  }
}

// Spec 2.5: a floating-point literal may begin with `.` directly followed by a digit.
TEST(TokenStart, fullStopBeforeEveryAsciiDigitBeginsANumber) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {".0", ".1", ".2", ".3", ".4", ".5", ".6", ".7", ".8", ".9"}) {
    EXPECT_EQ(startOf(text), TokenStart::Number) << text;
  }
}

// Spec 2.5, clarification: `.` followed by anything else than a digit is the token `.` (spec 2.9); `/` and `:` are the
// neighbours of `0` and `9` in ASCII.
TEST(TokenStart, fullStopBeforeACharacterThatIsNoDigitBeginsPunctuation) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {".b", "._", "./", ".:"}) {
    EXPECT_EQ(startOf(text), TokenStart::OperatorOrPunctuation) << text;
  }
}

TEST(TokenStart, everyTokenOfSpec29BeginsAnOperatorOrPunctuation) {
  IPP_REQUIRE_STAGE(M1);
  for(const auto& [text, kind] : test::SPEC_OPERATORS) {
    EXPECT_EQ(startOf(text), TokenStart::OperatorOrPunctuation) << text;
  }
}

TEST(TokenStart, everyLiteralOfSpec26And27BeginsACharacterOrString) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view literal : SPEC_LITERAL_STARTS) {
    EXPECT_EQ(startOf(literal), TokenStart::CharacterOrString) << literal;
  }
}

// Spec 2.10: whether the `#` begins a directive name or is an error depends on the name behind it.
TEST(TokenStart, hashHasAStartOfItsOwn) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view text : {"#define", "#foo", "#"}) {
    EXPECT_EQ(startOf(text), TokenStart::Hash) << text;
  }
}

TEST(TokenStart, backslashHasAStartOfItsOwn) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_EQ(startOf("\\"), TokenStart::Backslash);
}

} // namespace
} // namespace ipp::lexer
