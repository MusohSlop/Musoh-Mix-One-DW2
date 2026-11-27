"""gate.py: the check before every commit that adds exact functions, and the tip record after it.

  python docs/wf/gate.py [--session S] [--base REV] [--no-proof]   check committed HEAD against main
  python docs/wf/gate.py --record [--session S]                    after a passing gate: record the tip

Run it on a clean, committed HEAD. It compares HEAD with its merge base on `main` (or --base) and blocks on:

  1. uncommitted changes (the proof must be of the commit that gets merged);
  2. paths outside a matching session's area: s2-s5 change only src/, census/ notes and
     docs/local/handoff_<session>.md. include/, tools/, status/, config/ are main's (or the tool lane's,
     with --tool-lane) and need a full proof (docs/wf/ itself is main's);
  3. on added source lines: inline asm (asm, __asm__), .word/.byte/.long emission, #pragma GCC optimize,
     section attributes, register-asm variables (an empty-template `__asm__("" : ...)` on one line is
     allowed with a FAKEMATCH: tag, decision 10, 11-26; so is a one-line local declaration
     `register <type> <name> asm("$N")` (N 0-31, optional initializer), same tag, decision 10, 11-26 07:5xZ);
  4. on added source lines: `volatile` or a `FAKEMATCH`-class device without a `FAKEMATCH:` tag on the same
     line or in the comment block directly above that statement;
  5. newly exact functions that are not claimed by this session in the ledger, or already exact on main;
  6. a newly exact unit whose compile profile no exact sibling in the same TU uses on main
     (decision 4, 11-19); --tool-lane lets the tool lane pin a new opt-in profile. An already exact
     unit may be re-profiled when it stays MATCH and that makes its TU uniform (Daniel, 11-19);
  7. the VM proof (docs/local/local_verify.py against the proof base in the ledger dir) failing, any
     invalid or regressed function, or a newly claimed exact function that is not MATCH;
  8. region check (main has status/<region>/ledger.json, e.g. us): the changed src/ units are checked against the
     region executable (tools/verify_all.py --region R --only-source ...). A function exact in main's
     status/<region>/ledger.json that is no longer MATCH blocks; a newly region-exact function must belong to this
     session in docs/census/<region>_owners.tsv (no row there = anyone). A new or moved unit may claim a function
     that is already exact on main (a region migration, e.g. a legacy unit moved to src/ for its US guards) when the
     region does not have it exact yet, or when it moved with its legacy unit (migrate.py copy, "migrated_from"):
     the JP proof must still show it MATCH. A region-only unit (sidecar
     "functions": [], "functions_<region>") is no JP change (the JP proof skips it): step 8 finds its rows by region
     address and, for a unit claiming exact, requires MATCH. --no-region skips step 8 (a region-only exact unit
     then fails).

--record appends the tip to <ledger>/tips.jsonl and banks its new exact functions. main's merge_all.py
reads that file; nobody relays hashes by hand.
"""
import argparse
import json
import re
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402
import vm  # noqa: E402

SRC_EXT = ('.c', '.cpp', '.cc', '.h', '.inc')
BANNED = [
    (re.compile(r'\b(__asm__|asm)\b\s*(volatile|__volatile__)?\s*\('), 'inline asm'),
    (re.compile(r'^\s*\.(word|byte|long|half|dword)\b|"\s*\.(word|byte|long)\b'), 'byte emission'),
    (re.compile(r'#\s*pragma\s+GCC\s+optimize|__attribute__\s*\(\(\s*optimize'), 'in-source optimisation flag'),
    (re.compile(r'__attribute__\s*\(\(\s*section'), 'section attribute'),
    (re.compile(r'\bregister\b[^;]*\b(asm|__asm__)\s*\('), 'register-asm variable'),
]
NEEDS_TAG = re.compile(r'\bvolatile\b')
# Zero-byte asm statement (WORKFLOW_V2 decision 10, 11-26): an empty template ("" then `:` or `)`) on the
# same line as the asm keyword emits no instruction; it is allowed as a scheduling/register barrier when
# tagged FAKEMATCH: like volatile. Any non-empty template, or one split onto another line, stays blocked.
EMPTY_ASM = re.compile(r'\b(__asm__|asm)\b\s*(volatile|__volatile__)?\s*\(\s*""\s*[:)]')
ASM_ANY = re.compile(r'\b(__asm__|asm)\b\s*(volatile|__volatile__)?\s*\(')
# Local register-asm variable (decision 10, 11-26, s3's request for OMakeMsgVifgt): a one-line declaration inside a
# function body, `register <type> <name> asm("$N")` or `__asm__("$N")`, N 0-31, with an optional initializer and only a
# comment after it. It pins the variable to a hard register and emits nothing. Allowed with a FAKEMATCH: tag (line or
# comment block above); file-scope (global) register variables, other asm strings and multi-line forms stay blocked.
REG_ASM = re.compile(r'^\s*register\s+[A-Za-z_][\w\s*]*?[\s*][A-Za-z_]\w*\s*(?:asm|__asm__)\s*\(\s*'
                     r'"\$(?:[0-9]|[12][0-9]|3[01])"\s*\)\s*(?:=[^;{}]*)?;\s*(?://.*|/\*.*?\*/\s*)?$')
