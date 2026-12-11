#!/bin/sh
# tick_ab.sh TAG SECONDS "ENV..." [REGION]: one lockstep run of the Linux program with frames taken by tick
# (DW2_TICKSHOTS), for comparing two builds or two switch settings (docs/pc_port/NATIVE_PLAN.md, Step 0). Run on
# the Linux build guest, in a checkout (tools/pc_port/guest.sh), after port/host_linux/build.sh has written
# $LIN/dw2-REGION. Writes $AB/TAG: tick-N.ppm, digest.txt, dw2.log. Then:
#     python3 tools/pc_port/digest_compare.py $AB/A/digest.txt $AB/B/digest.txt
#     python3 tools/pc_port/shot_compare.py $AB/A $AB/B
# LIN defaults to $OUT/lin (or /tmp/lin), AB to $OUT/ab (or /tmp/ab); the pad script is tools/pc_port/pads/us_free.txt
# unless PAD names another file, the ticks tools/pc_port/pads/ticks.txt. Run under the guest's lock
# (flock /tmp/dw2-vm.lock): two runs side by side share the processor and their loading screens move.
T=$1; SECS=$2; ENVS=$3; REG=${4:-us}
TREE=$(pwd)
LIN=${LIN:-${OUT:+$OUT/lin}}; LIN=${LIN:-/tmp/lin}
AB=${AB:-${OUT:+$OUT/ab}}; AB=${AB:-/tmp/ab}
PAD=${PAD:-$TREE/tools/pc_port/pads/us_free.txt}
TICKS=${TICKS:-$TREE/tools/pc_port/pads/ticks.txt}
D=$AB/$T
rm -rf "$D"; mkdir -p "$D"
cd "$LIN" && ln -sfn "$HOME/gamefiles" 'game files'
env DW2_NOMOVIE=1 DW2_RESOLUTION=1 DW2_FIXED_SEED=1 DW2_LOCKSTEP=1 DW2_DIGEST=$D/digest.txt DW2_SHOTDIR=$D \
    DW2_TICKSHOTS="$(cat "$TICKS")" DW2_PAD="$(cat "$PAD")" $ENVS \
    xvfb-run -a -s '-screen 0 1280x800x24' timeout -s KILL $SECS ./dw2-$REG > $D/run.out 2>&1
cp dw2.log $D/ 2>/dev/null
LOG=$D/dw2.log; [ -f "$LOG" ] || LOG=$D/run.out     # (DW2_NOHOST: no host, no dw2.log; the 64-bit program on the guest)
echo "$T: $(wc -l < $D/digest.txt) ticks, $(ls $D/*.ppm 2>/dev/null | wc -l) frames; $(grep -c 'crash\|fatal' $LOG) crash lines"
