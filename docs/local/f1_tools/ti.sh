#!/bin/bash
# ti.sh name...: EU score of TITLE_Init variants v/NAME.c
cd "$(dirname "$0")"
args=""; for n in "$@"; do args="$args v/$n.c=v/$n.c"; done
python -B put.py $args
python -B ../../wf/vm.py run "cd ~/dw2-cache/f1 && mkdir -p v && for n in $*; do echo -n \"\$n: \"; python3 u.py v/\$n.c TITLE_Init 0x2cbbe8 --region eu --cv 2.9-ee-990721 --av 2.9-ee-991111-01-swap --quiet 2>&1 | tail -1 | cut -c1-150; done"
