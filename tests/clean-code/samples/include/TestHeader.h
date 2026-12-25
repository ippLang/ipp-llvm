// clean-code-sample: expect none as tests/unit/TestHeader.h
#pragma once

// Allowed boundary: included in the same way as IncludedOnlyFromTests.h, but it counts as a file under tests/, where
// rule 7 does not apply.
inline int timesSevenInTests(int value) {
  return value * 7;
}
