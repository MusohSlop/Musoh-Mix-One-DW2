#!/bin/bash
# smed.sh NAME: compile v/NAME.c for EU with dumps kept in guest ~/dw2-cache/f1/sme/NAME (gcse, lreg, greg, sched)
cd "$(dirname "$0")"
python -B put.py v/$1.c=v/$1.c
B=/home/dw2/wt/f1/src/game_c/021_frame
python -B ../../wf/vm.py run "cd ~/dw2-cache/f1 && python3 u.py v/$1.c set_motion_effect 0x22aaa8 --region eu --cv 2.9-ee-990721-divnop --av 2.9-ee-991111-01-swap --inc $B --bindings $B/set_motion_effect.bindings_eu.json --quiet --keep sme/$1 --flag=-dl --flag=-dg --flag=-dS --flag=-dG --flag=-fsched-verbose-5; grep -n 'PRE' sme/$1/x.i.gcse"
