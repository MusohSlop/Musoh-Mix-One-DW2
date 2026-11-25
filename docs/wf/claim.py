"""claim.py: claim DW2 functions in the shared ledger before working them (workflow v2).

The ledger is <git common dir>/dw2-ledger/events.jsonl, shared by every worktree. The session name is
--session, else $DW2_SESSION, else the checkout (worktrees/sN or branch matching-sN is sN; the root
checkout is main).

  claim.py next --lane L [--n K] [--dry] [--parks [H]]
        hand out (and claim) the top K free rows of lane L from the newest docs/census/queue_*.tsv.
        Lanes: tool near donor mid far deep giant, or 'any' (lane order). --parks also lists parks
        whose owner has not touched them for H hours (default 2); take those with `take`.
  claim.py take ADDR|SYMBOL... [--note N] [--force]    claim rows (refused while another live claim holds)
  claim.py renew ADDR...                               keep your claims live (stale after 24 h with no event)
  claim.py park ADDR... --note N                       give a row up with what is left (search queue)
  claim.py release ADDR...                             give a row up with no note
  claim.py bank ADDR... --hash H                       the row is exact in commit H (gate.py --record does it)
  claim.py who ADDR...                                 owner, last event, and state on this checkout
  claim.py whoami                                      the session name this checkout claims as
  claim.py list [--all]                                your live claims (or everyone's)

Rows exact on main are never handed out; banked rows are never handed out again.
"""
import argparse
import glob
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402

RESET_AT = '2026-11-25T15:30:00Z'
LANES = ['tool', 'near', 'donor', 'mid', 'far', 'deep', 'giant']


def queue_file():
    qs = sorted(glob.glob(str(C.main_root() / 'docs' / 'census' / 'queue_*.tsv')) +
                glob.glob(str(C.ROOT / 'docs' / 'census' / 'queue_*.tsv')), key=lambda p: Path(p).name)
    if not qs:
        raise SystemExit('no docs/census/queue_*.tsv: run docs/wf/queue.py')
    return qs[-1]


def load_queue():
    lines = open(queue_file(), encoding='utf-8').read().splitlines()
    cols = lines[0].split('\t')
    return [dict(zip(cols, ln.split('\t'))) for ln in lines[1:] if ln.strip()]


def row_owners():
    """{addr: owner} from main's docs/census/owners.tsv: s2, s3 or parked. No row there = anyone may take it."""
    p = C.main_root() / 'docs' / 'census' / 'owners.tsv'
    if not p.exists():
        return {}
    return {ln.split('	')[0]: ln.split('	')[1] for ln in p.read_text(encoding='utf-8').splitlines()[1:] if ln.strip()}


def owners():
    """{addr: last event} from the ledger."""
    last = {}
    for e in C.read_jsonl('events.jsonl'):
        last[e['addr']] = e
    return last


def live(e):
    return e and e['ev'] in ('claim', 'take', 'renew', 'hit') and C.age_hours(e['t']) < C.STALE_HOURS


def resolve(tokens, queue):
    by_sym = {q['symbol']: q['addr'] for q in queue}
    out = []
    for t in tokens:
        if t in by_sym:
            out.append(by_sym[t])
        else:
            try:
                out.append(C.norm(t))
            except ValueError:
                raise SystemExit(f'{t}: not an address or a queued symbol')
    return out


def exact_here():
    """Exact on main (not on this checkout: a session's own unproved sidecar edit must not block take)."""
    return C.exact_at('main')


