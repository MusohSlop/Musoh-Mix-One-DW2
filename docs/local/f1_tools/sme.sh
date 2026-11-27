#!/bin/bash
# sme.sh name...: EU score of set_motion_effect variants v/NAME.c ; FULL=1 prints the diff
cd "$(dirname "$0")"
args=""; for n in "$@"; do args="$args v/$n.c=v/$n.c"; done
python -B put.py $args
B=/home/dw2/wt/f1/src/game_c/021_frame
Q=--quiet; [ -n "$FULL" ] && Q=
python -B ../../wf/vm.py run "cd ~/dw2-cache/f1 && for n in $*; do echo -n \"\$n: \"; python3 u.py v/\$n.c set_motion_effect 0x22aaa8 --region eu --cv 2.9-ee-990721-divnop --av 2.9-ee-991111-01-swap --inc $B --bindings $B/set_motion_effect.bindings_eu.json $Q $UFLAGS | cut -c1-150; done"
