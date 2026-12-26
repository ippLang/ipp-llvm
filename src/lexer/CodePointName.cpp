#include "CodePointName.h"

#include <llvm/Support/Format.h>
#include <llvm/Support/raw_ostream.h>

namespace ipp::lexer {
namespace {

constexpr unsigned CODE_POINT_MIN_HEX_DIGITS = 4;

} // namespace

std::string codePointName(char32_t codePoint) {
  std::string name;
  llvm::raw_string_ostream stream(name);
  stream << "U+" << llvm::format_hex_no_prefix(codePoint, CODE_POINT_MIN_HEX_DIGITS, /*Upper=*/true);
  return stream.str();
}

} // namespace ipp::lexer