COMMENT_OR_LITERAL = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
MATCHING_OK = re.compile(r'^(src/|docs/census/notes_|docs/local/handoff_|docs/local/round_reports/|docs/local/s[2-9]_tools/)')


def proof_base():
    p = C.ledger_dir() / 'proof_base.json'
    if not p.exists():
        raise SystemExit('no proof base: main records one with merge_all.py --set-base COMMIT after a full proof')
    return json.loads(p.read_text())['commit']


def added_lines(base, path):
    """[(line number, text, previous lines)] for lines HEAD adds to path."""
    diff = C.git('diff', '-U0', f'{base}..HEAD', '--', path)
    new = C.git('show', f'HEAD:{path}').splitlines()
    out = []
    for m in re.finditer(r'^@@ -\d+(?:,\d+)? \+(\d+)(?:,(\d+))? @@', diff, re.M):
        start, n = int(m.group(1)), int(m.group(2) or 1)
        for i in range(start, start + n):
            if 1 <= i <= len(new):
                out.append((i, new[i - 1], new))
    return out


def tagged(i, lines):
    """FAKEMATCH tag on line i, or in the comment block directly above it (no code or blank line between)."""
    if 'FAKEMATCH' in lines[i - 1]:
        return True
    j = i - 2
    while j >= 0:
        s = lines[j].strip()
        if not s:
            return False
        if s.startswith(('//', '/*', '*')) or s.endswith('*/'):
            if 'FAKEMATCH' in s:
                return True
            j -= 1
            continue
        return False
    return False


def brace_depth(i, lines):
    """Brace depth at the start of line i (1-based), comments and string/char literals skipped."""
    text = COMMENT_OR_LITERAL.sub(' ', '\n'.join(lines[:i - 1]))
    return text.count('{') - text.count('}')


