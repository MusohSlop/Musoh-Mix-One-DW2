#!/bin/bash
# sc.sh name...: EU score of StageClear variants v/NAME.c (plus JP/US check with J=1)
cd "$(dirname "$0")"
args=""; for n in "$@"; do args="$args v/$n.c=v/$n.c"; done
python -B put.py $args
B=/home/dw2/wt/f1/src/game_c/068_stgclear
python -B ../../wf/vm.py run "cd ~/dw2-cache/f1 && for n in $*; do echo -n \"\$n: \"; python3 u.py v/\$n.c StageClear 0x2c0bb8 --region eu --cv 2.9-ee-990721-divnop --av 2.9-ee-991111-01-swap --quiet \$(ls $B/StageClear.bindings_eu.json 2>/dev/null | sed 's/^/--bindings /') | cut -c1-150; done"
