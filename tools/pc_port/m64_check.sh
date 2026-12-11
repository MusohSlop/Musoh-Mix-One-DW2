#!/bin/sh
# m64_check.sh [REGIONS] [TESTS]: the 64-bit program's checks for one commit, in one command (native plan Step 9,
# 64-bit; docs/pc_port/native/lanes/native-m64-run.md). Run on the Linux build guest in a checkout
# (tools/pc_port/guest.sh), not under the guest's lock (the runs are lockstep: they repeat tick for tick however
# busy the guest is; two run side by side). REGIONS defaults to "us"; TESTS to "free soak open hfree hsoak hopen win
# user" for the US and "free soak user" for the other releases (a test a release has no pad for is left out).
#
# For each release it links the program twice from this checkout (pc_link.py, 32-bit and --m64), builds both Linux
# programs and the 64-bit digest map (digest_map.py), then runs each test in both widths with DW2_DIGESTHEAP=1 and
# compares the tick digests (digest_compare.py): the 64-bit program hashes its state as the 32-bit program's
# (port/src/digest64.c, the map and the 32-bit run's allocation log, DW2_ALLOCLOG / DW2_ALLOCMAP).
#
#   free   Free Mode, headless (DW2_NOHOST), pads/<r>_free.txt
#   soak   the soak battle, headless, pads/<r>_soak.txt
#   open   the opening, headless, no pad (pads/opening_ticks.txt), US only
#   hfree, hsoak, hopen
#          the same with the host (window, software Vulkan under xvfb): the digests, the renderer's commands of
#          every tick (DW2_SENDHASH) and the frames at the ticks file's ticks, pixel for pixel (sendhash_compare.py
#          --frames). PASS when no more than 3 ticks in a row differ in their commands (two runs of one program
#          differ at a few single ticks) and every frame is identical or was drawn from the same commands at its
#          tick: the guest's 32-bit program draws with Debian's i386 lavapipe, the 64-bit one with the amd64
#          lavapipe, and these differ by a level here and there from the same commands (native-m64-run's brief,
#          2026-12-05). The report gives both counts. win and w32 (one lavapipe each) need identical frames.
#   win    the 64-bit Windows program (port/host_windows/build.sh from the --m64 link, its own map: digest_map.py
#          --win64) under Wine, Free Mode with its host, against the 64-bit Linux program's hosted Free Mode run
#          (hfree, run for it if not asked for): digests and frames. In the defaults of the US only; any release when
#          asked for.
#   w32    the 32-bit Windows program (from the 32-bit link) under Wine, hosted Free Mode as win, against the 32-bit
#          Linux program's hosted Free Mode run (hfree): digests and frames (the 32-bit programs' own check, and
#          the same Wine picture as win). Only when asked for.
#   user   the 64-bit Linux program as a player runs it: hosted Free Mode without DW2_DIGESTHEAP, the heap's arena
#          high in the address space (DW2_HEAPAT=7f0010000000: a pointer's low half read as an int is positive, as
#          in most player runs) and every block filled with 0xa5 when given out and when freed (DW2_HEAPFILL, heap.c):
#          PASS when it runs its time (FREE_SECS) with no crash and past tick USER_TICKS (10000, the battle); its
#          frames are compared with the 32-bit hfree run's when there is one (reported, not judged). Every release.
#
# BASE32=DIR (a pc_link.py --out folder of the commit this one is measured against, same release; %r in DIR is the
# release): the 32-bit objects are compared with it (obj_compare.py, debug information stripped): the 32-bit program
# must not change.
# GF: the discs, $GF/<r>/disc.bin (default $OUT/gf; the US one may be ~/gamefiles/us/disc.bin).
# Outputs under $OUT/m64 (OUT defaults to /tmp/m64_check): per release pc32, pc64, lin32, lin64, win, wide.map,
# win.map, and the runs in ab/ (frames there are the game's pictures: never commit them). Times: FREE_SECS (700),
# SOAK_SECS (700), OPEN_SECS (420), wall clock for the guest; the runs compare their common ticks. Prints PASS /
# FAIL / SKIP per release and test and a summary line; the exit status is 0 only when everything ran and passed.
REGIONS=${1:-us}; ASKED=$2
TREE=$(pwd)
OUT=${OUT:-/tmp/m64_check}; M=$OUT/m64
JOBS=${JOBS:-6}
FREE_SECS=${FREE_SECS:-700}; SOAK_SECS=${SOAK_SECS:-700}; OPEN_SECS=${OPEN_SECS:-420}
GF=${GF:-$OUT/gf}
PADS=$TREE/tools/pc_port/pads
PY="python3 $TREE/tools/pc_port"
fails=0; passes=0; skips=0
result() {   # result REGION TEST PASS|FAIL|SKIP WHY
    printf '%-3s %-6s %s  %s\n' "$1" "$2" "$3" "$4"
    case $3 in PASS) passes=$((passes + 1)) ;; FAIL) fails=$((fails + 1)) ;; *) skips=$((skips + 1)) ;; esac
}
disc() { if [ -f "$GF/$1/disc.bin" ]; then echo "$GF/$1/disc.bin"; elif [ "$1" = us ] && [ -f "$HOME/gamefiles/us/disc.bin" ]; then echo "$HOME/gamefiles/us/disc.bin"; fi; }
has() { case " $TESTS " in *" $1 "*) return 0 ;; esac; return 1; }

