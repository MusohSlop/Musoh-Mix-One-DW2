#!/bin/sh
# oc.sh SRC OUTDIR [S1ORDER] [S2ORDER]: compile KMakeSp draft with the oracle cc1, keep dumps, print score
src=$1; out=$2
[ -n "$3" ] && export DW2_S1FORCE=$3
[ -n "$4" ] && export DW2_S2FORCE=$4
rm -rf $out
cd /home/dw2/wt/s3 && WT=/home/dw2/wt/s3 python3 /home/dw2/dw2-cache/s2/t.py src/game_c/044_kanji/KMakeSp --src $src --cc1 /home/dw2/dw2-cache/fable/bo/gcc/cc1 --keep $out --flag=-fsched-verbose-5 --flag=-dS --flag=-dR --flag=-dl --flag=-dg > $out.diff 2>&1
grep -a "^score\|DW2FORCE\|compiled size" $out.diff | cut -c1-160
