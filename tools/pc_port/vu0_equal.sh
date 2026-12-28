#!/bin/sh
# vu0_equal.sh [N] [ELF]: build and run port/tests/vu0_equal.c (every native EE/VU0 form, and the resident VU0
# program's routines in port/src/native_vu0.c, against the replay and the VU0 interpreter the port ran before native
# plan Step 7.2, kept in port/tests/ref/; bit for bit, N random cases each, default a million) on the Linux build
# guest, in a checkout (tools/pc_port/guest.sh). ELF: the release's executable, for its VU0 program (default
# inputs/extracted/SLUS_200.79).
set -e
O=${OUT:-/tmp}/vu0_equal
arch=-m32
# DW2_TEST_64=1 exercises the packed PC math. The reference global-force
# loop uses 32-bit pointer increments, so its static buffers must be low.
if [ "${DW2_TEST_64:-0}" = 1 ]; then
    arch="-m64 -no-pie"
    O=${O}_64
fi
gcc $arch -O2 -g -Wall -Wno-unused-function -Wno-unused-variable -Wno-unused-but-set-variable -Wno-misleading-indentation -msse2 -mfpmath=sse -DTI=V4SI \
    -Iport/tests/ref -Iport/include port/tests/vu0_equal.c port/src/native_vu0.c port/tests/ref/vu0_interp.c -o "$O" -lm
"$O" "${1:-1000000}" "${2:-inputs/extracted/SLUS_200.79}" $3
