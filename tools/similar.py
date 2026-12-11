#!/usr/bin/env python3
"""Sibling index: closest exact functions for every unmatched game function.

Every function of config/tu_map.json is disassembled from the original ELF
(pinned binutils objdump, mips:5900, no aliases) and reduced to its opcode
sequence: mnemonics only, registers and immediates abstracted away.

similarity(a, b) = 1 - levenshtein(ops_a, ops_b) / max(len_a, len_b)

For each unmatched function of group game_c / game_cpp (functions.csv status
other than O) the index lists the TOP closest EXACT (status O) functions, and
its "family": the other unmatched game functions with similarity >= FAMILY.
The search is exact, not heuristic: candidates are ranked by an admissible
upper bound (length difference and mnemonic-histogram L1/2 both bound the edit
distance from below) and the bit-parallel Myers/Hyyro edit distance is computed
until no remaining candidate can beat the current top list.

Usage: python3 tools/similar.py [--out config/similar.json] [--top 5] [--family 0.9]
       python3 tools/similar.py --show NAME        # print one entry from the index
"""
import argparse
import csv
import json
import re
import subprocess
import sys
import time
from pathlib import Path

import numpy as np

TOOLS = Path(__file__).resolve().parent
ROOT = TOOLS.parent
ORIGINAL = ROOT / 'inputs/extracted/SLPM_620.05'
GAME = ('game_c', 'game_cpp')


def load_functions():
    tu = json.loads((ROOT / 'config/tu_map.json').read_text())
    status = {}
    with open(ROOT / 'functions.csv') as fh:
        for r in csv.DictReader(fh):
            status[(r['name'], int(r['address'], 16))] = r['status']
    funcs = []
    for unit in tu['units']:
        for f in unit['functions']:
            addr = int(f['address'], 16)
            funcs.append(dict(name=f['name'], address=addr, size=f['size'], tu=unit['tu'],
                              file=unit['file'], group=unit['group'],
                              exact=status.get((f['name'], addr)) == 'O'))
    return funcs


def opcode_map(original):
    out = subprocess.run([sys.executable, str(TOOLS / 'mips-binutils/run.py'), 'objdump', '-d', '-z',
                          '--no-show-raw-insn', '-M', 'no-aliases', '-m', 'mips:5900', '-j', '.text',
                          str(original)], check=True, capture_output=True, text=True).stdout
    ops = {}
    pat = re.compile(r'^\s*([0-9a-f]+):\t(\S+)')
    for line in out.splitlines():
        m = pat.match(line)
        if m:
            ops[int(m.group(1), 16)] = m.group(2)
    return ops


def levenshtein(peq, m, b):
    """Myers/Hyyro bit-parallel global edit distance. peq: symbol -> bitmask of
    pattern positions (pattern length m); b: text sequence."""
    if m == 0:
        return len(b)
    full = (1 << m) - 1
    high = 1 << (m - 1)
    pv, mv, score = full, 0, m
    for c in b:
        eq = peq.get(c, 0)
        xv = eq | mv
        xh = (((eq & pv) + pv) ^ pv) | eq
        ph = mv | (~(xh | pv) & full)
        mh = pv & xh
        if ph & high:
            score += 1
        elif mh & high:
            score -= 1
        ph = ((ph << 1) | 1) & full
        mh = (mh << 1) & full
        pv = mh | (~(xv | ph) & full)
        mv = ph & xv
    return score


def make_peq(seq):
    peq = {}
    for i, c in enumerate(seq):
        peq[c] = peq.get(c, 0) | (1 << i)
    return peq


def _selftest():
    import random
    rng = random.Random(1)
    for _ in range(300):
        a = [rng.randrange(4) for _ in range(rng.randrange(0, 90))]
        b = [rng.randrange(4) for _ in range(rng.randrange(0, 90))]
        d = list(range(len(b) + 1))
        for i, x in enumerate(a, 1):
            prev, d[0] = d[0], i
            for j, y in enumerate(b, 1):
                prev, d[j] = d[j], min(d[j] + 1, d[j - 1] + 1, prev + (x != y))
        assert levenshtein(make_peq(a), len(a), b) == d[len(b)], (a, b)


