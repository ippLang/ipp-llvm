// Rauchtest der Umgebung, noch nicht der i++-Compiler.
//
// Baut die LLVM-IR einer Funktion `main`, die 42 zurückgibt, prüft sie und schreibt sie als Objektdatei. Zeigt, dass
// Header, Bibliotheken und das X86-Backend des LLVM-Builds funktionieren (README.md, "Current state").
//
//   ippc <output.o> [target-triple]
//
// Ohne Triple gilt das Triple des Rechners.

#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/LegacyPassManager.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Verifier.h>
#include <llvm/MC/TargetRegistry.h>
#include <llvm/Support/FileSystem.h>
#include <llvm/Support/TargetSelect.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/Target/TargetMachine.h>
#include <llvm/Target/TargetOptions.h>
#include <llvm/TargetParser/Host.h>
#include <llvm/TargetParser/Triple.h>

#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace {

/// Der Exit-Code, den das Programm des Rauchtests zurückgibt; cmake/smoke-test.cmake erwartet ihn.
constexpr int SMOKE_EXIT_CODE = 42;
constexpr int EXIT_SUCCESS_CODE = 0;
constexpr int EXIT_ERROR_CODE = 1;
constexpr int EXIT_USAGE_CODE = 2;
constexpr std::string_view MESSAGE_PREFIX = "[Driver] : ";

void reportError(const std::string& message) {
  llvm::errs() << MESSAGE_PREFIX << message << "\n";
}

std::unique_ptr<llvm::Module> buildSmokeModule(llvm::LLVMContext& context) {
  auto module = std::make_unique<llvm::Module>("smoke", context);
  llvm::IRBuilder<> builder(*module);
  auto* const functionType = llvm::FunctionType::get(builder.getInt32Ty(), /*isVarArg=*/false);
  auto* const function = llvm::Function::Create(functionType, llvm::Function::ExternalLinkage, "main", module.get());
  builder.SetInsertPoint(llvm::BasicBlock::Create(context, "entry", function));
  builder.CreateRet(builder.getInt32(SMOKE_EXIT_CODE));
  return module;
}

std::unique_ptr<llvm::TargetMachine> createTargetMachine(const llvm::Triple& triple) {
  std::string error;
  const llvm::Target* const target = llvm::TargetRegistry::lookupTarget(triple, error);
  if(target == nullptr) {
    reportError(error);
    return nullptr;
  }
  return std::unique_ptr<llvm::TargetMachine>(
      target->createTargetMachine(triple, "generic", "", llvm::TargetOptions(), std::nullopt));
}

bool writeObjectFile(llvm::Module& module, llvm::TargetMachine& machine, const std::string& outputPath) {
  std::error_code openError;
  llvm::raw_fd_ostream output(outputPath, openError, llvm::sys::fs::OF_None);
  if(openError) {
    reportError("cannot open " + outputPath + ": " + openError.message());
    return false;
  }
  llvm::legacy::PassManager passes;
  if(machine.addPassesToEmitFile(passes, output, nullptr, llvm::CodeGenFileType::ObjectFile)) {
    reportError("the target cannot emit object files");
    return false;
  }
  passes.run(module);
  output.flush();
  return true;
}

int compileSmokeModule(const std::string& outputPath, const llvm::Triple& triple) {
  llvm::LLVMContext context;
  const auto module = buildSmokeModule(context);
  if(llvm::verifyModule(*module, &llvm::errs())) {
    reportError("module verification failed");
    return EXIT_ERROR_CODE;
  }
  const auto machine = createTargetMachine(triple);
  if(!machine) {
    return EXIT_ERROR_CODE;
  }
  module->setTargetTriple(triple);
  module->setDataLayout(machine->createDataLayout());
  module->print(llvm::outs(), nullptr);
  if(!writeObjectFile(*module, *machine, outputPath)) {
    return EXIT_ERROR_CODE;
  }
  llvm::outs() << "wrote " << outputPath << " for " << triple.str() << "\n";
  return EXIT_SUCCESS_CODE;
}

} // namespace

int main(int argc, char** argv) {
  const std::vector<std::string> arguments(argv + 1, argv + argc);
  if(arguments.empty()) {
    reportError("usage: ippc <output.o> [target-triple]");
    return EXIT_USAGE_CODE;
  }
  const llvm::Triple triple(arguments.size() > 1 ? arguments[1] : llvm::sys::getDefaultTargetTriple());

  llvm::InitializeAllTargetInfos();
  llvm::InitializeAllTargets();
  llvm::InitializeAllTargetMCs();
  llvm::InitializeAllAsmPrinters();

  return compileSmokeModule(arguments.front(), triple);
}
