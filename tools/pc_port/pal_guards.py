#!/usr/bin/env python3
"""PC port: the conditionals that separate the 50 Hz releases (Europe, France, Germany) from the US game.

    python tools/pc_port/pal_guards.py list [--out FILE]     # every such conditional, with a first guess at its kind
    python tools/pc_port/pal_guards.py timing [--apply]      # the ones that are 50 Hz timing: test DW2_PAL instead
    python tools/pc_port/pal_guards.py move FILE[:LINE] ...  # ones read and found to be timing (FILE: all of the file's)

The port runs every release on the US game's 60 ticks a second (Daniel, 2026-11-29: the other releases supply their
assets, the game's logic and frame rates are the US game's). A conditional that only rescales time for 50 Hz (a
frame count at 5/6, a speed or step at 6/5) therefore tests DW2_PAL (include/region.h): 1 on the PS2 in the three
European releases, where it is the same test as before and the bytes cannot move, and 0 in every PC build.
Conditionals that are about the release's content (text, disc sectors, the 512-line screen, memory card names)
keep testing DW2_REGION.

`timing` takes only what cannot be anything else: a conditional that defines a rescaling macro (PAL_SCALE,
FR(n) ((n) * 5 / 6), a ..._STEP) in both branches. The rest is for reading (`list`): numbers at 5/6 or 6/5 are
often times but sometimes screen rows (360 against 300), and "50 Hz" in a comment may be about a file's format
(the European event cameras are keyed in 50ths) and then must stay with the release.
Stdlib only.
"""
import argparse, collections, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
NUM = re.compile(r'(?<![\w.])(0x[0-9a-fA-F]+|\d+\.\d*(?:e-?\d+)?f?|\d+)(?![\w.])')
HEAD = re.compile(r'^(\s*#\s*)(if|elif)(\s+)DW2_REGION\s*(>=|<)\s*DW2_REGION_EU\b(.*)$')
SCALE_MACRO = re.compile(r'#\s*define\s+(PAL_SCALE|VY_SCALE|MOTION_FRAME_STEP|OC_FR|DW2_FRAMES|NEXT_FRAME|\w*_STEP)\b')
TICK_MACRO = re.compile(r'#\s*define\s+\w+\((\w+)\)\s*\(\(\1\)\s*\*\s*5\s*/\s*6\)')      # FR(n) ((n) * 5 / 6)


def val(t):
    try:
        return float(int(t, 16)) if t.lower().startswith('0x') else float(t.rstrip('f'))
    except ValueError:
        return None


def guess(eu, us, head):
    e, u = ' '.join(eu), ' '.join(us)
    first = ' '.join([head] + eu[:3])
    if eu and TICK_MACRO.search(eu[0]):
        return 'timing: rescaling macro'
    if re.search(r'50 ?Hz', first) and not re.search(r'512|PAL screen', first):
        return 'says 50 Hz (to read)'
    if eu and SCALE_MACRO.search(eu[0]) and us and SCALE_MACRO.search(us[0]):
        return 'timing: rescaling macro'
    if 'DW2_SECTOR' in e or 'SEC(' in e or re.search(r'sector|_sec\b', e + u, re.I):
        return 'sector'
    ne, nu = [val(x) for x in NUM.findall(e)], [val(x) for x in NUM.findall(u)]
    if NUM.sub('#', e) == NUM.sub('#', u) and len(ne) == len(nu) and ne != nu:
        ratios = [a / b for a, b in zip(ne, nu) if a != b and b]
        if ratios and all(abs(r - 5 / 6) < 0.03 or abs(r - 1.2) < 0.03 for r in ratios):
            return 'numbers at 5/6 or 6/5 (to read)'
        if ratios and all(abs(r - 512 / 448) < 0.04 or abs(r - 448 / 512) < 0.04 for r in ratios):
            return 'screen: numbers at 512/448'
        return 'numbers'
    if '"' in e or '"' in u:
        return 'text'
    return 'code'


def sources():
    for base, pats in (('src', ('*.c', '*.cpp', '*.cc', '*.h', '*.hpp')), ('include', ('*.h',))):
        for pat in pats:
            for p in sorted((ROOT / base).rglob(pat)):
                if p.is_file() and p.name not in ('_data.c', 'region.h') and 'legacy' not in p.parts:
                    yield p


