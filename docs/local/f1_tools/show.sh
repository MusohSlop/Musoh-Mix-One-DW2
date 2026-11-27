#!/bin/bash
# show.sh SYM ADDR NAME [extra u.py args]: print the diff (context 3) for one variant
sym=$1; addr=$2; n=$3; shift 3
cd "$(dirname "$0")"
python -B put.py v/$n.c=v/$n.c
python -B ../../wf/vm.py run "cd ~/dw2-cache/f1 && python3 u.py v/$n.c $sym $addr $* | cut -c1-118"
