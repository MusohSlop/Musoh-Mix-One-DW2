#!/usr/bin/env python3
"""Check committed main-wave changes since a caller-selected fully verified baseline.

Usage: tools/check_changed.py --base CHECKPOINT_COMMIT --out EMPTY_SCRATCH_DIR
The caller must supply a baseline that passed a full verify_all.py run. This does
not refresh the ledger, verify unchanged units, or replace full verification when
shared inputs change. JSON goes to stdout and OUT/report.json; exit 2 means full
verification is required, exit 1 means a check failed, and exit 0 means success.
"""
import argparse
import csv
import json
import os
import re
from pathlib import Path, PurePosixPath
import subprocess
import sys
from types import SimpleNamespace

import verify_all as verify

ROOT = Path(__file__).resolve().parent.parent
SELF = 'tools/check_changed.py'
HEADERS = {'.h', '.hh', '.hpp', '.hxx', '.inc', '.inl'}
EXACT = set(verify.TIER_RANK)


class FullVerification(ValueError):
    pass


def git(*args):
    return subprocess.check_output(['git', '-C', str(ROOT), *args]).decode()


def notes(path):
    p = PurePosixPath(path)
    return (path == SELF or path == 'progress.json' or
            p.parts[0] in {'docs', 'status', 'bootstrap_notes', 'wave'} or
            (p.suffix in {'.md', '.txt'} and p.parts[0] not in
             {'src', 'include', 'tools', 'config', 'inputs', 'legacy', 'artifacts'}))


def local_path(path):
    p = PurePosixPath(path)
    if p.is_absolute() or '..' in p.parts or not p.parts or p.parts[0] != 'src':
        raise FullVerification('unsupported wave dependency: ' + str(path))
    return str(p)


def metadata(paths, read):
    """Read Git-side ownership without checking out or building the baseline."""
    result = {}
    for side in sorted(p for p in paths if p.startswith('src/') and p.endswith('.unit.json')):
        d = json.loads(read(side))
        stem = side[:-len('.unit.json')]
        sources = [stem + ext for ext in verify.SRC_EXT if stem + ext in paths]
        if 'source' in d:
            sources = [local_path(str(PurePosixPath(side).parent / d['source']))]
        if len(sources) != 1 or sources[0] not in paths:
            raise FullVerification('missing or ambiguous source: ' + side)
        if PurePosixPath(sources[0]).suffix not in verify.SRC_EXT:
            raise FullVerification('unsupported source: ' + sources[0])
        if verify.region_only(d):
            # a region-only unit (tools/verify_all.py region_only): not in the Japanese build, owns no Japanese
            # function; docs/wf/gate.py step 8 checks it against the region executable
            result[side] = dict(source=sources[0], functions=[], bindings=None, region_only=True,
                                region_files=sorted(local_path(v) for k, v in d.items() if k.startswith('bindings_')
                                                    and k != 'bindings_sha256' and isinstance(v, str)))
            continue
        funcs = [int(f, 0) if isinstance(f, str) else int(f) for f in d['functions']]
        if not funcs or len(set(funcs)) != len(funcs):
            raise FullVerification('empty or duplicate function ownership: ' + side)
        flags, flag_binding = verify.strip_check_flags(d.get('check', []))
        # Additional checker modes / include paths need dependency analysis first: such a unit is refused only when a
        # change selects it (affected_units), so one migrated legacy unit (e.g. "check": []) does not block every gate.
        unsupported = flags != ['--relocate'] or any(x == '-I' or x.startswith('-I') or
                                                     'include' in x for x in d.get('compile', []))
        binding = d.get('bindings') or flag_binding
        binding = local_path(binding) if binding else None
        if binding and binding not in paths:
            raise FullVerification('missing bindings: ' + binding)
        state, tier = d.get('state', 'exact'), d.get('tier', 'exact')
        if state not in {'exact', 'nonmatching'} or tier not in EXACT:
            raise FullVerification('unsupported claim: ' + side)
        # a region's bindings override (sidecar "bindings_<region>", e.g. bindings_us) belongs to its unit too
        result[side] = dict(source=sources[0], functions=funcs, bindings=binding,
                            state=state, tier=tier, unsupported=unsupported,
                            region_files=sorted(local_path(v) for k, v in d.items() if k.startswith('bindings_')
                                                and k != 'bindings_sha256' and isinstance(v, str)))
    return result


def ownership(units):
    owners = {}
    for side, unit in units.items():
        for addr in unit['functions']:
            owners.setdefault(addr, set()).add(side)
    return owners


