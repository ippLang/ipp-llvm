// clean-code-sample: expect none
#pragma once

// Allowed boundary of the check that every .h file is included: only BracesMissingInHeader.h includes this file, no
// .cpp.sample file does so directly.
inline int includedIndirectly() {
  return 1;
}
