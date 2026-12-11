#!/usr/bin/env python3
"""Validate tools/diff.py scores against tools/check.py verdicts.

Samples compiled legacy objects (slot worktree build/*.o and artifacts/**/*.o,
read-only), runs check.compare() under the profiles the unit plausibly used
(--relocate with the unit's bindings file, --relocate, raw) and keeps the first
profile check.py does not reject as INVALID. Collects N exact (MATCH) and M
MISMATCH function samples and asserts, for each one:

  * score == 0  <=>  check.py MATCH (same arguments);
  * the instruction-level score (no verdict-derived terms) is 0 exactly when
    the relocated function bytes are equal, and the "unexplained" fallback
    never fires, i.e. the score is computed, not copied from the verdict;
  * INVALID verdicts encountered along the way have score > 0.

It also mutates one owned-data byte of a relocated MATCH object (scratch copy)
to prove that a data-only difference gives score > 0 with owned_data_mismatch.

Usage: python3 tools/test_diff_score.py [--exact 50] [--mismatch 20] [--seed 5]
                                        [--report status/diff_validation.md]
"""
import argparse
import json
import random
import shutil
import struct
import sys
import tempfile
import time
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
ROOT = TOOLS.parent
sys.path.insert(0, str(TOOLS))
import check  # noqa: E402
import diff  # noqa: E402
import mips_reloc  # noqa: E402

ORIGINAL = ROOT / 'inputs/extracted/SLPM_620.05'
WORKTREES = ROOT.parent / 'dw2-worktrees'
INSTRUCTION_KEYS = ('inserted', 'deleted', 'opcode', 'register_only', 'immediate_only',
                    'register_and_immediate', 'reordered', 'unresolved_relocations')


def game_function_names():
    names = set()
    for line in (ROOT / 'functions.csv').read_text().splitlines()[1:]:
        parts = line.split(',')
        if len(parts) >= 5:
            names.add(parts[0])
    return names


def binding_candidates(obj):
    stem = obj.stem
    out = []
    for p in (obj.parent.parent / 'bindings' / (stem + '.json'),
              obj.parent / (stem + '_bindings.json'),
              obj.parent / (stem.split('.')[0] + '_bindings.json'),
              obj.parent.parent / 'bindings' / (stem.split('.')[0] + '.json')):
        if p.is_file() and p not in out:
            out.append(p)
    return out


def objects(rng):
    objs = sorted(WORKTREES.glob('slot-*/build/*.o')) + sorted((ROOT / 'artifacts').rglob('*.o'))
    now = time.time()
    objs = [o for o in objs if now - o.stat().st_mtime > 120]  # skip files being written
    rng.shuffle(objs)
    return objs


def verdict(obj, sym, relocate, bindings):
    try:
        code, res = check.compare(ORIGINAL, obj, sym, None, None, relocate, bindings)
    except (ValueError, OSError, struct.error) as exc:
        code, res = 2, dict(status='INVALID', error=str(exc))
    return res


def evaluate(obj, sym, relocate, bindings, bpath):
    res = diff.run_diff(obj, sym, ORIGINAL, None, relocate, bindings)
    cats = res['categories']
    status = res['verdict']['status']
    inst_score = sum(diff.WEIGHTS[k] * cats.get(k, 0) for k in INSTRUCTION_KEYS)
    bytes_equal = (status != 'INVALID' and 'first_difference_offset' not in res['verdict']
                   and res['verdict'].get('original_size') == res['verdict'].get('compiled_size'))
    ok = ((res['score'] == 0) == (status == 'MATCH')) and cats.get('unexplained', 0) == 0
    if status != 'INVALID':
        ok = ok and ((inst_score == 0) == bytes_equal)
    return dict(object=str(obj), symbol=sym, relocate=relocate, bindings=str(bpath) if bpath else None,
                status=status, score=res['score'], instruction_score=inst_score,
                categories={k: v for k, v in cats.items() if v}, ok=ok)