def select(base):
    if subprocess.run(['git', '-C', str(ROOT), 'merge-base', '--is-ancestor', base, 'HEAD'],
                      capture_output=True).returncode:
        raise FullVerification('--base must be an ancestor of HEAD')
    dirty = set(git('diff', '--name-only', '-z', 'HEAD').split('\0')) - {''}
    untracked = set(git('ls-files', '--others', '--exclude-standard', '-z').split('\0')) - {''}
    ignored = set(git('ls-files', '--others', '--ignored', '--exclude-standard', '-z',
                      '--', 'src/', 'include/').split('\0')) - {''}
    build_suffixes = HEADERS | set(verify.SRC_EXT) | {'.s', '.asm', '.i', '.ii'}
    ignored_inputs = {p for p in ignored if PurePosixPath(p).suffix.lower() in build_suffixes
                      or p.endswith(('.unit.json', '.bindings.json'))}
    relevant = sorted(p for p in dirty | untracked | ignored_inputs
                      if not notes(p) or PurePosixPath(p).suffix in HEADERS)
    if relevant:
        raise FullVerification('dirty or untracked build input; commit changes or run full verification: ' + ', '.join(relevant))
    before_paths = set(git('ls-tree', '-r', '--name-only', '-z', base).split('\0')) - {''}
    paths = set(git('ls-tree', '-r', '--name-only', '-z', 'HEAD').split('\0')) - {''}
    before = metadata(before_paths, lambda p: git('show', base + ':' + p))
    current = metadata(paths, lambda p: (ROOT / p).read_text())
    tokens = git('diff', '--name-status', '--no-renames', '-z', base, 'HEAD').split('\0')
    changed = []
    for kind, path in zip(tokens[0::2], tokens[1::2]):
        if PurePosixPath(path).suffix in HEADERS:
            raise FullVerification('shared header/include changed: ' + path)
        if notes(path):
            continue
        if kind not in {'A', 'M'}:
            raise FullVerification('deletion, rename, or structural change: ' + path)
        if not path.startswith('src/'):
            raise FullVerification('shared build/checker, inventory, toolchain, or other input changed: ' + path)
        if git('ls-tree', 'HEAD', '--', path).split()[0] != '100644':
            raise FullVerification('unsupported file mode: ' + path)
        changed.append(path)
    old_owners, new_owners = ownership(before), ownership(current)
    if old_owners != new_owners:
        # New previously unowned functions are safe; removing/moving/duplicating an
        # existing owner requires a full run, including legacy and SDK units.
        for addr, owners in old_owners.items():
            if new_owners.get(addr) != owners:
                raise FullVerification('function ownership changed: ' + hex(addr))
    return before, current, affected_units(changed, current)


def affected_units(changed, current):
    """Sidecars the changed src/ paths belong to; a region-only unit is not in the Japanese build, so a path that
    only it uses selects nothing."""
    selected = set()
    for path in changed:
        affected = {side for side, u in current.items()
                    if path in {side, u['source'], u['bindings'], *u.get('region_files', ())}}
        if not affected:
            raise FullVerification('changed source/sidecar/bindings has no wave owner: ' + path)
        selected.update(side for side in affected if not current[side].get('region_only'))
    for side in sorted(selected):
        if current[side].get('unsupported'):
            raise FullVerification('unsupported build/check options: ' + side)
    return selected


def validate_includes(source, tracked, visited):
    """Follow the preprocessor's first existing quoted-include candidate."""
    source = Path(os.path.abspath(source))
    if (source != source.resolve() or not source.is_relative_to(ROOT)
            or str(source.relative_to(ROOT)) not in tracked):
        raise FullVerification('untracked or external include dependency: ' + str(source))
    if source in visited:
        return
    visited.add(source)
    for target in re.findall(r'^\s*#\s*include\s+([^\n]+)', source.read_text(), re.M):
        match = re.fullmatch(r'"([^"]+)"\s*(?://.*)?', target)
        if not match or PurePosixPath(match[1]).suffix not in HEADERS:
            raise FullVerification('unsupported include dependency: ' + target)
        name = Path(match[1])
        if name.is_absolute():
            raise FullVerification('external include dependency: ' + target)
        candidates = [source.parent / name, ROOT / 'include' / name]
        chosen = next((p for p in candidates if p.exists() or p.is_symlink()), None)
        if chosen is None:
            raise FullVerification('missing include dependency: ' + target)
        # A source-local untracked header must never fall through to a tracked
        # include/ header with the same name, even if Git normally ignores it.
        validate_includes(chosen, tracked, visited)


