"""rtry.py: trial check of edited src/ units against Japan and a region (US) without committing.

  python -B docs/wf/rtry.py SRC [SRC ...] [--region R ...] [--file PATH ...] [--diff SYMBOL] [--context N] [--no-jp]
                            [--timeout SECONDS]

SRC is a repo-relative source (or .unit.json) path in this checkout. The source, its sidecar and the sidecar's
bindings files (plus every --file, e.g. a local src/ header) are copied into this session's guest checkout
(/home/dw2/wt/<session>, synced first when its HEAD is not this checkout's HEAD), checked with
tools/verify_all.py --only-source for Japan and for the region, and put back to the committed state afterwards.
Prints one line per function: JP result, region result, region address; a region-only unit (sidecar
"functions_<region>", not in the Japanese build) prints jp '-'. --diff SYMBOL also prints tools/diff.py
(scored side-by-side, region original vs this object). Only the gate counts: commit, then docs/wf/gate.py.
Every guest command has a timeout (--timeout for each verify run, 120 s for the others): one that runs out is
reported and its check prints no result, and the checkout is put back all the same.
"""
import argparse
import hashlib
import contextlib
import json
import os
import re
import shlex
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402
import vm  # noqa: E402

SHORT = 120   # seconds for a guest command other than a verify run


def safe(uid):   # tools/verify_all.py
    return re.sub(r'[^A-Za-z0-9_.+-]+', '_', uid)[-100:] + '.' + hashlib.sha1(uid.encode()).hexdigest()[:10]


def guest(cmd, timeout=SHORT):
    """vm.run(cmd, check=False) with a timeout; None (and one printed line) when it runs out."""
    try:
        return vm.run(cmd, check=False, timeout=timeout)
    except subprocess.TimeoutExpired:
        print(f'guest command timed out after {timeout} s: {cmd[:160]}', flush=True)
        return None


def stdout(p):
    return p.stdout if p is not None else ''


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src', nargs='+')
    ap.add_argument('--region', action='append', help='region to check (repeatable); default: every '
                    'config/regions/<r> that has status/<r>/ledger.json (us, eu)')
    ap.add_argument('--file', action='append', default=[], help='extra file to copy (repo-relative)')
    ap.add_argument('--diff', help='symbol to show with tools/diff.py against the region original')
    ap.add_argument('--context', type=int, default=3)
    ap.add_argument('--no-jp', action='store_true', help='skip the Japanese check')
    ap.add_argument('--session')
    ap.add_argument('--timeout', type=int, default=900, help='seconds for each verify run in the guest (default 900)')
    a = ap.parse_args()
    if not a.region:   # Japan, the US and Europe once each region has a proven status/<r>
        a.region = sorted(p.name for p in (C.ROOT / 'config' / 'regions').glob('*')
                          if (C.ROOT / 'status' / p.name / 'ledger.json').is_file()) or ['us']
    sess = C.session_info(a.session)[0]
    with session_lock(sess):
        return run(a, sess)


def pid_alive(pid):
    """True while process pid runs (Windows: OpenProcess; os.kill(pid, 0) would terminate it there)."""
    if os.name == 'nt':
        import ctypes
        k = ctypes.windll.kernel32
        h = k.OpenProcess(0x1000, False, pid)          # PROCESS_QUERY_LIMITED_INFORMATION
        if not h:
            return False
        code = ctypes.c_ulong()
        ok = k.GetExitCodeProcess(h, ctypes.byref(code))
        k.CloseHandle(h)
        return bool(ok) and code.value == 259          # STILL_ACTIVE
    try:
        os.kill(pid, 0)
    except OSError:
        return False
    return True


