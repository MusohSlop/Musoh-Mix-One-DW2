#!/bin/sh
# Linux build guest: sh tools/pc_port/crowd_run.sh DIR/dw2.exe (or DIR/dw2-us[.exe])
# US Free Mode with both visibility mods. CROWD_FPS=120 exercises interpolation
# without the virtual display's vsync clamp. Compare two output directories with
# shot_compare.py. CROWD_FPS=240 selects x64 battle sampling and logs the
# sample counts. Tick shots still capture the original game fields. Software
# Vulkan timings are not native GPU frame rates.
# CROWD_ROUTE=dense maximizes model submissions even behind terrain.
# CROWD_ROUTE=formation keeps the fighting in sight during a ride through the group.
# CROWD_ROUTE=bow dismounts in the crowd, locks on, fires once and switches views.
# On x64 set DW2_HEAPAT=1000000000 to reproduce the distant field allocation.
set -eu
exe=${1:?give the US executable}
test -f "$exe"
game=${exe##*/}
if [ "$game" = dw2.exe ]; then
    WIN_MODE=shared sh "$(dirname "$0")/region_run.sh" --windows-games "$(dirname "$exe")" us >/dev/null
fi
disc=$(realpath "${GF:-${OUT:-/tmp}/gf}/us/disc.bin")
test -f "$disc"
pad=$(dirname "$0")/pads/us_free.txt
grep -q ',5180:start' "$pad"
# Stop pressing Start when play begins. Turn into the soldiers on the right.
DW2_PAD=$(sed 's/,5180:start.*//' "$pad")
DW2_PAD="$DW2_PAD,5580:right,5700:right+square,5720:right,5760:right+square,5780:right,5800:up+right"
case "${CROWD_ROUTE:-standard}" in
    standard) DW2_PAD="$DW2_PAD,5900:up+right+square,5920:up+right" ;;
    dense|bow)
        DW2_PAD="$DW2_PAD,5900:up+right+square,5915:-,5923:rsleft,5977:-"
        if [ "$CROWD_ROUTE" = bow ]; then
            DW2_PAD="$DW2_PAD,6010:cross,6021:-,6130:r1,6300:r1+square,6335:r1,6410:-,6420:up,6500:-"
            DW2_PAD="$DW2_PAD,6510:r1,6690:-,6730:l1,6890:-,6900:r2,7060:-,7070:l2,7270:-,7290:r1,7710:-"
        fi ;;
    formation) DW2_PAD="$DW2_PAD,5840:-,5880:rsright,5912:-,5920:up,6070:-" ;;
    *) echo "Expected CROWD_ROUTE standard, dense, bow or formation" >&2; exit 2 ;;
esac
export DW2_PAD
# DW2_DIGEST selects the original 448 KiB packet layout. Crowds need the
# player's larger buffers, even when input and timing are deterministic.
unset DW2_DIGEST DW2_NOHOST DW2_SKIN
export DW2_FIXED_SEED=1 DW2_LOCKSTEP=1 DW2_NOMOVIE=1 DW2_RESOLUTION=1
export DW2_SHOTDIR=. DW2_SAVES=save DW2_GPUSTATS=1
export DW2_TICKSHOTS=1200,2600,4200,5000,5100,5200,5300,5400,5500,5550,5600,5650,5700,5750,5800
case "${CROWD_ROUTE:-standard}" in
    standard) DW2_TICKSHOTS="$DW2_TICKSHOTS,5850,5900,5950,6000" ;;
    dense) DW2_TICKSHOTS="$DW2_TICKSHOTS,5850,5900,5950,6000,6050,6100,6150,6200,6250,6300,6350,6400,6439" ;;
    bow) DW2_TICKSHOTS="$DW2_TICKSHOTS,5977,6100,6130,6150,6250,6390,6460,6600,6790,7010,7200,7450,7790" ;;
    formation) DW2_TICKSHOTS="$DW2_TICKSHOTS,5840,5880,5904,5920,5960,6000,6040,6080,6120,6160,6200,6240,6280,6320,6360,6400,6439" ;;
esac
export CROWD_LAST=${DW2_TICKSHOTS##*,}
run=$(mktemp -d "${OUT:-/tmp}/crowd.XXXXXXXX")
echo "Crowd run in $run"
cp "$exe" "$run/"
case "$game" in
    dw2.exe|dw2-us.exe)
        export WINEPREFIX=${WINEPREFIX:-$HOME/.wine-st5-us} WINEDEBUG=-all
        export DW2_GAMEFILES="Z:$disc" DW2_ASPECT=16:10 DW2_NOCRASHBOX=1
        set -- wine "./$game" ;;
    dw2-us)
        export DW2_GAMEFILES="$disc"
        set -- ./dw2-us ;;
    *) echo "Expected dw2.exe, dw2-us or dw2-us.exe" >&2; exit 2 ;;
esac
cd "$run"
mkdir save
case "${CROWD_FPS:-60}" in
    60) ;;
    120) printf 'fps=120\nvsync=0\nresolution=1\n' > dw2.ini ;;
    240) printf 'fps=240\nvsync=0\nresolution=1\n' > dw2.ini
         export DW2_SCENE_TRACE=1 ;;
    *) echo "Expected CROWD_FPS 60, 120 or 240" >&2; exit 2 ;;
esac
if [ "${CROWD_ROUTE:-standard}" = bow ]; then
    printf 'camera_stick=1\ncamera_speed_x=7\n' >> dw2.ini
elif [ "${CROWD_ROUTE:-standard}" != standard ]; then
    printf 'camera_stick=1\ncamera_speed_x=0\n' >> dw2.ini
fi
printf 'unit_percent=100\nfog_percent=0\n' > save/modifications.ini
xvfb-run -a -s '-screen 0 1280x800x24' timeout -s KILL "${CROWD_SECS:-1200}" sh -c '
    "$@" &
    pid=$!
    while kill -0 "$pid" 2>/dev/null; do
        if [ -s "frame-$CROWD_LAST.ppm" ]; then
            sleep 1
            kill -KILL "$pid" 2>/dev/null
            wait "$pid" 2>/dev/null
            exit 0
        fi
        sleep 1
    done
    exit 1
' sh "$@" > run.out 2>&1
for t in $(echo "$DW2_TICKSHOTS" | tr ',' ' '); do test -s "frame-$t.ppm"; done
if [ "$game" = dw2.exe ] && ! grep -Fq 'shared game: selected us (' dw2.log; then
    echo "Shared game did not confirm the US release" >&2
    exit 1
fi
if [ "${CROWD_FPS:-60}" = 240 ]; then
    # Calls to show are not display scanout. Include misses and discards
    # and fail a run which silently fell back to the original fields.
    grep 'native240: tick' dw2.log | tail -1
    if ! grep -Eq 'native240: tick [0-9]+ slots [45] drawn [1-5] actors [1-9]' dw2.log; then
        echo "No sampled battle draws were recorded" >&2
        exit 1
    fi
fi
grep -E 'timing: a picture:|pacing:|skin blocks reused' dw2.log | tail -12
if grep -E 'NOT DRAWN|more blocks|PAST ITS ROOM|not played within a second|crash|fatal' dw2.log; then exit 1; fi
