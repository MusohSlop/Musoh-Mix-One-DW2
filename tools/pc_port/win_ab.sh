#!/bin/sh
# win_ab.sh TAG SECONDS "ENV..." [REGION]: one lockstep run of the Windows program under Wine on the Linux build
# guest, the same run tick_ab.sh makes of the Linux program (the same environment: DW2_LOCKSTEP, DW2_FIXED_SEED,
# DW2_DIGEST, DW2_TICKSHOTS, DW2_PAD), for comparing it with the Linux program's (native plan Step 14.4):
#     python3 tools/pc_port/digest_compare.py BASE/digest.txt $AB/TAG/digest.txt
#     python3 tools/pc_port/shot_compare.py BASE $AB/TAG
# WIN is the Windows build folder (default $OUT/win). WIN_MODE=shared selects dw2.exe, split selects
# dw2-REGION.exe and auto detects the build by default. LINUXPROG is the Linux
# program of the same pc_link run (default $OUT/lin/dw2-REGION): its symbols let the Windows program hash its pointers
# as the Linux program's (DW2_DIGESTMAP, port/host_windows/host_main.c). AB defaults to $OUT/ab, PAD and TICKS as in
# tick_ab.sh. Lockstep runs need no lock (lanes README).
T=$1; SECS=$2; ENVS=$3; REG=${4:-us}
TREE=$(pwd)
WIN=${WIN:-${OUT:+$OUT/win}}
AB=${AB:-${OUT:+$OUT/ab}}; AB=${AB:-/tmp/ab}
LINUXPROG=${LINUXPROG:-${OUT:+$OUT/lin/dw2-$REG}}
PAD=${PAD:-$TREE/tools/pc_port/pads/${REG}_free.txt}
TICKS=${TICKS:-$TREE/tools/pc_port/pads/ticks.txt}
GAME=$(sh "$(dirname "$0")/region_run.sh" --windows-games "$WIN" "$REG") || exit 2
D=$AB/$T
rm -rf "$D"; mkdir -p "$D"
MAP=
if [ -n "$LINUXPROG" ] && [ -f "$LINUXPROG" ]; then
    nm -p "$LINUXPROG" > "$D/linux.syms"
    MAP=$D/linux.syms
fi
# Pin the requested disc when present. Scanning a multi-disc directory can
# otherwise select the US image first even with another release's pad.
DISC=${GF:-${OUT:-/tmp}/gf}/$REG/disc.bin
[ -f "$DISC" ] || DISC=$HOME/gamefiles/$REG/disc.bin
if [ -z "$DW2_GAMEFILES" ] && [ -f "$DISC" ]; then
    export DW2_GAMEFILES="Z:$(realpath "$DISC")"
fi
cd "$WIN" || exit 2
[ -n "$DW2_GAMEFILES" ] || ln -sfn "$HOME/gamefiles" 'game files'
rm -f dw2.log
# DW2_ASPECT=16:10: the Linux program's picture shape there (its aspect is "auto" when it has no dw2.ini: the shape
# nearest the screen's, xvfb's 1280x800), which is also the game's view (SetView) and so part of what it simulates
env WINEDEBUG=-all DW2_NOCRASHBOX=1 DW2_NOMOVIE=1 DW2_RESOLUTION=1 DW2_ASPECT=16:10 DW2_FIXED_SEED=1 DW2_LOCKSTEP=1 \
    DW2_DIGEST=$D/digest.txt DW2_SHOTDIR=$D DW2_DIGESTMAP=$MAP \
    DW2_TICKSHOTS="$(cat "$TICKS")" DW2_PAD="$(cat "$PAD")" $ENVS \
    xvfb-run -a -s '-screen 0 1280x800x24' timeout -s KILL $SECS sh -c 'wine "$1"; wineserver -w' sh "./$GAME" \
    > $D/run.out 2>&1
# (the program runs as a process of its own beside `wine`, which the time limit ends: the prefix's processes end
# with it. WINEPREFIX names the prefix, ~/.wine by default: two runs at once need a prefix each, or the first to
# end ends the other.)
wineserver -k 2>/dev/null
cp dw2.log $D/ 2>/dev/null
if [ "$GAME" = dw2.exe ] && ! grep -Fq "shared game: selected $REG (" "$D/dw2.log"; then
    echo "$T: shared game did not confirm release $REG" >&2
    exit 1
fi
echo "$T: $(wc -l < $D/digest.txt) ticks, $(ls $D/*.ppm 2>/dev/null | wc -l) frames; $(grep -c 'crash\|fatal' $D/dw2.log) crash lines"
