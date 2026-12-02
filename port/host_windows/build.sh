#!/bin/sh
# Build the Windows host (build guest, MinGW-w64 i686 cross compiler) and assemble the program folder:
#   sh port/host_windows/build.sh OUT_DIR PC_LINK_DIR [REGION]
# PC_LINK_DIR is a tools/pc_port/pc_link.py --out directory; its dw2win.elf is the game image of REGION (jp, us, eu,
# fr or de; us when not given), the release pc_link.py --region built. OUT_DIR gets
#   dw2.exe          the launcher (holds the PS2 address range, launcher.c)
#   dw2host.dll      the host: loader, Linux C library, signals, window, pad
#   dw2-REGION.elf   the game image of that release (run the script once per release into the same OUT_DIR)
#   dw2-launcher.exe the settings launcher (settings.c; "DW2 Launcher.exe" in a folder for use)
# The user adds gamefiles\<region>\ with their own disc image (see port/host_windows/README.md).
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
OUT=$1
LINK=$2
REGION=${3:-us}
[ -n "$OUT" ] && [ -n "$LINK" ] || { echo "usage: build.sh OUT_DIR PC_LINK_DIR [REGION]" >&2; exit 2; }
[ -f "$LINK/dw2win.elf" ] || { echo "no $LINK/dw2win.elf (run tools/pc_port/pc_link.py first)" >&2; exit 2; }
mkdir -p "$OUT"
CC=i686-w64-mingw32-gcc
CFLAGS="-O2 -g -Wall -Wno-unused-function -Wno-unused-variable -I$HERE -I$HERE/../include -fno-omit-frame-pointer
        -msse2 -mfpmath=sse -mincoming-stack-boundary=2 -D_WIN32_WINNT=0x0A00 -D__USE_MINGW_ANSI_STDIO=1"
# the GPU renderer's shaders (vk.c) as SPIR-V arrays, and the Vulkan headers apart from the guest's own C headers
mkdir -p "$OUT/vk"
ln -sfn /usr/include/vulkan "$OUT/vk/vulkan"
ln -sfn /usr/include/vk_video "$OUT/vk/vk_video"
glslangValidator -V --quiet --vn render_vert_spv -o "$OUT/vk/render_vert.h" "$HERE/render.vert"
glslangValidator -V --quiet --vn render_frag_spv -o "$OUT/vk/render_frag.h" "$HERE/render.frag"
# the DLL at a fixed high address, outside every PS2 range the host maps
$CC $CFLAGS -isystem "$OUT/vk" -shared -o "$OUT/dw2host.dll" "$HERE/host_main.c" "$HERE/signals.c" "$HERE/linux_abi.c" \
    "$HERE/video.c" "$HERE/input.c" "$HERE/audio.c" "$HERE/vk.c" \
    -Wl,--image-base,0x60000000 -Wl,--disable-dynamicbase -Wl,--out-implib,"$OUT/libdw2host.a" \
    -static-libgcc -static -lwinmm -lgdi32 -luser32 -lsetupapi
# the launcher: an ordinary Windows program at image base 0x00100000 whose 31 MB array covers the PS2 range
(cd "$HERE" && i686-w64-mingw32-windres launcher.rc -O coff -o "$OUT/launcher.res.o")
$CC -O2 -mwindows -o "$OUT/dw2.exe" "$HERE/launcher.c" "$OUT/launcher.res.o" -L"$OUT" -ldw2host \
    -Wl,--image-base,0x00100000 -Wl,--disable-dynamicbase -Wl,--large-address-aware -Wl,--stack=0x100000 \
    -Wl,--no-insert-timestamp -static-libgcc     # (no build time in the file: the same source, the same launcher)
# its image is unmapped at start (host_main.c): the C runtime's TLS callback must not run for later threads
python3 - "$OUT/dw2.exe" <<'EOF'
import struct, sys
p = sys.argv[1]
b = bytearray(open(p, 'rb').read())
opt = struct.unpack_from('<I', b, 0x3c)[0] + 24
assert struct.unpack_from('<H', b, opt)[0] == 0x10b        # PE32
tls = opt + 96 + 9 * 8                                       # data directory 9: TLS
struct.pack_into('<II', b, tls, 0, 0)
open(p, 'wb').write(bytes(b))
lo = struct.unpack_from('<I', b, opt + 28)[0]; size = struct.unpack_from('<I', b, opt + 56)[0]
print('  dw2.exe image %08x-%08x, TLS directory removed' % (lo, lo + size))
assert lo == 0x00100000 and lo + size >= 0x02000000
EOF
# the settings launcher (settings.c): an ordinary small Windows program beside the game
(cd "$HERE" && i686-w64-mingw32-windres settings.rc -O coff -o "$OUT/settings.res.o")
$CC -O2 -Wall -mwindows -I"$HERE" -I"$HERE/../include" -D_WIN32_WINNT=0x0A00 -D__USE_MINGW_ANSI_STDIO=1     -o "$OUT/dw2-launcher.exe" "$HERE/settings.c" "$OUT/settings.res.o" -lcomctl32 -lshell32 -lole32 -lgdi32 -luser32     -Wl,--no-insert-timestamp -static-libgcc -static
rm -f "$OUT/libdw2host.a" "$OUT/launcher.res.o" "$OUT/settings.res.o"
rm -rf "$OUT/vk"
cp "$LINK/dw2win.elf" "$OUT/dw2-$REGION.elf"
i686-w64-mingw32-objdump -p "$OUT/dw2host.dll" | grep 'DLL Name' | sed 's/^/  dw2host.dll needs /'
ls -l "$OUT"
