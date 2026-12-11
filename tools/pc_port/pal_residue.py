#!/usr/bin/env python3
"""PC port: what a European release still compiles differently from the US game when it is built on the US game's
timing (DW2_PAL=0), and which of those lines still look like 50 Hz.

    python tools/pc_port/pal_residue.py [--region eu] [--all] [--out FILE]

For every source the lines the compiler gets for (region, DW2_PAL=0) are compared with the lines it gets for the US:
a line only the region has is the release's own (text, sectors, the 512-line screen, file formats) and should hold
no time. Lines among them with a timing look (a factor 1.2 or 5/6, fptosi of a frame, "50 Hz", a step or a timer)
are printed for reading; --all prints every one. Conditionals other than those on DW2_REGION and DW2_PAL are taken
as they stand (both branches). Stdlib only.
"""
import argparse, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
VALUE = {'JP': 0, 'US': 1, 'EU': 2, 'FR': 3, 'DE': 4}
REG = re.compile(r'^#\s*(if|elif)\s+DW2_REGION\s*(>=|==|<=|<|>|!=)\s*DW2_REGION_(JP|US|EU|FR|DE)\b')
PAL = re.compile(r'^#\s*(if|elif)\s+(!?)\s*DW2_PAL\b')
OPS = {'>=': lambda a, b: a >= b, '==': lambda a, b: a == b, '<': lambda a, b: a < b,
       '<=': lambda a, b: a <= b, '>': lambda a, b: a > b, '!=': lambda a, b: a != b}
LOOK = re.compile(r'1\.2f|1\.1f|/ ?1\.2|\* ?1\.2|\* ?5 ?/ ?6|\*5\+3\)/6|5 ?/ ?6\b|50 ?/ ?60|60\.0f ?/ ?50|fptosi|50 ?Hz|\b[Pp][Aa][Ll]\b.*(frame|tick|step|speed)|'
                  r'\b(step|timer|frames?)\b.*=', re.I)


def active(lines, region, pal):
    """Indices of the lines compiled for (region, pal). A conditional on anything else passes both branches."""
    out, stack = [], []          # [kind, taken already, active now]; kind 'x' = not ours
    for i, line in enumerate(lines):
        s = line.strip()
        m, p = REG.match(s), PAL.match(s)
        if m or p:
            hit = OPS[m.group(2)](region, VALUE[m.group(3)]) if m else (bool(pal) != bool(p.group(2)))
            word = (m or p).group(1)
            if word == 'if':
                stack.append(['r', hit, hit])
            elif stack and stack[-1][0] == 'r':
                top = stack[-1]
                top[2] = hit and not top[1]
                top[1] = top[1] or hit
        elif re.match(r'#\s*if', s):
            stack.append(['x', True, True])
        elif re.match(r'#\s*(else|elif)', s):
            if stack and stack[-1][0] == 'r':
                top = stack[-1]
                top[2] = not top[1]
                top[1] = True
        elif re.match(r'#\s*endif', s):
            if stack:
                stack.pop()
        elif all(x[2] for x in stack):
            out.append(i)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--region', default='eu')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--out')
    a = ap.parse_args()
    region = VALUE[a.region.upper()]
    out = open(a.out, 'w', encoding='utf-8') if a.out else sys.stdout
    files = own = shown = 0
    for base, pats in (('src', ('*.c', '*.cpp', '*.cc', '*.h', '*.hpp')), ('include', ('*.h',))):
        for pat in pats:
            for p in sorted((ROOT / base).rglob(pat)):
                if not p.is_file() or p.name in ('_data.c', 'region.h') or 'legacy' in p.parts:
                    continue
                text = p.read_bytes().decode('utf-8', errors='replace')
                if 'DW2_REGION' not in text:
                    continue
                lines = text.split('\n')
                mine = set(active(lines, region, 0)) - set(active(lines, 1, 0))
                if not mine:
                    continue
                files += 1
                own += len(mine)
                hits = [i for i in sorted(mine) if a.all or LOOK.search(lines[i])]
                for i in hits:
                    out.write('%s:%d: %s\n' % (p.relative_to(ROOT).as_posix(), i + 1, lines[i].strip()[:150]))
                shown += len(hits)
    print('%s on the US timing: %d files with lines of its own, %d lines; %d printed' % (a.region, files, own, shown),
          file=sys.stderr)


if __name__ == '__main__':
    main()