def conditionals(lines):
    """(line index, head match, [(directive line index, body lines)]) of every Europe conditional."""
    for i, line in enumerate(lines):
        m = HEAD.match(line.rstrip('\r'))
        if not m:
            continue
        depth, j, branches = 0, i + 1, [(i, [])]
        while j < len(lines):
            t = lines[j].strip()
            if t.startswith('#if'):
                depth += 1
            elif t.startswith('#endif'):
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and (t.startswith('#else') or t.startswith('#elif')):
                branches.append((j, []))
                j += 1
                continue
            branches[-1][1].append(lines[j].rstrip('\r'))
            j += 1
        yield i, m, branches


def move(items):
    """Conditionals read and found to be timing: FILE:LINE for one, FILE for every Europe conditional of the file
    (a file whose only differences from the US game are timing: the PC build then compiles the US text)."""
    n = 0
    for item in items:
        path, _, line = item.partition(':')
        p = ROOT / path
        lines = p.read_bytes().decode('utf-8', errors='surrogateescape').split('\n')
        todo = [int(line) - 1] if line else [i for i, x in enumerate(lines) if HEAD.match(x.rstrip('\r'))]
        for i in todo:
            m = HEAD.match(lines[i].rstrip('\r'))
            if not m:
                raise SystemExit('%s: line %d is not a Europe conditional: %s' % (path, i + 1, lines[i][:80]))
            pre, word, gap, op, rest = m.groups()
            cr = '\r' if lines[i].endswith('\r') else ''
            lines[i] = '%s%s%s%s%s%s' % (pre, word, gap, 'DW2_PAL' if op == '>=' else '!DW2_PAL', rest, cr)
            n += 1
        p.write_bytes('\n'.join(lines).encode('utf-8', errors='surrogateescape'))
    print('%d conditionals moved to DW2_PAL' % n)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=('list', 'timing', 'move'))
    ap.add_argument('items', nargs='*')
    ap.add_argument('--out')
    ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    if a.cmd == 'move':
        return move(a.items)
    out = open(a.out, 'w', encoding='utf-8') if a.out else None
    kinds, changed = collections.Counter(), 0
    for p in sources():
        raw = p.read_bytes().decode('utf-8', errors='surrogateescape')
        lines = raw.split('\n')
        edits = []
        for i, m, branches in conditionals(lines):
            pre, word, gap, op, rest = m.groups()
            eu = branches[0][1]
            us = branches[1][1] if len(branches) > 1 else []
            if op == '<':
                eu, us = us, eu
            if word == 'elif':
                us = branches[1][1] if len(branches) > 1 else []
            k = guess(eu, us, lines[i])
            kinds[k] += 1
            if out and a.cmd == 'list':
                out.write('=== %s:%d  [%s]\n' % (p.relative_to(ROOT).as_posix(), i + 1, k))
                for n, (at, body) in enumerate(branches):
                    out.write('  ' + lines[at].strip() + '\n')
                    for b in body[:16]:
                        out.write('      ' + b[:150] + '\n')
                    if len(body) > 16:
                        out.write('      ... %d more lines\n' % (len(body) - 16))
            if a.cmd == 'timing' and k.startswith('timing'):
                cr = '\r' if lines[i].endswith('\r') else ''
                edits.append((i, '%s%s%s%s%s%s' % (pre, word, gap, 'DW2_PAL' if op == '>=' else '!DW2_PAL', rest, cr)))
                print('%s:%d  [%s]  %s' % (p.relative_to(ROOT).as_posix(), i + 1, k, (eu[0].strip() if eu else '')[:90]))
        if edits and a.apply:
            for i, text in edits:
                lines[i] = text
            p.write_bytes('\n'.join(lines).encode('utf-8', errors='surrogateescape'))
            changed += 1
    for k, v in kinds.most_common():
        print('%5d  %s' % (v, k))
    if a.cmd == 'timing':
        print('%d files %s' % (changed, 'rewritten' if a.apply else 'would change (no --apply)'))


if __name__ == '__main__':
    main()
