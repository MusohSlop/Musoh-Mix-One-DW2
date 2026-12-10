#!/bin/sh
# Build the Windows program of one release (build guest, MinGW-w64 i686, or x86-64 when pc_link.py built the 64-bit
# program, --m64; native plan Step 14.4):
#   sh port/host_windows/build.sh OUT_DIR PC_LINK_DIR [REGION]
# PC_LINK_DIR is a tools/pc_port/pc_link.py --out directory of REGION (jp, us, eu, fr or de; us when not given).
# The game's units and port/src are compiled once more by MinGW from its win_plan.json (tools/pc_port/pc_win.py, run
# here when its objects are missing or older than the plan) and linked with the host (this folder) into one
# ordinary Windows executable. OUT_DIR gets
#   dw2-REGION.exe   the game of that release (run the script once per release into the same OUT_DIR)
#   dw2.exe          what the user starts: it starts the first dw2-*.exe there, which runs the release of the disc
#   dw2-launcher.exe the settings launcher (settings.c; "DW2 Launcher.exe" in a folder for use)
# The user adds "game files" with their own disc image (see port/host_windows/README.md).
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
OUT=$1
LINK=$2
REGION=${3:-us}
[ -n "$OUT" ] && [ -n "$LINK" ] || { echo "usage: build.sh OUT_DIR PC_LINK_DIR [REGION]" >&2; exit 2; }
[ -f "$LINK/win_plan.json" ] || { echo "no $LINK/win_plan.json (run tools/pc_port/pc_link.py first)" >&2; exit 2; }
if [ ! -f "$LINK/objects_win.txt" ] || [ "$LINK/win_plan.json" -nt "$LINK/objects_win.txt" ]; then
    python3 "$HERE/../../tools/pc_port/pc_win.py" "$LINK" --jobs "${JOBS:-6}" $PC_WIN_FLAGS || exit 1
fi
O=$OUT/obj-$REGION                       # (a folder each: releases may be built side by side into one OUT_DIR)
mkdir -p "$O"
# the target pc_link.py built (its width.txt): i686 (the default) or x86-64 (no -mincoming-stack-boundary: Windows
# keeps a 64-bit stack 16-byte aligned; no --large-address-aware: every x86-64 image is)
if [ "$(cat "$LINK/width.txt" 2>/dev/null)" = 64 ]; then
    T=x86_64-w64-mingw32 STACK= BIG= BASE=0x140000000 U= ARCH=amd64
else
    T=i686-w64-mingw32 STACK=-mincoming-stack-boundary=2 BIG=-Wl,--large-address-aware BASE=0x60000000 U=_ ARCH=x86
fi
# The manifests of dw2.exe and the launcher name the program's processor (x86 in the files): a 64-bit program that
# asks for the x86 Common Controls cannot start (0xc000007b). Their copies in $O name the target's, and the
# resources are compiled from there.
for f in launcher settings; do
    cp "$HERE/$f.rc" "$O/$f.rc"
    sed "s/processorArchitecture=\"x86\"/processorArchitecture=\"$ARCH\"/g" "$HERE/$f.manifest" > "$O/$f.manifest"
done
CC=$T-gcc
CFLAGS="-O2 -g -Wall -Wno-unused-function -Wno-unused-variable -Wno-prio-ctor-dtor -I$HERE -I$HERE/../include -fno-omit-frame-pointer
        -msse2 -mfpmath=sse $STACK -D_WIN32_WINNT=0x0A00 -D__USE_MINGW_ANSI_STDIO=1 -DDW2_HOST_WINDOWS"
# the GPU renderer's shaders (vk.c) as SPIR-V arrays, and the Vulkan headers apart from the guest's own C headers
mkdir -p "$O/vk"
ln -sfn /usr/include/vulkan "$O/vk/vulkan"
ln -sfn /usr/include/vk_video "$O/vk/vk_video"
glslangValidator -V --quiet --vn render_vert_spv -o "$O/vk/render_vert.h" "$HERE/render.vert"
glslangValidator -V --quiet --vn render_frag_spv -o "$O/vk/render_frag.h" "$HERE/render.frag"
glslangValidator -V --quiet --vn skin_vert_spv -o "$O/vk/skin_vert.h" "$HERE/skin.vert"
HOST=""
for f in host_main posix video input audio vk; do
    $CC $CFLAGS -isystem "$O/vk" -c "$HERE/$f.c" -o "$O/$f.o"
    HOST="$HOST $O/$f.o"