def lint_line(p, i, text, lines):
    """Source-lint errors (rules 3-4) for added line i of p."""
    errors = []
    n_asm = len(ASM_ANY.findall(text))
    empty_asm = (n_asm == len(EMPTY_ASM.findall(text)) > 0)
    reg_asm = n_asm == 1 and bool(REG_ASM.match(text)) and brace_depth(i, lines) > 0
    if empty_asm and not tagged(i, lines):
        errors.append(f'{p}:{i}: empty asm without a FAKEMATCH: tag on the line or the comment above')
    if reg_asm and not tagged(i, lines):
        errors.append(f'{p}:{i}: register-asm variable without a FAKEMATCH: tag on the line or the comment above')
    for rx, what in BANNED:
        if empty_asm and what == 'inline asm':
            continue
        if reg_asm and what in ('inline asm', 'register-asm variable'):
            continue
        if rx.search(text):
            errors.append(f'{p}:{i}: {what}: {text.strip()[:80]}')
    if NEEDS_TAG.search(text) and not tagged(i, lines):
        errors.append(f'{p}:{i}: volatile without a FAKEMATCH: tag on the line or the comment above')
    return errors


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--session')
    ap.add_argument('--base', help='compare against this commit instead of merge-base(HEAD, main)')
    ap.add_argument('--record', action='store_true')
    ap.add_argument('--no-proof', action='store_true', help='lint only (never enough for --record)')
    ap.add_argument('--tool-lane', action='store_true', help='tool lane: allow tools/ and new pinned profiles')
    ap.add_argument('--jobs', type=int, default=3)
    ap.add_argument('--no-region', action='store_true', help='skip the region check (step 8)')
    ap.add_argument('--region-base', help='step 8: read config/regions, status/<r>/ledger.json and '
                    'docs/census/<r>_owners.tsv from this commit instead of main (a region not yet on main)')
    a = ap.parse_args()
    sess = C.session_info(a.session)[0]
    head = C.git('rev-parse', 'HEAD')
    if a.record:
        return record(sess, head)

    errors, notes = [], []
    if C.git('status', '--porcelain', '--untracked-files=no'):
        errors.append('uncommitted changes to tracked files: commit first, the gate proves HEAD')
    main_rev = C.git('rev-parse', 'main')
    base = a.base or C.git('merge-base', 'HEAD', main_rev)
    print(f'gate: session {sess}, HEAD {head[:12]}, base {base[:12]}')
    paths = [p for p in C.git('diff', '--name-only', f'{base}..HEAD').splitlines() if p]
    # A file whose HEAD content equals main's came in through `git merge main`: not this session's change.
    same_as_main = set(paths) - set(C.git('diff', '--name-only', main_rev, 'HEAD', '--', *paths).splitlines())         if paths else set()
    paths = [p for p in paths if p not in same_as_main]

    # 2. paths
    for p in paths:
        if sess == 'main' or MATCHING_OK.match(p):
            continue
        if a.tool_lane and p.startswith(('tools/ee-gcc', 'tools/ee-gcc-src/', 'tools/ee-gcc-variants/',
                                        'status/toolchain', 'tests/')):
            continue
        errors.append(f'{p}: outside a matching session\'s area (ask main)')

    # 3-4. source lints on added lines
    for p in paths:
        if not p.endswith(SRC_EXT):
            continue
        try:
            rows = added_lines(base, p)
        except SystemExit:
            continue           # deleted file
        for i, text, lines in rows:
            errors.extend(lint_line(p, i, text, lines))

    # 5-6. sidecars: newly exact functions
    head_side = {}
    for p in paths:
        if p.endswith('.unit.json'):
            try:
                head_side[p] = json.loads(C.git('show', f'HEAD:{p}'))
            except (SystemExit, json.JSONDecodeError):
                pass
    main_state = {}
    main_side = C.sidecars(rev=main_rev)
    for r in C.ledger_rows(rev=main_rev):
        st = r['state']
        for path, j in main_side.get(r['address'], []):
            if st == 'nonmatching' and j.get('state') not in (None, 'nonmatching'):
                st = 'exact'
        main_state[r['address']] = st
    tu_profiles = {}
    for addr, lst in main_side.items():
        for path, j in lst:
            if j.get('state') in C.EXACT:
                tu_profiles.setdefault(C.tu_of(path), set()).add(C.profile_of(j))
    regions = {} if a.no_region else region_bases(C.git('rev-parse', a.region_base) if a.region_base else main_rev)
    # A region-only unit (sidecar "functions": [], "functions_<region>"): no Japanese change (the JP proof skips
    # it); only step 8 proves it, so it needs that region's check.
    for p, j in head_side.items():
        need = sorted(k[len('functions_'):] for k, v in j.items() if k.startswith('functions_') and isinstance(v, list))
        if not j.get('functions') and need and j.get('state') in C.EXACT and any(r not in regions for r in need):
            errors.append(f'{p}: region-only unit for {", ".join(need)}: only step 8 proves it (run without '
                          f'--no-region; main needs status/<region>/ledger.json)')
    migrated = []
    events = C.read_jsonl('events.jsonl')
    last = {}
    for e in events:
        last[e['addr']] = e
    new_exact = []
    for p, j in head_side.items():
        if j.get('state') not in C.EXACT:
            continue
        try:
            old = json.loads(C.git('show', f'{base}:{p}'))
        except SystemExit:
            old = {}
        if old.get('state') in C.EXACT and C.profile_of(old) == C.profile_of(j):
            continue
        for addr in j.get('functions') or []:
            if old.get('state') in C.EXACT:
                continue
            if main_state.get(addr) in C.EXACT:
                open_in = [r for r, b in regions.items() if C.norm(addr) in b['by_jp']
                           and b['by_jp'][C.norm(addr)]['state'] not in C.EXACT]
                if open_in:
                    migrated.append((addr, p))
                    notes.append(f'{addr} ({p}): already exact on main, region migration for {", ".join(open_in)} '
                                 f'(the JP proof must keep it MATCH)')
                elif moved_with_unit(j, addr, main_rev):
                    migrated.append((addr, p))
                    notes.append(f'{addr} ({p}): already exact on main, moved with its unit ({j["migrated_from"]}; '
                                 f'JP and region proofs must keep it MATCH)')
                else:
                    errors.append(f'{addr} ({p}): already exact on main')
                continue
            new_exact.append((addr, p))
            e = last.get(C.norm(addr))
            if not e or e['s'] != sess or e['ev'] not in ('claim', 'take', 'renew', 'hit', 'bank'):
                errors.append(f'{addr} ({p}): not claimed by {sess} in the ledger (claim.py take {addr})')
        if any(q == p for _, q in migrated) and not any(q == p for _, q in new_exact):
            continue           # a region migration keeps its own (proven) profile
        prof = C.profile_of(j)
        sibs = tu_profiles.get(C.tu_of(p), set())
        if old.get('state') in C.EXACT:
            # Re-profiling an exact unit (Daniel, 11-19 10:46Z): allowed when it stays MATCH (the proof
            # below checks) and it makes its TU uniform. Land the re-profile first; then a new match can
            # use that profile as its sibling's.
            notes.append(f'{p}: exact unit re-profiled to {prof[:2]}; the proof must keep it MATCH')
            continue
        # Decision 10 (11-26, patches 16, 17, 17c): the -easm/-easmdel/-eglue/-eglue-easm/-edetach/-edetach-easm/-edetach-easmdel
        # compilers differ from -divnop-1104 only for an empty-template asm, so for the sibling rule they count as
        # -divnop-1104.
        base = prof
        if str(prof[0]).endswith(('-1104-easm', '-1104-easmdel', '-1104-eglue', '-1104-eglue-easm', '-1104-edetach',
                                    '-1104-edetach-easm', '-1104-edetach-easmdel')):
            base = (str(prof[0]).split('-1104-')[0] + '-1104',) + tuple(prof[1:])
            if base in sibs:
                notes.append(f'{p}: {prof[0]} counts as its -divnop-1104 sibling profile (patch 16, decision 10)')
        if sibs and prof not in sibs and base not in sibs and not a.tool_lane:
            errors.append(f'{p}: profile {prof[:4]} {list(prof[4])} is used by no exact unit in {C.tu_of(p)} '
                          f'(decision 4: reuse a sibling profile)')
        elif not sibs:
            notes.append(f'{p}: no exact sidecar unit in {C.tu_of(p)} to compare its profile with')

    for n in notes:
        print('note: ' + n)
    if errors:
        print('\n'.join('ERROR ' + e for e in errors))
        print(f'GATE FAILED ({len(errors)} errors)')
        return 1
    if a.no_proof:
        print(f'lint OK, {len(new_exact)} newly exact functions; proof skipped (--no-proof)')
        return 0

    # 7. proof in the VM
    pbase = proof_base()
    vm.sync(sess)
    stamp = time.strftime('%Y%m%d-%H%M%S')
    out = f'/home/dw2/wt-runs/{sess}/{stamp}'
    cmd = (f'mkdir -p /home/dw2/wt-runs/{sess} && cd {vm.wt(sess)} && '
           f'python3 docs/local/local_verify.py --base {pbase} --out {out} '
           f'--cache /home/dw2/dw2-cache/wf-cache --jobs {min(a.jobs, 3)} > {out}.json 2> {out}.err; '
           f'echo EXIT=$?; tail -3 {out}.err')
    print(f'gate: proving {head[:12]} against proof base {pbase[:12]} in {vm.wt(sess)} ...', flush=True)
    r = vm.run(cmd, check=False)
    m = re.search(r'EXIT=(\d+)', r.stdout)
    code = int(m.group(1)) if m else 99
    rep = vm.run(f'cat {out}.json', check=False).stdout
    try:
        report = json.loads(rep)
    except json.JSONDecodeError:
        print(r.stdout[-2000:], r.stderr[-2000:])
        print('GATE FAILED (no proof report)')
        return 1
    status = {row['address']: row['status'] for row in report.get('functions', [])}
    for addr, p in new_exact + migrated:
        if status.get(C.norm(addr)) != 'MATCH':
            errors.append(f'{addr} ({p}): proof says {status.get(C.norm(addr), "not checked")}')
    for row in report.get('exact_regressions', []):
        errors.append(f"regression {row['address']} {row.get('symbol')}: {row['status']}")
    for row in report.get('invalids', []):
        errors.append(f"invalid {row['address']} {row.get('symbol')}: {row['status']}")
    if code == 2:
        errors.append(f"full verification required: {report.get('reason', '')} (ask main)")
    elif code != 0 and not errors:
        errors.append(f'local_verify exit {code}')
    region_new = {}
    if regions and not errors:
        k = len(notes)
        region_new = region_check(sess, regions, paths, out, a.jobs, errors, notes)
        for n in notes[k:]:
            print('note: ' + n)
    result = dict(t=C.now(), s=sess, head=head, base=base, proof_base=pbase, report=f'{out}.json',
                  result='PASS' if not errors else 'FAIL', new_exact=[x for x, _ in new_exact],
                  checked=len(report.get('functions', [])), migrated=[x for x, _ in migrated],
                  region_new_exact=region_new)
    C.append_jsonl('gates.jsonl', [result])
    if errors:
        print('\n'.join('ERROR ' + e for e in errors))
        print(f'GATE FAILED ({len(errors)} errors); report {out}.json')
        return 1
    nb = sum(s['row']['size'] for s in C.current_state() if s['row']['address'] in {x for x, _ in new_exact})
    rn = '; '.join(f'{r} {len(v)} newly exact' for r, v in region_new.items())
    print(f'GATE OK: {len(new_exact)} newly exact functions ({nb:,} B), '
          f'{len(report.get("functions", []))} functions proved' + (f'; {rn}' if rn else '') + '; now run gate.py --record')
    return 0


