"""rtry.py: trial check of edited src/ units against Japan and a region (US) without committing.

  python -B docs/wf/rtry.py SRC [SRC ...] [--region us] [--file PATH ...] [--diff SYMBOL] [--context N] [--no-jp]

SRC is a repo-relative source (or .unit.json) path in this checkout. The source, its sidecar and the sidecar's
bindings files (plus every --file, e.g. a local src/ header) are copied into this session's guest checkout
(/home/dw2/wt/<session>, synced first when its HEAD is not this checkout's HEAD), checked with
tools/verify_all.py --only-source for Japan and for the region, and put back to the committed state afterwards.
Prints one line per function: JP result, region result, region address. --diff SYMBOL also prints tools/diff.py
(scored side-by-side, region original vs this object). Only the gate counts: commit, then docs/wf/gate.py.
"""
import argparse
import hashlib
import json
import os
import re
import shlex
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402
import vm  # noqa: E402


def safe(uid):   # tools/verify_all.py
    return re.sub(r'[^A-Za-z0-9_.+-]+', '_', uid)[-100:] + '.' + hashlib.sha1(uid.encode()).hexdigest()[:10]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src', nargs='+')
    ap.add_argument('--region', default='us')
    ap.add_argument('--file', action='append', default=[], help='extra file to copy (repo-relative)')
    ap.add_argument('--diff', help='symbol to show with tools/diff.py against the region original')
    ap.add_argument('--context', type=int, default=3)
    ap.add_argument('--no-jp', action='store_true', help='skip the Japanese check')
    ap.add_argument('--session')
    a = ap.parse_args()
    sess = C.session_info(a.session)[0]
    g = vm.wt(sess)
    head = C.git('rev-parse', 'HEAD')
    gh = vm.run(f'git -C {g} rev-parse HEAD 2>/dev/null', check=False).stdout.strip()
    if gh != head:
        vm.sync(sess, head)
    files, srcs = [], []
    for s in a.src:
        p = Path(s).as_posix()
        side = p if p.endswith('.unit.json') else re.sub(r'\.(c|cpp|cc)$', '', p) + '.unit.json'
        srcs.append(p)
        files.append(p)
        sp = C.ROOT / side
        if sp.exists():
            files.append(side)
            d = json.loads(sp.read_text(encoding='utf-8'))
            if isinstance(d.get('source'), str):
                files.append((Path(side).parent / d['source']).as_posix())
            for k, v in d.items():
                if k.startswith('bindings') and k != 'bindings_sha256' and isinstance(v, str):
                    files.append(v)
    files += [Path(f).as_posix() for f in a.file]
    files = sorted(set(f for f in files if (C.ROOT / f).is_file()))
    for f in files:
        data = (C.ROOT / f).read_bytes().replace(b'\r\n', b'\n')
        fd, tmp = tempfile.mkstemp(prefix='rtry')
        os.write(fd, data)
        os.close(fd)
        tmp = Path(tmp)
        vm.run(f'mkdir -p {shlex.quote(str(Path(g, f).parent.as_posix()))}')
        vm.put(tmp, f'{g}/{f}')
        tmp.unlink()
    d = f'/home/dw2/dw2-cache/{sess}/rtry'
    only = ' '.join(f'--only-source {shlex.quote(p)}' for p in srcs)
    cmds = [f'rm -rf {d} && mkdir -p {d} && cd {g}']
    if not a.no_jp:
        cmds.append(f'python3 -B tools/verify_all.py --no-legacy --no-sdk --jobs 3 --out {d}/jp {only} > {d}/jp.log 2>&1 '
                    f'|| tail -5 {d}/jp.log')
    cmds.append(f'python3 -B tools/verify_all.py --region {a.region} --no-legacy --no-sdk --jobs 3 --out {d}/{a.region} {only} '
                f'> {d}/{a.region}.log 2>&1 || tail -5 {d}/{a.region}.log')
    vm.run(' && '.join(cmds[:1]) + '; ' + '; '.join(cmds[1:]), check=False, timeout=1800)
    res = {}
    for k in (['jp'] if not a.no_jp else []) + [a.region]:
        out = vm.run(f'cat {d}/{k}/units.json', check=False).stdout
        try:
            res[k] = json.loads(out)
        except json.JSONDecodeError:
            print(f'{k}: no result; log tail:', vm.run(f'tail -8 {d}/{k}.log', check=False).stdout)
            res[k] = dict(units=[])
    inv = {}
    for u in res.get(a.region, {}).get('units', []):
        for jp, f in u['functions'].items():
            inv[(u['id'], jp)] = f
    names = {}
    try:
        for r in C.ledger_rows():
            names[C.norm(r['address'])] = r['symbol']
    except (OSError, ValueError, KeyError):
        pass
    target = None
    for u in res.get('jp', res.get(a.region, {})).get('units', []):
        if u.get('error'):
            print(f"{u['id']}: ERROR {u['error'][:300]}")
        for jp, f in u['functions'].items():
            rf = inv.get((u['id'], jp), {})
            jr = f['result'] if 'jp' in res else '-'
            sym = names.get(C.norm(jp), '?')
            print(f"{sym:40s} jp {jp:9s} {jr[:40]:40s} {a.region} {rf.get('region_address') or '-':9s} {rf.get('result', '-')[:60]}")
            if a.diff and sym == a.diff:
                target = (u, rf)
    for u in res.get(a.region, {}).get('units', []):
        if u.get('error') and 'jp' in res:
            print(f"{u['id']} ({a.region}): ERROR {u['error'][:300]}")
    if a.diff:
        if not target or not target[1].get('region_address'):
            print(f'--diff {a.diff}: not found in the checked units')
        else:
            u, rf = target
            cfg = json.loads((C.ROOT / f'config/regions/{a.region}/region.json').read_text())
            side = json.loads((C.ROOT / u['sidecar']).read_text(encoding='utf-8'))
            chk = [x for x in side.get('check', []) if x == '--relocate']
            sid = safe(u['id'])
            rb = f'{d}/{a.region}/region_bindings/{sid}.json'
            cmd = (f'cd {g} && B=""; [ -f {rb} ] && B="--bindings {rb}"; python3 -B tools/diff.py {d}/{a.region}/obj/{sid}.o '
                   f'--symbol {shlex.quote(a.diff)} --original {cfg["elf"]} --original-address {rf["region_address"]} '
                   f'{" ".join(chk)} $B --context {a.context} 2>&1 | head -150')
            print(vm.run(cmd, check=False, timeout=600).stdout)
    vm.run(f'cd {g} && git checkout -q -- . && git clean -fq -- src', check=False)
    return 0


if __name__ == '__main__':
    sys.exit(main())
