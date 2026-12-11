#!/bin/sh
# base_run.sh SHA: (on the Linux build guest, in a checkout of main at commit SHA, synced by guest.sh) the lockstep
# baseline of that commit, kept on the guest's disk as ~/dw2-baselines/main/<sha>/<pad>/ (digest.txt,
# frame-N.ppm, dw2.log) and reused: lockstep runs repeat exactly since da1db710 (two runs of one build: the same
# frames, every tick's digest equal), so a lane or main compares its build against one baseline run per commit
# instead of running the base again each time. Prints the baseline's folder.
#     sh tools/pc_port/base_run.sh 8995f2b9 && sh tools/pc_port/tick_ab.sh mine 330 "" && \
#     python3 tools/pc_port/digest_compare.py ~/dw2-baselines/main/<sha>/us_free/digest.txt $OUT/ab/mine/digest.txt
# PAD (default us_free) names the pad script, SECS (default 330) the run's length. The checkout must be that commit:
# guest.sh copies a working tree without its history, so check the commit out in a worktree on the PC (main keeps
# ..\worktrees\mainbase for this) and sync that.
SHA=$1; PAD=${PAD:-us_free}; SECS=${SECS:-330}
TREE=$(pwd)
[ -n "$SHA" ] || { echo "usage: base_run.sh SHA (in a checkout of that commit)"; exit 2; }
B=~/dw2-baselines/main/$SHA/$PAD
if [ -f "$B/digest.txt" ]; then echo "$B"; exit 0; fi
O=/tmp/base-$SHA; mkdir -p "$O" "$B"
python3 tools/pc_port/pc_link.py --out $O/pc-us --evidence /tmp/regions/link-us --region us --jobs 6 > $O/link.log 2>&1 &&
  sh port/host_linux/build.sh $O/lin $O/pc-us us > $O/build.log 2>&1 || { tail -3 $O/link.log $O/build.log; exit 1; }
LIN=$O/lin AB=$O/ab PAD=$TREE/tools/pc_port/pads/$PAD.txt sh tools/pc_port/tick_ab.sh run $SECS "" > /dev/null
cp $O/ab/run/* "$B/" && rm -rf "$O"
echo "$B"
