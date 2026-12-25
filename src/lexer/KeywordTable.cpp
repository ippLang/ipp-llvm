#include "KeywordTable.h"

#include <algorithm>
#include <array>

namespace ipp::lexer {
namespace {

/// One entry of the keyword table: the text of a word and its token kind.
///
/// **Sources:** spec 2.3 (the keywords); work plan, stage M1, item 5 (keywords stand in a table, so that question S1
/// and PR #14 of the Java version only change entries).
struct KeywordEntry {
  const std::string_view text;
  const TokenKind kind;
};

// The only list of keywords of the lexer, in the order of the table of spec 2.3. `when` is the last entry: it is not a
// keyword of spec 2.3 in the state fe3eea1, but gets a token kind of its own until question S1 is in the spec.
constexpr auto KEYWORDS = std::to_array<KeywordEntry>({
    {"fn", TokenKind::Fn},
    {"const", TokenKind::Const},
    {"return", TokenKind::Return},
    {"if", TokenKind::If},
    {"else", TokenKind::Else},
    {"while", TokenKind::While},
    {"for", TokenKind::For},
    {"break", TokenKind::Break},
    {"continue", TokenKind::Continue},
    {"goto", TokenKind::Goto},
    {"defer", TokenKind::Defer},
    {"switch", TokenKind::Switch},
    {"case", TokenKind::Case},
    {"default", TokenKind::Default},
    {"yield", TokenKind::Yield},
    {"match", TokenKind::Match},
    {"true", TokenKind::True},
    {"false", TokenKind::False},
    {"null", TokenKind::Null},
    {"class", TokenKind::Class},
    {"new", TokenKind::New},
    {"delete", TokenKind::Delete},
    {"this", TokenKind::This},
    {"with", TokenKind::With},
    {"as", TokenKind::As},
    {"extends", TokenKind::Extends},
    {"implements", TokenKind::Implements},
    {"interface", TokenKind::Interface},
    {"abstract", TokenKind::Abstract},
    {"final", TokenKind::Final},
    {"override", TokenKind::Override},
    {"super", TokenKind::Super},
    {"static", TokenKind::Static},
    {"unsafe_static", TokenKind::UnsafeStatic},
    {"unsynced", TokenKind::Unsynced},
    {"cast", TokenKind::Cast},
    {"unsafe_cast", TokenKind::UnsafeCast},
    {"instanceof", TokenKind::Instanceof},
    {"import", TokenKind::Import},
    {"export", TokenKind::Export},
    {"protected", TokenKind::Protected},
    {"from", TokenKind::From},
    {"ref", TokenKind::Ref},
    {"lambda", TokenKind::Lambda},
    {"synchronized", TokenKind::Synchronized},
    {"volatile", TokenKind::Volatile},
    {"threadlocker", TokenKind::Threadlocker},
    {"primitive_type", TokenKind::PrimitiveType},
    {"primitive_num", TokenKind::PrimitiveNum},
    {"DLL_PATH", TokenKind::DllPath},
    {"import_from", TokenKind::ImportFrom},
    {"i8", TokenKind::I8},
    {"i16", TokenKind::I16},
    {"i32", TokenKind::I32},
    {"i64", TokenKind::I64},
    {"u8", TokenKind::U8},
    {"u16", TokenKind::U16},
    {"u32", TokenKind::U32},
    {"u64", TokenKind::U64},
    {"f32", TokenKind::F32},
    {"f64", TokenKind::F64},
    {"chr", TokenKind::Chr},
    {"bool", TokenKind::Bool},
    {"str", TokenKind::Str},
    {"when", TokenKind::When},
});

} // namespace

std::optional<TokenKind> keywordKindOf(std::string_view word) {
  const auto* const entry = std::find_if(KEYWORDS.begin(), KEYWORDS.end(),
                                         [word](const KeywordEntry& candidate) { return candidate.text == word; });
  if(entry == KEYWORDS.end()) {
    return std::nullopt;
  }
  return entry->kind;
}

} // namespace ipp::lexer
