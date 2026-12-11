#!/bin/sh
# libm_agree.sh PC_LINK_DIR [N|list]: the maths functions of the Linux and the Windows programs agree, bit for bit
# (lane native-libm; port/src/mathfix.c and newlib_libm.c). Run on the build guest in a checkout, after pc_link.py
# and port/host_windows/build.sh (or pc_win.py) have built PC_LINK_DIR.
#   1. The list: every name of glibc's libm that the release's game and port objects (objects.txt) use, and every
#      one the Windows objects leave to the C library (win_undef.txt). The port must define each: "list OK".
#      With N = list the script stops here (a release built for Linux only).
#   2. tools/pc_port/libm_agree.c linked with the Linux program's own port objects (PC_LINK_DIR/port/) by gcc -m32,
#      and with the Windows program's (PC_LINK_DIR/obj_win/port/) by i686-w64-mingw32-gcc, run natively and under
#      Wine (a Wine prefix of its own) with N inputs per function (default 4,194,304) and the edges, under the game
#      thread's MXCSR (0xffc0) and the C runtime's (0x1f80). The hash lines of the two programs must be identical:
#      "agree". The rest of each output counts the results that differ from the platform's C library and from
#      the program before the port owned the functions.
# Output in $OUT/libm_agree (OUT defaults to /tmp).
set -e
LINK=${1:?usage: libm_agree.sh PC_LINK_DIR [N]}
N=${2:-4194304}
O=${OUT:-/tmp}/libm_agree
mkdir -p "$O"
HERE=$(cd "$(dirname "$0")" && pwd)

# 1. the list
for l in /usr/lib32/libm.so.6 /lib32/libm.so.6; do
    [ -f "$l" ] && { nm -D --defined-only "$l" | awk '{print $3}' | sed 's/@.*//' | sort -u > "$O/libm.names"; break; }
done
nm --defined-only "$LINK"/port/*.o | awk 'NF == 3 && $2 ~ /[TW]/ {print $3}' | sort -u > "$O/port.names"
for o in $(cat "$LINK/objects.txt"); do nm -u "$o" | awk '{print $2}'; done | sort -u > "$O/undef.names"
comm -12 "$O/undef.names" "$O/libm.names" > "$O/used.names"
comm -23 "$O/used.names" "$O/port.names" > "$O/missing.names"
echo "maths names the program uses: $(tr '\n' ' ' < "$O/used.names")"
if [ -f "$LINK/win_undef.txt" ]; then
    sort -u "$LINK/win_undef.txt" | comm -12 - "$O/libm.names" > "$O/missing_win.names"
else
    : > "$O/missing_win.names"
fi
if [ -s "$O/missing.names" ] || [ -s "$O/missing_win.names" ]; then
    echo "list FAILED: from the C library on Linux: $(tr '\n' ' ' < "$O/missing.names"); on Windows: $(tr '\n' ' ' < "$O/missing_win.names")"
else
    echo "list OK: the port defines every one (Linux$([ -f "$LINK/win_undef.txt" ] && echo " and Windows"))"
fi
[ "$N" = list ] && exit 0

# 2. the two programs
gcc -m32 -O2 -msse2 -mfpmath=sse -no-pie -w "$HERE/libm_agree.c" "$LINK/port/mathfix.o" "$LINK/port/newlib_libm.o" \
    -o "$O/agree" -ldl
WP=$LINK/obj_win/port
[ -f "$WP/mathfix.o" ] || { echo "no $WP/mathfix.o (port/host_windows/build.sh or pc_win.py first)" >&2; exit 2; }
i686-w64-mingw32-gcc -O2 -msse2 -mfpmath=sse -w "$HERE/libm_agree.c" "$WP/mathfix.o" "$WP/newlib_libm.o" \
    -o "$O/agree.exe" -static
export WINEPREFIX="$O/wine" WINEDEBUG=-all
rc=0
for m in ffc0 1f80; do
    "$O/agree" "$N" $m > "$O/linux_$m.txt"
    wine "$O/agree.exe" "$N" $m 2>/dev/null | tr -d '\r' > "$O/windows_$m.txt"
    wineserver -w
    grep "hash\|sincosf" "$O/linux_$m.txt" > "$O/linux_$m.hash"
    grep "hash\|sincosf" "$O/windows_$m.txt" > "$O/windows_$m.hash"
    if [ "$(grep -c hash "$O/linux_$m.hash")" -gt 0 ] && cmp -s "$O/linux_$m.hash" "$O/windows_$m.hash"; then
        echo "MXCSR $m: agree ($(grep -c hash "$O/linux_$m.hash") functions, identical results on both)"
    else
        echo "MXCSR $m: DIFFER"; diff "$O/linux_$m.hash" "$O/windows_$m.hash" || true; rc=1
    fi
    echo "-- Linux (glibc):"; grep -v "^libm_agree" "$O/linux_$m.txt" | grep -v hash
    echo "-- Windows (MinGW/msvcrt under Wine):"; grep -v "^libm_agree" "$O/windows_$m.txt" | grep -v hash
done
wineserver -k 2>/dev/null || true
rm -rf "$O/wine"
exit $rc
