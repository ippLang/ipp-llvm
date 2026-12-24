#pragma once

#include <string>

namespace ipp::test {

/// A `.ipp` test file: its path relative to the folder `ipp/` of the submodule and its content as bytes.
///
/// **Sources:** docs/entwurf.md, section 7 (test name `<phase>:<path relative to ipp/>`); spec 1 (a file is UTF-8).
struct SourceFile {
  const std::string relativePath;
  const std::string text;
};

} // namespace ipp::test
