#!/usr/bin/env python3
"""Rebuild every known unit from source and recount exact functions.

Unit sources (all rebuilt from scratch on every run, objects under build/verify/):
  * legacy  - config/units.json (tools/recover_units.py): slot-worktree sources, tier exact.
  * wave    - <tree>/src/**/<name>.unit.json sidecars next to <name>.c|.cpp, for every --tree
              (repeatable; default: this repository). Tier/state come from the sidecar.
  * sdk     - the SDK-assisted units of tools/rebuild_sdk_assisted.py (build/sdk_rebuild/results.json):
              original source with its sdk_*.h include lines redirected to include/ee_macros.h,
              tier exact-macro, compliant helpers only.

Each unit is compiled with tools/ee-gcc/compile.py (or, for sources with preprocessor directives,
with the tree's tools/cc.py), then tools/check.py checks every function the unit claims. Only a
fresh MATCH printed by check.py counts; stored checker JSON is never read. Writes
status/ledger.json and status/progress.json. Nothing is written into worktrees.
"""
import argparse
import collections
import concurrent.futures as cf
import csv
import datetime
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ORIGINAL = ROOT / 'inputs/extracted/SLPM_620.05'
COMPILE = ROOT / 'tools/ee-gcc/compile.py'
CHECK = ROOT / 'tools/check.py'
TOOLCHAIN = ROOT / 'tools/ee-gcc'
SRC_EXT = {'.c': 'c', '.cpp': 'c++', '.cc': 'c++', '.cxx': 'c++'}
TIER_RANK = {'exact': 0, 'exact-macro': 1, 'exact-asm': 2}
DIRECTIVE = re.compile(r'^\s*#\s*(include|define|if|ifdef|ifndef|undef|pragma)\b', re.M)
SDK_INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"\s*$')


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def safe(uid):
    return re.sub(r'[^A-Za-z0-9_.+-]+', '_', uid)[-100:] + '.' + hashlib.sha1(uid.encode()).hexdigest()[:10]


def strip_check_flags(flags):
    """Keep only the comparison-mode flags of a recorded check.py command line."""
    out, bindings = [], None
    i = 0
    flags = [str(x) for x in flags]
    while i < len(flags):
        x = flags[i]
        if x in ('--all',):
            i += 1
        elif x in ('--original', '--object', '--symbol', '--original-address', '--address-map', '--object-symbol'):
            i += 2
        elif x.split('=', 1)[0] in ('--original', '--object', '--symbol', '--original-address', '--address-map', '--object-symbol'):
            i += 1
        elif x == '--bindings':
            bindings = flags[i + 1] if i + 1 < len(flags) else None
            i += 2
        elif x.startswith('--bindings='):
            bindings = x.split('=', 1)[1]
            i += 1
        else:
            out.append(x)
            i += 1
    return out, bindings


# ---------------------------------------------------------------- unit loaders

def load_legacy(path, trees_override):
    if not path.exists():
        return [], ['legacy units file missing: %s' % path]
    doc = json.loads(path.read_text())
    trees = (trees_override or (ROOT / doc['worktrees'])).resolve()
    units = []
    for u in doc['units']:
        slot_dir = trees / ('slot-' + u['slot'])
        b = u['check'].get('bindings')
        units.append(dict(
            id='legacy:' + u['id'], kind='legacy', tier='exact', claim='exact', root=str(trees),
            source=slot_dir / u['source'], source_sha256=u.get('source_sha256'),
            build=dict(tool='compile', args=list(u['compile_args'])),
            check=(['--relocate'] if u['check'].get('relocate') else []),
            bindings=(trees / ('slot-' + b['slot']) / b['path']) if b else None,
            bindings_sha256=b.get('sha256') if b else None,
            functions=[int(f['address'], 0) for f in u['functions']]))
    return units, []


