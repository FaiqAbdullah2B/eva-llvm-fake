/*
 * Eva to LLVM IR Compiler
 */

#ifndef EvaLLVM_h
#define EvaLLVM_h

#include <string>

#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"

class EvaLLVM {
public:
    EvaLLVM() { moduleInit(); }

    /*
     * Executes a program
     */
    void exec(const std::string& program) {
        // 1. Parse the program
        // auto ast = parsert->parse(program);

        // 2. Compile to the LLVM IR;
        // compile(ast)

        // print generated code
        module->print(llvm::outs(), nullptr);

        // 3. Save module IR to file:
        saveModuleToFile("./out.ll");
    }
private:

    void saveModuleToFile(const std::string& fileName) {
        std::error_code errorCode;
        llvm::raw_fd_ostream outLL(fileName, errorCode);
        module->print(outLL, nullptr /* extra assembler annotations */);
    }
    void moduleInit() {
        // Open a new context and module
        ctx = std::make_unique<llvm::LLVMContext>();
        module = std::make_unique<llvm::Module>("EvaLLVM", *ctx);

        // create a new builder for the module
        builder = std::make_unique<llvm::IRBuilder<>>(*ctx);
    }
    std::unique_ptr<llvm::LLVMContext> ctx;
    std::unique_ptr<llvm::Module> module;
    std::unique_ptr<llvm::IRBuilder<>> builder;
};
#endif
