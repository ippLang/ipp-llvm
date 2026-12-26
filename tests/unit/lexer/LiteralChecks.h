#pragma once

#include "lexer/TokenKind.h"

#include <gtest/gtest.h>

#include <string_view>
#include <vector>

namespace ipp::test {

/// Tells whether the lexer reads `literal`, alone in a file, as one token of `kind` with exactly this text and without
/// a diagnostic.
[[nodiscard]] testing::AssertionResult isOneToken(std::string_view literal, lexer::TokenKind kind);

/// Tells whether the lexer reports exactly one diagnostic for `literal`, an error on the line where the literal begins,
/// makes no token of it and reads the tokens on the lines before and behind it.
[[nodiscard]] testing::AssertionResult isOneError(std::string_view literal);

/// Tells whether `isOneError` holds and the message is `message` behind the prefix of the lexer.
[[nodiscard]] testing::AssertionResult isOneErrorWithMessage(std::string_view literal, std::string_view message);

/// Tells whether the lexer reports exactly the errors on `lines` for the file `text`; a line with two errors stands
/// twice in `lines`, which are in ascending order.
[[nodiscard]] testing::AssertionResult hasErrorsOnLines(std::string_view text, const std::vector<int>& lines);

} // namespace ipp::test
