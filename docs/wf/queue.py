"""queue.py: build the ranked queue of unmatched functions (docs/census/queue_MMDD.tsv).

  python docs/wf/queue.py [--out census/queue_1119.tsv]

Columns: addr, symbol, size, tu, score, lane, fresh, family, siblings_exact, profile, unit. File order is
rank; claim.py hands rows out in this order within a lane. Lanes:

  tool    toolchain-blocked rows (s2 only)        giant   over 6,000 B (last, when lanes drop under 1 KB/h)
  near    score 10 or less                        mid     score 11-50
  far     score 51-200                            deep    score over 200
  donor   score over 10 with 3+ exact siblings of the same name family in the same TU

`fresh` = no round 1-4 attempt key (r1_..r4_) in the sidecar. Within a lane fresh rows come first
(HW:DE: untouched rows close about 2 in 3, retried near misses about 1 in 6), then bytes per score point.
"""
import argparse
import collections
import datetime
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402

TOOL_ROWS = {  # proven or suspected toolchain residue (see the plan doc and status/shortloop_study.md)
    'InitDispList', 'InitDispData', 'init_event_motion', 'InitSelectCharaModels', 'InitFaceAnim',
    'kpmDispSetTags', 'kpmDispCreate',
}
LANE_ORDER = ['tool', 'near', 'donor', 'mid', 'far', 'deep', 'giant']


GENERIC = {'set', 'get', 'init', 'check', 'draw', 'g', 'is', 'chk', 'calc', 'make', 'load', 'read', 'end'}


def family(sym):
    """Name family: snake_case -> first token (first two when the first is generic, e.g. set_minimap);
    CamelCase -> first two capitalised parts (OptionOp, SetView, MMc); C++ mangled -> the method name."""
    s = sym.lstrip('_')
    if '__' in s:                      # Update__9CHorseObj -> Update
        s = s.split('__')[0]
    if '_' in s:
        t = [x for x in s.split('_') if x]
        return '_'.join(t[:2]) if t and t[0].lower() in GENERIC and len(t) > 1 else t[0]
    parts = re.findall(r'[A-Z]+[a-z0-9]*|[a-z0-9]+', s)
    return ''.join(parts[:2]) or s


def load_rescore():
    """{addr: best allowed-profile score} from the newest docs/census/rescore_*.tsv (decision 4)."""
    fs = sorted((C.ROOT / 'docs' / 'census').glob('rescore_*.tsv'))
    out = {}
    if fs:
        for ln in fs[-1].read_text(encoding='utf-8').splitlines()[1:]:
            f = ln.split('	')
            out[f[0]] = int(f[3]) if f[3] not in ('None', '') else None
    return out


RESCORE = {}


def build():
    RESCORE.update(load_rescore())
    state = C.current_state()
    fam_exact = collections.Counter()
    for s in state:
        if s['state'] in C.EXACT:
            fam_exact[(s['row']['tu'], family(s['row']['symbol']))] += 1
    rows = []
    for s in state:
        if s['state'] in C.EXACT:
            continue
        r, sc = s['row'], s['sc']
        score = sc.get('score')
        score = 999 if score is None else int(score)
        if r['address'] in RESCORE and RESCORE[r['address']] is not None:
            score = RESCORE[r['address']]      # best score under the allowed profiles (rescore.py)
        sym = r['symbol']
        fam = family(sym)
        sib = fam_exact[(r['tu'], fam)]
        fresh = not any(re.match(r'r[1-4]_', k) for k in sc)
        if sym in TOOL_ROWS:
            lane = 'tool'
        elif r['size'] > 6000:
            lane = 'giant'
        elif score <= 10:
            lane = 'near'
        elif sib >= 3:
            lane = 'donor'
        elif score <= 50:
            lane = 'mid'
        elif score <= 200:
            lane = 'far'
        else:
            lane = 'deep'
        prof = C.profile_of(sc)
        rows.append(dict(addr=r['address'], symbol=sym, size=r['size'], tu=r['tu'], score=score, lane=lane,
                         fresh=int(fresh), family=fam, siblings_exact=sib,
                         profile='/'.join([prof[0], prof[1], 'G' + prof[2]] + list(prof[4])),
                         unit=s['side'] or r.get('unit', '')))
    rows.sort(key=lambda x: (LANE_ORDER.index(x['lane']), -x['fresh'], -x['size'] / (x['score'] + 5)))
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', type=Path)
    a = ap.parse_args()
    out = a.out or C.ROOT / 'docs' / 'census' / f'queue_{datetime.date.today():%m%d}.tsv'
    rows = build()
    out.parent.mkdir(exist_ok=True)
    cols = ['addr', 'symbol', 'size', 'tu', 'score', 'lane', 'fresh', 'family', 'siblings_exact', 'profile', 'unit']
    with open(out, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\t'.join(cols) + '\n')
        for r in rows:
            f.write('\t'.join(str(r[c]) for c in cols) + '\n')
    tally = collections.defaultdict(lambda: [0, 0, 0])
    for r in rows:
        t = tally[r['lane']]
        t[0] += 1
        t[1] += r['size']
        t[2] += r['fresh']
    print(f'{out.relative_to(C.ROOT).as_posix()}: {len(rows)} rows')
    for lane in LANE_ORDER:
        n, b, fr = tally[lane]
        print(f'  {lane:6} {n:4} rows {b:8,} B  fresh {fr}')


if __name__ == '__main__':
    main()
