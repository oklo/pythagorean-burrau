#!/bin/sh
set -eu
sh buildref.sh -DORDER=34 shoot.cpp -o repeat
for n in "$@"
do
  set -- $(awk '/^final/{print $3,$4}' runs/$n.log)
  ./repeat "$n" 2e-30 "$1" "$2" > "runs/check$n.log"
  cat "runs/check$n.log"
done
