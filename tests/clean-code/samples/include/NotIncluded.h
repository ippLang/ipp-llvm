// clean-code-sample: expect not-included
#pragma once

// Violation: no sample includes this file, so clang-tidy never sees the if body without braces.
inline void stopAtZeroUnseen(int count) {
  if(count == 0) return;
  --count;
}
