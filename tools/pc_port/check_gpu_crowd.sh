#!/bin/sh
# Standalone x64 Vulkan regression test on the Linux build guest.
# Run from the checkout with a scratch output directory. Uses no game data.
set -eu
out=${1:?usage: sh tools/pc_port/check_gpu_crowd.sh output-directory}
mkdir -p "$out"
host=port/host_windows
shader() {
    name=$1
    shift
    glslangValidator -V --quiet "$@" -o "$out/$name.spv"
    spirv-val --target-env vulkan1.3 "$out/$name.spv"
    glslangValidator -V --quiet "$@" --vn "${name}_spv" -o "$out/$name.h"
}
shader render_vert "$host/render.vert"
shader aa_vert "$host/aa.vert"
shader aa_frag "$host/aa.frag"
shader render_frag "$host/render.frag"
shader table_frag -DSKIN_TABLE "$host/render.frag"
shader skin_vert "$host/skin.vert"
shader visibility -S comp -DVISIBILITY "$host/skin.vert"
shader pose_comp "$host/pose.comp"

if [ "${DW2_WINDOWS_AA_TEST:-0}" = 1 ]; then
    # MinGW needs the Vulkan headers without the guest's C runtime headers.
    mkdir -p "$out/win"
    ln -sfn /usr/include/vulkan "$out/win/vulkan"
    ln -sfn /usr/include/vk_video "$out/win/vk_video"
    x86_64-w64-mingw32-gcc -O2 -Wall -D_WIN32_WINNT=0x0A00 -DDW2_HOST_WINDOWS \
        -D__USE_MINGW_ANSI_STDIO=1 -Iport/include -I"$out" -isystem "$out/win" \
        port/tests/aa_windows.c -o "$out/aa-test.exe" -Wl,--no-insert-timestamp -static -lgdi32 -luser32
fi

gcc -m64 -O2 -ffunction-sections -fdata-sections -DDW2_PLATFORM=1 -DDW2_REGION=1 \
    -Iport/include -Iinclude -c port/tests/stage_compute.c -o "$out/stage_compute.o"
gcc -m64 -O2 -DDW2_HOST_LINUX -DDW2_TEST_CELLS -Iport/host_linux -Iport/include -I"$out" \
    port/tests/skin_reuse.c "$out/stage_compute.o" -Wl,--gc-sections \
    -l:libSDL2-2.0.so.0 -lpthread -lm -ldl -o "$out/crowd_gpu"
unset DW2_GPUPOSE DW2_GPUWRAP DW2_GPUCULL DW2_GPUSTAGE DW2_GPUCELLS DW2_SKINTABLE
xvfb-run -a "$out/crowd_gpu" > "$out/test.log"
cat "$out/test.log"
grep -q 'projected stage vertices' "$out/test.log"
grep -q 'indirect visibility matched' "$out/test.log"
grep -q 'solid draws matched with aa 3' "$out/test.log"
grep -q 'AA coverage, uploads, resolution and mode changes passed' "$out/test.log"
