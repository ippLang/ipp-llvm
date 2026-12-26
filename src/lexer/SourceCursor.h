#pragma once

#include "diagnostics/SourcePosition.h"

#include <cstddef>
#include <string_view>

namespace ipp::lexer {

/// Walks through the text of a module character by character and counts its lines.
///
/// The text must be valid UTF-8 (the lexer checks that first). A line break of spec 1 (U+000A, U+000D U+000A, a lone
/// U+000D) is one character for this class, so U+000D U+000A counts as one line. Reading a character at the end of
/// the text or in invalid UTF-8 is a bug of the compiler and ends it with `llvm::report_fatal_error`.
///
/// **Sources:** spec 1 (UTF-8, the three forms of a line break, no other character is a line break); docs/entwurf.md,
/// section 6.2 (the lexer works on UTF-8 text and delivers positions).
class SourceCursor final {
public:
  /// A cursor at the start of `moduleText` (line 1, offset 0); the text must outlive the cursor.
  explicit SourceCursor(std::string_view moduleText);

  /// Tells whether every character has been read.
  [[nodiscard]] bool atEnd() const;

  /// The code point of the current character; only valid before the end.
  [[nodiscard]] char32_t current() const;

  /// Tells whether the bytes at the current position begin with `bytes`.
  [[nodiscard]] bool startsWith(std::string_view bytes) const;

  /// The next `count` bytes from the current position on, fewer at the end of the text.
  [[nodiscard]] std::string_view upcomingBytes(std::size_t count) const;

  /// Tells whether the current character is a line break of spec 1.
  [[nodiscard]] bool atLineBreak() const;

  /// Moves behind the current character; behind a line break the line count grows by 1.
  void advance();

  /// Moves behind `bytes`, which must stand at the current position and contain no line break.
  void skip(std::string_view bytes);

  /// The position of the current character (at the end: the position after the last character).
  [[nodiscard]] diagnostics::SourcePosition position() const;

  /// The bytes of the module text from `start` up to (not including) `end`.
  [[nodiscard]] std::string_view textBetween(const diagnostics::SourcePosition& start,
                                             const diagnostics::SourcePosition& end) const;

private:
  const std::string_view text;
  std::size_t offset = 0;
  int line = 1;
};

} // namespace ipp::lexer
