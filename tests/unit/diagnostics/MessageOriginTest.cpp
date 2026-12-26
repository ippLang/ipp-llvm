// Tests of the message prefixes (docs/entwurf.md, section 9: `[Lexer]` … `[Linker]` and `[Driver]`, followed by " : ").

#include "RequireStage.h"

#include "diagnostics/MessageOrigin.h"

#include <gtest/gtest.h>

#include <string_view>
#include <utility>
#include <vector>

namespace ipp::diagnostics {
namespace {

TEST(MessageOrigin, everyOriginHasThePrefixOfTheDesign) {
  IPP_REQUIRE_STAGE(M1);
  const std::vector<std::pair<MessageOrigin, std::string_view>> expected = {
      {MessageOrigin::Lexer, "[Lexer] : "},     {MessageOrigin::Preprocessor, "[Preprocessor] : "},
      {MessageOrigin::Parser, "[Parser] : "},   {MessageOrigin::Analyzer, "[Analyzer] : "},
      {MessageOrigin::IRGen, "[IRGen] : "},     {MessageOrigin::Passes, "[Passes] : "},
      {MessageOrigin::Codegen, "[Codegen] : "}, {MessageOrigin::Linker, "[Linker] : "},
      {MessageOrigin::Driver, "[Driver] : "},
  };
  for(const auto& [origin, prefix] : expected) {
    EXPECT_EQ(messagePrefix(origin), prefix);
  }
}

} // namespace
} // namespace ipp::diagnostics
