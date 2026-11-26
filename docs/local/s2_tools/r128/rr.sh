#!/bin/sh
# rr.sh FILE REGNO...: diag compile, print score and local/global/final of the pseudos
f=$1; shift; d=/home/dw2/dw2-cache/s2/r128/dk_$$
cd /home/dw2/wt/s2; python3 /home/dw2/dw2-cache/s2/t.py src/game_c/044_kanji/KMakeSp --src $f --cv 2.9-ee-990721-divnop-1104-edetach --cc1 /home/dw2/dw2-cache/s2/r128/bdiag/gcc/cc1 --keep $d --dump g | grep '^score' | cut -c1-12
python3 /home/dw2/dw2-cache/s2/r128/ra.py $d/x.i.greg "$@"; rm -rf $d
