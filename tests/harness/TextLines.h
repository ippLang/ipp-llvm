#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace ipp::test {

/// Splits a text into lines without their line breaks. A line break is U+000A, U+000D U+000A or a U+000D that is not
/// followed by U+000A (spec 1, like Java's `BufferedReader.readLine` in `Files.readAllLines`). A line break at the very
/// end does not start another line.
[[nodiscard]] std::vector<std::string> splitLines(std::string_view text);

} // namespace ipp::test
