#!/bin/sh
# No disc or window required. Run from the checkout root in the build guest.
set -eu
out=${1:?usage: sh tools/pc_port/check_native_scene.sh output-directory}
mkdir -p "$out"
gcc -m64 -O2 -fno-strict-aliasing -ffp-contract=off -ffunction-sections -fdata-sections \
    -Iinclude -Iport/include -DDW2_PLATFORM=1 -DDW2_REGION=1 ${CFLAGS:-} \
    port/tests/native_scene.c port/src/native_scene.c port/src/native_vu0.c \
    -Wl,--gc-sections -lm -o "$out/native_scene"
"$out/native_scene"
for test in pose_history stage_snapshots; do
    gcc -m64 -O2 -fno-strict-aliasing -ffp-contract=off -ffunction-sections -fdata-sections \
        -Iinclude -Iport/include -DDW2_PLATFORM=1 -DDW2_REGION=1 ${CFLAGS:-} \
        "port/tests/$test.c" -Wl,--gc-sections -lm -o "$out/$test"
    "$out/$test"
done
gcc -m64 -O2 -fno-strict-aliasing -ffp-contract=off -Iinclude -Iport/include \
    -DDW2_PLATFORM=1 -DDW2_REGION=1 ${CFLAGS:-} port/tests/field_lock.c \
    port/src/field_slots.c src/game_c/022_object/BowLockOn.c -lm -o "$out/field_lock"
"$out/field_lock"
