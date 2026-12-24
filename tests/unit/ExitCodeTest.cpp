// Tests der Exit-Codes der Testprogramme (Entwurf 7: ein übersprungener Test endet mit 77).

#include "ExitCode.h"

#include <gtest/gtest.h>

namespace ipp::test {
namespace {

TEST(ExitCode, skippedTestExitsWith77) {
  EXPECT_EQ(exitCodeFor(Verdict::Skipped), 77);
}

TEST(ExitCode, passedTestExitsWith0) {
  EXPECT_EQ(exitCodeFor(Verdict::Passed), 0);
}

TEST(ExitCode, failedTestExitsWithNeither0Nor77) {
  EXPECT_NE(exitCodeFor(Verdict::Failed), 0);
  EXPECT_NE(exitCodeFor(Verdict::Failed), 77);
}

} // namespace
} // namespace ipp::test
