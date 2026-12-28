#!/bin/sh
# Synthetic motion and stage checks for the x64 port. Run from the repository root.
set -eu
out=${1:?usage: sh tools/pc_port/check_crowd_motion.sh output-directory}
mkdir -p "$out"
flags="-m64 -O2 -fno-strict-aliasing -ffp-contract=off -Iinclude -Iport/include -DDW2_PLATFORM=1 -DDW2_REGION=1 ${CFLAGS:-}"
gcc $flags -DDW2_TEST_LINEAR_FIELD -Dmark_field2=linear_field -c src/game_c/037_stageclp/mark_field2.c -o "$out/field.o"
gcc $flags -DDW2_TEST_LINEAR_MOTION -Drun_frame_motion=linear_motion -c src/game_c/010_motion/run_frame_motion.c -o "$out/motion.o"
gcc $flags -DDW2_TEST_LINEAR_FIELD -DSearchPoly=linear_polygon -c src/game_c/036_collisionf/SearchPoly.c -o "$out/poly.o"
gcc $flags -ffunction-sections -fdata-sections -Wl,--gc-sections port/tests/crowd_motion.c \
    port/src/native_vu0.c port/src/vu0lib.c "$out/field.o" "$out/motion.o" "$out/poly.o" -lm -o "$out/crowd_motion"
"$out/crowd_motion"
gcc $flags -DDW2_TEST_LINEAR_LW -Dget_lw=linear_lw -c src/game_c/009_gsfunc/get_lw.c -o "$out/lw.o"
gcc $flags port/tests/world_matrix.c "$out/lw.o" -o "$out/world_matrix"
"$out/world_matrix"
