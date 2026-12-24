// Tests of the format of tests/known-deviations.txt (docs/entwurf.md, section 7, "Bekannte Test-Abweichungen").

#include "KnownDeviations.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

const std::set<std::string> REGISTERED_TESTS = {"lexer:invalid/lexer/foo.ipp", "parser:valid/arrays.ipp"};

// The example from docs/entwurf.md, section 7.
TEST(KnownDeviations, entwurfExampleIsAnEntry) {
  const auto knownDeviations =
      parseKnownDeviations("lexer:invalid/lexer/foo.ipp\tstage line missing\tArbeitsplan 2.5, Nr. 1\n");
  ASSERT_EQ(knownDeviations.entries.size(), 1U);
  EXPECT_EQ(knownDeviations.entries.front().testName, "lexer:invalid/lexer/foo.ipp");
  EXPECT_EQ(knownDeviations.entries.front().reason, "stage line missing");
  EXPECT_EQ(knownDeviations.entries.front().reference, "Arbeitsplan 2.5, Nr. 1");
  EXPECT_TRUE(checkKnownDeviations(knownDeviations, REGISTERED_TESTS).empty());
}

// The counterexample from docs/entwurf.md, section 7: spaces instead of TAB, no reference.
TEST(KnownDeviations, entwurfCounterexampleIsAFormatError) {
  const auto knownDeviations = parseKnownDeviations("lexer:invalid/lexer/foo.ipp stage line missing\n");
  EXPECT_TRUE(knownDeviations.entries.empty());
  EXPECT_EQ(checkKnownDeviations(knownDeviations, REGISTERED_TESTS).size(), 1U);
}

TEST(KnownDeviations, llvmQuestionReferenceIsAllowed) {
  const auto knownDeviations = parseKnownDeviations("parser:valid/arrays.ipp\topen question\tArbeitsplan 2.1, L4\n");
  ASSERT_EQ(knownDeviations.entries.size(), 1U);
  EXPECT_TRUE(knownDeviations.formatErrors.empty());
}

TEST(KnownDeviations, languageQuestionReferenceIsAllowed) {
  const auto knownDeviations =
      parseKnownDeviations("lexer:invalid/lexer/foo.ipp\topen question\tArbeitsplan 2.1, S1\n");
  ASSERT_EQ(knownDeviations.entries.size(), 1U);
  EXPECT_EQ(knownDeviations.entries.front().reference, "Arbeitsplan 2.1, S1");
  EXPECT_TRUE(checkKnownDeviations(knownDeviations, REGISTERED_TESTS).empty());
}

TEST(KnownDeviations, languageQuestionReferenceWithoutPositiveNumberIsAFormatError) {
  EXPECT_EQ(parseKnownDeviations("parser:valid/arrays.ipp\treason\tArbeitsplan 2.1, S0\n").formatErrors.size(), 1U);
  EXPECT_EQ(parseKnownDeviations("parser:valid/arrays.ipp\treason\tArbeitsplan 2.1, S\n").formatErrors.size(), 1U);
  EXPECT_EQ(parseKnownDeviations("parser:valid/arrays.ipp\treason\tArbeitsplan 2.1, S1x\n").formatErrors.size(), 1U);
}

TEST(KnownDeviations, otherReferenceIsAFormatError) {
  EXPECT_EQ(parseKnownDeviations("parser:valid/arrays.ipp\treason\tArbeitsplan 2.3, Nr. 1\n").formatErrors.size(), 1U);
  EXPECT_EQ(parseKnownDeviations("parser:valid/arrays.ipp\treason\tArbeitsplan 2.5, Nr. 01\n").formatErrors.size(), 1U);
  EXPECT_EQ(parseKnownDeviations("parser:valid/arrays.ipp\treason\tArbeitsplan 2.5, Nr. \n").formatErrors.size(), 1U);
}

TEST(KnownDeviations, fourFieldsAreAFormatError) {
  EXPECT_EQ(parseKnownDeviations("a\tb\tArbeitsplan 2.5, Nr. 1\textra\n").formatErrors.size(), 1U);
}

TEST(KnownDeviations, emptyReasonIsAFormatError) {
  EXPECT_EQ(parseKnownDeviations("parser:valid/arrays.ipp\t\tArbeitsplan 2.5, Nr. 1\n").formatErrors.size(), 1U);
}

TEST(KnownDeviations, emptyAndCommentLinesAreIgnored) {
  const auto knownDeviations = parseKnownDeviations("# comment\n\n#\tx\ty\n");
  EXPECT_TRUE(knownDeviations.entries.empty());
  EXPECT_TRUE(knownDeviations.formatErrors.empty());
}

TEST(KnownDeviations, indentedCommentIsAFormatError) {
  EXPECT_EQ(parseKnownDeviations(" # comment\n").formatErrors.size(), 1U);
}

TEST(KnownDeviations, lineOfSpacesIsAFormatError) {
  EXPECT_EQ(parseKnownDeviations("   \n").formatErrors.size(), 1U);
}

TEST(KnownDeviations, formatErrorNamesTheLine) {
  const auto knownDeviations = parseKnownDeviations("# comment\nbad line\n");
  ASSERT_EQ(knownDeviations.formatErrors.size(), 1U);
  EXPECT_TRUE(knownDeviations.formatErrors.front().starts_with("line 2: ")) << knownDeviations.formatErrors.front();
}

TEST(KnownDeviations, entryWithoutRegisteredTestIsAProblem) {
  const auto knownDeviations = parseKnownDeviations("lexer:valid/missing.ipp\treason\tArbeitsplan 2.5, Nr. 1\n");
  const auto problems = checkKnownDeviations(knownDeviations, REGISTERED_TESTS);
  ASSERT_EQ(problems.size(), 1U);
  EXPECT_EQ(problems.front(), "entry for test 'lexer:valid/missing.ipp', but there is no such test");
}

TEST(KnownDeviations, secondEntryForTheSameTestIsAProblem) {
  const auto knownDeviations = parseKnownDeviations("parser:valid/arrays.ipp\ta\tArbeitsplan 2.5, Nr. 1\n"
                                                    "parser:valid/arrays.ipp\tb\tArbeitsplan 2.5, Nr. 2\n");
  EXPECT_EQ(checkKnownDeviations(knownDeviations, REGISTERED_TESTS).size(), 1U);
}

TEST(KnownDeviations, entryIsFoundByTestName) {
  const auto knownDeviations = parseKnownDeviations("parser:valid/arrays.ipp\treason\tArbeitsplan 2.5, Nr. 1\n");
  const auto* const entry = findKnownDeviation(knownDeviations, "parser:valid/arrays.ipp");
  ASSERT_NE(entry, nullptr);
  EXPECT_EQ(entry->reason, "reason");
}

TEST(KnownDeviations, entryOfAnotherTestIsNotFound) {
  const auto knownDeviations = parseKnownDeviations("parser:valid/arrays.ipp\treason\tArbeitsplan 2.5, Nr. 1\n");
  EXPECT_EQ(findKnownDeviation(knownDeviations, "lexer:valid/arrays.ipp"), nullptr);
}

} // namespace
} // namespace ipp::test