def data_mutation_cases(match_samples):
    """Flip one byte of an owned data section (and, separately, of an owned
    .lit4/.lit8 literal) in a scratch copy of a relocated MATCH object."""
    cases = {}
    for s in match_samples:
        if not s['relocate'] or len(cases) == 2:
            continue
        bindings = json.loads(Path(s['bindings']).read_text()) if s['bindings'] else None
        res = verdict(Path(s['object']), s['symbol'], True, bindings)
        obj = check.Elf(Path(s['object']))
        names = [mips_reloc.section_name(obj, i) for i in range(len(obj.sections))]
        owned = [r['section'] for r in res.get('owned_data', []) if r['size']]
        lits = [n for n in ('.lit4', '.lit8') if n in names and obj.sections[names.index(n)][5]]
        for kind, secs in (('data', [x for x in owned if not x.startswith('.lit')]), ('literal', lits)):
            if kind in cases or not secs:
                continue
            idx = names.index(secs[0])
            if obj.sections[idx][1] != 1:
                continue
            tmpdir = Path(tempfile.mkdtemp(prefix='diffscore'))
            try:
                mutated = tmpdir / 'mutated.o'
                shutil.copy(s['object'], mutated)
                raw = bytearray(mutated.read_bytes())
                raw[obj.sections[idx][4]] ^= 0x5a
                mutated.write_bytes(bytes(raw))
                r = evaluate(mutated, s['symbol'], True, bindings, s['bindings'])
            finally:
                shutil.rmtree(tmpdir, ignore_errors=True)
            if r['status'] == 'MATCH':
                continue  # flipped byte not actually used by this function
            r['object'] = s['object'] + ' (owned %s byte 0 flipped)' % secs[0]
            key = 'owned_data_mismatch' if kind == 'data' else 'literal_mismatch'
            r['ok'] = r['ok'] and r['categories'].get(key, 0) > 0
            cases[kind] = r
    return list(cases.values())


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--exact', type=int, default=50)
    ap.add_argument('--mismatch', type=int, default=20)
    ap.add_argument('--seed', type=int, default=5)
    ap.add_argument('--per-object', type=int, default=2)
    ap.add_argument('--report', type=Path)
    a = ap.parse_args()
    rng = random.Random(a.seed)
    names = game_function_names()
    matches, mismatches, invalids = [], [], []
    seen = set()
    t0 = time.time()
    for obj in objects(rng):
        if len(matches) >= a.exact and len(mismatches) >= a.mismatch:
            break
        try:
            syms = [n for n in check.Elf(obj).function_names() if n in names]
        except (ValueError, OSError, struct.error):
            continue
        rng.shuffle(syms)
        taken = 0
        for sym in syms:
            if taken >= a.per_object or sym in seen:
                continue
            profiles = [(True, json.loads(b.read_text()), b) for b in binding_candidates(obj)]
            profiles += [(True, None, None), (False, None, None)]
            chosen = None
            for relocate, bindings, bpath in profiles:
                res = verdict(obj, sym, relocate, bindings)
                if res['status'] != 'INVALID':
                    chosen = (relocate, bindings, bpath, res['status'])
                    break
                if len(invalids) < 10 and (relocate, bpath) == (False, None):
                    invalids.append(evaluate(obj, sym, relocate, bindings, bpath))
            if not chosen:
                continue
            relocate, bindings, bpath, status = chosen
            bucket = matches if status == 'MATCH' else mismatches
            quota = a.exact if status == 'MATCH' else a.mismatch
            if len(bucket) >= quota:
                continue
            bucket.append(evaluate(obj, sym, relocate, bindings, bpath))
            seen.add(sym)
            taken += 1
    mutations = data_mutation_cases(matches)
    elapsed = time.time() - t0
    allrows = matches + mismatches + invalids + mutations
    failures = [r for r in allrows if not r['ok']]
    passed = (len(matches) >= a.exact and len(mismatches) >= a.mismatch and not failures)
    print('exact samples %d/%d, mismatch samples %d/%d, invalid samples %d, data mutations %d, failures %d, %.1fs'
          % (len(matches), a.exact, len(mismatches), a.mismatch, len(invalids), len(mutations),
             len(failures), elapsed))
    for r in failures:
        print('FAIL', json.dumps(r))
    if a.report:
        write_report(a, matches, mismatches, invalids, mutations, failures, passed, elapsed)
    print('PASS' if passed else 'FAIL')
    return 0 if passed else 1


def rel(p):
    p = str(p)
    for base in (str(ROOT) + '/', str(ROOT.parent) + '/'):
        if p.startswith(base):
            return p[len(base):]
    return p


def write_report(a, matches, mismatches, invalids, mutations, failures, passed, elapsed):
    L = ['# diff.py score validation', '',
         'Generated by `python3 tools/test_diff_score.py --exact %d --mismatch %d --seed %d --report %s`.'
         % (a.exact, a.mismatch, a.seed, rel(a.report)), '',
         'Result: **%s**. %d exact + %d mismatch samples (plus %d INVALID and %d owned-data/literal mutations), '
         '%d failures, %.1f s.' % ('PASS' if passed else 'FAIL', len(matches), len(mismatches), len(invalids),
                                   len(mutations), len(failures), elapsed), '',
         'Assertions per sample: `score == 0` iff check.py MATCH (same object, symbol, --relocate, bindings); '
         'instruction-level score is 0 iff the relocated bytes are equal; the `unexplained` fallback never fires.', '',
         'Objects come from the legacy slot worktrees (`dw2-worktrees/slot-*/build`) and `artifacts/`, read-only. '
         'Profile per sample: first of (--relocate + unit bindings file, --relocate, raw) that check.py does not '
         'reject as INVALID.', '']

    def table(title, rows):
        L.extend(['## ' + title, '', '| object | symbol | reloc | check.py | score | categories | ok |',
                  '|---|---|---|---|---:|---|---|'])
        for r in rows:
            cats = ', '.join('%s=%s' % kv for kv in r['categories'].items())
            L.append('| %s | %s | %s | %s | %d | %s | %s |' % (rel(r['object']), r['symbol'],
                     ('yes+bindings' if r['bindings'] else 'yes') if r['relocate'] else 'no',
                     r['status'], r['score'], cats, 'ok' if r['ok'] else 'FAIL'))
        L.append('')
    table('Exact (MATCH) samples', matches)
    table('Mismatch samples', mismatches)
    if invalids:
        table('INVALID samples (raw profile rejected by check.py)', invalids)
    if mutations:
        table('Owned-data / literal mutations (synthetic, scratch copies)', mutations)
    a.report.parent.mkdir(parents=True, exist_ok=True)
    a.report.write_text('\n'.join(L) + '\n')


def test_diff_score():
    sys.argv = [sys.argv[0]]
    assert main() == 0


if __name__ == '__main__':
    sys.exit(main())
