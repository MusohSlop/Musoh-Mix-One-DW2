#!/bin/sh
# tick_ab.sh TAG SECONDS "ENV...": native_ab.sh with the frames taken by lockstep tick (DW2_TICKSHOTS, /tmp/ticks.txt)
T=$1; SECS=$2; ENVS=$3
D=/tmp/ab/$T
rm -rf $D; mkdir -p $D
cd /tmp/lin && ln -sfn $HOME/gamefiles 'game files'
env DW2_NOMOVIE=1 DW2_RESOLUTION=1 DW2_FIXED_SEED=1 DW2_LOCKSTEP=1 DW2_DIGEST=$D/digest.txt DW2_SHOTDIR=$D \
    DW2_TICKSHOTS="$(cat /tmp/ticks.txt)" DW2_PAD="$(cat /tmp/pad.txt)" $ENVS \
    xvfb-run -a -s '-screen 0 1280x800x24' timeout -s KILL $SECS ./dw2-us > $D/run.out 2>&1
cp dw2.log $D/ 2>/dev/null
echo "$T: $(wc -l < $D/digest.txt) ticks, $(ls $D/*.ppm 2>/dev/null | wc -l) frames; $(grep -c 'crash\|fatal' $D/dw2.log) crash lines"