done
(cd "$O" && $T-windres launcher.rc -O coff -o "$O/launcher.res.o")

# The C library's names the game and the port use (pc_win.py: win_undef.txt; they are compiled without MinGW's
# leading underscore): MinGW's own under its name (memcpy is MinGW's _memcpy), the formatted output MinGW's C99
# one (glibc's formatting: __mingw_snprintf), and none for what the host defines itself (posix.c) or what the
# compiler names in MinGW's own way already (___chkstk_ms).
MLIB=/usr/$T/lib
{
    $T-nm --defined-only $HOST
    $T-nm --defined-only $MLIB/crt2.o $MLIB/libmingw32.a $MLIB/libmingwex.a $MLIB/libmsvcrt.a \
        $MLIB/libkernel32.a "$($CC -print-libgcc-file-name)" 2>/dev/null
} | awk 'NF == 3 {print $3}' | sort -u > "$O/defined_names.txt"
{
    cat "$LINK/win_link.ld"
    echo "/* the C library's names (build.sh) */"
    sort -u "$LINK/win_undef.txt" | comm -23 - "$O/defined_names.txt" | while read -r n; do
        case "$n" in
            printf|fprintf|sprintf|snprintf|vprintf|vfprintf|vsprintf|vsnprintf)
                echo "PROVIDE ($n = ${U}__mingw_$n); EXTERN (${U}__mingw_$n);" ;;
            *)  [ -z "$U" ] || echo "PROVIDE ($n = _$n); EXTERN (_$n);" ;;   # (x86-64: no leading underscore: MinGW's own name)
        esac
    done
} > "$O/link.ld"

# One program: the game's and the port's objects in the Linux program's order, then the host's. Relocatable,
# randomised by Windows (--dynamicbase); its preferred place is high, where the game's numbers do not fall (the tick
# digest's canonical words, port/src/heap.c). Its symbol table stays in the file (the crash log's names).
$CC -mwindows -o "$OUT/dw2-$REGION.exe" @"$LINK/objects_win.txt" $HOST "$O/launcher.res.o" \
    -Wl,-T,"$O/link.ld" -Wl,--image-base,$BASE -Wl,--dynamicbase -Wl,--nxcompat $BIG \
    -Wl,--no-insert-timestamp -static -static-libgcc -lwinmm -lgdi32 -luser32 -lsetupapi 2> "$O/link.log" || {
    grep -v "^\s*$" "$O/link.log" | head -60 >&2; exit 1; }
grep -i "warning" "$O/link.log" | head -5 || true

# dw2.exe, which starts the release's program, and the settings launcher (settings.c); made apart and moved into
# place (another release's build may be writing them at the same time)
$CC -O2 -Wall -mwindows -o "$O/dw2.exe" "$HERE/launcher.c" "$O/launcher.res.o" -Wl,--dynamicbase -Wl,--nxcompat \
    -Wl,--no-insert-timestamp -static-libgcc
(cd "$O" && $T-windres settings.rc -O coff -o "$O/settings.res.o")
$CC -O2 -Wall -mwindows -I"$HERE" -I"$HERE/../include" -D_WIN32_WINNT=0x0A00 -D__USE_MINGW_ANSI_STDIO=1 \
    -o "$O/dw2-launcher.exe" "$HERE/settings.c" "$O/settings.res.o" -lcomctl32 -lshell32 -lole32 -lgdi32 -luser32 \
    -Wl,--dynamicbase -Wl,--nxcompat -Wl,--no-insert-timestamp -static-libgcc -static
mv -f "$O/dw2.exe" "$O/dw2-launcher.exe" "$OUT/"
rm -rf "$O/vk"
$T-objdump -p "$OUT/dw2-$REGION.exe" | grep 'DLL Name' | sed "s/^/  dw2-$REGION.exe needs /"
ls -l "$OUT"
