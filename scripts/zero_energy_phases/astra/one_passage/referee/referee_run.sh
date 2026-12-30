#!/bin/sh
set -eu
export TMPDIR="$PWD"
clang++ -std=c++17 -O3 -ffp-contract=off -fno-fast-math referee_shoot.cpp -o referee_shoot
./referee_shoot > referee_shoot.log
grep certified referee_shoot.log
