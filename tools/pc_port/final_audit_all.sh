#!/bin/sh
# final_audit_all.sh SHA BASE [WIDTHS]: the native plan's final audit (NATIVE_PLAN.md section 15) for main's commit
# SHA, every line a program can check, in the five releases, on Linux and Windows. Run it on the Linux build guest in
# a copy of that commit (check it out in ..\worktrees\mainbase, then tools/pc_port/guest.sh mainbase '...'):
#     sh tools/pc_port/guest.sh mainbase 'sh tools/pc_port/final_audit_all.sh d484b2f0e ~/dw2-baselines/native-d484b2f0e'
# BASE: standing5.sh's records of the five releases (baselines.sh SHA makes them in ~/dw2-baselines/native-SHA).
# WIDTHS: "32" (default) or "32 64" (the 64-bit programs too: built, image and run; then their tick digest against
# the 32-bit programs' with tools/pc_port/m64_check.sh over the five releases, its default tests per release).
#
# Per width it builds the five releases (pc_link.py, the Linux and the Windows program) into /tmp/audit-SHA/wW, then
# runs final_audit.py image (with --win), run, and once source, port and packet_words.py scan; then standing5.sh check
# (free, soak) of the 32-bit Linux programs and, with WIN=, of the 32-bit Windows programs under Wine, against BASE.
# The lines no program checks are printed as such at the end: the hand-played battle, the docs re-read.
# Writes /tmp/audit-SHA/summary.txt (also printed) and each step's whole output beside it. About four hours.
SHA=$1; BASE=$2; WIDTHS=${3:-32}
GF=${GF:-/tmp/maingf}; R5="us jp eu fr de"
[ -n "$BASE" ] && [ -d "$BASE" ] || { echo "usage: final_audit_all.sh SHA BASE [WIDTHS]  (BASE: standing5 records)"; exit 2; }
O=/tmp/audit-$SHA; mkdir -p $O; S=$O/summary.txt; : > $S
say() { echo "$*" | tee -a $S; }
verdict() { grep -h "VERDICT" "$1" 2>/dev/null | tail -1 | cut -c1-200; }
say "final audit of $SHA, widths $WIDTHS, standing records $BASE"
for w in $WIDTHS; do
    W=$O/w$w; mkdir -p $W; M=; [ "$w" = 64 ] && M=--m64
    for r in $R5; do
        python3 tools/pc_port/pc_link.py $M --out $W/pc-$r --evidence /tmp/regions/link-$r --region $r --jobs 6 \
            > $W/link-$r.log 2>&1
        b="$(grep -E 'compiled .* units' $W/link-$r.log | tail -1)"
        sh port/host_linux/build.sh $W/lin $W/pc-$r $r > $W/lin-$r.log 2>&1 && b="$b; Linux built" || b="$b; Linux FAILED"
        sh port/host_windows/build.sh $W/win $W/pc-$r $r > $W/win-$r.log 2>&1 && b="$b; Windows built" || b="$b; Windows FAILED"
        say "build $w-bit $r: $b"
    done
    python3 tools/pc_port/final_audit.py image --lin $W/lin --pc $W --win $W/win > $W/image.txt 2>&1
    say "image $w-bit (item 8 files, nm, sections, abi_report, linux_abi.c, PE flags, handlers): $(verdict $W/image.txt)"
    python3 tools/pc_port/final_audit.py run --lin $W/lin --gf $GF >$W/run.txt 2>&1
    say "run $w-bit (no fixed mapping, randomised, crash logger's signals only, SSE masked): $(verdict $W/run.txt)"
done
python3 tools/pc_port/final_audit.py source --out $O/source > $O/source.txt 2>&1
say "source (no PS2 address as a pointer, no uncached mirror): $(verdict $O/source.txt)"
python3 tools/pc_port/final_audit.py port > $O/port.txt 2>&1
say "port (item 1, port side: no VIF code or GIF tag built or read): $(verdict $O/port.txt)"
python3 tools/pc_port/packet_words.py scan --out $O/pw > $O/packet_words.txt 2>&1
say "packet_words (item 1, game side): $(verdict $O/packet_words.txt)"
if [ -x $O/w32/lin/dw2-us ]; then
    LIN=$O/w32/lin BASE=$BASE GF=$GF OUT=$O/st-lin sh tools/pc_port/standing5.sh check "$R5" "free soak" 2>&1 \
        | grep -v "X connection" > $O/standing-lin.txt
    say "standing tests, Linux 32-bit: $(grep 'standing5 check' $O/standing-lin.txt)"
    grep -E "^(us|jp|eu|fr|de) .*FAIL" $O/standing-lin.txt | tee -a $S
    WIN=$O/w32/win LIN=$O/w32/lin BASE=$BASE GF=$GF OUT=$O/st-win sh tools/pc_port/standing5.sh check "$R5" "free soak" \
        2>&1 | grep -v "X connection" > $O/standing-win.txt
    say "standing tests, Windows 32-bit under Wine: $(grep 'standing5 check' $O/standing-win.txt)"
    grep -E "^(us|jp|eu|fr|de) .*FAIL" $O/standing-win.txt | tee -a $S
    rm -rf $O/st-lin $O/st-win
fi
case " $WIDTHS " in *" 64 "*)
    OUT=$O/m64c GF=$GF sh tools/pc_port/m64_check.sh "$R5" > $O/m64_check.txt 2>&1
    say "64-bit against 32-bit (m64_check.sh, five releases): $(tail -1 $O/m64_check.txt)"
    grep -E "^(us|jp|eu|fr|de) .* (FAIL|SKIP) " $O/m64_check.txt | tee -a $S
    rm -rf $O/m64c ;;
esac
say "not checked here: the hand-played battle (Daniel's), BUILD_PLAN.md and the host READMEs re-read, dw2.ini's"
say "defaults and the launcher without the removed settings (read them)"
