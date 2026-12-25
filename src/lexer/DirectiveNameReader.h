#pragma once

#include "SourceCursor.h"
#include "TokenKind.h"

#include <optional>
#include <string_view>

namespace ipp::lexer {

/// Reads the `#` at the cursor and the name directly behind it, the longest sequence of letters (spec 2.2) and `-`
/// (spec 2.10), and moves behind the name. Returns the `#` and the name, whether or not they are a directive name; the
/// name can be empty.
[[nodiscard]] std::string_view readHashAndName(SourceCursor& cursor);

/// The token kind of `hashAndName`, read by `readHashAndName`, if it is one of the directive names of spec 2.10; empty
/// otherwise. The names are case-sensitive.
[[nodiscard]] std::optional<TokenKind> directiveKindOf(std::string_view hashAndName);

} // namespace ipp::lexer