def load_wave(tree, inventory):
    """<tree>/src/**/<name>.unit.json sidecars."""
    tree = tree.resolve()
    units, warnings = [], []
    label = tree.name if tree != ROOT else 'main'
    for side in sorted((tree / 'src').rglob('*.unit.json')):
        rel = side.relative_to(tree)
        try:
            d = json.loads(side.read_text())
        except (ValueError, OSError) as e:
            warnings.append('%s: unreadable sidecar (%s)' % (rel, type(e).__name__))
            continue
        stem = side.name[:-len('.unit.json')]
        srcs = [side.with_name(stem + ext) for ext in SRC_EXT if side.with_name(stem + ext).is_file()]
        if isinstance(d.get('source'), str):
            srcs = [side.parent / d['source']]
        if len(srcs) != 1:
            warnings.append('%s: expected exactly one source next to the sidecar, found %d' % (rel, len(srcs)))
            continue
        src = srcs[0]
        try:
            funcs = [int(x, 0) if isinstance(x, str) else int(x) for x in d.get('functions', [])]
        except (TypeError, ValueError):
            warnings.append('%s: bad functions list' % rel)
            continue
        compile_flags = [str(x) for x in d.get('compile', [])]
        if SRC_EXT[src.suffix] == 'c++' and not any(x == 'c++' or x == '--language=c++' for x in compile_flags):
            compile_flags = ['--language', 'c++'] + compile_flags
        check_flags, b_in_flags = strip_check_flags(d.get('check', []))
        b = d.get('bindings') or b_in_flags
        tier = d.get('tier') or 'exact'
        state = d.get('state') or 'exact'
        cc = tree / 'tools/cc.py'
        directive = bool(DIRECTIVE.search(src.read_text(errors='replace')))
        units.append(dict(
            id='%s:%s' % (label, src.relative_to(tree)), kind='wave', tier=tier if tier in TIER_RANK else 'exact',
            claim=state, score=d.get('score'), root=str(tree), source=src, sidecar=str(rel),
            build=dict(tool='cc' if directive else 'compile', cc=str(cc if cc.exists() else ROOT / 'tools/cc.py'),
                       compile=str(tree / 'tools/ee-gcc/compile.py' if (tree / 'tools/ee-gcc/compile.py').exists() else COMPILE),
                       args=compile_flags, cwd=str(tree)),
            check=check_flags, bindings=(tree / b) if b else None, functions=funcs))
        if tier not in TIER_RANK:
            warnings.append('%s: unknown tier %r treated as exact' % (rel, tier))
    return units, warnings


def load_sdk(results_path):
    if not results_path.exists():
        return [], ['SDK-assisted results missing: %s (run tools/rebuild_sdk_assisted.py)' % results_path]
    units, warnings = [], []
    art = ROOT / 'artifacts/sdk_assisted/dw2-sdk-matching'
    for rec in json.loads(results_path.read_text()):
        if rec.get('status') != 'DONE' or not rec.get('compliant_helpers') or not rec.get('profile'):
            continue
        funcs = [f for f in rec['functions'] if rec.get('ee', {}).get(f['symbol'])]
        if not funcs:
            continue
        compiler, assembler, small = rec['profile']
        src = ROOT / rec['source']
        pdir = art / os.path.dirname(rec['proof'])
        hint = rec.get('hint') or {}
        units.append(dict(
            id='sdk:' + rec['proof'], kind='sdk', tier='exact-macro', claim='exact', root=str(ROOT), source=src,
            build=dict(tool='sdk', include=[str(pdir)], defines=list(rec.get('defines', [])),
                       args=['--small-data', str(small), '--compiler-version', compiler, '--assembler-version', assembler]),
            check=['--relocate'], bindings=(pdir / hint['bindings']) if hint.get('bindings') else None,
            functions=[int(f['address'], 0) for f in funcs]))
    return units, warnings


# ---------------------------------------------------------------- build + check

