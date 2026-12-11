#!/bin/sh
# baselines.sh SHA [PREV]: main's baselines at commit SHA, on the Linux build guest, in a guest copy of that commit
# (check it out in ..\worktrees\mainbase and sync it with tools/pc_port/guest.sh mainbase). Builds the five releases
# into /tmp/base-SHA, runs the US Free Mode, soak and opening in lockstep side by side (since 2583725d the digest is
# the same run to run, however busy the guest), keeps them in ~/dw2-baselines/main/SHA/{us_free,us_soak,opening}
# (digest.txt, frame-N.ppm, dw2.log) and records standing5's free and soak for the five releases in
# ~/dw2-baselines/native-SHA. With PREV (an older baseline's SHA) it compares the new runs with that one.
#     sh tools/pc_port/guest.sh mainbase 'sh tools/pc_port/baselines.sh bc6c9a2b9 620c06595'
# The other releases' discs: $GF/<r>/disc.bin (GF defaults to /tmp/maingf).
SHA=$1; PREV=$2; GF=${GF:-/tmp/maingf}
[ -n "$SHA" ] || { echo "usage: baselines.sh SHA [PREV]"; exit 2; }
B=~/dw2-baselines/main/$SHA; O=/tmp/base-$SHA; mkdir -p $B $O
for r in us jp eu fr de; do
  python3 tools/pc_port/pc_link.py --out $O/pc-$r --evidence /tmp/regions/link-$r --region $r --jobs 6 > $O/link-$r.log 2>&1
  echo "$r: $(grep -E 'compiled .* units' $O/link-$r.log | tail -1)"
  sh port/host_linux/build.sh $O/lin $O/pc-$r $r > $O/build-$r.log 2>&1 || { tail -3 $O/build-$r.log; exit 1; }
done
for p in us_free us_soak opening; do L=$O/l-$p; rm -rf $L; cp -r $O/lin $L; done
(LIN=$O/l-us_free AB=$O/ab PAD=$PWD/tools/pc_port/pads/us_free.txt sh tools/pc_port/tick_ab.sh us_free 330 "") &
(LIN=$O/l-us_soak AB=$O/ab PAD=$PWD/tools/pc_port/pads/us_soak.txt sh tools/pc_port/tick_ab.sh us_soak 700 "") &
(LIN=$O/l-opening AB=$O/ab PAD=/dev/null TICKS=$PWD/tools/pc_port/pads/opening_ticks.txt sh tools/pc_port/tick_ab.sh opening 420 "") &
wait
for p in us_free us_soak opening; do mkdir -p $B/$p; cp $O/ab/$p/* $B/$p/; done
if [ -n "$PREV" ]; then
  P=~/dw2-baselines/main/$PREV
  for p in us_free us_soak opening; do
    echo "--- $p against $PREV"
    python3 tools/pc_port/digest_compare.py $P/$p/digest.txt $B/$p/digest.txt | tail -2
    python3 tools/pc_port/shot_compare.py $P/$p $B/$p | tail -1
  done
fi
GF=$GF LIN=$O/lin OUT=$O BASE=~/dw2-baselines/native-$SHA sh tools/pc_port/standing5.sh record "us jp eu fr de" "free soak" 2>&1 | tail -15
echo "$B"
