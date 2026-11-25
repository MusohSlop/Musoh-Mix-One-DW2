"""Shared helpers for the DW2 workflow-v2 tools (claim, queue, gate, merge_all, status).

Runs with the Windows Python from any checkout or worktree of the DW2 repo. The shared ledger lives in
`<git common dir>/dw2-ledger/` so every worktree sees the same claims, tips and scoreboard lines.
"""
import collections
import contextlib
import datetime
import glob
import json
import os
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]          # this checkout's root
EXACT = ('exact', 'exact-macro', 'exact-asm')
TOTAL_BYTES = 1183728
TOTAL_FUNCS = 3704
STALE_HOURS = 24.0         # an owner keeps a row for a day (layout of 11-25)
PARK_OPEN_HOURS = 2.0


def git(*args, cwd=None, check=True):
    r = subprocess.run(['git', '-C', str(cwd or ROOT), *args], capture_output=True, text=True)
    if check and r.returncode:
        raise SystemExit(f'git {" ".join(args)} failed: {r.stderr.strip()}')
    return r.stdout.strip()


def common_dir():
    d = Path(git('rev-parse', '--git-common-dir'))
    return d if d.is_absolute() else (ROOT / d).resolve()


def main_root():
    """The root checkout (the one whose .git is the common dir)."""
    return common_dir().parent


def ledger_dir():
    d = common_dir() / 'dw2-ledger'
    d.mkdir(exist_ok=True)
    return d


def now():
    return datetime.datetime.now(datetime.timezone.utc).strftime('%Y-%m-%dT%H:%M:%SZ')


def age_hours(ts):
    t = datetime.datetime.strptime(ts, '%Y-%m-%dT%H:%M:%SZ').replace(tzinfo=datetime.timezone.utc)
    return (datetime.datetime.now(datetime.timezone.utc) - t).total_seconds() / 3600


def session_info(explicit=None):
    """Session name: --session, else $DW2_SESSION, else the checkout (worktrees/sN or branch matching-sN
    is sN; the root checkout is main)."""
    if explicit:
        return explicit, '--session'
    if os.environ.get('DW2_SESSION'):
        return os.environ['DW2_SESSION'], 'DW2_SESSION'
    if ROOT.parent.name == 'worktrees':
        return ROOT.name, 'worktree folder'
    branch = git('branch', '--show-current', check=False)
    if branch.startswith('matching-'):
        return branch[len('matching-'):], 'branch'
    if ROOT.resolve() == main_root().resolve():
        return 'main', 'root checkout'
    raise SystemExit('cannot tell which session this checkout is: pass --session NAME or set DW2_SESSION')


