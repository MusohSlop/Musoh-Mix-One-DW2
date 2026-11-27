#!/bin/bash
# rs.sh REGION SYM ADDR UNITDIR name...: score variants v/NAME.c for a region (bindings_<region> of SYM in UNITDIR used when present)
# FULL=1 prints the diff; DUMP=1 keeps dumps in guest ~/dw2-cache/f1/d/NAME
r=$1; sym=$2; addr=$3; ud=$4; shift 4
cd "$(dirname "$0")"
args=""; for n in "$@"; do args="$args v/$n.c=v/$n.c"; done
python -B put.py u.py $args
B=/home/dw2/wt/f1/$ud
Q=--quiet; [ -n "$FULL" ] && Q=--full
K=""; [ -n "$DUMP" ] && K="--flag=-dl --flag=-dg --flag=-dS --flag=-dG --flag=-dL --flag=-fsched-verbose-5"
python -B ../../wf/vm.py run "cd ~/dw2-cache/f1 && for n in $*; do echo -n \"\$n: \"; bf=$B/$sym.bindings_$r.json; [ -f \$bf ] || bf=$B/$sym.bindings.json; b=''; [ -f \$bf ] && b=\"--bindings \$bf\"; k=''; [ -n \"$K\" ] && k=\"--keep d/\$n $K\"; python3 u.py v/\$n.c $sym $addr --region $r --cv 2.9-ee-990721-divnop --av 2.9-ee-991111-01-swap --inc $B \$b \$k $Q \$UFLAGS | cut -c1-150; done"
