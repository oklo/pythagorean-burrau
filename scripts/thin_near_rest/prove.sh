#!/bin/bash
# prove.sh ID RP RB RS : wait for centre, one high-precision update, then the proof run
while [ ! -s center$1.txt ]; do sleep 2; done
./thin_pair_mp center $(cat center$1.txt) 140 1e-30 36 > hi$1.out 2>hi$1.err
grep CENTER hi$1.out | cut -d' ' -f2- > hicenter$1.txt
./thin_pair_mp prove $(cat hicenter$1.txt) 140 1e-30 36 $2 $3 $4 > proof$1.out 2>proof$1.err
