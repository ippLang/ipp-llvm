#pragma once

#include "TokenTable.h"

#include <array>

namespace ipp::lexer {

// The only list of operators and punctuation of the lexer: every token of the table of spec 2.9, in its order; `&`,
// which stands in two of its rows, has one entry. `>>`, `>>=`, `>>>` and `>>>=` are no tokens (spec 2.9,
// clarification).
inline constexpr auto OPERATORS = std::to_array<TokenTableEntry>({
    {"+", TokenKind::Plus},
    {"-", TokenKind::Minus},
    {"*", TokenKind::Star},
    {"/", TokenKind::Slash},
    {"%", TokenKind::Percent},
    {"++", TokenKind::PlusPlus},
    {"--", TokenKind::MinusMinus},
    {"==", TokenKind::EqualEqual},
    {"!=", TokenKind::ExclamationEqual},
    {"<", TokenKind::Less},
    {"<=", TokenKind::LessEqual},
    {">", TokenKind::Greater},
    {">=", TokenKind::GreaterEqual},
    {"&&", TokenKind::AmpersandAmpersand},
    {"||", TokenKind::PipePipe},
    {"!", TokenKind::Exclamation},
    {"&", TokenKind::Ampersand},
    {"|", TokenKind::Pipe},
    {"^", TokenKind::Caret},
    {"~", TokenKind::Tilde},
    {"<<", TokenKind::LessLess},
    {"<<<", TokenKind::LessLessLess},
    {"=", TokenKind::Equal},
    {"+=", TokenKind::PlusEqual},
    {"-=", TokenKind::MinusEqual},
    {"*=", TokenKind::StarEqual},
    {"/=", TokenKind::SlashEqual},
    {"&=", TokenKind::AmpersandEqual},
    {"|=", TokenKind::PipeEqual},
    {"^=", TokenKind::CaretEqual},
    {"<<=", TokenKind::LessLessEqual},
    {"<<<=", TokenKind::LessLessLessEqual},
    {"@", TokenKind::At},
    {"->", TokenKind::Arrow},
    {"(", TokenKind::LeftParenthesis},
    {")", TokenKind::RightParenthesis},
    {"{", TokenKind::LeftBrace},
    {"}", TokenKind::RightBrace},
    {"[", TokenKind::LeftBracket},
    {"]", TokenKind::RightBracket},
    {",", TokenKind::Comma},
    {";", TokenKind::Semicolon},
    {".", TokenKind::FullStop},
    {":", TokenKind::Colon},
    {"?", TokenKind::QuestionMark},
    {"...", TokenKind::Ellipsis},
    {"$", TokenKind::Dollar},
});

} // namespace ipp::lexer
