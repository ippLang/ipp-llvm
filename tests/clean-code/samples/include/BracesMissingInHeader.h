#pragma once

// Belongs to header-filter.cpp.sample: the violation is in a .h file under tests/ that HeaderFilterRegex covers.
inline void stopAtZeroInHeader(int count) {
  if(count == 0) return;
  --count;
}