_LEGACY = {}


def moved_with_unit(side, addr, rev):
    """True when side is a migrate.py copy ("migrated_from": "legacy:ID") of main's legacy unit ID and that unit
    claims addr: a function exact everywhere that moved along with its unit's other functions (s6, 11-26)."""
    mf = side.get('migrated_from') or ''
    if not mf.startswith('legacy:'):
        return False
    if rev not in _LEGACY:
        try:
            _LEGACY[rev] = {u['id']: {C.norm(f['address']) for f in u['functions']}
                            for u in json.loads(C.git('show', f'{rev}:config/units.json'))['units']}
        except (SystemExit, ValueError, KeyError):
            _LEGACY[rev] = {}
    return C.norm(addr) in _LEGACY[rev].get(mf[len('legacy:'):], set())


def region_bases(rev):
    """{region: dict(by_jp={jp: row}, by_addr={region address: row}, owners={region address: owner})} for every
    config/regions/<r> whose status/<r>/ledger.json exists at rev (step 8)."""
    out = {}
    names = C.git('ls-tree', '--name-only', f'{rev}:config/regions', check=False).splitlines()
    for r in names:
        try:
            rows = json.loads(C.git('show', f'{rev}:status/{r}/ledger.json'))['functions']
        except (SystemExit, json.JSONDecodeError):
            continue
        owners = {}
        try:
            for ln in C.git('show', f'{rev}:docs/census/{r}_owners.tsv').splitlines()[1:]:
                f = ln.split('\t')
                if len(f) >= 2 and f[0].startswith('0x'):
                    owners[C.norm(f[0])] = f[1]
        except SystemExit:
            pass
        out[r] = dict(by_jp={C.norm(x['jp_address']): x for x in rows if x.get('jp_address')},
                      by_addr={C.norm(x['address']): x for x in rows}, owners=owners)
    return out


