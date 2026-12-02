#!/bin/sh
# vu0_equal.sh [N]: build and run port/tests/vu0_equal.c (each native EE/VU0 primitive against its replay, bit
# for bit, N random cases each; default a million) on the Linux build guest, in a checkout (tools/pc_port/guest.sh).
set -e
O=${OUT:-/tmp}/vu0_equal
gcc -m32 -O2 -g -Wall -Wno-unused-function -Wno-unused-variable -msse2 -mfpmath=sse -DTI=V4SI -Iport/include port/tests/vu0_equal.c -o "$O" -lm
"$O" "${1:-1000000}"
