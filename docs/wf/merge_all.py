"""merge_all.py: main's merge cycle (about every 30-45 minutes).

  python docs/wf/merge_all.py [--dry] [--only s3 s4]   merge every recorded tip main lacks, one at a time
  python docs/wf/merge_all.py --set-base COMMIT        record COMMIT as the proof base after a FULL proof
                                                        (rebuild_sdk_assisted.py + verify_all.py) passed
  python docs/wf/merge_all.py --scoreboard             print the scoreboard without merging

Run it in the root checkout, on `main`, with a clean tree. For each session's newest recorded tip
(<ledger>/tips.jsonl) that main does not contain, it merges the tip (--no-ff), proves the merged main in
the VM checkout ~/wt/main against the proof base, and keeps the merge only if the proof passes and every
function the tip banked is MATCH. A failing tip is rolled back to the previous main and reported; the cycle
goes on with the rest. Each cycle appends a scoreboard line to <ledger>/scoreboard.jsonl.
"""
import argparse
import collections
import json
import re
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402
import vm  # noqa: E402


def is_ancestor(a, b):
    import subprocess
    return subprocess.run(['git', '-C', str(C.ROOT), 'merge-base', '--is-ancestor', a, b]).returncode == 0


SCALARS = ('compile', 'check', 'bindings', 'functions', 'tier', 'state', 'score', 'blocker', 'symbol')


def resolve_sidecars(ours, theirs):
    """Resolve a merge whose only conflicts are .unit.json sidecars (two sessions annotated one parked
    row). History keys are unioned. The scalar fields (profile, state, score, ...) come from the side whose
    source the merge kept: the side that changed the .c/.cpp, else the side with the lower score. Any other
    conflict, or a conflicted source, returns False (the caller aborts the merge)."""
    import subprocess
    files = [f for f in C.git('diff', '--name-only', '--diff-filter=U').splitlines() if f]
    if not files or any(not f.endswith('.unit.json') for f in files):
        return False
    base = C.git('merge-base', ours, theirs)

    def load(rev, f):
        r = subprocess.run(['git', '-C', str(C.ROOT), 'show', f'{rev}:{f}'], capture_output=True, text=True)
        return json.loads(r.stdout) if r.returncode == 0 else {}

    def src_changed(rev, f):
        stem = f[:-len('.unit.json')]
        for ext in ('.c', '.cpp'):
            r = subprocess.run(['git', '-C', str(C.ROOT), 'diff', '--quiet', base, rev, '--', stem + ext])
            if r.returncode == 1:
                return True
        return False
    for f in files:
        o, t, b = load(ours, f), load(theirs, f), load(base, f)
        co, ct = src_changed(ours, f), src_changed(theirs, f)
        if co and ct:
            return False                      # both rewrote the source: a real conflict
        if ct or (not co and (t.get('score', 1e9) if t.get('state') != 'exact' else -1)
                  < (o.get('score', 1e9) if o.get('state') != 'exact' else -1)):
            win, other = t, o
        else:
            win, other = o, t
        merged = dict(win)
        for k, v in other.items():
            if k not in SCALARS and k not in merged:
                merged[k] = v
        for k, v in b.items():
            if k not in SCALARS and k not in merged and k in o and k in t:
                merged[k] = v
        with open(C.ROOT / f, 'w', encoding='utf-8', newline=chr(10)) as fh:
            fh.write(json.dumps(merged, indent=1, ensure_ascii=False) + chr(10))
        C.git('add', f)
    if C.git('diff', '--name-only', '--diff-filter=U'):
        return False
    C.git('commit', '-q', '--no-edit')
    print(f'resolved sidecar-only conflicts: {", ".join(files)}')
    return True


def prove(rev, label):
    pbase = json.loads((C.ledger_dir() / 'proof_base.json').read_text())['commit']
    vm.sync('main', rev)
    out = f'/home/dw2/wt-runs/main/{time.strftime("%Y%m%d-%H%M%S")}-{label}'
    r = vm.run(f'mkdir -p /home/dw2/wt-runs/main && cd {vm.wt("main")} && python3 docs/local/local_verify.py '
               f'--base {pbase} --out {out} --cache /home/dw2/dw2-cache/wf-cache --jobs 3 > {out}.json '
               f'2> {out}.err; echo EXIT=$?', check=False)
    code = int(re.search(r'EXIT=(\d+)', r.stdout).group(1)) if 'EXIT=' in r.stdout else 99
    try:
        rep = json.loads(vm.run(f'cat {out}.json', check=False).stdout)
    except json.JSONDecodeError:
        rep = {}
    return code, rep, f'{out}.json'


