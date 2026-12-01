#!/bin/sh
# census_run.sh TAG SECONDS "ENV..." [REGION]: one lockstep run of the Linux program with the packet census on
# (DW2_GSCENSUS), no frames saved, for ranking what still draws through packets (docs/pc_port/native/layouts/).
# Run on the Linux build guest in a checkout (tools/pc_port/guest.sh), under the guest's lock, after
# port/host_linux/build.sh wrote $LIN/dw2-REGION. ENV must set DW2_GSCENSUS (1: by the data's address; sender: by
# the game code that called sceDmaSend) and may set DW2_NATIVE. PAD names the pad script (default: the US Free
# Mode run); PAD=none runs without one (the title waits, then the attract opening plays). Writes $CEN/TAG:
# gscensus.txt, vucensus.txt, dw2.log, run.out; then
#     python3 tools/pc_port/census_report.py $CEN/TAG --elf $LIN/dw2-REGION
T=$1; SECS=$2; ENVS=$3; REG=${4:-us}
TREE=$(pwd)
LIN=${LIN:-${OUT:+$OUT/lin}}; LIN=${LIN:-/tmp/lin}
CEN=${CEN:-${OUT:+$OUT/cen}}; CEN=${CEN:-/tmp/cen}
PAD=${PAD:-$TREE/tools/pc_port/pads/us_free.txt}
D=$CEN/$T
rm -rf "$D"; mkdir -p "$D"
cd "$LIN" && ln -sfn "$HOME/gamefiles" 'game files'
rm -f gscensus.txt vucensus.txt
if [ "$PAD" = none ]; then P=; else P=$(cat "$PAD"); fi
env DW2_NOMOVIE=1 DW2_RESOLUTION=1 DW2_FIXED_SEED=1 DW2_LOCKSTEP=1 DW2_DIGEST=$D/digest.txt DW2_PAD="$P" $ENVS \
    xvfb-run -a -s '-screen 0 1280x800x24' timeout -s KILL $SECS ./dw2-$REG > $D/run.out 2>&1
mv gscensus.txt vucensus.txt "$D/" 2>/dev/null
cp dw2.log "$D/" 2>/dev/null
echo "$T: $(wc -l < $D/digest.txt) ticks; $(wc -l < $D/gscensus.txt 2>/dev/null) census lines"
