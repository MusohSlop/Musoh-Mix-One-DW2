#!/bin/sh
# Link the Windows host and settings launcher on the build guest.
#   sh port/host_windows/build.sh OUT LINK [REGION|unified] [HOST_WORK]
# For one x64 game, build_unified.sh prepares LINK and calls this script
# with "unified". Reuse that link for host-only edits. The only outputs
# needed in the installed game are dw2.exe and dw2-launcher.exe.
#
# For a single release, LINK is pc_link.py's output for jp, us (default),
# eu, fr or de. This mode runs pc_win.py if needed and writes dw2-REGION.exe,
# a dw2.exe bootstrapper and dw2-launcher.exe. Keep them in a separate OUT.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
OUT=$1
LINK=$2
REGION=${3:-us}
if [ "$#" -lt 2 ] || [ "$#" -gt 4 ] || [ -z "$OUT" ] || [ -z "$LINK" ]; then
    echo "usage: build.sh OUT LINK [REGION|unified] [HOST_WORK]" >&2
    exit 2
fi
case "$REGION" in
    jp|us|eu|fr|de|unified) ;;
    *) echo "Unknown release: $REGION" >&2; exit 2 ;;
esac
SHARED=
if [ "$REGION" = unified ]; then
    [ -f "$LINK/unified.json" ] && [ "$(cat "$LINK/width.txt")" = 64 ] || {
        echo "run tools/pc_port/pc_unified.py for the shared x64 link first" >&2; exit 2; }
    SHARED=-DDW2_UNIFIED
    GAME=dw2.exe
else
    GAME=dw2-$REGION.exe
    [ -f "$LINK/win_plan.json" ] || { echo "no $LINK/win_plan.json (run tools/pc_port/pc_link.py first)" >&2; exit 2; }
    if [ ! -f "$LINK/objects_win.txt" ] || [ "$LINK/win_plan.json" -nt "$LINK/objects_win.txt" ]; then
        python3 "$HERE/../../tools/pc_port/pc_win.py" "$LINK" --jobs "${JOBS:-6}" $PC_WIN_FLAGS || exit 1
    fi
fi
O=${4:-$OUT/obj-$REGION}                 # keep debug objects outside a shared release folder
mkdir -p "$OUT" "$O"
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
# The programs' icon (resource 1, also the windows' icon: video.c, settings.c) is the game's artwork, so it stays
# outside the repository: DW2_ICON names it, by default ~/dw2-art/dw2.ico on the build guest. Without one the
# programs have Windows' default icon.
ICON=${DW2_ICON:-$HOME/dw2-art/dw2.ico}
if [ -f "$ICON" ]; then
    cp "$ICON" "$O/dw2.ico"
    for f in launcher settings; do printf '\n1 ICON "dw2.ico"\n' >> "$O/$f.rc"; done
else
    echo "no icon at $ICON: the programs keep Windows' default icon" >&2
fi
CC=$T-gcc
CFLAGS="$SHARED -O2 -g -Wall -Wno-unused-function -Wno-unused-variable -Wno-prio-ctor-dtor -I$HERE -I$HERE/../include -fno-omit-frame-pointer
        -msse2 -mfpmath=sse $STACK -D_WIN32_WINNT=0x0A00 -D__USE_MINGW_ANSI_STDIO=1 -DDW2_HOST_WINDOWS"
# the GPU renderer's shaders (vk.c) as SPIR-V arrays, and the Vulkan headers apart from the guest's own C headers
mkdir -p "$O/vk"
ln -sfn /usr/include/vulkan "$O/vk/vulkan"
ln -sfn /usr/include/vk_video "$O/vk/vk_video"
glslangValidator -V --quiet --vn render_vert_spv -o "$O/vk/render_vert.h" "$HERE/render.vert"
glslangValidator -V --quiet --vn aa_vert_spv -o "$O/vk/aa_vert.h" "$HERE/aa.vert"
glslangValidator -V --quiet --vn aa_frag_spv -o "$O/vk/aa_frag.h" "$HERE/aa.frag"
glslangValidator -V --quiet --vn render_frag_spv -o "$O/vk/render_frag.h" "$HERE/render.frag"
glslangValidator -V --quiet -DSKIN_TABLE --vn table_frag_spv -o "$O/vk/table_frag.h" "$HERE/render.frag"
glslangValidator -V --quiet --vn skin_vert_spv -o "$O/vk/skin_vert.h" "$HERE/skin.vert"
glslangValidator -V --quiet --vn pose_comp_spv -o "$O/vk/pose_comp.h" "$HERE/pose.comp"
glslangValidator -V --quiet -S comp -DVISIBILITY --vn visibility_spv -o "$O/vk/visibility.h" "$HERE/skin.vert"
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
$CC -mwindows -o "$O/$GAME" @"$LINK/objects_win.txt" $HOST "$O/launcher.res.o" \
    -Wl,-T,"$O/link.ld" -Wl,--image-base,$BASE -Wl,--dynamicbase -Wl,--nxcompat $BIG \
    -Wl,--no-insert-timestamp -static -static-libgcc -lwinmm -lgdi32 -luser32 -lsetupapi 2> "$O/link.log" || {
    grep -v "^\s*$" "$O/link.log" | head -60 >&2; exit 1; }
grep -i "warning" "$O/link.log" | head -5 || true

# Keep full debugging information in the build tree. The installed game
# keeps the COFF symbol table for readable crash reports.
if [ -n "$SHARED" ]; then
    $T-objcopy --strip-debug "$O/$GAME" "$OUT/$GAME"
else
    mv -f "$O/$GAME" "$OUT/"
    $CC -O2 -Wall -mwindows -o "$O/dw2.exe" "$HERE/launcher.c" "$O/launcher.res.o" -Wl,--dynamicbase -Wl,--nxcompat \
        -Wl,--no-insert-timestamp -static-libgcc
    mv -f "$O/dw2.exe" "$OUT/"
fi
(cd "$O" && $T-windres settings.rc -O coff -o "$O/settings.res.o")
$CC $SHARED -O2 -Wall -mwindows -I"$HERE" -I"$HERE/../include" -D_WIN32_WINNT=0x0A00 -D__USE_MINGW_ANSI_STDIO=1 \
    -o "$O/dw2-launcher.exe" "$HERE/settings.c" "$O/settings.res.o" -lcomctl32 -lshell32 -lole32 -lgdi32 -luser32 \
    -Wl,--dynamicbase -Wl,--nxcompat -Wl,--no-insert-timestamp -static-libgcc -static
mv -f "$O/dw2-launcher.exe" "$OUT/"
rm -rf "$O/vk"
$T-objdump -p "$OUT/$GAME" | grep 'DLL Name' | sed "s/^/  $GAME needs /"
ls -l "$OUT"
