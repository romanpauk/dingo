#!/bin/sh
set -eu

compiler=${1:-${CXX:-g++}}
source_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
build_dir=${BUILD_DIR:-"$source_dir/build/scratch"}
mkdir -p "$build_dir"
build_dir=$(CDPATH= cd -- "$build_dir" && pwd)
export TMPDIR="$build_dir" TMP="$build_dir" TEMP="$build_dir" FTLC_NOCACHE=1

"$compiler" -std=c++17 -O3 -c "$source_dir/specialization.cpp" -o "$build_dir/specialization.o"
"$compiler" -std=c++17 -O3 -c "$source_dir/main.cpp" -o "$build_dir/main.o"

"$compiler" -std=c++17 -O3 "$build_dir/specialization.o" "$build_dir/main.o" -o "$build_dir/repro"
"$build_dir/repro"
"$compiler" -std=c++17 -O3 "$build_dir/main.o" "$build_dir/specialization.o" -o "$build_dir/reversed"
"$build_dir/reversed"
