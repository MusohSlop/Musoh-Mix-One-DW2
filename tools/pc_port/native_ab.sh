#!/bin/sh
# native_ab.sh TAG SECONDS "ENV..." : one lockstep run of the Linux program, for comparing the packet path with a
# family drawn natively (docs/pc_port/NATIVE_PLAN.md, Step 0). Run on the Linux build guest after
# port/host_linux/build.sh has written /tmp/lin/dw2-us; the game's discs are in ~/gamefiles, the scripted pad in
# /tmp/pad.txt and the frames to capture in /tmp/frames.txt (a comma list). Writes /tmp/ab/TAG: frame-N.ppm,
# digest.txt, dw2.log. Then:
#     python3 tools/pc_port/digest_compare.py /tmp/ab/A/digest.txt /tmp/ab/B/digest.txt
#     python3 tools/pc_port/shot_compare.py /tmp/ab/A /tmp/ab/B
# Run the two one after the other: run side by side they share the processor, and a loading screen then lasts a
# different time in each, which moves the frames' numbers.
T=$1; SECS=$2; ENVS=$3
D=/tmp/ab/$T
rm -rf $D; mkdir -p $D
cd /tmp/lin && ln -sfn $HOME/gamefiles 'game files'
env DW2_NOMOVIE=1 DW2_RESOLUTION=1 DW2_FIXED_SEED=1 DW2_LOCKSTEP=1 DW2_DIGEST=$D/digest.txt DW2_SHOTDIR=$D \
    DW2_FRAMESHOTS="$(cat /tmp/frames.txt)" DW2_PAD="$(cat /tmp/pad.txt)" $ENVS \
    xvfb-run -a -s '-screen 0 1280x800x24' timeout -s KILL $SECS ./dw2-us > $D/run.out 2>&1
cp dw2.log $D/ 2>/dev/null
echo "$T: $(wc -l < $D/digest.txt) ticks, $(ls $D/*.ppm 2>/dev/null | wc -l) frames; $(grep -c 'crash\|fatal' $D/dw2.log) crash lines"
