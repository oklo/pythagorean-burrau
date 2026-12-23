#!/bin/bash
# refine.sh ID P B S : two Newton updates of the centre
q="$2 $3 $4"
for k in 1 2; do ./thin_pair_mp center $q 110 1e-22 30 > ref$1_$k.out 2>/dev/null; q=$(grep CENTER ref$1_$k.out | cut -d' ' -f2-); done
echo "$q" > center$1.txt
