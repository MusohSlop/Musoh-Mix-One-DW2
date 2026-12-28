#!/bin/sh
# region_run.sh TAG REGION PAD SECONDS ["ENV..."]: one headless run of the Linux program of one release with a
# scripted pad, frames taken by tick (DW2_TICKSHOTS), for the five-release tests
# (docs/pc_port/native/lanes/native-tests.md). Run on the Linux build guest in a checkout (tools/pc_port/guest.sh)
# after port/host_linux/build.sh has written $LIN/dw2-REGION. PAD is a file of tools/pc_port/pads/ (or a path).
#
# The disc: $GF/REGION/disc.bin (GF defaults to $OUT/gf; the US one to ~/gamefiles/us/disc.bin when GF has none),
# named to the program by DW2_GAMEFILES. Switches: LOCK=1 (default) runs in lockstep with the fixed seed and writes
# the tick digest; LOCK=0 runs on real time (the pad's clock is then every vertical blank). MOVIES=1 plays the
# movies (default off: DW2_NOMOVIE=1). TICKS names the ticks to save (a file of comma-separated ticks, default
# pads/ticks.txt; an empty file saves none). STOP=N ends a lockstep run once its digest has N ticks.
#
# WIN=DIR runs the Windows game under Wine. WIN_MODE=shared selects dw2.exe, split selects dw2-REGION.exe.
# The default, auto, prefers a verified shared game. Its pointers are hashed as the Linux program
# $LIN/dw2-REGION has them (DW2_DIGESTMAP, so its digest compares with
# the Linux baselines), the Linux program's picture shape under xvfb (DW2_ASPECT=16:10), a Wine prefix per release
# (WINEPREFIX, default ~/.wine-st5-REGION) so that runs side by side do not end each other. DW2_FPESITES does
# nothing there.
#
# Writes $AB/TAG (AB defaults to $OUT/ab): frame-N.ppm (N the tick), digest.txt, dw2.log, run.out, and prints one
# line: ticks, frames, crash lines, the last "native stage" line. Each run has a program folder of its own (the
# program writes dw2.log and its save folder beside itself), so runs can go side by side. A real-time run goes
# under the guest's lock (flock /tmp/dw2-vm.lock); a lockstep run repeats tick for tick however busy the guest is
# and does not need it.

# Also used by win_ab, crowd_run and the image audit. A split build includes
# a small dw2.exe bootstrapper. Only the shared game defines dw2_select_region
# (region_start.c), and build.sh retains its COFF symbols after stripping debug.
windows_games() {
    dir=$1; shift
    mode=${WIN_MODE:-auto}
    case "$mode" in
        auto|shared|split) ;;
        *) echo "WIN_MODE must be auto, shared or split" >&2; return 2 ;;
    esac
    if [ "$mode" != split ] && [ -f "$dir/dw2.exe" ] &&
       nm -g --defined-only "$dir/dw2.exe" 2>/dev/null | grep -Eq ' T dw2_select_region$'; then
        echo dw2.exe
        return 0
    fi
    if [ "$mode" = shared ]; then
        echo "No shared game with dw2_select_region at $dir/dw2.exe" >&2
        return 2
    fi
    for region do
        game=dw2-$region.exe
        [ -f "$dir/$game" ] || { echo "No $dir/$game or selected shared game" >&2; return 2; }
        echo "$game"
    done
}
if [ "$1" = --windows-games ]; then
    [ "$#" -ge 3 ] || { echo "usage: region_run.sh --windows-games DIR REGION..." >&2; exit 2; }
    shift
    windows_games "$@"
    exit $?
fi