@contextlib.contextmanager
def locked(name='ledger'):
    lock = ledger_dir() / (name + '.lock')
    for _ in range(600):
        try:
            fd = os.open(lock, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
            os.write(fd, f'{os.getpid()} {now()}'.encode())
            os.close(fd)
            break
        except FileExistsError:
            try:
                if time.time() - lock.stat().st_mtime > 120:
                    lock.unlink()
                    continue
            except FileNotFoundError:
                continue
            time.sleep(0.1)
    else:
        raise SystemExit(f'ledger lock {lock} held too long')
    try:
        yield
    finally:
        with contextlib.suppress(FileNotFoundError):
            lock.unlink()


def read_jsonl(name):
    p = ledger_dir() / name
    if not p.exists():
        return []
    out = []
    for line in p.read_text(encoding='utf-8').splitlines():
        if line.strip():
            out.append(json.loads(line))
    return out


def append_jsonl(name, rows):
    with open(ledger_dir() / name, 'a', encoding='utf-8', newline='\n') as f:
        for r in rows:
            f.write(json.dumps(r, sort_keys=True) + '\n')


def norm(addr):
    """Addresses are always hex ('0x2192c0' or '2192c0')."""
    return hex(int(str(addr), 16))


# ---------------------------------------------------------------- source state

def ledger_rows(rev=None, root=None):
    """Function rows of status/ledger.json, at a commit or in the working tree."""
    if rev:
        return json.loads(git('show', f'{rev}:status/ledger.json', cwd=root))['functions']
    return json.load(open(Path(root or ROOT) / 'status/ledger.json', encoding='utf-8'))['functions']


def sidecars(root=None, rev=None):
    """{address: (sidecar path, json)} for every unit sidecar, from a tree or a commit."""
    out = {}
    if rev:
        names = [n for n in git('ls-tree', '-r', '--name-only', rev, 'src', cwd=root).splitlines()
                 if n.endswith('.unit.json')]
        p = subprocess.run(['git', '-C', str(root or ROOT), 'cat-file', '--batch'],
                           input=''.join(f'{rev}:{n}\n' for n in names).encode(), capture_output=True, check=True)
        data, pos = p.stdout, 0
        for n in names:
            header_end = data.index(b'\n', pos)
            size = int(data[pos:header_end].split()[2])
            j = json.loads(data[header_end + 1:header_end + 1 + size].decode('utf-8'))
            pos = header_end + 1 + size + 1
            for a in j.get('functions') or []:
                out.setdefault(a, []).append((n, j))
        return out
    base = Path(root or ROOT)
    for p in glob.glob(str(base / 'src' / '**' / '*.unit.json'), recursive=True):
        rel = Path(p).relative_to(base).as_posix()
        j = json.load(open(p, encoding='utf-8'))
        for a in j.get('functions') or []:
            out.setdefault(a, []).append((rel, j))
    return out


def current_state(root=None):
    """Per ledger function: dict(row, state, tier, side, sc). The ledger state is kept unless the owning
    unit's sidecar now says exact (newer than the ledger) or the ledger row is nonmatching."""
    rows = ledger_rows(root=root)
    side = sidecars(root=root)
    res = []
    for r in rows:
        unit = r.get('unit', '').split(':', 1)[-1].rsplit('.', 1)[0]
        cands = side.get(r['address'], [])
        pick = ([c for c in cands if c[0].startswith(unit)] or cands or [(None, {})])[0]
        st, tier = r['state'], None
        if r['state'] == 'nonmatching' and pick[1].get('state') and pick[1]['state'] != 'nonmatching':
            tier = pick[1].get('tier', 'exact')
            st = tier if tier in EXACT else 'exact'
        res.append(dict(row=r, state=st, side=pick[0], sc=pick[1]))
    return res


def exact_at(rev='main'):
    """Addresses exact at a commit (its ledger, plus sidecars that turned exact after it)."""
    side = sidecars(rev=rev)
    out = set()
    for r in ledger_rows(rev=rev):
        if r['state'] in EXACT or any(j.get('state') in EXACT for _, j in side.get(r['address'], [])):
            out.add(r['address'])
    return out


def totals(state=None):
    state = state or current_state()
    fn = sum(1 for s in state if s['state'] in EXACT)
    by = sum(s['row']['size'] for s in state if s['state'] in EXACT)
    plain = sum(s['row']['size'] for s in state if s['state'] == 'exact')
    return dict(functions=fn, bytes=by, plain_bytes=plain, left=TOTAL_FUNCS - fn,
                pct=100.0 * by / TOTAL_BYTES, plain_pct=100.0 * plain / TOTAL_BYTES)


def status_line(t=None):
    t = t or totals()
    return (f"{t['functions']:,}/{TOTAL_FUNCS:,} functions ({100.0 * t['functions'] / TOTAL_FUNCS:.1f}%) | "
            f"{t['bytes']:,}/{TOTAL_BYTES:,} B ({t['pct']:.2f}%) | plain C {t['plain_pct']:.2f}% | "
            f"{t['left']} left")


def profile_of(sc):
    """The compile profile tuple a sidecar uses (compiler, assembler, -G, language, extra flags)."""
    c = list(sc.get('compile') or [])

    def opt(name, default):
        return c[c.index(name) + 1] if name in c and c.index(name) + 1 < len(c) else default
    flags = tuple(sorted(x for x in c if x.startswith('--flag=') or x.startswith('--asm-flag=')))
    return (opt('--compiler-version', '2.9-ee-991111'), opt('--assembler-version', 'default'),
            opt('--small-data', '0'), opt('--language', 'c'), flags)


def tu_of(path):
    """TU folder of a unit path: src/<group>/<tu>/<name>.unit.json -> <group>/<tu>."""
    parts = Path(path).as_posix().split('/')
    return '/'.join(parts[1:3]) if len(parts) >= 4 else Path(path).parent.as_posix()
