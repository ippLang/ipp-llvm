// Tests of the lexer for spec 1: a valid UTF-8 file, the byte order mark and the three forms of a line break. Invalid
// UTF-8 is open question S3 (work plan, stage M1, *Offene Fragen*), so no test here expects anything for it; the UTF-8
// decoder itself is tested in Utf8DecoderTest.cpp.

#include "LexedText.h"
#include "RequireStage.h"

#include <gtest/gtest.h>

#include <array>
#include <string>
#include <string_view>

namespace ipp::test {
namespace {

// The bytes EF BB BF of spec 1 (U+FEFF in UTF-8).
const std::string BYTE_ORDER_MARK = "\xEF\xBB\xBF";

// U+2028, U+2029, U+0085 and U+000C are no line breaks (spec 1).
constexpr std::array<std::string_view, 4> NO_LINE_BREAKS = {"\u2028", "\u2029", "\u0085", "\x0C"};

TEST(LexerSourceFile, validUtf8FileIsRead) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("i32 gr\u00F6\u00DFe");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"i32", "gr\u00F6\u00DFe"}));
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerSourceFile, byteOrderMarkAtTheStartIsSkipped) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText(BYTE_ORDER_MARK + "abc");
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"abc"});
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerSourceFile, byteOrderMarkAtTheStartIsNotPartOfTheModuleText) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText(BYTE_ORDER_MARK + "abc");
  EXPECT_EQ(lexed.tokens.front().start.offset, 0U);
  EXPECT_EQ(lexed.tokens.front().end.offset, 3U);
}

// Counterexample of spec 1: a U+FEFF that is not at the start of the file.
TEST(LexerSourceFile, byteOrderMarkBetweenTokensIsError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\nc" + BYTE_ORDER_MARK + "b");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2});
}

TEST(LexerSourceFile, secondByteOrderMarkAtTheStartIsError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText(BYTE_ORDER_MARK + BYTE_ORDER_MARK + "a");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1});
}

TEST(LexerSourceFile, byteOrderMarkInsideACommentIsIgnored) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a // " + BYTE_ORDER_MARK + "\nb /* " + BYTE_ORDER_MARK + " */");
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerSourceFile, lineFeedIsALineBreak) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\nb");
  EXPECT_EQ(lexed.tokens[1].start.line, 2);
}

TEST(LexerSourceFile, carriageReturnLineFeedIsOneLineBreak) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\r\nb");
  EXPECT_EQ(lexed.tokens[1].start.line, 2);
}

TEST(LexerSourceFile, loneCarriageReturnIsALineBreak) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\rb");
  EXPECT_EQ(lexed.tokens[1].start.line, 2);
}

TEST(LexerSourceFile, lineFeedCarriageReturnIsTwoLineBreaks) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\n\rb");
  EXPECT_EQ(lexed.tokens[1].start.line, 3);
}

TEST(LexerSourceFile, mixedLineBreaksAreCountedOneByOne) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("a\r\n\rb\nc\r\r\nd");
  ASSERT_EQ(lexed.tokens.size(), 5U);
  EXPECT_EQ(lexed.tokens[1].start.line, 3);
  EXPECT_EQ(lexed.tokens[2].start.line, 4);
  EXPECT_EQ(lexed.tokens[3].start.line, 6);
}

// The token after such a character stays on the line of the character.
TEST(LexerSourceFile, otherLineSeparatingCharactersAreNoLineBreaks) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view character : NO_LINE_BREAKS) {
    const auto lexed = lexText("x\na" + std::string(character) + "b");
    EXPECT_EQ(lexed.tokens[2].start.line, 2) << character;
  }
}

// Outside comments and literals each of them is neither whitespace nor part of a token (spec 2, spec 2.1).
TEST(LexerSourceFile, otherLineSeparatingCharactersAreErrors) {
  IPP_REQUIRE_STAGE(M1);
  for(const std::string_view character : NO_LINE_BREAKS) {
    const auto lexed = lexText("x\na" + std::string(character) + "b");
    EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2}) << character;
  }
}

} // namespace
} // namespace ipp::test
