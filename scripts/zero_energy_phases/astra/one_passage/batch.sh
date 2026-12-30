#!/bin/sh
set -e
for n in "$@"; do
  case "$n" in
    a) set -- -1 0 1 ;;
    b) set -- 1 0 1 ;;
    c) set -- 0 -8 -4.6 ;;
    d) set -- 0 -4.5 -2.22 ;;
    e) set -- 0 -2.15 -.19 ;;
    f) set -- 0 -.15 .24 ;;
    g) set -- 0 .28 8 ;;
  esac
  ./cover "$@" 21 2 > "global-$n.log" &
done
wait
