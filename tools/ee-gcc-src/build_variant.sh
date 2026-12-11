#!/bin/sh
# Build one EE cc1 (and optionally cc1plus) variant from the GirianSeed/ee-gcc src-2.9-ee-990721 tree.
# Relative source paths keep build paths out of the stripped executables; only the 20-byte
# .note.gnu.build-id still depends on OUT_DIR (the pinned ones were built with OUT_DIR
# /home/user/dw2/toolchain-src/final2/<variant>). Compare other builds after
# objcopy --remove-section=.note.gnu.build-id.
# usage: build_variant.sh SRC_TREE OUT_DIR VARIANT [TARGETS]   (VARIANT: plain | divs | shortloop | shortloop-recount | olddor | divs-olddor | divs-1104 | divs-1104-easm | divs-1104-easmdel | divs-1104-eglue | divs-1104-eglue-easm | divs-1104-edetach | divs-1104-edetach-easm | divs-1104-edetach-easmdel)
#   TARGETS   space-separated frontends to build (default "cc1"; "cc1 cc1plus" adds the C++ frontend)
#   SRC_TREE  pristine checkout of tag src-2.9-ee-990721 (commit 0c1831e73679ff6f19bcd5e20d0cc320137f8579)
#   OUT_DIR   scratch build directory (created; must not exist)
# Patches are taken from ./patches next to this script.
set -eu
SRC=$(cd "$1" && pwd); OUT=$2; VARIANT=$3; TARGETS=${4:-cc1}
PATCHES=$(cd "$(dirname "$0")/patches" && pwd)
mkdir "$OUT"; OUT=$(cd "$OUT" && pwd)
cp -a "$SRC" "$OUT/src"; rm -rf "$OUT/src/.git"
find "$OUT/src" -name configure -o -name config.guess -o -name config.sub -o -name install-sh \
     -o -name move-if-change -o -name mkinstalldirs | xargs chmod +x
