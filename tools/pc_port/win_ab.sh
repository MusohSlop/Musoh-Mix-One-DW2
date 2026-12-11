#!/bin/sh
# win_ab.sh TAG SECONDS "ENV..." [REGION]: one lockstep run of the Windows program under Wine on the Linux build
# guest, the same run tick_ab.sh makes of the Linux program (the same environment: DW2_LOCKSTEP, DW2_FIXED_SEED,
# DW2_DIGEST, DW2_TICKSHOTS, DW2_PAD), for comparing it with the Linux program's (native plan Step 14.4):
#     python3 tools/pc_port/digest_compare.py BASE/digest.txt $AB/TAG/digest.txt
#     python3 tools/pc_port/shot_compare.py BASE $AB/TAG
# WIN is the folder port/host_windows/build.sh wrote (default $OUT/win), with dw2-REGION.exe; LINUXPROG the Linux
# program of the same pc_link run (default $OUT/lin/dw2-REGION): its symbols let the Windows program hash its pointers
# as the Linux program's (DW2_DIGESTMAP, port/host_windows/host_main.c). AB defaults to $OUT/ab, PAD and TICKS as in
# tick_ab.sh. Lockstep runs need no lock (lanes README).
T=$1; SECS=$2; ENVS=$3; REG=${4:-us}
TREE=$(pwd)
WIN=${WIN:-${OUT:+$OUT/win}}
AB=${AB:-${OUT:+$OUT/ab}}; AB=${AB:-/tmp/ab}
LINUXPROG=${LINUXPROG:-${OUT:+$OUT/lin/dw2-$REG}}
PAD=${PAD:-$TREE/tools/pc_port/pads/us_free.txt}
TICKS=${TICKS:-$TREE/tools/pc_port/pads/ticks.txt}
[ -f "$WIN/dw2-$REG.exe" ] || { echo "no $WIN/dw2-$REG.exe (port/host_windows/build.sh)" >&2; exit 2; }
D=$AB/$T
rm -rf "$D"; mkdir -p "$D"
MAP=
if [ -n "$LINUXPROG" ] && [ -f "$LINUXPROG" ]; then
    nm -p "$LINUXPROG" > "$D/linux.syms"
    MAP=$D/linux.syms
fi
cd "$WIN" && ln -sfn "$HOME/gamefiles" 'game files'
# DW2_ASPECT=16:10: the Linux program's picture shape there (its aspect is "auto" when it has no dw2.ini: the shape
# nearest the screen's, xvfb's 1280x800), which is also the game's view (SetView) and so part of what it simulates
env WINEDEBUG=-all DW2_NOCRASHBOX=1 DW2_NOMOVIE=1 DW2_RESOLUTION=1 DW2_ASPECT=16:10 DW2_FIXED_SEED=1 DW2_LOCKSTEP=1 \
    DW2_DIGEST=$D/digest.txt DW2_SHOTDIR=$D DW2_DIGESTMAP=$MAP \
    DW2_TICKSHOTS="$(cat "$TICKS")" DW2_PAD="$(cat "$PAD")" $ENVS \
    xvfb-run -a -s '-screen 0 1280x800x24' timeout -s KILL $SECS sh -c 'wine ./dw2-'$REG'.exe; wineserver -w' \
    > $D/run.out 2>&1
# (the program runs as a process of its own beside `wine`, which the time limit ends: the prefix's processes end
# with it. WINEPREFIX names the prefix, ~/.wine by default: two runs at once need a prefix each, or the first to
# end ends the other.)
wineserver -k 2>/dev/null
cp dw2.log $D/ 2>/dev/null
echo "$T: $(wc -l < $D/digest.txt) ticks, $(ls $D/*.ppm 2>/dev/null | wc -l) frames; $(grep -c 'crash\|fatal' $D/dw2.log) crash lines"
