// clean-code-sample: expect none
#pragma once

#include "IncludedIndirectly.h"

// Belongs to header-filter.cpp.sample, which gets the finding: the violation is in a .h file under tests/ that
// HeaderFilterRegex covers.
inline void stopAtZeroInHeader(int count) {
  if(count == 0) return;
  --count;
}