def event(sess, ev, addrs, **kw):
    C.append_jsonl('events.jsonl', [dict(t=C.now(), s=sess, ev=ev, addr=a, **kw) for a in addrs])


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=['next', 'take', 'renew', 'park', 'release', 'bank', 'who', 'whoami', 'list'])
    ap.add_argument('addrs', nargs='*')
    ap.add_argument('--session')
    ap.add_argument('--lane')
    ap.add_argument('--n', type=int, default=5)
    ap.add_argument('--note', default='')
    ap.add_argument('--hash')
    ap.add_argument('--dry', action='store_true')
    ap.add_argument('--force', action='store_true')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--parks', nargs='?', const=C.PARK_OPEN_HOURS, type=float)
    a = ap.parse_args()
    sess, how = C.session_info(a.session)
    if a.cmd == 'whoami':
        print(f'{sess} ({how})')
        return 0
    queue = load_queue()
    qby = {q['addr']: q for q in queue}
    with C.locked():
        last = owners()
        own = row_owners()
        if a.cmd == 'next':
            lanes = LANES if a.lane in (None, 'any') else [a.lane]
            if a.lane and a.lane != 'any' and a.lane not in LANES:
                raise SystemExit(f'unknown lane {a.lane}; lanes: {" ".join(LANES)} any')
            done = exact_here()
            # A row banked in any recorded tip is done even before main merges it, whatever came after.
            done |= {e['addr'] for e in C.read_jsonl('events.jsonl') if e['ev'] == 'bank'}
            picked, parks = [], []
            for q in sorted(queue, key=lambda q: lanes.index(q['lane']) if q['lane'] in lanes else 99):
                if q['lane'] not in lanes or q['addr'] in done:
                    continue
                if own.get(q['addr'], sess) != sess:
                    continue
                e = last.get(q['addr'])
                if e and e['ev'] == 'bank':
                    continue
                if live(e):
                    continue
                if e and e['ev'] == 'park':
                    # a park from before the 11-25 reset does not hide an owner's row; a later park does
                    if not (own.get(q['addr']) == sess and e['t'] < RESET_AT):
                        if a.parks is not None and C.age_hours(e['t']) >= a.parks:
                            parks.append((q, e))
                        continue
                if len(picked) < a.n:
                    picked.append(q)
            if picked and not a.dry:
                event(sess, 'claim', [q['addr'] for q in picked], note='next ' + ','.join(lanes))
            for q in picked:
                print(f"{'would claim' if a.dry else 'claimed'} {q['addr']} {q['symbol']} {q['size']}B "
                      f"score={q['score']} lane={q['lane']} fresh={q['fresh']} sib={q['siblings_exact']} {q['unit']}")
            for q, e in parks:
                print(f"open park {q['addr']} {q['symbol']} {q['size']}B score={q['score']} by {e['s']} "
                      f"{e['t']}: {e.get('note', '')}")
            if not picked and not parks:
                print('lane empty')
            return 0
        if a.cmd in ('list',):
            for addr, e in sorted(last.items()):
                if live(e) and (a.all or e['s'] == sess):
                    q = qby.get(addr, {})
                    print(f"{addr} {q.get('symbol', '?')} {e['s']} {e['ev']} {e['t']} {e.get('note', '')}")
            return 0
        addrs = resolve(a.addrs, queue)
        if not addrs:
            raise SystemExit('give at least one address or symbol')
        if a.cmd == 'who':
            done = exact_here()
            for addr in addrs:
                e = last.get(addr)
                q = qby.get(addr, {})
                state = 'exact on main' if addr in done else ('queued ' + q.get('lane', '')) if q else 'not queued'
                own = f"{e['s']} {e['ev']} {e['t']} {'live' if live(e) else 'not live'} {e.get('note', '')}" if e else 'no ledger events'
                print(f"{addr} {q.get('symbol', '')}: {state}; {own}")
            return 0
        if a.cmd == 'take':
            done = exact_here() | {e['addr'] for e in C.read_jsonl('events.jsonl') if e['ev'] == 'bank'}
            ok = []
            for addr in addrs:
                e = last.get(addr)
                if addr in done:
                    print(f'{addr}: already exact on main or banked in a recorded tip; not claimed')
                    continue
                if own.get(addr, sess) != sess and not a.force:
                    print(f"{addr}: refused, row is {own[addr]} in docs/census/owners.tsv")
                    continue
                if live(e) and e['s'] != sess and not a.force:
                    print(f"{addr}: refused, live claim by {e['s']} since {e['t']}")
                    continue
                ok.append(addr)
            if ok:
                event(sess, 'take', ok, note=a.note)
                print('claimed ' + ' '.join(ok))
            return 0 if len(ok) == len(addrs) else 1
        if a.cmd in ('renew', 'park', 'release'):
            mine = [x for x in addrs if last.get(x) and last[x]['s'] == sess]
            for x in set(addrs) - set(mine):
                print(f'{x}: not your claim; skipped')
            if a.cmd == 'park' and not a.note:
                raise SystemExit('park needs --note "what is left"')
            if mine:
                event(sess, a.cmd, mine, note=a.note)
                print(f"{a.cmd} {' '.join(mine)}")
            return 0
        if a.cmd == 'bank':
            if not a.hash:
                raise SystemExit('bank needs --hash COMMIT')
            event(sess, 'bank', addrs, hash=a.hash)
            print('banked ' + ' '.join(addrs))
            return 0


if __name__ == '__main__':
    sys.exit(main())
