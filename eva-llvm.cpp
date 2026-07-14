/*
 * Eva LLVM executable
 */
#include <string>

#include "./src/EvaLLVM.h"

int main(int argc, char const *argv[]) {
    /*
     * program to execute
     */
    std::string program = R"(
        42
    )";

    /*
     * Compiler Instants
     */
    EvaLLVM vm;

    /*
     * Generate LLVM IR;
     */

    vm.exec(program);
    return 0;
}
