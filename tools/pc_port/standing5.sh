#!/bin/sh
# standing5.sh record|check [REGIONS] [TESTS]: the native plan's standing tests on the five releases
# (docs/pc_port/NATIVE_PLAN.md section 15; docs/pc_port/native/lanes/native-tests.md). Run on the Linux build guest
# in a checkout (tools/pc_port/guest.sh) after port/host_linux/build.sh has written $LIN/dw2-<region> for each
# release named. The real-time run (attract) takes the guest's lock for itself (flock /tmp/dw2-vm.lock); the lockstep
# runs repeat tick for tick however busy the guest is and run without it. Do not hold the lock around this script.
#
#   free     the lockstep Free Mode run (pads/<r>_free.txt, DW2_LOCKSTEP=1 DW2_FIXED_SEED=1): the tick digest and
#            the frames at pads/ticks.txt against the baseline (the digest by digest_compare.py's rule; every frame
#            the same, compared by a hash of its pixels). It also surveys the float traps: DW2_FPESITES must stay
#            empty (NATIVE_PLAN 14.1).
#   soak     the soak battle (pads/<r>_soak.txt) in lockstep for SOAK_SECS: no crash, at least SOAK_TICKS ticks,
#            the digest against the baseline, and no float trap.
#   attract  the attract loop with the movies (no pad, real time, ATTRACT_SECS): no crash, the program still
#            running when the time is up, and frames at the ticks of pads/attract_ticks.txt (when the game shows
#            something there: a frame that is not all one colour).
#
# record writes the baselines into $BASE/<r> (default ~/dw2-baselines/native): the digests, the frame hashes and
# the counts; nothing of the game's pictures or sound. check compares and prints PASS or FAIL per test and release,
# then one summary line; the exit status is 0 only when everything passed. A release whose disc is not at
# $GF/<r>/disc.bin (GF defaults to $OUT/gf; the US one may be ~/gamefiles/us/disc.bin) is reported as SKIP.
# WIN=DIR runs the Windows game under Wine against the Linux baselines. region_run.sh
# accepts WIN_MODE=shared for dw2.exe or split for dw2-<r>.exe and auto-detects by default.
#
# Times are wall-clock limits for the guest (14 cores, software Vulkan); the lockstep runs compare their common
# ticks, and a run must reach FREE_TICKS / SOAK_TICKS for the comparison to count.
MODE=$1; REGIONS=${2:-"us jp eu fr de"}; TESTS=${3:-"free soak attract"}
case "$MODE" in record|check) ;; *) echo "usage: standing5.sh record|check [REGIONS] [TESTS]"; exit 2 ;; esac
TREE=$(pwd)
OUT=${OUT:-/tmp/standing5}
BASE=${BASE:-$HOME/dw2-baselines/native}
AB=${AB:-$OUT/st5}
FREE_SECS=${FREE_SECS:-600}; FREE_TICKS=${FREE_TICKS:-9000}
SOAK_SECS=${SOAK_SECS:-2700}; SOAK_TICKS=${SOAK_TICKS:-42000}
ATTRACT_SECS=${ATTRACT_SECS:-1260}
export OUT AB
RUN="$TREE/tools/pc_port/region_run.sh"
fails=0; passes=0; skips=0
say() { echo "$1"; }
result() {   # result REGION TEST PASS|FAIL|SKIP WHY
    say "$(printf '%-3s %-8s %s  %s' "$1" "$2" "$3" "$4")"
    case $3 in PASS) passes=$((passes + 1)) ;; FAIL) fails=$((fails + 1)) ;; *) skips=$((skips + 1)) ;; esac
}
# frame hashes: "tick sha1" of each tick-N.ppm's pixels
frame_hashes() {
    for f in "$1"/frame-*.ppm; do
        [ -f "$f" ] || continue
        n=${f##*/frame-}; n=${n%.ppm}
        echo "$n $(sha1sum < "$f" | cut -c1-40)"
    done | sort -n
}
# a frame that is all one colour (nothing shown)
blank_frames() {
    python3 - "$1" <<'PY'
import glob, re, sys
n = 0
for p in glob.glob(sys.argv[1] + '/frame-*.ppm'):
    b = open(p, 'rb').read()
    m = re.match(rb'P6\s+(\d+)\s+(\d+)\s+(\d+)\s', b)
    px = b[m.end():]
    if px.count(px[:3]) * 3 >= len(px) - 2:
        n += 1
print(n)
PY
}
digest_check() {   # digest_check NEW BASE MINTICKS -> sets why, returns 0 on pass
    nt=$(wc -l < "$1" 2>/dev/null || echo 0)
    if [ "${nt:-0}" -lt "$3" ]; then why="$nt ticks, fewer than $3"; return 1; fi
    if [ "$MODE" = record ]; then why="$nt ticks recorded"; return 0; fi
    [ -f "$2" ] || { why="no baseline $2"; return 1; }
    bt=$(wc -l < "$2")
    if python3 "$TREE/tools/pc_port/digest_compare.py" "$2" "$1" > "$1.cmp" 2>&1; then
        why="digest same ($nt ticks, baseline $bt)"; return 0
    fi
    why="digest differs: $(grep -m1 'ticks' "$1.cmp")"; return 1
}
fpe_check() {   # fpe_check FILE -> appends to why, returns 1 when a site trapped
    if [ -n "$WIN" ]; then why="$why; float traps not surveyed (Windows)"; return 0; fi
    if [ -s "$1" ]; then why="$why; float traps at $(wc -l < "$1") sites"; return 1; fi
    why="$why; no float trap"; return 0
}

GF0=${GF:-$OUT/gf}
for r in $REGIONS; do
    disc=$GF0/$r/disc.bin
    [ -f "$disc" ] || [ "$r" != us ] || disc=$HOME/gamefiles/us/disc.bin
    if [ ! -f "$disc" ] || [ ! -x "${LIN:-$OUT/lin}/dw2-$r" ]; then
        for t in $TESTS; do result $r $t SKIP "no disc or no program"; done
        continue
    fi
    export GF=$(dirname "$(dirname "$disc")")
    B=$BASE/$r
    mkdir -p "$B"
    for t in $TESTS; do
        D=$AB/$r-$t
        case $t in
        free)
            STOP=$FREE_TICKS LOCK=1 sh "$RUN" $r-free $r ${r}_free.txt $FREE_SECS "DW2_FPESITES=$AB/$r-free.fpe" > /dev/null \
                || { result "$r" "$t" FAIL "region run failed"; continue; }
            ok=1; digest_check "$D/digest.txt" "$B/free.digest" $FREE_TICKS || ok=0
            frame_hashes "$D" > "$D/frames.txt"
            nf=$(wc -l < "$D/frames.txt")
            if [ "$MODE" = record ]; then
                [ $ok = 1 ] && cp "$D/digest.txt" "$B/free.digest" && cp "$D/frames.txt" "$B/free.frames"
                why="$why, $nf frames recorded"
            elif [ -f "$B/free.frames" ]; then
                bad=$(join "$B/free.frames" "$D/frames.txt" | awk '$2 != $3' | wc -l)
                both=$(join "$B/free.frames" "$D/frames.txt" | wc -l)
                [ "$bad" = 0 ] && [ "$both" = "$(wc -l < "$B/free.frames")" ] || ok=0
                why="$why; frames $((both - bad)) of $(wc -l < "$B/free.frames") the same"
                [ "$bad" = 0 ] || why="$why (ticks $(join "$B/free.frames" "$D/frames.txt" | awk '$2 != $3 {print $1}' | head -5 | tr '\n' ' '))"
            else
                ok=0; why="$why; no frame baseline"
            fi
            cp "$AB/$r-free.fpe" "$D/fpe.txt" 2>/dev/null
            fpe_check "$AB/$r-free.fpe" || ok=0
            [ $ok = 1 ] && result $r free PASS "$why" || result $r free FAIL "$why"
            ;;
        soak)
            STOP=$SOAK_TICKS TICKS=/dev/null LOCK=1 sh "$RUN" $r-soak $r ${r}_soak.txt $SOAK_SECS "DW2_FPESITES=$AB/$r-soak.fpe" > /dev/null \
                || { result "$r" "$t" FAIL "region run failed"; continue; }
            ok=1; digest_check "$D/digest.txt" "$B/soak.digest" $SOAK_TICKS || ok=0
            [ "$MODE" = record ] && [ $ok = 1 ] && cp "$D/digest.txt" "$B/soak.digest"
            c=$(grep -c 'crash\|fatal' "$D/dw2.log" 2>/dev/null); [ "${c:-0}" = 0 ] || { ok=0; why="$why; $c crash lines"; }
            fpe_check "$AB/$r-soak.fpe" || ok=0
            [ $ok = 1 ] && result $r soak PASS "$why" || result $r soak FAIL "$why"
            ;;
        attract)
            TICKS=$TREE/tools/pc_port/pads/attract_ticks.txt MOVIES=1 LOCK=0 flock /tmp/dw2-vm.lock \
                sh "$RUN" $r-attract $r "" $ATTRACT_SECS > /dev/null \
                || { result "$r" "$t" FAIL "region run failed"; continue; }
            ok=1
            c=$(grep -c 'crash\|fatal' "$D/dw2.log" 2>/dev/null)
            nf=$(ls "$D"/frame-*.ppm 2>/dev/null | wc -l)
            # the ticks the run should have reached (vertical blanks: 60 a second, less half a minute to start)
            want=$(tr ',' '\n' < "$TREE/tools/pc_port/pads/attract_ticks.txt" | awk -v m=$(( (ATTRACT_SECS - 30) * 60 )) '$1 <= m' | wc -l)
            nb=$(blank_frames "$D")
            why="$nf of $want frames, $nb blank, $c crash lines"
            [ "${c:-0}" = 0 ] && [ "$nf" = "$want" ] && [ "${nb:-0}" -le $((want / 4)) ] || ok=0
            [ "$MODE" = record ] && echo "$why" > "$B/attract.txt"
            [ $ok = 1 ] && result $r attract PASS "$why" || result $r attract FAIL "$why"
            ;;
        *) result $r $t SKIP "unknown test" ;;
        esac
    done
done
echo "standing5 $MODE: $passes passed, $fails failed, $skips skipped"
[ $fails = 0 ]
