// clean-code-sample: expect not-included
#pragma once

// Violation: counts as a file under src/, but only a sample that is checked as a file under tests/ includes it, so
// clang-tidy never checks rule 7 here.
inline int timesSevenOutsideTests(int value) {
  return value * 7;
}
