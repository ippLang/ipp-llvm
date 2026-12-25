#pragma once

#include <cstddef>

namespace ipp::diagnostics {

/// A position in the text of a module: its line and its byte offset.
///
/// `line` counts from 1; every line break of spec 1 (U+000A, U+000D U+000A as one line break, a lone U+000D) starts
/// a new line. `offset` counts the bytes of the UTF-8 text of the module from 0; the byte order mark at the start of
/// the file does not belong to that text (spec 1), so the first byte after it has the offset 0.
///
/// **Sources:** spec 1 (text of a module, line breaks); docs/entwurf.md, section 6.1 (`ipp::diagnostics` holds
/// diagnostics and positions); work plan, stage M1, item 3 (a token knows its start and its end).
struct SourcePosition {
  const int line;
  const std::size_t offset;
};

} // namespace ipp::diagnostics
