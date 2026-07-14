cmake_minimum_required(VERSION 3.15)

# ------------------------------------------------------------------
# 1. HARDCODE PATHS (Must be done BEFORE the project() call!)
# ------------------------------------------------------------------
set(LLVM_INSTALL_DIR "$ENV{HOME}/llvm14")

# Force CMake to use our LLVM 14 Clang compilers
set(CMAKE_C_COMPILER "${LLVM_INSTALL_DIR}/bin/clang")
set(CMAKE_CXX_COMPILER "${LLVM_INSTALL_DIR}/bin/clang++")

# Tell CMake exactly where the LLVM configuration files are
set(LLVM_DIR "${LLVM_INSTALL_DIR}/lib/cmake/llvm")
# ------------------------------------------------------------------

project(MyLLVMProject CXX)

# LLVM 14 requires C++14 or higher
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find LLVM using the path we hardcoded above
find_package(LLVM REQUIRED CONFIG)

message(STATUS "SUCCESS: Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Using LLVM Config: ${LLVM_DIR}")
message(STATUS "Using C++ Compiler: ${CMAKE_CXX_COMPILER}")

include_directories(${LLVM_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})

add_executable(llvm_test main.cpp)

# Map the components we need (core, support, and IRReader)
llvm_map_components_to_libnames(llvm_libs core support irreader)
target_link_libraries(llvm_test PRIVATE ${llvm_libs})
