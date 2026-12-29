mkdir -p build/scratch && TMPDIR="$PWD/build/scratch" g++ -std=c++23 -O3 specialization.cpp main.cpp -o build/scratch/gcc-repro && ./build/scratch/gcc-repro
TMPDIR="$PWD/build/scratch" ftlc -std=c++23 -O3 specialization.cpp main.cpp -o build/scratch/ftlc-repro && ./build/scratch/ftlc-repro