def build(unit, out):
    """Compile one unit into out/obj; returns (object path, error)."""
    src = Path(unit['source'])
    obj = out / 'obj' / (safe(unit['id']) + '.o')
    obj.parent.mkdir(parents=True, exist_ok=True)
    b = unit['build']
    env = dict(os.environ)
    if b['tool'] == 'compile':
        cmd = [sys.executable, b.get('compile', str(COMPILE)), str(src), '-o', str(obj)] + b['args']
    elif b['tool'] == 'cc':
        cmd = [sys.executable, b['cc'], str(src), '-o', str(obj)] + b['args']
    else:  # sdk: redirect the sdk_*.h include lines to ee_macros.h in a copy, then tools/cc.py
        copy = out / 'sdk' / safe(unit['id']) / src.name
        copy.parent.mkdir(parents=True, exist_ok=True)
        lines = src.read_text().splitlines(keepends=True)
        copy.write_text(''.join('#include "ee_macros.h"\n' if (SDK_INCLUDE.match(l) and os.path.basename(SDK_INCLUDE.match(l).group(1)).startswith('sdk_')) else l
                                for l in lines))
        cmd = [sys.executable, str(ROOT / 'tools/cc.py'), str(copy), '-o', str(obj)]
        for d in b['include']:
            cmd += ['-I', d]
        for d in b['defines']:
            cmd += ['-D', d]
        cmd += b['args']
    if b['tool'] in ('cc', 'compile') and not (Path(b.get('compile', COMPILE)).parent / 'qemu-i386').exists():
        env['DW2_EE_TOOLCHAIN'] = str(TOOLCHAIN)   # worktrees carry compile.py but not the binaries
    if b['tool'] == 'cc':
        env.setdefault('DW2_EE_TOOLCHAIN', str(TOOLCHAIN))
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=str(out), env=env)
    if r.returncode != 0 or not obj.exists():
        return None, 'compile failed (exit %d): %s' % (r.returncode, (r.stderr or r.stdout).strip()[-400:])
    return obj, None


def check_unit(unit, out, inventory):
    t0 = time.time()
    res = dict(id=unit['id'], functions={}, warnings=[], error=None)
    src = Path(unit['source'])
    if not src.is_file():
        res['error'] = 'source missing: %s' % src
        return res
    if unit.get('source_sha256') and sha256(src) != unit['source_sha256']:
        res['warnings'].append('source changed since recovery (sha256 differs)')
    obj, err = build(unit, out)
    if err:
        res['error'] = err
        return res
    args = list(unit['check'])
    if unit.get('bindings'):
        bp = Path(unit['bindings'])
        if not bp.is_file():
            res['error'] = 'bindings missing: %s' % bp
            return res
        if unit.get('bindings_sha256') and sha256(bp) != unit['bindings_sha256']:
            res['warnings'].append('bindings changed since recovery (sha256 differs)')
        args += ['--bindings', str(bp)]
    # one invocation per round; a name appears at most once per round (statics that share a
    # name in the original are checked against each claimed address separately)
    by_name = collections.defaultdict(list)
    for a in unit['functions']:
        if a in inventory:
            by_name[inventory[a]['name']].append(a)
        else:
            res['functions'][a] = 'INVALID address not in functions.csv'
    rounds = []
    for name, addrs in sorted(by_name.items()):
        for k, a in enumerate(addrs):
            while len(rounds) <= k:
                rounds.append({})
            rounds[k][name] = a
    for k, batch in enumerate(rounds):
        mp = out / 'maps' / ('%s.%d.json' % (safe(unit['id']), k))
        mp.parent.mkdir(parents=True, exist_ok=True)
        mp.write_text(json.dumps({n: hex(a) for n, a in batch.items()}, sort_keys=True))
        cmd = [sys.executable, str(CHECK), '--original', str(ORIGINAL), '--object', str(obj), '--address-map', str(mp)] + args
        for n in sorted(batch):
            cmd += ['--symbol', n]
        r = subprocess.run(cmd, capture_output=True, text=True)
        try:
            doc = json.loads(r.stdout)
        except ValueError:
            doc = {}
        rows = doc['functions'] if 'functions' in doc else ([doc] if 'symbol' in doc else [])
        seen = set()
        for row in rows:
            n = row.get('symbol')
            if n not in batch:
                continue
            a = batch[n]
            ok = (row.get('status') == 'MATCH' and isinstance(row.get('original_address'), str)
                  and int(row['original_address'], 0) == a and row.get('compiled_size') == row.get('original_size'))
            res['functions'][a] = 'MATCH' if ok else (row.get('status') or 'INVALID') + (
                (' ' + row['error']) if row.get('error') else (' @' + row['first_difference_offset'] if row.get('first_difference_offset') else ''))
            seen.add(n)
        for n, a in batch.items():
            if n not in seen:
                res['functions'][a] = 'INVALID checker produced no result (exit %d) %s' % (
                    r.returncode, (doc.get('error') or r.stderr or '').strip()[-200:])
    res['seconds'] = round(time.time() - t0, 2)
    return res


