"""region_proof.py: full region proof of main (default us) in guest wt/main<r>, then status/<r> on main.

  python -B docs/wf/region_proof.py [--region us] [--commit] [--rev REV]

Syncs REV (default main) to /home/dw2/wt/main<r>, runs tools/verify_all.py --region R there (sdk results from the
last full JP proof in wt/mainscratch, about 7 min) and compares the region-exact set with main's status/<r>/ledger.json.
A function exact there and not now is LOST (exit 1, nothing committed). With --commit and a changed exact set, the two
status files go into a commit on REV built in plumbing (root's working tree is not touched) and main fast-forwards to
it when REV is main's tip. <ledger>/region_<r>.json records the last proven commit; cycle.py runs this after merges
that touched src/, include/, tools/ or config/ since then.
"""
import argparse
import json
import os
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402
import vm  # noqa: E402

SDK = '/home/dw2/wt/mainscratch/build/sdk_rebuild/results.json'
INPUTS = ('src', 'include', 'tools', 'config')


def exact_map(rows):
    return {C.norm(r['address']): r['state'] for r in rows if r['state'] in C.EXACT}


def needs_proof(region):
    """True when main changed a build input since the last region proof."""
    rec = C.ledger_dir() / f'region_{region}.json'
    if not rec.exists():
        return True
    last = json.loads(rec.read_text())['commit']
    return bool(C.git('diff', '--name-only', last, 'main', '--', *INPUTS, check=False).strip())


def summary(rows, region):
    n = sum(1 for r in rows if r['state'] in C.EXACT)
    b = sum(r['size'] for r in rows if r['state'] in C.EXACT)
    tot = sum(r['size'] for r in rows)
    return f'{region.upper()} {n:,}/{len(rows):,} functions, {b:,}/{tot:,} B ({100.0 * b / tot:.2f}%)'


def prove(region='us', commit=False, rev='main'):
    """Returns (ok, line)."""
    head = C.git('rev-parse', rev)
    sess = f'main{region}'
    vm.sync(sess, head)
    d = f'/home/dw2/dw2-cache/main/rp_{region}'
    r = vm.run(f'rm -rf {d} && mkdir -p {d} && cp {SDK} {d}/sdk_results.json && cd {vm.wt(sess)} && '
               f'python3 -B tools/verify_all.py --region {region} --jobs 3 --sdk-results {d}/sdk_results.json '
               f'--out {d}/build --status {d}/status > {d}/verify.log 2>&1; echo EXIT=$?; tail -1 {d}/verify.log',
               check=False, timeout=5400)
    files = {}
    for n in ('ledger.json', 'progress.json'):
        p = vm.run(f'cat {d}/status/{n}', check=False, timeout=600)
        if p.returncode or not p.stdout.strip():
            return False, f'{region} proof of {head[:12]} wrote no status/{n}: {r.stdout[-300:].strip()}'
        files[f'status/{region}/{n}'] = p.stdout.replace('\r\n', '\n').encode()
    new_rows = json.loads(files[f'status/{region}/ledger.json'])['functions']
    try:
        old_rows = json.loads(C.git('show', f'{head}:status/{region}/ledger.json'))['functions']
    except SystemExit:
        old_rows = []
    new, old = exact_map(new_rows), exact_map(old_rows)
    lost = sorted(set(old) - set(new))
    gained = sorted(set(new) - set(old))
    line = f'{summary(new_rows, region)} (+{len(gained)}'
    line += f', LOST {len(lost)}: {" ".join(lost[:8])})' if lost else ')'
    rec = dict(t=C.now(), commit=head, exact=len(new), gained=gained, lost=lost)
    if lost:
        return False, f'{region} proof of {head[:12]}: ' + line
    if commit and new != old:
        env = dict(os.environ)
        with tempfile.TemporaryDirectory() as td:
            env['GIT_INDEX_FILE'] = str(Path(td) / 'index')
            subprocess.run(['git', '-C', str(C.ROOT), 'read-tree', head], env=env, check=True)
            for path, data in files.items():
                h = subprocess.run(['git', '-C', str(C.ROOT), 'hash-object', '-w', '--stdin'], input=data,
                                   capture_output=True, check=True).stdout.decode().strip()
                subprocess.run(['git', '-C', str(C.ROOT), 'update-index', '--add', '--cacheinfo',
                                f'100644,{h},{path}'], env=env, check=True)
            tree = subprocess.run(['git', '-C', str(C.ROOT), 'write-tree'], env=env, capture_output=True,
                                  check=True).stdout.decode().strip()
        msg = (f'{region.upper()} status from the region proof of {head[:12]}: {summary(new_rows, region)}\n\n'
               f'Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>\n')
        c = subprocess.run(['git', '-C', str(C.ROOT), 'commit-tree', tree, '-p', head], input=msg.encode(),
                           capture_output=True, check=True).stdout.decode().strip()
        if C.git('rev-parse', 'main') == head and C.git('branch', '--show-current') == 'main' \
                and not C.git('status', '--porcelain', '--untracked-files=no'):
            C.git('merge', '-q', '--ff-only', c)
            rec['status_commit'] = c
            line += f', status/{region} committed {c[:12]}'
        else:
            rec['status_commit_unmerged'] = c
            line += f', status/{region} commit {c[:12]} not merged (main moved or is dirty)'
    (C.ledger_dir() / f'region_{region}.json').write_text(json.dumps(rec) + '\n')
    return True, line


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--region', default='us')
    ap.add_argument('--commit', action='store_true')
    ap.add_argument('--rev', default='main')
    a = ap.parse_args()
    if os.environ.get('DW2_CYCLE_LOCK') != '1':  # standalone: hold the cycle's lock (shared guest checkouts)
        from withlock import run_locked
        return run_locked([sys.executable, '-B', __file__] + sys.argv[1:])
    ok, line = prove(a.region, a.commit, a.rev)
    print(line)
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
