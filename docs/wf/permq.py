"""permq.py: central low-priority permuter queue in the guest for rows at score 25 or less.

  python -B docs/wf/permq.py start [--max-score 25] [--minutes 15]   (re)build the list and start the loop
  python -B docs/wf/permq.py status                                  best score per row so far

The loop runs one permuter at a time (-j2, nice 19) and only while the guest's 1-minute load average is
under LOAD_MAX, so it uses spare cores and yields to the sessions. Sources come from the checkout
~/wt/permq (synced to main at start). Rows with a live claim are skipped at start; a hit (score 0) is a
candidate only: the owner (or main) reads it, rewrites it as natural C, and gates it.
"""
import argparse
import csv
import glob
import json
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402
import vm  # noqa: E402

GUEST = '/home/dw2/dw2-cache/permq'
LOAD_MAX = 9
LOOP = r'''#!/bin/bash
# central permuter loop: one row at a time, only when the guest has spare cores
Q=/home/dw2/dw2-cache/permq; R=/home/dw2/wt/permq; P=/home/dw2/tooling/permuter
cd $R
while read -r sym unit addr <&3; do
  [ -z "$sym" ] && continue
  while [ "$(cut -d' ' -f1 /proc/loadavg | cut -d. -f1)" -ge LOADMAX ]; do sleep 30; done
  D=$Q/runs/$sym; mkdir -p $D
  flags=$(python3 -c "import json;print(' '.join(json.load(open('$unit.unit.json'))['compile']))")
  src=$(ls $unit.c $unit.cpp 2>/dev/null | head -1)
  python3 tools/cc.py $src -o $D/trial.o $flags -I $(dirname $unit) > $D/cc.log 2>&1 || { echo "$sym cc-fail" >> $Q/results.txt; continue; }
  i=$(ls $D/trial.i $D/trial.ii 2>/dev/null | head -1)
  rm -rf $D/perm; tools/permute.sh $sym $i $D/perm $flags > $D/setup.log 2>&1 || { echo "$sym setup-fail" >> $Q/results.txt; continue; }
  (cd $D/perm && nice -n 19 timeout MINUTESm $P/.venv/bin/python $P/decomp-permuter/permuter.py $D/perm -j2 --stop-on-zero > $D/permuter.log 2>&1)
  best=$(ls -d $D/perm/output-* 2>/dev/null | sed 's/.*output-\([0-9]*\)-.*/\1/' | sort -n | head -1)
  echo "$(date -u +%FT%TZ) $sym $addr best=${best:-none}" >> $Q/results.txt
done 3< $Q/list.txt
echo DONE >> $Q/results.txt
'''


def rows(max_score):
    qs = sorted(glob.glob(str(C.ROOT / 'docs' / 'census' / 'queue_*.tsv')))
    q = list(csv.DictReader(open(qs[-1], encoding='utf-8'), delimiter='\t'))
    last = {}
    for e in C.read_jsonl('events.jsonl'):
        last[e['addr']] = e
    out = []
    for r in q:
        if r['lane'] == 'tool' or int(r['score']) > max_score or not r['unit'] or r['unit'].startswith('src/game_cpp'):
            continue
        e = last.get(r['addr'])
        if e and e['ev'] in ('claim', 'take', 'renew') and C.age_hours(e['t']) < C.STALE_HOURS:
            continue
        out.append((r['symbol'], r['unit'].replace('.unit.json', ''), r['addr'], int(r['score'])))
    return sorted(out, key=lambda x: x[3])


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=['start', 'status'])
    ap.add_argument('--max-score', type=int, default=25)
    ap.add_argument('--minutes', type=int, default=15)
    a = ap.parse_args()
    if a.cmd == 'status':
        print(vm.run(f'cat {GUEST}/results.txt 2>/dev/null | tail -40', check=False).stdout)
        return 0
    rs = rows(a.max_score)
    print(f'{len(rs)} rows at score <= {a.max_score} without a live claim')
    vm.sync('permq', 'main')
    vm.run(f'mkdir -p {GUEST}/runs; pkill -f "{GUEST}/loop.sh" || true')
    with tempfile.TemporaryDirectory() as d:
        (Path(d) / 'list.txt').write_text(''.join(f'{s} {u} {ad}\n' for s, u, ad, _ in rs), newline='\n')
        (Path(d) / 'loop.sh').write_text(LOOP.replace('LOADMAX', str(LOAD_MAX)).replace('MINUTES', str(a.minutes)),
                                        newline='\n')
        vm.put(Path(d) / 'list.txt', f'{GUEST}/list.txt')
        vm.put(Path(d) / 'loop.sh', f'{GUEST}/loop.sh')
    vm.run(f'chmod +x {GUEST}/loop.sh && (setsid nohup {GUEST}/loop.sh > {GUEST}/loop.out 2>&1 < /dev/null &)')
    print('permuter queue started')
    return 0


if __name__ == '__main__':
    sys.exit(main())
