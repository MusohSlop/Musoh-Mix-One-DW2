#!/bin/sh
# cpu_threads.sh LIN [SECS] [REGION]: CPU time per thread of one real-time run of $LIN/dw2-REGION (US Free Mode
# script, movies off), for the native plan's measurements after Steps 6 and 9 (docs/pc_port/native/HANDOFF.md). Run on
# the Linux build guest in a checkout; it takes the guest's lock for the run (flock /tmp/dw2-vm.lock), so do not hold
# the lock around it. Prints one line per thread name (user + system seconds, summed over threads of that name), the
# game's own threads (the unnamed ones: the game, render and drawing threads) and the whole process. Compare two
# builds by alternating them (A B A B): the guest is shared, so one pair says little.
LIN=$1; SECS=${2:-180}; R=${3:-us}
TREE=$(pwd)
[ -x "$LIN/dw2-$R" ] || { echo "usage: cpu_threads.sh LIN [SECS] [REGION] (no $LIN/dw2-$R)"; exit 2; }
PAD=$TREE/tools/pc_port/pads/${R}_free.txt
OUTF=$(mktemp)
flock /tmp/dw2-vm.lock sh -c '
  cd "$1" && ln -sfn "$HOME/gamefiles" "game files" 2>/dev/null
  env DW2_NOMOVIE=1 DW2_RESOLUTION=1 DW2_FIXED_SEED=1 DW2_PAD="$(cat "$2")" \
      xvfb-run -a -s "-screen 0 1280x800x24" ./dw2-$3 > /dev/null 2>&1 &
  sleep 3
  p=; here=$(pwd -P)   # (this run only: other runs of ./dw2-$3 on the shared guest have their own folders)
  for q in $(pgrep -f "^./dw2-$3"); do [ "$(readlink /proc/$q/cwd)" = "$here" ] && p=$q; done
  [ -n "$p" ] || { echo "cpu_threads.sh: no ./dw2-$3 running in $here" >&2; exit 1; }
  sleep $(( $4 - 3 ))
  hz=$(getconf CLK_TCK)
  for t in /proc/$p/task/*; do
    name=$(cat $t/comm)
    set -- $(cut -d")" -f2 $t/stat)
    echo "$name $(( ${12} + ${13} )) $hz"
  done > "$5"
  kill $p 2>/dev/null; sleep 1; kill -9 $p 2>/dev/null
' sh "$LIN" "$PAD" "$R" "$SECS" "$OUTF"
python3 - "$OUTF" <<'EOF'
import collections, sys
by = collections.Counter(); hz = 100; game = 0.0; total = 0.0
for line in open(sys.argv[1]):
    name, ticks, hz = line.rsplit(' ', 2)
    s = int(ticks) / int(hz)
    by[name] += s; total += s
    if name.startswith('dw2-'):
        game += s
for name, s in sorted(by.items(), key=lambda x: -x[1]):
    print('%-20s %8.1f s' % (name, s))
print('%-20s %8.1f s' % ('game threads', game))
print('%-20s %8.1f s' % ('process', total))
EOF
rm -f "$OUTF"
