#pragma once

#include "lexer/TokenKind.h"

#include <string_view>
#include <vector>

namespace ipp::test {

/// A token with a fixed text in a table of the spec, and its token kind.
///
/// **Sources:** spec 2.9 (operators and punctuation), spec 2.10 (directive names).
struct SpecToken {
  const std::string_view text;
  const lexer::TokenKind kind;
};

/// Every token of the table of spec 2.9, row by row, written out again here, independent of the lexer. `&` stands in
/// two rows of the spec (bit operations, pointers) and once here.
inline const std::vector<SpecToken> SPEC_OPERATORS = {
    // arithmetic
    {"+", lexer::TokenKind::Plus},
    {"-", lexer::TokenKind::Minus},
    {"*", lexer::TokenKind::Star},
    {"/", lexer::TokenKind::Slash},
    {"%", lexer::TokenKind::Percent},
    {"++", lexer::TokenKind::PlusPlus},
    {"--", lexer::TokenKind::MinusMinus},
    // comparison
    {"==", lexer::TokenKind::EqualEqual},
    {"!=", lexer::TokenKind::ExclamationEqual},
    {"<", lexer::TokenKind::Less},
    {"<=", lexer::TokenKind::LessEqual},
    {">", lexer::TokenKind::Greater},
    {">=", lexer::TokenKind::GreaterEqual},
    // logic
    {"&&", lexer::TokenKind::AmpersandAmpersand},
    {"||", lexer::TokenKind::PipePipe},
    {"!", lexer::TokenKind::Exclamation},
    // bit operations
    {"&", lexer::TokenKind::Ampersand},
    {"|", lexer::TokenKind::Pipe},
    {"^", lexer::TokenKind::Caret},
    {"~", lexer::TokenKind::Tilde},
    {"<<", lexer::TokenKind::LessLess},
    {"<<<", lexer::TokenKind::LessLessLess},
    // assignment
    {"=", lexer::TokenKind::Equal},
    {"+=", lexer::TokenKind::PlusEqual},
    {"-=", lexer::TokenKind::MinusEqual},
    {"*=", lexer::TokenKind::StarEqual},
    {"/=", lexer::TokenKind::SlashEqual},
    {"&=", lexer::TokenKind::AmpersandEqual},
    {"|=", lexer::TokenKind::PipeEqual},
    {"^=", lexer::TokenKind::CaretEqual},
    {"<<=", lexer::TokenKind::LessLessEqual},
    {"<<<=", lexer::TokenKind::LessLessLessEqual},
    // pointers
    {"@", lexer::TokenKind::At},
    {"->", lexer::TokenKind::Arrow},
    // punctuation
    {"(", lexer::TokenKind::LeftParenthesis},
    {")", lexer::TokenKind::RightParenthesis},
    {"{", lexer::TokenKind::LeftBrace},
    {"}", lexer::TokenKind::RightBrace},
    {"[", lexer::TokenKind::LeftBracket},
    {"]", lexer::TokenKind::RightBracket},
    {",", lexer::TokenKind::Comma},
    {";", lexer::TokenKind::Semicolon},
    {".", lexer::TokenKind::FullStop},
    {":", lexer::TokenKind::Colon},
    // conditional operator, variable type lists, index in an array pattern
    {"?", lexer::TokenKind::QuestionMark},
    {"...", lexer::TokenKind::Ellipsis},
    {"$", lexer::TokenKind::Dollar},
};

/// Every directive name of the table of spec 2.10, written out again here, independent of the lexer.
inline const std::vector<SpecToken> SPEC_DIRECTIVE_NAMES = {
    {"#define", lexer::TokenKind::DirectiveDefine},
    {"#undef", lexer::TokenKind::DirectiveUndef},
    {"#ifdef", lexer::TokenKind::DirectiveIfdef},
    {"#ifndef", lexer::TokenKind::DirectiveIfndef},
    {"#else", lexer::TokenKind::DirectiveElse},
    {"#endif", lexer::TokenKind::DirectiveEndif},
    {"#switch-start", lexer::TokenKind::DirectiveSwitchStart},
    {"#case", lexer::TokenKind::DirectiveCase},
    {"#default", lexer::TokenKind::DirectiveDefault},
    {"#switch-end", lexer::TokenKind::DirectiveSwitchEnd},
    {"#error", lexer::TokenKind::DirectiveError},
};

} // namespace ipp::test
