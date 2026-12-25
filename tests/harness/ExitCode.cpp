#include "ExitCode.h"

#include <llvm/Support/ErrorHandling.h>

namespace ipp::test {

int exitCodeFor(Verdict verdict) {
  switch(verdict) {
    case Verdict::Passed: return EXIT_PASSED;
    case Verdict::Skipped: return EXIT_SKIPPED;
    case Verdict::Failed: return EXIT_FAILED;
  }
  llvm_unreachable("every Verdict has an exit code");
}

} // namespace ipp::test
