#include "MessageOrigin.h"

#include <llvm/Support/ErrorHandling.h>

namespace ipp::diagnostics {

// NOLINTNEXTLINE(readability-function-size): dispatcher
std::string_view messagePrefix(MessageOrigin origin) {
  switch(origin) {
    case MessageOrigin::Lexer: return "[Lexer] : ";
    case MessageOrigin::Preprocessor: return "[Preprocessor] : ";
    case MessageOrigin::Parser: return "[Parser] : ";
    case MessageOrigin::Analyzer: return "[Analyzer] : ";
    case MessageOrigin::IRGen: return "[IRGen] : ";
    case MessageOrigin::Passes: return "[Passes] : ";
    case MessageOrigin::Codegen: return "[Codegen] : ";
    case MessageOrigin::Linker: return "[Linker] : ";
    case MessageOrigin::Driver: return "[Driver] : ";
  }
  llvm_unreachable("every MessageOrigin has a prefix");
}

} // namespace ipp::diagnostics