build() {   # build R: both links, both Linux programs, the map
    R=$1; D=$M/$R; mkdir -p $D
    $PY/pc_link.py --out $D/pc32 --evidence /tmp/regions/link-$R --region $R --jobs $JOBS > $D/link32.log 2>&1 \
        || { echo "32-bit link failed: $(tail -n 2 $D/link32.log | tr '\n' ' ')"; return 1; }
    $PY/pc_link.py --m64 --out $D/pc64 --evidence /tmp/regions/link-$R --region $R --jobs $JOBS > $D/link64.log 2>&1 \
        || { echo "64-bit link failed: $(tail -n 2 $D/link64.log | tr '\n' ' ')"; return 1; }
    sh port/host_linux/build.sh $D/lin32 $D/pc32 $R > $D/build32.log 2>&1 || { echo "32-bit build failed"; return 1; }
    sh port/host_linux/build.sh $D/lin64 $D/pc64 $R > $D/build64.log 2>&1 || { echo "64-bit build failed"; return 1; }
    $PY/digest_map.py --link32 $D/pc32 --exe32 $D/lin32/dw2-$R --link64 $D/pc64 --exe64 $D/lin64/dw2-$R \
        --out $D/wide.map > $D/map.log 2>&1 || { echo "digest map failed: $(tail -n 1 $D/map.log)"; return 1; }
    return 0
}
buildwin() {   # buildwin R: the 64-bit Windows program and its map
    R=$1; D=$M/$R
    JOBS=$JOBS sh port/host_windows/build.sh $D/win $D/pc64 $R > $D/buildwin.log 2>&1 \
        || { echo "Windows build failed: $(tail -n 2 $D/buildwin.log | tr '\n' ' ')"; return 1; }
    $PY/digest_map.py --link32 $D/pc32 --exe32 $D/lin32/dw2-$R --link64 $D/pc64 --exe64 $D/lin64/dw2-$R \
        --win64 $D/win/dw2-$R.exe --out $D/win.map > $D/winmap.log 2>&1 \
        || { echo "Windows digest map failed: $(tail -n 1 $D/winmap.log)"; return 1; }
    return 0
}
buildwin32() {   # buildwin32 R: the 32-bit Windows program (w32)
    R=$1; D=$M/$R
    JOBS=$JOBS sh port/host_windows/build.sh $D/win32 $D/pc32 $R > $D/buildwin32.log 2>&1 \
        || { echo "32-bit Windows build failed: $(tail -n 2 $D/buildwin32.log | tr '\n' ' ')"; return 1; }
    return 0
}