def guarded_checker_run(*args, **kwargs):
    """Keep check_unit's statuses, but refuse crashes or malformed MATCH results."""
    result = subprocess.run(*args, **kwargs)
    command = args[0]
    if str(verify.CHECK) not in command:
        return result
    doc = json.loads(result.stdout)
    rows = doc.get('functions', [doc] if 'symbol' in doc else [])
    statuses = [row.get('status') for row in rows]
    expected_exit = 2 if 'INVALID' in statuses else (1 if 'MISMATCH' in statuses else 0)
    if (not rows or any(s not in {'MATCH', 'MISMATCH', 'INVALID'} for s in statuses)
            or result.returncode != expected_exit):
        raise ValueError('checker crash, missing result, or inconsistent exit status: %s' % result.returncode)
    address_map = json.loads(Path(command[command.index('--address-map') + 1]).read_text())
    for row in rows:
        if row.get('status') == 'MATCH' and (
                row.get('symbol') not in address_map or
                int(row.get('original_address', '-1'), 0) != int(address_map[row['symbol']], 0) or
                not isinstance(row.get('compiled_size'), int) or
                row['compiled_size'] != row.get('original_size')):
            raise ValueError('checker returned malformed MATCH')
    return result


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base', required=True)
    parser.add_argument('--out', required=True, type=Path)
    args = parser.parse_args(argv)
    report = dict(baseline=None, head=git('rev-parse', 'HEAD').strip(), checked_units=[],
                  functions=[], exact_regressions=[], invalids=[], unexpected_matches=[],
                  scope='changed committed main wave units only; unchanged units were not rebuilt',
                  baseline_requirement='caller asserts baseline passed full verification')
    out = args.out.resolve()
    report_allowed = False
    try:
        report['baseline'] = git('rev-parse', '--verify', args.base + '^{commit}').strip()
        # Never delete a scratch directory or write into tracked source/status trees.
        if out == ROOT or any(out == ROOT / p or (ROOT / p) in out.parents
                              for p in ('src', 'include', 'tools', 'config', 'status', 'inputs', 'legacy')):
            raise FullVerification('--out must be a scratch directory')
        if out.exists() and (not out.is_dir() or any(out.iterdir())):
            raise FullVerification('--out must be an empty directory')
        report_allowed = True
        previous, current, selected = select(report['baseline'])
        ledger = json.loads(git('show', report['baseline'] + ':status/ledger.json'))
        confirmed = {int(r['address'], 0): r['state'] for r in ledger['functions'] if r['state'] in EXACT}
        inventory = {int(r['address'], 0): r for r in csv.DictReader((ROOT / 'functions.csv').open())}
        units, warnings = verify.load_wave(ROOT, inventory)
        if warnings:
            raise FullVerification('; '.join(warnings))
        tracked = set(git('ls-files', '-z').split('\0'))
        visited = set()
        for unit in units:
            if unit['sidecar'] in selected:
                validate_includes(Path(unit['source']), tracked, visited)
        out.mkdir(parents=True, exist_ok=True)
        # The existing verifier sets this fallback for worktrees without binaries.
        verify.TOOLCHAIN = Path(os.environ.get('DW2_EE_TOOLCHAIN', verify.TOOLCHAIN)).resolve()
        verify.subprocess = SimpleNamespace(run=guarded_checker_run)
        for unit in units:
            side = unit['sidecar']
            if side not in selected:
                continue
            unit['id'] = 'main:' + current[side]['source']
            report['checked_units'].append(unit['id'])
            try:
                result = verify.check_unit(unit, out, inventory)
            except Exception as exc:
                result = dict(error='INVALID %s: %s' % (type(exc).__name__, exc), functions={})
            old = previous.get(side)
            for addr in unit['functions']:
                status = result['functions'].get(addr, 'INVALID not checked')
                if result['error']:
                    status = 'INVALID ' + result['error']
                row = dict(unit=unit['id'], address=hex(addr), symbol=inventory.get(addr, {}).get('name'),
                           status=status, previous_claim=({k: old[k] for k in ('state', 'tier')} if old else None),
                           current_claim=dict(state=unit['claim'], tier=unit['tier']),
                           baseline_confirmed_state=confirmed.get(addr))
                report['functions'].append(row)
                downgrade = old and old['state'] == 'exact' and (
                    unit['claim'] != 'exact' or verify.TIER_RANK[unit['tier']] > verify.TIER_RANK[old['tier']])
                if downgrade or (status != 'MATCH' and (addr in confirmed or (old and old['state'] == 'exact') or unit['claim'] == 'exact')):
                    report['exact_regressions'].append(row)
                if status != 'MATCH' and not status.startswith('MISMATCH'):
                    report['invalids'].append(row)
                if status == 'MATCH' and unit['claim'] != 'exact':
                    report['unexpected_matches'].append(row)
        failed = bool(report['exact_regressions'] or report['invalids'])
        report['result'] = 'FAIL' if failed else 'PASS'
        code = int(failed)
    except (FullVerification, OSError, ValueError, KeyError, TypeError, subprocess.CalledProcessError) as exc:
        report.update(result='FULL_VERIFICATION_REQUIRED', reason=str(exc))
        code = 2
    rendered = json.dumps(report, indent=2) + '\n'
    if report_allowed and out.is_dir() and not any(out.iterdir()):
        # Refusals also get a report when an already empty scratch dir was supplied.
        (out / 'report.json').write_text(rendered)
    elif report_allowed and code != 2 and out.is_dir():
        (out / 'report.json').write_text(rendered)
    print(rendered, end='')
    return code


if __name__ == '__main__':
    sys.exit(main())
