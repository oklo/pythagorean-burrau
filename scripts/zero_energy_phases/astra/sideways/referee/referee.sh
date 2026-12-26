#!/bin/sh
# Reproduce in the directory containing the submission.
set -eu
case "${1:-intervals}" in
audit)
  mkdir -p audit
  cp proof.cpp center.cpp matrix.cpp one.cpp signs.cpp late.cpp bridge.cpp compile check.sh scalar.py audit/
  (cd audit; export TMPDIR="$PWD" CLANG_MODULE_CACHE_PATH="$PWD/modules"; sh check.sh > check.log 2>&1)
  for p in scalar late one signs matrix bridge; do cmp "$p.log" "audit/$p.log"; echo "$p identical"; done > audit/match.log
  ;;
intervals)
  python3 -B constants.py > constants.log
  sh buildref.sh restricted.cpp -o restricted
  ./restricted m > scatter.log
  ./restricted l > trial.log
  ./restricted e > cover.log
  ./restricted s > examples.log
  sh buildref.sh connection.cpp -o connection
  ./connection > connection.log
  ;;
predict)
  sh buildref.sh predict.cpp -o predict
  ./predict > prediction.log
  python3 -B compare.py > compare.log
  ;;
full)
  mkdir -p runs
  sh buildref.sh shoot.cpp -o shoot
  for n in 250 500 1000 2000 4000 8000 16000 32000 64000 128000 22371 22372 22373 22380
  do ./shoot "$n" > "runs/$n.log"; done
  sh buildref.sh -DCLOSE shoot.cpp -o closepass
  for n in 500 4000; do ./closepass "$n" > "runs/close$n.log"; done
  sh referee.sh repeat
  ;;
repeat)
  sh repeat.sh 250 500 1000 2000 4000 8000 16000 32000 64000 128000
  sh buildref.sh -DORDER=36 shoot.cpp -o fine
  for n in 22371 22372
  do
    set -- $(awk '/^final/{print $3,$4}' runs/$n.log)
    test "$#" = 2
    ./fine "$n" 1e-30 "$1" "$2" > "runs/check$n.log"
  done
  sh referee.sh predict
  ;;
*) exit 1 ;;
esac