def scoreboard(write=True):
    t = C.totals()
    tips = C.read_jsonl('tips.jsonl')
    prev = C.read_jsonl('scoreboard.jsonl')
    since = prev[-1]['t'] if prev else '1970-01-01T00:00:00Z'
    sizes = {s['row']['address']: s['row']['size'] for s in C.current_state()}
    per = collections.Counter()
    nfn = collections.Counter()
    seen = set()
    for tip in tips:
        if tip['t'] > since:
            for x in tip['new_exact']:
                if (tip['s'], C.norm(x)) in seen:
                    continue
                seen.add((tip['s'], C.norm(x)))
                per[tip['s']] += sizes.get(C.norm(x), 0)
                nfn[tip['s']] += 1
    hours = max(C.age_hours(since), 0.01) if prev else None
    line = dict(t=C.now(), head=C.git('rev-parse', 'main'), **t,
                sessions={s: dict(functions=nfn[s], bytes=per[s],
                                  kb_per_h=round(per[s] / 1024 / hours, 2) if hours else None) for s in per})
    print(C.status_line(t))
    for s in sorted(per):
        rate = f", {line['sessions'][s]['kb_per_h']} KB/h" if hours else ''
        print(f'  {s}: +{nfn[s]} functions, +{per[s]:,} B since {since}{rate}')
    if write:
        C.append_jsonl('scoreboard.jsonl', [line])
    return line


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--dry', action='store_true')
    ap.add_argument('--only', nargs='*')
    ap.add_argument('--set-base')
    ap.add_argument('--scoreboard', action='store_true')
    a = ap.parse_args()
    if a.set_base:
        c = C.git('rev-parse', a.set_base)
        (C.ledger_dir() / 'proof_base.json').write_text(json.dumps(dict(commit=c, t=C.now())) + '\n')
        print(f'proof base = {c}')
        return 0
    if a.scoreboard:
        scoreboard(write=False)
        return 0
    if C.git('branch', '--show-current') != 'main':
        raise SystemExit('run merge_all.py in the root checkout on main')
    if C.git('status', '--porcelain', '--untracked-files=no'):
        raise SystemExit('main has uncommitted changes')
    newest = {}
    for tip in C.read_jsonl('tips.jsonl'):
        newest[tip['s']] = tip
    todo = [t for s, t in sorted(newest.items())
            if (not a.only or s in a.only) and not is_ancestor(t['head'], 'HEAD')]
    if not todo:
        print('no new tips')
    for t in todo:
        print(f"tip {t['s']} {t['head'][:12]} ({t.get('branch')}): {len(t['new_exact'])} new exact")
    if a.dry:
        return 0
    merged, failed = [], []
    for t in todo:
        before = C.git('rev-parse', 'HEAD')
        import subprocess
        m = subprocess.run(['git', '-C', str(C.ROOT), 'merge', '--no-ff', '-q', '-m',
                            f"Merge {t['s']} tip {t['head'][:12]} ({len(t['new_exact'])} new exact)", t['head']],
                           capture_output=True, text=True)
        if m.returncode and not resolve_sidecars(before, t['head']):
            subprocess.run(['git', '-C', str(C.ROOT), 'merge', '--abort'], capture_output=True)
            failed.append((t, 'merge conflict: ' + (m.stdout + m.stderr).strip()[:300]))
            continue
        code, rep, path = prove('HEAD', t['s'])
        status = {r['address']: r['status'] for r in rep.get('functions', [])}
        bad = [x for x in t['new_exact'] if status.get(C.norm(x)) != 'MATCH']
        if code != 0 or bad or rep.get('exact_regressions') or rep.get('invalids'):
            subprocess.run(['git', '-C', str(C.ROOT), 'reset', '-q', '--hard', before], check=True)
            failed.append((t, f'proof exit {code}, not MATCH: {bad[:5]}, regressions '
                              f'{len(rep.get("exact_regressions", []))}, report {path}'))
            continue
        merged.append(t)
        print(f"merged {t['s']} {t['head'][:12]}: proof PASS ({len(rep.get('functions', []))} functions)")
    for t, why in failed:
        print(f"ROLLED BACK {t['s']} {t['head'][:12]}: {why}")
    C.append_jsonl('merges.jsonl',
                   [dict(t=C.now(), head=C.git('rev-parse', 'HEAD'), merged=[x['head'] for x in merged],
                         failed=[dict(head=x['head'], why=w) for x, w in failed])])
    scoreboard()
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
