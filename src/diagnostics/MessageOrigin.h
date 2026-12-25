#pragma once

#include <string_view>

namespace ipp::diagnostics {

/// The part of the compiler that gives a message; it decides the prefix of the message.
///
/// **Sources:** docs/entwurf.md, section 9 (prefixes `[Lexer]` … `[Linker]` and `[Driver]`); docs/entwurf.md,
/// section 6.1 (the stages of the compiler and the driver).
enum class MessageOrigin { Lexer, Preprocessor, Parser, Analyzer, IRGen, Passes, Codegen, Linker, Driver };

/// The prefix of every message of `origin`, e.g. `[Lexer] : `.
[[nodiscard]] std::string_view messagePrefix(MessageOrigin origin);

} // namespace ipp::diagnostics
