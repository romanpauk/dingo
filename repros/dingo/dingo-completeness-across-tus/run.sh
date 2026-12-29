#!/bin/sh
set -eu

compiler=${1:-${CXX:-g++}}
source_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
build_dir=${BUILD_DIR:-"$source_dir/build/scratch"}
mkdir -p "$build_dir"
build_dir=$(CDPATH= cd -- "$build_dir" && pwd)
export TMPDIR="$build_dir" TMP="$build_dir" TEMP="$build_dir" FTLC_NOCACHE=1

case ${2:-corrected} in
    corrected) set -- -DDIRECT_REGISTRATION_CHECK ;;
    original) set -- ;;
    *)
        printf 'Usage: %s [compiler] [corrected|original]\n' "$0" >&2
        exit 2
        ;;
esac

"$compiler" -std=c++23 -O3 "$@" -c "$source_dir/resolver.cpp" -o "$build_dir/resolver.o"
"$compiler" -std=c++23 -O3 "$@" -c "$source_dir/main.cpp" -o "$build_dir/main.o"

"$compiler" -std=c++23 -O3 "$build_dir/resolver.o" "$build_dir/main.o" -o "$build_dir/repro"
"$build_dir/repro"
