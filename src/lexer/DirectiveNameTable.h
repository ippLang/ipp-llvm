#pragma once

#include "TokenTable.h"

#include <array>

namespace ipp::lexer {

// The only list of directive names of the lexer, in the order of the table of spec 2.10. The `#` belongs to the token.
inline constexpr auto DIRECTIVE_NAMES = std::to_array<TokenTableEntry>({
    {"#define", TokenKind::DirectiveDefine},
    {"#undef", TokenKind::DirectiveUndef},
    {"#ifdef", TokenKind::DirectiveIfdef},
    {"#ifndef", TokenKind::DirectiveIfndef},
    {"#else", TokenKind::DirectiveElse},
    {"#endif", TokenKind::DirectiveEndif},
    {"#switch-start", TokenKind::DirectiveSwitchStart},
    {"#case", TokenKind::DirectiveCase},
    {"#default", TokenKind::DirectiveDefault},
    {"#switch-end", TokenKind::DirectiveSwitchEnd},
    {"#error", TokenKind::DirectiveError},
});

} // namespace ipp::lexer