spec() {   # spec TEST R: "PAD TICKS SECS HOST" of a run, or nothing when the release has no such run
    case $1 in h*) h=1; t=${1#h} ;; *) h=0; t=$1 ;; esac
    case $t in
        user) [ -f $PADS/${2}_free.txt ] && echo "$PADS/${2}_free.txt $PADS/ticks.txt $FREE_SECS 1" ;;
        free) [ -f $PADS/${2}_free.txt ] && echo "$PADS/${2}_free.txt $PADS/ticks.txt $FREE_SECS $h" ;;
        soak) [ -f $PADS/${2}_soak.txt ] && echo "$PADS/${2}_soak.txt $PADS/ticks.txt $SOAK_SECS $h" ;;
        open) [ $2 = us ] && echo "/dev/null $PADS/opening_ticks.txt $OPEN_SECS $h" ;;
    esac
}

run() {   # run TEST R WIDTH (32, 64 or win): one lockstep run (region_run.sh) into $M/R/ab/<WIDTH>_<TEST>
    T=$1; R=$2; W=$3; D=$M/$R
    set -- $(spec $T $R); P=$1; TK=$2; S=$3; H=$4
    E="DW2_DIGESTHEAP=1"
    [ $T = user ] && E="DW2_HEAPAT=7f0010000000 DW2_HEAPFILL=0xa5"
    [ "$H" = 1 ] || E="$E DW2_NOHOST=1"
    [ "$H" = 1 ] && E="$E DW2_SENDHASH=999999999"   # (each tick's commands hashed: sendhash_compare.py)
    case $W in
        32) E="$E DW2_ALLOCLOG=$D/ab/alloc_$T.bin"; X= ;;
        64) [ $T = user ] || E="$E DW2_WIDEMAP=$D/wide.map DW2_ALLOCMAP=$D/ab/alloc_$T.bin"; X= ;;
        win) E="$E DW2_WIDEMAP=$D/win.map DW2_ALLOCMAP=$D/ab/alloc_$T.bin"; X=$D/win ;;
        w32) X=$D/win32 ;;
    esac
    L=$D/lin64; case $W in 32|w32) L=$D/lin32 ;; esac
    LIN=$L AB=$D/ab GF=$GF TICKS=$TK WIN=$X WINEPREFIX=$OUT/wine-$R-$W \
        sh $TREE/tools/pc_port/region_run.sh ${W}_$T $R "$P" $S "$E" > $D/ab/${W}_$T.line 2>&1
}
pairs() {   # pairs R WIDTH TEST...: the runs two at a time
    R=$1; W=$2; shift 2
    while [ $# -gt 0 ]; do
        run $1 $R $W & a=$!
        b=; [ $# -gt 1 ] && { run $2 $R $W & b=$!; }
        wait $a; [ -n "$b" ] && wait $b
        shift; [ $# -gt 0 ] && shift
    done
}
compare() {   # compare R TEST A B
    D=$M/$1/ab
    if [ ! -s $D/$3/digest.txt ] || [ ! -s $D/$4/digest.txt ]; then
        result $1 $2 FAIL "no digest ($(cat $D/$3.line $D/$4.line 2>/dev/null | tr '\n' ' '))"; return
    fi
    c=$($PY/digest_compare.py $D/$3/digest.txt $D/$4/digest.txt 2>&1 | head -n 2 | tr '\n' ' ')
    ok=1; case "$c" in *PASS*) ;; *) ok=0 ;; esac
    case $2 in h*)             # (the two widths: the commands tick for tick, and the frames)
        f=$($PY/sendhash_compare.py $D/$3 $D/$4 --frames 2>&1); fs=$?
        nf=$(ls $D/$4/frame-*.ppm 2>/dev/null | wc -l)
        [ $fs = 0 ] && [ $nf -gt 0 ] || ok=0
        c="$c; $(echo "$f" | tail -n 1 | cut -c1-160)" ;;
    win|w32)                   # (one width, one lavapipe: the frames identical)
        f=$($PY/shot_compare.py $D/$3 $D/$4 2>&1); fs=$?
        nf=$(ls $D/$4/frame-*.ppm 2>/dev/null | wc -l)
        [ $fs = 0 ] && [ $nf -gt 0 ] || ok=0
        c="$c; frames: $nf, $(echo "$f" | tail -n 1 | cut -c1-120)" ;;
    esac
    crash=$(cat $D/$4/dw2.log $D/$4/run.out 2>/dev/null | grep -c 'crash\|fatal')
    [ "$crash" = 0 ] || { ok=0; c="$c; $crash crash lines"; }
    if [ $ok = 1 ]; then result $1 $2 PASS "$c"; else result $1 $2 FAIL "$c"; fi
}
user() {   # user R: the player-like run's verdict (no crash, past USER_TICKS); its frames against 32_hfree's
    D=$M/$1/ab/64_user
    n=$(cat $D/digest.txt 2>/dev/null | wc -l)
    crash=$(cat $D/dw2.log $D/run.out 2>/dev/null | grep -c 'crash\|fatal')
    c="$n ticks, $crash crash lines"
    if [ -d $M/$1/ab/32_hfree ]; then
        c="$c; frames against 32_hfree: $($PY/shot_compare.py $M/$1/ab/32_hfree $D 2>&1 | tail -n 1 | cut -c1-120)"
    fi
    if [ "$crash" = 0 ] && [ "$n" -gt "${USER_TICKS:-10000}" ]; then result $1 user PASS "$c"; else result $1 user FAIL "$c"; fi
}

