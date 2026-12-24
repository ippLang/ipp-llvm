#pragma once

// Gehört zu header-filter.cpp.sample: der Verstoß steht in einer .h-Datei unter tests/, die HeaderFilterRegex erfasst.
inline void stopAtZeroInHeader(int count) {
  if(count == 0) return;
  --count;
}
