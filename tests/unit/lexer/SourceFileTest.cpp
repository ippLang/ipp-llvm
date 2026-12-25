// Tests of the lexer for spec 1: UTF-8 (open question S3 stops the compiler), the byte order mark and the three forms
// of a line break.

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

TEST(LexerSourceFile, validUtf8FileIsRead) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText("i32 gr\u00F6\u00DFe");
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"i32", "gr\u00F6\u00DFe"}));
  EXPECT_TRUE(lexed.diagnostics.empty());
}

TEST(LexerSourceFileDeathTest, byteFfStopsWithOpenQuestionS3) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("i32 a\xFF")),
               "\\[Lexer\\] : open question S3: the file test\\.ipp is not valid UTF-8 \\(first invalid byte at "
               "offset 5\\)");
}

TEST(LexerSourceFileDeathTest, invalidUtf8InsideACommentStopsWithOpenQuestionS3) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("a // \xC0\xAF\nb")), "open question S3");
}

TEST(LexerSourceFileDeathTest, encodedSurrogateStopsWithOpenQuestionS3) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("/* \xED\xA0\x80 */")), "open question S3");
}

TEST(LexerSourceFileDeathTest, truncatedSequenceAtTheEndStopsWithOpenQuestionS3) {
  IPP_REQUIRE_STAGE(M1);
  EXPECT_DEATH(static_cast<void>(lexText("a \xE2\x82")), "open question S3");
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
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", "c", "b"}));
}

TEST(LexerSourceFile, secondByteOrderMarkAtTheStartIsError) {
  IPP_REQUIRE_STAGE(M1);
  const auto lexed = lexText(BYTE_ORDER_MARK + BYTE_ORDER_MARK + "a");
  EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{1});
  EXPECT_EQ(textsOf(lexed.tokens), std::vector<std::string>{"a"});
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
  EXPECT_EQ(textsOf(lexed.tokens), (std::vector<std::string>{"a", "b", "c", "d"}));
  EXPECT_EQ(lexed.tokens[1].start.line, 3);
  EXPECT_EQ(lexed.tokens[2].start.line, 4);
  EXPECT_EQ(lexed.tokens[3].start.line, 6);
}

// U+2028, U+2029, U+0085 and U+000C are no line breaks (spec 1); outside comments and literals each is an error on
// the line where it stands, and the token after it stays on that line.
TEST(LexerSourceFile, otherLineSeparatingCharactersAreNoLineBreaks) {
  IPP_REQUIRE_STAGE(M1);
  constexpr std::array<std::string_view, 4> NO_LINE_BREAKS = {"\u2028", "\u2029", "\u0085", "\x0C"};
  for(const std::string_view character : NO_LINE_BREAKS) {
    const auto lexed = lexText("x\na" + std::string(character) + "b");
    EXPECT_EQ(lexed.tokens[2].start.line, 2) << character;
    EXPECT_EQ(errorLinesOf(lexed.diagnostics), std::set<int>{2}) << character;
  }
}

} // namespace
} // namespace ipp::test
