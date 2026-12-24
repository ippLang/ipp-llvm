#pragma once

#include <string>

namespace ipp::test {

/// Kind of a diagnostic that a compiler stage gives to the test harness.
///
/// **Sources:** test README, section *Markers* (`// expect-error`, `// expect-warning`).
enum class Severity { Error, Warning };

/// A diagnostic of a compiler stage about a file: line (from 1), kind and text.
///
/// **Sources:** work plan, task M0.2, item 3 (diagnostics with line, error or warning); test README, section *Markers*
/// (the set of lines is compared).
struct Diagnostic {
  const int line;
  const Severity severity;
  const std::string message;
};

} // namespace ipp::test
