#!/bin/sh
set -eu
export TMPDIR="$PWD" CLANG_MODULE_CACHE_PATH="$PWD/audit/modules"
clang++ -std=c++17 -O3 -ffp-contract=off -fno-fast-math "$@"