# ---------------------------------------------------------------- main

def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--units', type=Path, default=ROOT / 'config/units.json', help='legacy units (tools/recover_units.py)')
    ap.add_argument('--worktrees', type=Path, help='legacy slot worktrees (default: the units file "worktrees" entry)')
    ap.add_argument('--tree', type=Path, action='append', default=[],
                    help='tree whose src/**/*.unit.json units are built (repeatable; default: this repository)')
    ap.add_argument('--sdk-results', type=Path, default=ROOT / 'build/sdk_rebuild/results.json')
    ap.add_argument('--no-legacy', action='store_true')
    ap.add_argument('--no-sdk', action='store_true')
    ap.add_argument('--jobs', type=int, default=3, help='parallel units (capped at 3)')
    ap.add_argument('--out', type=Path, default=ROOT / 'build/verify')
    ap.add_argument('--status', type=Path, default=ROOT / 'status')
    a = ap.parse_args()
    t0 = time.time()
    out = a.out.resolve()
    inventory = {int(r['address'], 0): r for r in csv.DictReader(open(ROOT / 'functions.csv'))}
    exclusions = json.loads((ROOT / 'config/excluded_matches.json').read_text())
    excluded = {int(k, 0): v for k, v in exclusions.items()}
    tu = {}
    for unit in json.loads((ROOT / 'config/tu_map.json').read_text())['units']:
        for f in unit['functions']:
            tu[int(f['address'], 0)] = (unit['tu'], unit['group'])

    units, warnings = [], []
    if not a.no_legacy:
        u, w = load_legacy(a.units, a.worktrees)
        units += u; warnings += w
    for tree in (a.tree or [ROOT]):
        u, w = load_wave(tree, inventory)
        units += u; warnings += w
    if not a.no_sdk:
        u, w = load_sdk(a.sdk_results)
        units += u; warnings += w
    ids = collections.Counter(u['id'] for u in units)
    dup = sorted(i for i, n in ids.items() if n > 1)
    if dup:
        sys.exit('duplicate unit ids: %s' % ', '.join(dup[:10]))
    for u in units:
        if str(out).startswith(u['root'].rstrip('/') + '/') and Path(u['root']) != ROOT:
            sys.exit('refusing to write build output inside %s' % u['root'])
    if out.exists():
        shutil.rmtree(out)
    out.mkdir(parents=True)

    results = {}
    with cf.ThreadPoolExecutor(max(1, min(a.jobs, 3))) as ex:
        futs = [ex.submit(check_unit, u, out, inventory) for u in units]
        for n, f in enumerate(cf.as_completed(futs), 1):
            r = f.result()
            results[r['id']] = r
            if n % 100 == 0:
                print('%d/%d units, %.0f s' % (n, len(units), time.time() - t0), file=sys.stderr, flush=True)

    # ---------------- per-function state: fresh MATCH only; best tier wins (exact > exact-macro)
    best = {}            # addr -> (tier, unit id)
    nonmatching = {}     # addr -> (unit id, score)
    failures, unexpected = [], []
    for u in units:
        r = results[u['id']]
        for w in r['warnings']:
            warnings.append('%s: %s' % (u['id'], w))
        for addr in u['functions']:
            o = inventory.get(addr)
            sym = o['name'] if o else None
            if u['claim'] != 'exact':
                if not r['error'] and r['functions'].get(addr) == 'MATCH':
                    unexpected.append(dict(address=hex(addr), symbol=sym, unit=u['id'], note='claimed %s but check.py reports MATCH' % u['claim']))
                if addr not in nonmatching:
                    nonmatching[addr] = (u['id'], u.get('score'), 'compile failed' if r['error'] else None)
                continue
            st = r['error'] or r['functions'].get(addr, 'INVALID not checked')
            if not o:
                failures.append(dict(address=hex(addr), symbol=None, unit=u['id'], tier=u['tier'], reason='address not in functions.csv'))
            elif addr in excluded:
                continue
            elif st == 'MATCH':
                cur = best.get(addr)
                if cur is None or TIER_RANK[u['tier']] < TIER_RANK[cur[0]]:
                    best[addr] = (u['tier'], u['id'])
            else:
                failures.append(dict(address=hex(addr), symbol=sym, unit=u['id'], tier=u['tier'], reason=st))
    # a claim that failed in one unit but is exact through another is not a lost function
    lost = [f for f in failures if int(f['address'], 0) not in best]

    states = ('exact', 'exact-macro', 'exact-asm', 'nonmatching', 'todo')
    def blank():
        d = dict(functions=0, bytes=0)
        for s in states:
            d[s.replace('-', '_') + '_functions'] = 0
            d[s.replace('-', '_') + '_bytes'] = 0
        return d
    groups = collections.OrderedDict((g, blank()) for g in ('game_c', 'game_cpp', 'library'))
    overall, game = blank(), blank()
    ledger = []
    for addr in sorted(inventory):
        r = inventory[addr]
        name, group = tu.get(addr, (None, 'unmapped'))
        size = int(r['size'])
        if addr in best:
            state, unit = best[addr][0], best[addr][1]
        elif addr in nonmatching:
            state, unit = 'nonmatching', nonmatching[addr][0]
        else:
            state, unit = 'todo', None
        row = dict(address=hex(addr), symbol=r['name'], size=size, tu=name, group=group, state=state, unit=unit)
        if state == 'nonmatching' and nonmatching[addr][1] is not None:
            row['score'] = nonmatching[addr][1]
        if addr in excluded:
            row['excluded'] = excluded[addr].get('reason') if isinstance(excluded[addr], dict) else str(excluded[addr])
        ledger.append(row)
        for d in [groups.setdefault(group, blank()), overall] + ([game] if group in ('game_c', 'game_cpp') else []):
            d['functions'] += 1
            d['bytes'] += size
            d[state.replace('-', '_') + '_functions'] += 1
            d[state.replace('-', '_') + '_bytes'] += size
    for d in list(groups.values()) + [overall, game]:
        d['exact_percent_bytes'] = round(100.0 * d['exact_bytes'] / d['bytes'], 3) if d['bytes'] else 0.0
        d['exact_or_macro_percent_bytes'] = round(100.0 * (d['exact_bytes'] + d['exact_macro_bytes']) / d['bytes'], 3) if d['bytes'] else 0.0
        d['byte_matched_percent_bytes'] = round(100.0 * (d['exact_bytes'] + d['exact_macro_bytes'] + d['exact_asm_bytes']) / d['bytes'], 3) if d['bytes'] else 0.0
    by_kind = collections.OrderedDict()
    for u in units:
        k = by_kind.setdefault(u['kind'], dict(units=0, units_failed=0, claimed_functions=0, counted_functions=0))
        k['units'] += 1
        k['units_failed'] += bool(results[u['id']]['error'])
        k['claimed_functions'] += len(u['functions']) if u['claim'] == 'exact' else 0
    for addr, (tier, uid) in best.items():
        kind = next(u['kind'] for u in units if u['id'] == uid)
        by_kind[kind]['counted_functions'] += 1
    # Functions whose counting unit is built with a reconstructed toolchain profile (tools/ee-gcc-src,
    # status/toolchain_b.md): still byte-identical MATCHes, reported separately so the dependence is visible.
    RTC = ('2.9-ee-990721-divnop', '2.9-ee-990721-shortloop',
           '2.9-ee-990721-shortloop-recount', '2.9-ee-990721-olddor',
           '2.9-ee-990721-divnop-olddor', '2.9-ee-990721-divnop-1104', '2.9-ee-990721-divnop-1104-easm',
           '2.9-ee-990721-divnop-1104-easmdel', '2.9-ee-990721-divnop-1104-eglue',
           '2.9-ee-990721-divnop-1104-eglue-easm', '2.9-ee-990721-divnop-1104-edetach',
           '2.9-ee-990721-divnop-1104-edetach-easm', '2.9-ee-990721-divnop-1104-edetach-easmdel',
           '2.9-ee-991111-01-swap')
    by_id = {u['id']: u for u in units}
    sizes = {a: int(r['size']) for a, r in inventory.items()}
    rtc = dict(functions=0, bytes=0, by_profile={})
    for addr, (tier, uid) in best.items():
        args = by_id[uid].get('build', {}).get('args', []) or []
        used = sorted(p for p in RTC if p in args)
        if used:
            rtc['functions'] += 1
            rtc['bytes'] += sizes.get(addr, 0)
            for p in used:
                rtc['by_profile'][p] = rtc['by_profile'].get(p, 0) + 1
    now = datetime.datetime.now(datetime.timezone.utc).isoformat(timespec='seconds')
    progress = dict(
        generated_utc=now,
        verification='every unit compiled fresh from source; a function counts only if tools/check.py prints MATCH '
                     'for it from that object; stored checker output is not used. exact-macro = MATCH through '
                     'include/ee_macros.h; exact-asm = MATCH from a documented whole-function asm body (original was hand-written asm); both reported separately and never mixed into exact.',
        trees=[str(t.resolve()) for t in (a.tree or [ROOT])],
        units=len(units), units_by_kind=by_kind,
        units_failed=sorted(i for i, r in results.items() if r['error']),
        overall=overall, game=game, groups=groups,
        failed_claims=lost, failed_claims_covered_elsewhere=len(failures) - len(lost),
        unexpected_matches=unexpected,
        excluded=[dict(address=hex(k), symbol=(v.get('symbol') if isinstance(v, dict) else None) or inventory.get(k, {}).get('name'),
                       reason=v.get('reason') if isinstance(v, dict) else str(v)) for k, v in sorted(excluded.items())],
        reconstructed_toolchain=rtc,
        warnings=warnings, seconds=round(time.time() - t0, 1))
    a.status.mkdir(parents=True, exist_ok=True)
    (a.status / 'ledger.json').write_text(json.dumps(dict(generated_utc=now, functions=ledger), indent=1) + '\n')
    (a.status / 'progress.json').write_text(json.dumps(progress, indent=2) + '\n')
    print(json.dumps(dict(exact_functions=overall['exact_functions'], exact_bytes=overall['exact_bytes'],
                          exact_macro_functions=overall['exact_macro_functions'], exact_macro_bytes=overall['exact_macro_bytes'],
                          exact_asm_functions=overall['exact_asm_functions'], exact_asm_bytes=overall['exact_asm_bytes'],
                          nonmatching_functions=overall['nonmatching_functions'], failed_claims=len(lost),
                          units=len(units), seconds=progress['seconds'])))
    return 0 if not lost else 1


if __name__ == '__main__':
    sys.exit(main())