cd "$OUT/src"
patch -p1 < "$PATCHES/01-host-obstack.patch"
# cc1plus only (cp/rtti.c): give build_x_typeid's uninitialized "nonnull" the nonzero value the original build read.
patch -p1 < "$PATCHES/04-host-typeid-nonnull.patch"
case $VARIANT in
  plain) ;;
  divs) patch -p1 < "$PATCHES/02-divs-nopnop.patch" ;;
  shortloop|shortloop-recount)
    patch -p1 < "$PATCHES/02-divs-nopnop.patch"
    patch -p1 < "$PATCHES/03-shortloop-early.patch"
    if [ "$VARIANT" = shortloop-recount ]; then
      patch -p1 < "$PATCHES/05-shortloop-recount.patch"
    fi ;;
  # Plain 990721 with the older delete_output_reload rules: 07 at the inheritance site (newlib build),
  # 08 for combined input-output reloads and the inoperative half combine_reloads leaves,
  # 11 for an equivalent register the insn's own output lands in (emit the input reload),
  # 12 for the same case through reg_last_reload_reg (no inheritance, fresh reload not recorded),
  # 13 except that a constant input's fresh reload is still recorded,
  # 14 as 11 for an equivalent register that is neither live before the insn nor a spill register.
  olddor) patch -p1 < "$PATCHES/07-reload-olddor.patch"
    patch -p1 < "$PATCHES/08-reload-inout.patch"
    patch -p1 < "$PATCHES/11-reload-equiv-output.patch"
    patch -p1 < "$PATCHES/12-reload-output-inherit.patch"
    patch -p1 < "$PATCHES/13-reload-output-inherit-const.patch"
    patch -p1 < "$PATCHES/14-reload-equiv-dead.patch" ;;
  # As olddor, plus the div.s/sqrt.s/rsqrt.s "nop; nop" prefix of divs.
  divs-olddor) patch -p1 < "$PATCHES/02-divs-nopnop.patch"
    patch -p1 < "$PATCHES/07-reload-olddor.patch"
    patch -p1 < "$PATCHES/08-reload-inout.patch"
    patch -p1 < "$PATCHES/11-reload-equiv-output.patch"
    patch -p1 < "$PATCHES/12-reload-output-inherit.patch"
    patch -p1 < "$PATCHES/13-reload-output-inherit-const.patch"
    patch -p1 < "$PATCHES/14-reload-equiv-dead.patch" ;;
  # 02 plus the historical 4 November 1999 reload fix (15); none of the reconstructed rules 07 to 14.
  divs-1104) patch -p1 < "$PATCHES/02-divs-nopnop.patch"
    patch -p1 < "$PATCHES/15-reload-reg-used.patch" ;;
  # divs-1104 plus 16: after reload an asm with an empty template takes no sched2 issue slot
  # (16b also deletes such asms before sched2). Reconstructions for zero-byte FAKEMATCH devices, not historical.
  divs-1104-easm|divs-1104-easmdel) patch -p1 < "$PATCHES/02-divs-nopnop.patch"
    patch -p1 < "$PATCHES/15-reload-reg-used.patch"
    patch -p1 < "$PATCHES/16-sched-empty-asm.patch"
    if [ "$VARIANT" = divs-1104-easmdel ]; then
      patch -p1 < "$PATCHES/16b-sched2-delete-empty-asm.patch"
    fi ;;
  # divs-1104 plus 17: before reload a non-volatile empty-template asm on pseudo operands (outputs also inputs) takes no
  # part in sched1 beyond staying after its operands' setters (it stays right after the insn before it); after reload it
  # is scheduled as stock (-eglue) or with 16's no-slot rule (-eglue-easm). 17b: flow never deletes such an asm as dead.
  # 17c (-edetach, -edetach-easm): such an asm is taken out of the insn chain for sched1 instead (its deaths go to the
  # insn before it that reads the register last) and put back right after the insn before it once sched1 is done.
  # 17d (same two): an output-less empty asm with register inputs, asm("" :: "r"(v)), is no scheduling barrier in
  # either pass and is taken out of sched1 (or glued) like the others; it only adds a reference to each input.
  # -edetach-easmdel: -edetach-easm plus 16b, so every empty-template asm (17c's reattached ones too) is deleted at the
  # start of sched2; before reload it is -edetach.
  divs-1104-eglue|divs-1104-eglue-easm|divs-1104-edetach|divs-1104-edetach-easm|divs-1104-edetach-easmdel) patch -p1 < "$PATCHES/02-divs-nopnop.patch"
    patch -p1 < "$PATCHES/15-reload-reg-used.patch"
    case $VARIANT in *-easm|*-easmdel) patch -p1 < "$PATCHES/16-sched-empty-asm.patch" ;; esac
    case $VARIANT in *-easmdel) patch -p1 < "$PATCHES/16b-sched2-delete-empty-asm.patch" ;; esac
    patch -p1 < "$PATCHES/17-sched1-glue-empty-asm.patch"
    patch -p1 < "$PATCHES/17b-flow-keep-glued-asm.patch"
    case $VARIANT in *-edetach*) patch -p1 < "$PATCHES/17c-sched1-detach-glued-asm.patch"
      patch -p1 < "$PATCHES/17d-sched-bare-empty-asm.patch" ;; esac ;;
  *) echo "unknown variant $VARIANT" >&2; exit 2 ;;
esac
HOSTCC="gcc -m32 -std=gnu89 -fcommon -w -O1 -fno-strict-aliasing -fwrapv -fno-delete-null-pointer-checks -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -fno-stack-protector -fno-pie"
# The tree's own bison 1.x generates c-parse.c (modern bison rejects c-parse.y).
mkdir "$OUT/bison" && cd "$OUT/bison"
CC="$HOSTCC" ../src/bison/configure --host=i686-pc-linux-gnu > configure.log 2>&1
make -j2 > make.log 2>&1
cat > run-bison <<EOS
#!/bin/sh
BISON_SIMPLE=$OUT/bison/bison.s1 BISON_HAIRY=$OUT/src/bison/bison.hairy exec $OUT/bison/bison "\$@"
EOS
chmod +x run-bison
mkdir "$OUT/libiberty" && cd "$OUT/libiberty"
CC="$HOSTCC" ../src/libiberty/configure --host=i686-pc-linux-gnu > configure.log 2>&1
make -j2 > make.log 2>&1
# Present a gas build directory so gcc/configure takes the single-tree path, as Sony's
# combined build did (HAVE_GAS_BALIGN_AND_P2ALIGN, HAVE_GAS_MAX_SKIP_P2ALIGN; .p2align output).
mkdir "$OUT/gas" && touch "$OUT/gas/Makefile"
mkdir "$OUT/gcc" && cd "$OUT/gcc"
CC="$HOSTCC" ../src/gcc/configure --host=i686-pc-linux-gnu --build=i686-pc-linux-gnu \
    --target=ee --enable-c-cpplib --with-gnu-as --with-gnu-ld > configure.log 2>&1
make -j2 BISON="$OUT/bison/run-bison" LDFLAGS="-static -no-pie" $TARGETS > make.log 2>&1
for t in $TARGETS; do file $t; sha256sum $t; done