class Index:
    def __init__(self, funcs, ops):
        self.funcs = funcs
        vocab = {}
        for f in funcs:
            seq = []
            for addr in range(f['address'], f['address'] + f['size'] - f['size'] % 4, 4):
                seq.append(vocab.setdefault(ops.get(addr, '.word'), len(vocab)))
            f['seq'] = seq
        self.vocab = vocab
        self.hist = np.zeros((len(funcs), len(vocab)), dtype=np.int32)
        for i, f in enumerate(funcs):
            if f['seq']:
                np.add.at(self.hist[i], f['seq'], 1)
        self.lens = np.array([len(f['seq']) for f in funcs], dtype=np.int64)
        self.evaluations = 0

    def upper_bounds(self, i, cand):
        """Admissible similarity upper bound of function i against rows cand."""
        m = self.lens[i]
        n = self.lens[cand]
        l1 = np.abs(self.hist[cand] - self.hist[i]).sum(axis=1)
        lb = np.maximum(np.abs(n - m), (l1 + 1) // 2)
        mx = np.maximum(np.maximum(n, m), 1)
        return 1.0 - lb / mx

    def similarity(self, i, j, peq_cache):
        a = self.funcs[i]['seq']
        b = self.funcs[j]['seq']
        mx = max(len(a), len(b))
        if mx == 0:
            return 1.0
        if i not in peq_cache:
            peq_cache.clear()
            peq_cache[i] = make_peq(a)
        self.evaluations += 1
        return 1.0 - levenshtein(peq_cache[i], len(a), b) / mx

    def top(self, i, cand, k):
        ub = self.upper_bounds(i, cand)
        order = np.argsort(-ub, kind='stable')
        best = []  # (sim, tiebreak, j)
        peq = {}
        fi = self.funcs[i]
        for pos in order:
            j = int(cand[pos])
            if len(best) >= k and best[-1][0] >= ub[pos] - 1e-12:
                break
            s = self.similarity(i, j, peq)
            fj = self.funcs[j]
            tie = (fj['tu'] != fi['tu'], abs(fj['size'] - fi['size']), abs(fj['address'] - fi['address']))
            best.append((s, tie, j))
            best.sort(key=lambda x: (-x[0], x[1]))
            del best[k:]
        return [(s, j) for s, tie, j in best]

    def within(self, i, cand, threshold):
        if not len(cand):
            return []
        ub = self.upper_bounds(i, cand)
        out = []
        peq = {}
        for pos in np.nonzero(ub >= threshold - 1e-12)[0]:
            j = int(cand[pos])
            s = self.similarity(i, j, peq)
            if s >= threshold - 1e-12:
                out.append((s, j))
        return out


def build(a):
    t0 = time.time()
    funcs = load_functions()
    ops = opcode_map(a.original)
    idx = Index(funcs, ops)
    exact = np.array([i for i, f in enumerate(funcs) if f['exact']], dtype=np.int64)
    todo = [i for i, f in enumerate(funcs) if f['group'] in GAME and not f['exact']]
    todo_arr = np.array(todo, dtype=np.int64)
    entries = {}
    families = {i: [] for i in todo}
    for n, i in enumerate(todo):
        later = todo_arr[n + 1:]
        for s, j in idx.within(i, later, a.family):
            families[i].append((s, j))
            families[j].append((s, i))
    for i in todo:
        f = funcs[i]
        sib = []
        for s, j in idx.top(i, exact, a.top):
            g = funcs[j]
            sib.append(dict(name=g['name'], address=hex(g['address']), size=g['size'],
                            similarity=round(s, 4), same_tu=g['tu'] == f['tu'], tu=g['tu']))
        fam = sorted(families[i], key=lambda x: (-x[0], funcs[x[1]]['address']))
        entries[i] = dict(name=f['name'], address=hex(f['address']), size=f['size'], group=f['group'],
                          tu=f['tu'], instructions=len(f['seq']),
                          best_similarity=sib[0]['similarity'] if sib else 0.0,
                          siblings=sib,
                          family=[dict(name=funcs[j]['name'], address=hex(funcs[j]['address']),
                                       size=funcs[j]['size'], similarity=round(s, 4),
                                       same_tu=funcs[j]['tu'] == f['tu']) for s, j in fam])
    elapsed = time.time() - t0
    result = dict(
        generated_by='tools/similar.py',
        original=str(a.original.relative_to(ROOT)) if a.original.is_relative_to(ROOT) else str(a.original),
        method='opcode-only sequences (pinned objdump, mips:5900, no aliases); similarity = 1 - '
               'levenshtein/max(len); exact top-%d via admissible bound pruning; family = other unmatched '
               'game functions with similarity >= %s' % (a.top, a.family),
        counts=dict(unmatched_game_functions=len(todo), exact_functions=len(exact),
                    with_sibling_ge_0_9=sum(1 for e in entries.values() if e['best_similarity'] >= 0.9),
                    with_sibling_eq_1=sum(1 for e in entries.values() if e['best_similarity'] >= 1.0),
                    with_family=sum(1 for e in entries.values() if e['family']),
                    edit_distance_evaluations=idx.evaluations),
        runtime_seconds=round(elapsed, 1),
        functions=[entries[i] for i in sorted(todo, key=lambda i: funcs[i]['address'])])
    a.out.parent.mkdir(parents=True, exist_ok=True)
    a.out.write_text(json.dumps(result, indent=1) + '\n')
    print('%d unmatched game functions indexed against %d exact; %d with sibling >= 0.9, %d with family; '
          '%d edit distances; %.1fs -> %s (%d bytes)'
          % (len(todo), len(exact), result['counts']['with_sibling_ge_0_9'], result['counts']['with_family'],
             idx.evaluations, elapsed, a.out, a.out.stat().st_size))


def show(a):
    data = json.loads(a.out.read_text())
    for e in data['functions']:
        if e['name'] == a.show or e['address'] == a.show:
            print('%s %s size %d %s  best %.3f' % (e['name'], e['address'], e['size'], e['tu'], e['best_similarity']))
            for s in e['siblings']:
                print('  sibling %-40s %s size %5d sim %.3f%s' % (s['name'], s['address'], s['size'], s['similarity'],
                                                                 '  same TU' if s['same_tu'] else '  ' + s['tu']))
            for s in e['family']:
                print('  family  %-40s %s size %5d sim %.3f' % (s['name'], s['address'], s['size'], s['similarity']))
            return 0
    print('not in index (exact, library or unknown): ' + a.show)
    return 1


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--original', type=Path, default=ORIGINAL)
    ap.add_argument('--out', type=Path, default=ROOT / 'config/similar.json')
    ap.add_argument('--top', type=int, default=5)
    ap.add_argument('--family', type=float, default=0.9)
    ap.add_argument('--show', help='print the entry for a function name or 0x address')
    ap.add_argument('--selftest', action='store_true', help='check the edit distance against plain DP')
    a = ap.parse_args()
    a.original = a.original.resolve()
    if a.selftest:
        _selftest()
        print('levenshtein selftest ok')
        return 0
    if a.show:
        return show(a)
    _selftest()
    build(a)
    return 0


if __name__ == '__main__':
    sys.exit(main())
