#!/bin/sh
# Build GNU as for target ee from the GirianSeed/ee-gcc src-2.9-ee-991111-01 tree.
# usage: build_gas.sh SRC_TREE OUT_DIR VARIANT   (VARIANT: plain | swapfix)
set -eu
SRC=$(cd "$1" && pwd); OUT=$2; VARIANT=$3
PATCHES=$(cd "$(dirname "$0")/patches" && pwd)
mkdir "$OUT"; OUT=$(cd "$OUT" && pwd)
cp -a "$SRC" "$OUT/src"; rm -rf "$OUT/src/.git"
find "$OUT/src" -name configure -o -name config.guess -o -name config.sub -o -name install-sh \
     -o -name move-if-change -o -name mkinstalldirs -o -name ylwrap -o -name missing | xargs chmod +x
cd "$OUT/src"
# Only bfd, opcodes, libiberty and gas are needed; drop the rest so top-level configure skips them.
for d in tcl tk itcl tix expect dejagnu gdb libgui sim gcc newlib libgloss libstdc++ libio ld binutils \
         bison byacc flex make diff patch texinfo readline mmalloc utils winsup gprof gperf bsp etc \
         examples intl libtermcap send-pr xiberty dosrel; do rm -rf "$d"; done
patch -p1 < "$PATCHES/01-host-obstack.patch"
case $VARIANT in
  plain) ;;
  swapfix) patch -p1 < "$PATCHES/11-gas-swap-sync-test.patch" ;;
  *) echo "unknown variant $VARIANT" >&2; exit 2 ;;
esac
HOSTCC="gcc -m32 -std=gnu89 -fcommon -w -O1 -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -fno-stack-protector -fno-pie"
mkdir "$OUT/obj" && cd "$OUT/obj"
CC="$HOSTCC" LDFLAGS="-static -no-pie" ../src/configure --host=i686-pc-linux-gnu --build=i686-pc-linux-gnu \
    --target=ee --without-sim --disable-sim --disable-nls > configure.log 2>&1
make -j2 LDFLAGS="-all-static -no-pie" all-gas > make.log 2>&1
file gas/as-new; sha256sum gas/as-new
