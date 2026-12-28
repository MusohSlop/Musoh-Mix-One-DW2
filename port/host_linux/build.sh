#!/bin/sh
# Build the Linux program of one release (build guest, gcc -m32; -m64 when pc_link.py built the 64-bit program, --m64):
#   sh port/host_linux/build.sh OUT_DIR PC_LINK_DIR [REGION]
# PC_LINK_DIR is a tools/pc_port/pc_link.py --out directory (its objects.txt, aliases.ld and pc.ld: the game and the
# port as linked for DIR/dw2). OUT_DIR gets dw2-REGION: the same program with the Linux host (host_linux.c) and the
# Vulkan renderer (port/host_windows/vk.c, built for Linux through linux_shim.h) linked in. SDL2 and the Vulkan
# library are loaded by name when it starts; nothing of them is needed to build but Vulkan's headers.
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
OUT=$1
LINK=$2
REGION=${3:-us}
[ -n "$OUT" ] && [ -n "$LINK" ] || { echo "usage: build.sh OUT_DIR PC_LINK_DIR [REGION]" >&2; exit 2; }
[ -f "$LINK/objects.txt" ] || { echo "no $LINK/objects.txt (run tools/pc_port/pc_link.py first)" >&2; exit 2; }
mkdir -p "$OUT/obj"
CC=gcc
# the target pc_link.py built (width.txt: 32, i386, the default; 64, x86-64: position-independent code, as the game's)
if [ "$(cat "$LINK/width.txt" 2>/dev/null)" = 64 ]; then
    M=-m64 PIC=-fpie EMU=elf_x86_64 LIBS="/lib/x86_64-linux-gnu/libc.so.6 /lib/x86_64-linux-gnu/libm.so.6 /usr/lib/x86_64-linux-gnu/libstdc++.so.6"
else
    M=-m32 PIC=-fno-pie EMU=elf_i386 LIBS="/lib32/libc.so.6 /lib32/libm.so.6 /usr/lib32/libstdc++.so.6"
fi
STDCXX=${LIBS##* }
# The host's own code uses the C library's allocator, never the game's (see the link below).
CFLAGS="$M -O2 -g -Wall -Wno-unused-function -Wno-unused-variable $PIC -fno-omit-frame-pointer -msse2 -mfpmath=sse
        -DDW2_HOST_LINUX -I$HERE -I$HERE/../include -I$OUT/obj
        -Dmalloc=__libc_malloc -Dcalloc=__libc_calloc -Drealloc=__libc_realloc -Dfree=__libc_free"
glslangValidator -V --quiet --vn render_vert_spv -o "$OUT/obj/render_vert.h" "$HERE/../host_windows/render.vert"
glslangValidator -V --quiet --vn aa_vert_spv -o "$OUT/obj/aa_vert.h" "$HERE/../host_windows/aa.vert"
glslangValidator -V --quiet --vn aa_frag_spv -o "$OUT/obj/aa_frag.h" "$HERE/../host_windows/aa.frag"
glslangValidator -V --quiet --vn render_frag_spv -o "$OUT/obj/render_frag.h" "$HERE/../host_windows/render.frag"
glslangValidator -V --quiet -DSKIN_TABLE --vn table_frag_spv -o "$OUT/obj/table_frag.h" "$HERE/../host_windows/render.frag"
glslangValidator -V --quiet --vn skin_vert_spv -o "$OUT/obj/skin_vert.h" "$HERE/../host_windows/skin.vert"
glslangValidator -V --quiet --vn pose_comp_spv -o "$OUT/obj/pose_comp.h" "$HERE/../host_windows/pose.comp"
glslangValidator -V --quiet -S comp -DVISIBILITY --vn visibility_spv -o "$OUT/obj/visibility.h" "$HERE/../host_windows/skin.vert"
$CC $CFLAGS -c "$HERE/../host_windows/vk.c" -o "$OUT/obj/vk.o"
$CC $CFLAGS -c "$HERE/host_linux.c" -o "$OUT/obj/host_linux.o"
# The host's two objects as one. (Until native plan Step 9.7 a script, host.ld, gathered their data into sections
# the link put outside the PS2 RAM window; there is no window and the heap is an arena of its own.)
ld -m $EMU -r "$OUT/obj/host_linux.o" "$OUT/obj/vk.o" -o "$OUT/obj/host.o"

# The game brings pieces of a C library of its own: an allocator that hands out the PS2's 27 MB
# (port/src/heap.c), its own rand and float functions. They are the game's alone. But a program's functions are
# normally also what the shared libraries it runs with get under those names, and then the graphics driver and SDL
# would allocate from the PS2's heap (seen: the software Vulkan driver's compiler crashing in operator new). So
# nothing is exported (no -rdynamic), and what the linker would still export because a library of the link refers
# to it is kept local (hide.map: every function here that libc, libm or libstdc++ also has, and the two operator
# deletes host_linux.c defines).
# the image's layout as pc_link.py linked it: relocatable (the default) or fixed (--no-pie: data at 0x00200000)
LAYOUT=$(cat "$LINK/link_flags.txt" 2>/dev/null || echo "-no-pie -Wl,-Ttext-segment=0x00200000")
LINK_ARGS="@$LINK/objects.txt $OUT/obj/host.o $LINK/aliases.ld -Wl,--as-needed $STDCXX -Wl,--no-as-needed -lm -ldl -lpthread
           -Wl,--no-warn-rwx-segments -Wl,-T,$LINK/pc.ld"
$CC $M $LAYOUT -o "$OUT/obj/probe" $LINK_ARGS
nm --defined-only "$OUT/obj/probe" | awk '$2 ~ /^[TtWw]$/ {print $3}' | sort -u > "$OUT/obj/exe_fn.txt"
for l in $LIBS; do
    nm -D --defined-only $l | awk '{print $NF}' | sed 's/@.*//'
done | sort -u > "$OUT/obj/lib_fn.txt"
{
    echo '{ local:'
    comm -12 "$OUT/obj/exe_fn.txt" "$OUT/obj/lib_fn.txt" | grep -vE '^(_start|_init|_fini|main|__libc_csu_.*)$' | sed 's/$/;/'
    echo '_ZdlPv; _ZdaPv; };'
} > "$OUT/obj/hide.map"
$CC $M $LAYOUT -o "$OUT/dw2-$REGION" $LINK_ARGS "-Wl,--version-script=$OUT/obj/hide.map"
rm -f "$OUT/obj/probe"
if nm -D --defined-only "$OUT/dw2-$REGION" | grep -qwE 'malloc|free|calloc|realloc|_ZdlPv'; then
    echo "error: the game's allocator is still exported from dw2-$REGION" >&2
    exit 1
fi
ls -l "$OUT/dw2-$REGION"
