#!/bin/sh
set -eu
python3 -B scalar.py > scalar.log
for p in late one signs matrix bridge
do
    sh compile "$p"
    if test "$p" = matrix
    then
        ./matrix 384 > matrix.log
    else
        "./$p" > "$p.log"
    fi
    echo "$p passed"
done