def region_check(sess, regions, paths, out, jobs, errors, notes):
    """Step 8: check the changed src/ units against each region executable; returns {region: [new exact addresses]}."""
    srcs = sorted(p for p in paths if p.startswith('src/') and p.endswith(('.c', '.cpp', '.cc', '.unit.json')))
    hdrs = [p for p in paths if p.startswith('src/') and p.endswith(('.h', '.inc'))]
    if hdrs:
        notes.append(f"region check covers the changed units only; {len(hdrs)} changed src headers are left to the "
                     f"cycle's region proof")
    found = {}
    if not srcs:
        return found
    for r, b in regions.items():
        ro = f'{out}-{r}'
        cmd = (f'cd {vm.wt(sess)} && python3 -B tools/verify_all.py --region {r} --no-legacy --no-sdk '
               f'--jobs {min(jobs, 3)} --out {ro} ' + ' '.join(f"--only-source '{p}'" for p in srcs) +
               f' > {ro}.log 2>&1; echo EXIT=$?; tail -2 {ro}.log')
        print(f'gate: region check ({r}) of {len(srcs)} changed paths ...', flush=True)
        res = vm.run(cmd, check=False, timeout=3600)
        try:
            doc = json.loads(vm.run(f'cat {ro}/units.json', check=False).stdout)
        except json.JSONDecodeError:
            errors.append(f'region {r}: no units.json from verify_all ({res.stdout[-300:].strip()})')
            continue
        new = region_results(r, b, doc, sess, errors, notes)
        if doc.get('unmatched_paths'):
            notes.append(f"region {r}: not a src unit, left to the cycle's region proof: {', '.join(doc['unmatched_paths'][:5])}")
        notes.append(f"region {r}: {len(doc['units'])} units checked, {len(new)} newly exact")
        found[r] = sorted(set(new))
    return found