for R in $REGIONS; do
    if [ -n "$ASKED" ]; then TESTS=$ASKED; elif [ $R = us ]; then TESTS="free soak open hfree hsoak hopen win user"; else TESTS="free soak user"; fi
    if [ -z "$(disc $R)" ]; then result $R all SKIP "no disc at $GF/$R/disc.bin"; continue; fi
    why=$(build $R) || { result $R build FAIL "$why"; continue; }
    result $R build PASS "both widths linked and built, the map written"
    if has win; then
        why=$(buildwin $R) || { result $R win FAIL "$why"; TESTS=$(echo " $TESTS " | sed "s/ win / /g"); }
    fi
    if has w32; then
        why=$(buildwin32 $R) || { result $R w32 FAIL "$why"; TESTS=$(echo " $TESTS " | sed "s/ w32 / /g"); }
    fi
    if [ -n "$BASE32" ]; then
        c=$($PY/obj_compare.py $(echo "$BASE32" | sed "s/%r/$R/g") $M/$R/pc32 --jobs $JOBS 2>&1 | tail -n 1)
        case "$c" in *" of "*identical*) n=${c%% of *}; t=${c#* of }; t=${t%% *}
            if [ "$n" = "$t" ]; then result $R ident PASS "$c"; else result $R ident FAIL "$c"; fi ;;
        *) result $R ident FAIL "$c" ;; esac
    fi
    LIST=; for t in $TESTS; do case $t in win|w32|user) continue ;; esac; [ -n "$(spec $t $R)" ] && LIST="$LIST $t"; done
    { has win || has w32; } && ! has hfree && [ -n "$(spec hfree $R)" ] && LIST="$LIST hfree"
    U=; has user && [ -n "$(spec user $R)" ] && U=user
    mkdir -p $M/$R/ab
    pairs $R 32 $LIST          # the 32-bit runs first: each 64-bit run maps through its allocation log
    pairs $R 64 $LIST $U
    a=; b=                     # the Windows programs side by side, each in a Wine prefix of its own
    has win && { run hfree $R win & a=$!; }
    has w32 && { run hfree $R w32 & b=$!; }
    [ -n "$a" ] && wait $a; [ -n "$b" ] && wait $b
    for t in $LIST; do has $t && compare $R $t 32_$t 64_$t; done
    [ -n "$U" ] && user $R
    has win && compare $R win 64_hfree win_hfree
    has w32 && compare $R w32 32_hfree w32_hfree
done
echo "m64_check: $passes passed, $fails failed, $skips skipped"
[ $fails = 0 ] && [ $skips = 0 ]
