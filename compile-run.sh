# Compile main:
clang++-14 eva-llvm.cpp `llvm-config-14 --cxxflags --ldflags --system-libs --libs core` -o eva-llvm

# Run main:
./eva-llvm

# Execute generated IR:
lli-14 ./out.ll

# Print result
echo $?
