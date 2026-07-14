/*
 * Eva to LLVM IR Compiler
 */

#ifndef EvaLLVM_h
#define EvaLLVM_h

#include <iostream> 
#include <string>

#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Verifier.h"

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
        compile();

        // print generated code
        module->print(llvm::outs(), nullptr);

        std::cout << "\n";
        
        // 3. Save module IR to file:
        saveModuleToFile("./out.ll");
    }
private:

    /*
     * Compiles an expression
     */
    void compile(/* TODO: ast */) {
        // 1. Create main function;
        fn = createFunction("main", llvm::FunctionType::get(/* return type */ builder->getInt32Ty(),
            /* vararg */ false));

        // 2. Compile main body
        auto result = gen(/* ast */);

        // Casr the i32 to return from main
        auto i32Result = 
            builder->CreateIntCast(result, builder->getInt32Ty(), true /*signed*/);

        builder->CreateRet(i32Result);
    }

    /*
     * Main compile loop
     */

    llvm::Value* gen(/* exp */) {
        // return builder->getInt32(42);

        // strings
        return builder->CreateGlobalStringPtr("Hello, World\n");    
    }

    /*
     * Creates a Function
     */
    llvm::Function* createFunction(const std::string& fnName,
        llvm::FunctionType* fnType) {
        // Function might already be defined
        auto fn = module->getFunction(fnName);

        if (fn == nullptr) {
            fn = createFunctionProto(fnName, fnType);
        }

        createFunctionBlock(fn);
        return fn;
    }

    /*
     * Creates Function Prototype (defines the function, but not the body)
     */
    llvm::Function* createFunctionProto(const std::string& fnName,
        llvm::FunctionType* fnType) {
        auto fn = llvm::Function::Create(fnType, llvm::Function::ExternalLinkage,
            fnName, *module);
        verifyFunction(*fn);

        return fn;
    }

    /*
     * Creates function block
     */
    void createFunctionBlock(llvm::Function* fn) {
        auto entry = createBB("entry", fn);
        builder->SetInsertPoint(entry);
    }

    /*
     * Creates a basic block, if the 'fn' is passed, the block is
     * automatically appended to the parent function. Otherwise,
     * the block should later be appended manually via
     * fn->getBasicBlockList().push_back(block);
     */
    llvm::BasicBlock* createBB(std::string name, llvm::Function* fn = nullptr) {
        return llvm::BasicBlock::Create(*ctx, name, fn);
    }
    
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

    /*
     * current compiling function.
     */
    llvm::Function* fn;
    
    std::unique_ptr<llvm::LLVMContext> ctx;
    std::unique_ptr<llvm::Module> module;
    std::unique_ptr<llvm::IRBuilder<>> builder;
};
#endif
