#include "NumberLiteralChecks.h"

#include <string>

namespace ipp::test {

testing::AssertionResult isOneErrorOf(std::string_view literal, std::string_view brokenRule) {
  return isOneErrorWithMessage(literal,
                               "malformed number literal " + std::string(literal) + ": " + std::string(brokenRule));
}

} // namespace ipp::test