def region_results(r, b, doc, sess, errors, notes):
    """Step 8 verdicts on one region's verify_all --only-source units.json; returns the newly region-exact addresses.
    A region-only function (key '<region>:<address>', "region_only") is found by its region address, and in a unit
    claiming exact it must be MATCH and must build: no Japanese proof covers it."""
    new = []
    for u in doc['units']:
        only = u.get('region_only') or any(f.get('region_only') for f in u['functions'].values())
        if u.get('error'):
            had = [jp for jp, f in u['functions'].items() if not f.get('region_only')
                   and (b['by_jp'].get(C.norm(jp)) or {}).get('state') in C.EXACT]
            # a unit with no region-exact function may not build for the region yet (it needs a region body)
            (errors if had or (only and u['claim'] == 'exact') else notes).append(f"region {r}: {u['id']}: {u['error'][:200]}")
            continue
        for jp, f in u['functions'].items():
            if f.get('region_only'):
                row = b['by_addr'].get(C.norm(f['region_address']))
                if row is None or row.get('jp_address'):
                    errors.append(f"region {r} {jp} ({u['sidecar']}): not a region-only row of status/{r}/ledger.json")
                    continue
                if u['claim'] == 'exact' and f['result'] != 'MATCH':
                    errors.append(f"region {r} {jp} {row['symbol']} ({u['sidecar']}): region-only unit claims exact, "
                                  f"check says {f['result'][:120]}")
                    continue
            else:
                row = b['by_jp'].get(C.norm(jp))
            if f['result'] == 'REGION-ABSENT' or row is None:
                continue
            ra = C.norm(row['address'])
            if row['state'] in C.EXACT and f['result'] != 'MATCH':
                errors.append(f"region {r} regression {ra} {row['symbol']} ({u['sidecar']}): {f['result'][:120]}")
            elif f['result'] == 'MATCH' and row['state'] not in C.EXACT and u['claim'] == 'exact':
                own = b['owners'].get(ra)
                if own and own != sess:
                    errors.append(f"region {r} {ra} {row['symbol']}: owned by {own} in docs/census/{r}_owners.tsv")
                else:
                    new.append(ra)
    return new


def record(sess, head):
    gates = [g for g in C.read_jsonl('gates.jsonl') if g['head'] == head and g['s'] == sess]
    if not gates or gates[-1]['result'] != 'PASS':
        raise SystemExit('no passing gate for HEAD: run gate.py first')
    g = gates[-1]
    branch = C.git('branch', '--show-current', check=False)
    with C.locked():
        C.append_jsonl('tips.jsonl', [dict(t=C.now(), s=sess, head=head, branch=branch, base=g['base'],
                                            new_exact=g['new_exact'], report=g['report'],
                                            region_new_exact=g.get('region_new_exact') or {})])
        if g['new_exact']:
            C.append_jsonl('events.jsonl', [dict(t=C.now(), s=sess, ev='bank', addr=C.norm(x), hash=head)
                                             for x in g['new_exact']])
    rn = ''.join(f', {len(v)} new {r} exact' for r, v in (g.get('region_new_exact') or {}).items())
    print(f'recorded tip {head[:12]} ({branch}) with {len(g["new_exact"])} new exact functions{rn}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
