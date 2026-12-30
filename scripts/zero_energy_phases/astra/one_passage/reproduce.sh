#!/bin/sh
# Run from this directory. Steering parameters of the proof are in batch.sh and panels.cpp.
set -eu
export TMPDIR="$PWD"
for f in cover panels identify; do sh compile "$f"; done
sh batch.sh a b c d e f g
for i in 0 1 2 3; do
 ./panels "$i" > "panel-$i.log"
 ./panels "$i" 0 > "gap-$i-0.log" &
 ./panels "$i" 1 > "gap-$i-1.log" &
done
./identify > identify.log
wait
python3 -B check.py > check.log
cat check.log
