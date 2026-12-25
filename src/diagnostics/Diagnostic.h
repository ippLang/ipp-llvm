#pragma once

#include <string>

namespace ipp::diagnostics {

/// Kind of a diagnostic about an i++ program.
///
/// **Sources:** docs/entwurf.md, section 6.10 (errors and warnings; only errors decide the exit code); test README,
/// section *Markers* (`// expect-error`, `// expect-warning`).
enum class Severity { Error, Warning };

/// One diagnostic about an i++ program: file, line (from 1), kind and English message with the prefix of its stage.
///
/// **Sources:** docs/entwurf.md, section 6.10 (one line `<file>:<line>: <message>` per diagnostic); docs/entwurf.md,
/// section 9 (English messages with the prefix of the stage, e.g. `[Lexer] : `); test README, section *Markers* (the
/// tests compare the set of lines).
struct Diagnostic {
  const std::string file;
  const int line;
  const Severity severity;
  const std::string message;
};

} // namespace ipp::diagnostics