@contextlib.contextmanager
def session_lock(sess, wait=5400):
    """One rtry at a time per guest checkout (/home/dw2/wt/<session>): two runs there collide (s2, 11-26). The lock
    file <ledger>/rtry-<session>.lock holds the owner's pid; a dead owner's (or a 3 h old) lock is taken over."""
    lock = C.ledger_dir() / f'rtry-{sess}.lock'
    t0, said = time.time(), False
    while True:
        try:
            fd = os.open(lock, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
            os.write(fd, f'{os.getpid()} {C.now()}'.encode())
            os.close(fd)
            break
        except FileExistsError:
            try:
                pid = int(lock.read_text().split()[0])
                stale = not pid_alive(pid) or time.time() - lock.stat().st_mtime > 3 * 3600
            except (FileNotFoundError, ValueError, IndexError):
                time.sleep(1)
                continue
            if stale:
                with contextlib.suppress(FileNotFoundError):
                    lock.unlink()
                continue
            if time.time() - t0 > wait:
                raise SystemExit(f'rtry: {lock} still held by pid {pid} after {wait} s')
            if not said:
                print(f'rtry: another rtry (pid {pid}) is using session {sess}; waiting', flush=True)
                said = True
            time.sleep(5)
    try:
        yield
    finally:
        with contextlib.suppress(FileNotFoundError):
            lock.unlink()


def run(a, sess):
    g = vm.wt(sess)
    head = C.git('rev-parse', 'HEAD')
    gh = stdout(guest(f'git -C {g} rev-parse HEAD 2>/dev/null')).strip()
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
    try:
        rc = 0
        for i, region in enumerate(a.region):   # Japan once, with the first region
            if len(a.region) > 1:
                print(f'== {region}' + (' (and jp)' if i == 0 and not a.no_jp else ''))
            rc |= trial(a, sess, g, files, srcs, region, a.no_jp or i > 0)
        return rc
    finally:
        guest(f'cd {g} && git checkout -q -- . && git clean -fq -- src')


def trial(a, sess, g, files, srcs, region, no_jp):
    for f in files:
        data = (C.ROOT / f).read_bytes().replace(b'\r\n', b'\n')
        fd, tmp = tempfile.mkstemp(prefix='rtry')
        os.write(fd, data)
        os.close(fd)
        tmp = Path(tmp)
        try:
            vm.run(f'mkdir -p {shlex.quote(str(Path(g, f).parent.as_posix()))}', timeout=SHORT)
            vm.put(tmp, f'{g}/{f}', timeout=SHORT)
        finally:
            tmp.unlink()
    d = f'/home/dw2/dw2-cache/{sess}/rtry'
    only = ' '.join(f'--only-source {shlex.quote(p)}' for p in srcs)
    guest(f'rm -rf {d} && mkdir -p {d}')
    if not no_jp:
        guest(f'cd {g} && python3 -B tools/verify_all.py --no-legacy --no-sdk --jobs 3 --out {d}/jp {only} '
              f'> {d}/jp.log 2>&1 || tail -5 {d}/jp.log', a.timeout)
    guest(f'cd {g} && python3 -B tools/verify_all.py --region {region} --no-legacy --no-sdk --jobs 3 --out {d}/{region} '
          f'{only} > {d}/{region}.log 2>&1 || tail -5 {d}/{region}.log', a.timeout)
    res = {}
    for k in (['jp'] if not no_jp else []) + [region]:
        out = stdout(guest(f'cat {d}/{k}/units.json'))
        try:
            res[k] = json.loads(out)
        except json.JSONDecodeError:
            print(f'{k}: no result; log tail:', stdout(guest(f'tail -8 {d}/{k}.log')))
            res[k] = dict(units=[])
    inv = {}
    for u in res.get(region, {}).get('units', []):
        for jp, f in u['functions'].items():
            inv[(u['id'], jp)] = f
    names, rnames = {}, {}
    try:
        for r in C.ledger_rows():
            names[C.norm(r['address'])] = r['symbol']
    except (OSError, ValueError, KeyError):
        pass
    try:
        for r in json.loads((C.ROOT / f'status/{region}/ledger.json').read_text(encoding='utf-8'))['functions']:
            rnames[C.norm(r['address'])] = r['symbol']
    except (OSError, ValueError, KeyError):
        pass
    target = None
    for u in res.get('jp', res.get(region, {})).get('units', []):
        if u.get('error'):
            print(f"{u['id']}: ERROR {u['error'][:300]}")
        for jp, f in u['functions'].items():
            if f.get('region_only'):
                continue       # printed below
            rf = inv.get((u['id'], jp), {})
            jr = f['result'] if 'jp' in res else '-'
            sym = names.get(C.norm(jp), '?')
            print(f"{sym:40s} jp {jp:9s} {jr[:40]:40s} {region} {rf.get('region_address') or '-':9s} {rf.get('result', '-')[:60]}")
            if a.diff and sym == a.diff:
                target = (u, rf)
    for u in res.get(region, {}).get('units', []):
        for k, rf in u['functions'].items():
            if not rf.get('region_only'):
                continue
            sym = rnames.get(C.norm(rf['region_address']), '?')
            print(f"{sym:40s} jp {'-':9s} {'(region-only unit)':40s} {region} {rf['region_address']:9s} {rf['result'][:60]}")
            if a.diff and sym == a.diff:
                target = (u, rf)
    for u in res.get(region, {}).get('units', []):
        if u.get('error') and 'jp' in res:
            print(f"{u['id']} ({region}): ERROR {u['error'][:300]}")
    if a.diff:
        if not target or not target[1].get('region_address'):
            print(f'--diff {a.diff}: not found in the checked units')
        else:
            u, rf = target
            cfg = json.loads((C.ROOT / f'config/regions/{region}/region.json').read_text())
            side = json.loads((C.ROOT / u['sidecar']).read_text(encoding='utf-8'))
            chk = [x for x in side.get('check', []) if x == '--relocate']
            sid = safe(u['id'])
            rb = f'{d}/{region}/region_bindings/{sid}.json'
            cmd = (f'cd {g} && B=""; [ -f {rb} ] && B="--bindings {rb}"; python3 -B tools/diff.py {d}/{region}/obj/{sid}.o '
                   f'--symbol {shlex.quote(a.diff)} --original {cfg["elf"]} --original-address {rf["region_address"]} '
                   f'{" ".join(chk)} $B --context {a.context} 2>&1 | head -150')
            print(stdout(guest(cmd, 600)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
