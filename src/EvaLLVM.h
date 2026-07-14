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
    EvaLLVM() { 
        moduleInit();
        setupExternFunctions();
    }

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


        builder->CreateRet(builder->getInt32(0));
    }

    /*
     * Main compile loop
     */

    llvm::Value* gen(/* exp */) {
        // return builder->getInt32(42);

        // strings
        auto str = builder->CreateGlobalStringPtr("Hello, World\n");    

        // call to print
        auto printfFn = module->getFunction("printf");

        // args:
        std::vector<llvm::Value*> args{str};

        return builder->CreateCall(printfFn, args);
    }

    /*
     * Define external functions (from libc++)
     */
    void setupExternFunctions() {
        // i8* to substitute for char*, void*, etc
        auto bytePtrTy = builder->getInt8Ty()->getPointerTo();
        // int printf(const char* format, ...)
        module->getOrInsertFunction("printf", llvm::FunctionType::get(
            /* return type */ builder->getInt32Ty(),
            /* format arg */ bytePtrTy,
            /* vararg */ true
        ));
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