T=$1; R=$2; P=$3; SECS=$4; ENVS=$5
[ -n "$SECS" ] || { echo "usage: region_run.sh TAG REGION PAD SECONDS [\"ENV...\"]"; exit 2; }
TREE=$(pwd)
LIN=${LIN:-${OUT:+$OUT/lin}}; LIN=${LIN:-/tmp/lin}
AB=${AB:-${OUT:+$OUT/ab}}; AB=${AB:-/tmp/ab}
GF=${GF:-${OUT:+$OUT/gf}}; GF=${GF:-/tmp/gf}
LOCK=${LOCK:-1}
case "$P" in */*) ;; ?*) P=$TREE/tools/pc_port/pads/$P ;; esac
TICKS=${TICKS:-$TREE/tools/pc_port/pads/ticks.txt}
DISC=$GF/$R/disc.bin
[ -f "$DISC" ] || [ "$R" != us ] || DISC=$HOME/gamefiles/us/disc.bin
[ -f "$DISC" ] || { echo "$T: no disc $DISC"; exit 2; }
[ -x "$LIN/dw2-$R" ] || { echo "$T: no program $LIN/dw2-$R"; exit 2; }
if [ -n "$WIN" ]; then
    WIN=$(cd "$WIN" && pwd) || exit 2
    GAME=$(windows_games "$WIN" "$R") || exit 2
fi
D=$AB/$T
rm -rf "$D"; mkdir -p "$D"
set --
[ "$LOCK" = 1 ] && set -- DW2_FIXED_SEED=1 DW2_LOCKSTEP=1 DW2_DIGEST=$D/digest.txt
[ "${MOVIES:-0}" = 1 ] || set -- "$@" DW2_NOMOVIE=1
[ -n "$P" ] && set -- "$@" DW2_PAD="$(cat "$P")"
# a folder of its own for this run (the program writes dw2.log and its save folder beside itself), so that runs
# side by side do not share them
RUNDIR=$D/prog
mkdir -p "$RUNDIR" && cd "$RUNDIR" || exit 2
if [ -n "$WIN" ]; then
    cp "$WIN/$GAME" . && nm -p "$LIN/dw2-$R" > "$D/linux.syms" || exit 2
    export WINEPREFIX=${WINEPREFIX:-$HOME/.wine-st5-$R} WINEDEBUG=-all
    env DW2_NOCRASHBOX=1 DW2_ASPECT=16:10 DW2_DIGESTMAP=$D/linux.syms DW2_RESOLUTION=1 DW2_GAMEFILES="$DISC" \
        DW2_SHOTDIR=$D DW2_TICKSHOTS="$(cat "$TICKS")" "$@" $ENVS \
        xvfb-run -a -s '-screen 0 1280x800x24' timeout -s KILL $SECS sh -c 'wine "$1"; wineserver -w' sh "./$GAME" \
        > $D/run.out 2>&1 &
else
    cp "$LIN/dw2-$R" . || exit 2
    env DW2_RESOLUTION=1 DW2_GAMEFILES="$DISC" DW2_SHOTDIR=$D DW2_TICKSHOTS="$(cat "$TICKS")" "$@" $ENVS \
        xvfb-run -a -s '-screen 0 1280x800x24' timeout -s KILL $SECS ./dw2-$R > $D/run.out 2>&1 &
fi
PID=$!
# STOP=N (lockstep): end the run once the digest has N ticks, rather than at the time limit
while [ -n "$STOP" ] && kill -0 $PID 2>/dev/null; do
    if [ "$(cat $D/digest.txt 2>/dev/null | wc -l)" -ge "$STOP" ]; then
        for t in $(pgrep -P $PID -x timeout); do pkill -KILL -P $t; done; break   # (this run's program only)
    fi
    sleep 5
done
wait $PID
[ -n "$WIN" ] && wineserver -k 2>/dev/null
cp dw2.log crash* digest-*.bin digest-*.canon $D/ 2>/dev/null
cd $D && rm -rf "$RUNDIR"
if [ -n "$WIN" ] && [ "$GAME" = dw2.exe ] && ! grep -Fq "shared game: selected $R (" "$D/dw2.log"; then
    echo "$T: shared game did not confirm release $R" >&2
    exit 1
fi
echo "$T: $(cat $D/digest.txt 2>/dev/null | wc -l) ticks, $(ls $D/frame-*.ppm 2>/dev/null | wc -l) frames, $(grep -c 'crash\|fatal' $D/dw2.log 2>/dev/null) crash lines; $(grep 'native stage' $D/dw2.log 2>/dev/null | tail -1 | cut -c1-120)"
