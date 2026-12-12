// Environment smoke test, not the i++ compiler.
//
// Builds the LLVM IR for a function `main` that returns 42, verifies it and
// writes it as an object file. Proves that headers, libraries and the X86
// backend of the LLVM build work.
//
//   ippc <output.o> [target-triple]
//
// Without a triple the host triple is used.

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

int main(int argc, char **argv) {
  if (argc < 2) {
    llvm::errs() << "usage: ippc <output.o> [target-triple]\n";
    return 2;
  }
  const std::string outPath = argv[1];
  const llvm::Triple triple(argc > 2 ? argv[2] : llvm::sys::getDefaultTargetTriple());

  llvm::InitializeAllTargetInfos();
  llvm::InitializeAllTargets();
  llvm::InitializeAllTargetMCs();
  llvm::InitializeAllAsmPrinters();

  llvm::LLVMContext context;
  auto module = std::make_unique<llvm::Module>("smoke", context);
  llvm::IRBuilder<> builder(*module);

  auto *fnType = llvm::FunctionType::get(builder.getInt32Ty(), /*isVarArg=*/false);
  auto *fn = llvm::Function::Create(fnType, llvm::Function::ExternalLinkage, "main", module.get());
  builder.SetInsertPoint(llvm::BasicBlock::Create(context, "entry", fn));
  builder.CreateRet(builder.getInt32(42));

  if (llvm::verifyModule(*module, &llvm::errs())) {
    llvm::errs() << "error: module verification failed\n";
    return 1;
  }

  std::string error;
  const llvm::Target *target = llvm::TargetRegistry::lookupTarget(triple, error);
  if (!target) {
    llvm::errs() << "error: " << error << "\n";
    return 1;
  }
  std::unique_ptr<llvm::TargetMachine> machine(target->createTargetMachine(
      triple, "generic", "", llvm::TargetOptions(), std::nullopt));
  module->setTargetTriple(triple);
  module->setDataLayout(machine->createDataLayout());

  module->print(llvm::outs(), nullptr);

  std::error_code ec;
  llvm::raw_fd_ostream out(outPath, ec, llvm::sys::fs::OF_None);
  if (ec) {
    llvm::errs() << "error: cannot open " << outPath << ": " << ec.message() << "\n";
    return 1;
  }
  llvm::legacy::PassManager passes;
  if (machine->addPassesToEmitFile(passes, out, nullptr, llvm::CodeGenFileType::ObjectFile)) {
    llvm::errs() << "error: target cannot emit object files\n";
    return 1;
  }
  passes.run(*module);
  out.flush();
  llvm::outs() << "wrote " << outPath << " for " << triple.str() << "\n";
  return 0;
}
