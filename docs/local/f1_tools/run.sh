#!/bin/bash
# run.sh SYM ADDR name...: put variants v/NAME.c into the guest and print each score
sym=$1; addr=$2; shift 2
cd "$(dirname "$0")"
args=""; for n in "$@"; do args="$args v/$n.c=v/$n.c"; done
python -B put.py $args
python -B ../../wf/vm.py run "cd ~/dw2-cache/f1 && for n in $*; do echo -n \"\$n: \"; python3 u.py v/\$n.c $sym $addr --quiet \$UFLAGS; done"
