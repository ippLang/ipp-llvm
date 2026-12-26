// Tests of the lexer for a file that is not valid UTF-8 (spec 1; docs/fragen.md, S3): exactly one error, on the line of
// the first invalid byte, no tokens, and nothing else in the file is checked. Which bytes are invalid is tested in
// Utf8DecoderTest.cpp.

#include "LexedText.h"
#include "RequireStage.h"

#include "diagnostics/DiagnosticReporter.h"
#include "lexer/Lexer.h"

#include <gtest/gtest.h>

#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {
namespace {

const std::string BYTE_ORDER_MARK = "\xEF\xBB\xBF";
const std::string INVALID_BYTE = "\xFF";

// Tells whether the lexer reports exactly one error for `fileContent`, on `line`, and delivers no tokens.
testing::AssertionResult isOnlyInvalidUtf8OnLine(std::string_view fileContent, int line) {
  diagnostics::DiagnosticReporter reporter;
  const auto tokens = lexer::Lexer(std::string(LEXED_FILE_NAME), fileContent, reporter).readTokens();
  if(tokens) {
    return testing::AssertionFailure() << fileContent << " gives tokens";
  }
  if(reporter.diagnostics().size() != 1 || errorLinesOf(reporter.diagnostics()) != std::set<int>{line}) {
    return testing::AssertionFailure() << fileContent << " gives not exactly one error on line " << line;
  }
  return testing::AssertionSuccess();
}

// The example of S3: line 7 and line 9 contain an invalid byte, line 7 in a comment.
TEST(LexerInvalidUtf8, onlyTheFirstInvalidByteIsReported) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(isOnlyInvalidUtf8OnLine("a\n\n\n\n\n\n// c" + INVALID_BYTE + "\nb\nc" + INVALID_BYTE + "\n", 7));
}

TEST(LexerInvalidUtf8, nothingElseInTheFileIsChecked) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(isOnlyInvalidUtf8OnLine("100_ `\n\"a\n" + INVALID_BYTE + "\n#foo", 3));
}

TEST(LexerInvalidUtf8, eachLineBreakBeforeTheByteCountsOnce) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(isOnlyInvalidUtf8OnLine(INVALID_BYTE, 1));
  EXPECT_TRUE(isOnlyInvalidUtf8OnLine("a\n" + INVALID_BYTE, 2));
  EXPECT_TRUE(isOnlyInvalidUtf8OnLine("a\r\n" + INVALID_BYTE, 2));
  EXPECT_TRUE(isOnlyInvalidUtf8OnLine("a\r" + INVALID_BYTE, 2));
  EXPECT_TRUE(isOnlyInvalidUtf8OnLine("a\r\r\n\n" + INVALID_BYTE, 4));
}

// U+2028 and U+000C are no line breaks (spec 1).
TEST(LexerInvalidUtf8, otherLineSeparatingCharactersChangeNoLine) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(isOnlyInvalidUtf8OnLine("a\n\u2028\x0C" + INVALID_BYTE, 2));
}

TEST(LexerInvalidUtf8, byteOrderMarkChangesNoLine) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(isOnlyInvalidUtf8OnLine(BYTE_ORDER_MARK + INVALID_BYTE, 1));
  EXPECT_TRUE(isOnlyInvalidUtf8OnLine(BYTE_ORDER_MARK + "\n" + INVALID_BYTE, 2));
}

// E2 82 AC is €; without its last byte the sequence is ill-formed, and its first byte stands before the line break.
TEST(LexerInvalidUtf8, incompleteSequenceIsReportedOnTheLineOfItsFirstByte) {
  IPP_REQUIRE_STAGE(M2);
  EXPECT_TRUE(isOnlyInvalidUtf8OnLine("a\n\xE2\x82\nb", 2));
  EXPECT_TRUE(isOnlyInvalidUtf8OnLine("a\n\xE2\x82", 2));
}

TEST(LexerInvalidUtf8, messageSaysThatNothingElseIsChecked) {
  IPP_REQUIRE_STAGE(M2);
  diagnostics::DiagnosticReporter reporter;
  static_cast<void>(lexer::Lexer(std::string(LEXED_FILE_NAME), INVALID_BYTE, reporter).readTokens());
  ASSERT_EQ(reporter.diagnostics().size(), 1U);
  EXPECT_EQ(reporter.diagnostics().front().message,
            "[Lexer] : the file is not valid UTF-8; nothing else in it is checked");
  EXPECT_EQ(reporter.diagnostics().front().file, LEXED_FILE_NAME);
}

// A file with errors but valid UTF-8 gives its tokens, so that the later stages check it (docs/fragen.md, S24).
TEST(LexerInvalidUtf8, fileWithAnotherErrorGivesItsTokens) {
  IPP_REQUIRE_STAGE(M2);
  diagnostics::DiagnosticReporter reporter;
  const auto tokens = lexer::Lexer(std::string(LEXED_FILE_NAME), "a ` b", reporter).readTokens();
  ASSERT_TRUE(tokens.has_value());
  EXPECT_EQ(textsOf(*tokens), (std::vector<std::string>{"a", "b"}));
  EXPECT_TRUE(reporter.hasErrors());
}

} // namespace
} // namespace ipp::test
