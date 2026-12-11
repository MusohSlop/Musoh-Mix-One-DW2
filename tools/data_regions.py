#!/usr/bin/env python3
"""Data as source for all five regions: draft every data unit per region and merge the drafts into one source.

    python3 tools/data_regions.py check             # do the merged sources still say what src/**/_data.c says?
    python3 tools/data_regions.py write             # rewrite src/**/_data.c and the sidecars' anonymous lists
    python3 tools/data_regions.py write --out DIR   # the same into DIR (nothing in src/ is touched)

Each region's draft is tools/data_units.py's (raw byte-exact definitions from that region's executable, pointer
words as symbol references). Words that only look like addresses are written as numbers, by the rules of
tools/pc_port/data_false_pointers.py taken over all the regions at once. The drafts are then merged line by
line along the release chain of include/region.h (Japan, US, Europe, then France and Germany as siblings made
from Europe): a line every region shares appears once, a differing run becomes one conditional

    #if DW2_REGION == DW2_REGION_FR ... #elif DW2_REGION == DW2_REGION_DE ... #elif DW2_REGION >= DW2_REGION_EU
    ... #elif DW2_REGION >= DW2_REGION_US ... #else ... #endif

with the branches a region does not need left out (`>= DW2_REGION_FR` when France and Germany agree).

`check` compares, region by region, the lines the present source gives the compiler with the lines the merge
would give it. Japan and the US were written by the two-region merge and proven; they must come out the same.
A region needs config[/regions/<r>]/data_inventory.json (data_units.py inventory, with --objects for the
function statics no function source defines). Reads inputs/extracted; stdlib only.
"""
import argparse, collections, difflib, json, re, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import data_units as du                 # noqa: E402
import data_false_pointers as fp        # noqa: E402

REGIONS = ('jp', 'us', 'eu', 'fr', 'de')
VALUE = {'jp': 0, 'us': 1, 'eu': 2, 'fr': 3, 'de': 4}
PARENT = {'us': 'jp', 'eu': 'us', 'fr': 'eu', 'de': 'eu'}
SIDE_KEY = {r: 'anonymous' if r == 'jp' else 'anonymous_' + r for r in REGIONS}
COND = re.compile(r'^#\s*(if|elif)\s+DW2_REGION\s*(>=|==|<|<=|>|!=)\s*DW2_REGION_(JP|US|EU|FR|DE)\b')
PAL_COND = re.compile(r'^#\s*(if|elif)\s+DW2_PAL\b')      # on the PS2 the three European releases (include/region.h)
DEFINITION = re.compile(r'^(?:static\s+)?(?:const\s+)?u_(?:int|char)\s+(\w+)\[\d*\].*=\s*\{')
OPS = {'>=': lambda a, b: a >= b, '==': lambda a, b: a == b, '<': lambda a, b: a < b,
       '<=': lambda a, b: a <= b, '>': lambda a, b: a > b, '!=': lambda a, b: a != b}


def active(lines, region):
    """The lines a region compiles (conditionals on DW2_REGION only, as the data sources have them)."""
    v, out, stack = VALUE[region], [], []      # stack of [taken already, active now]
    for line in lines:
        s = line.strip()
        m = COND.match(s) or PAL_COND.match(s)
        if m:
            hit = OPS[m.group(2)](v, VALUE[m.group(3).lower()]) if m.re is COND else v >= VALUE['eu']
            if m.group(1) == 'if':
                stack.append([hit, hit])
            else:
                top = stack[-1]
                top[1] = hit and not top[0]
                top[0] = top[0] or hit
        elif s.startswith('#if'):
            raise ValueError('unexpected conditional: ' + s)
        elif s.startswith('#else'):
            top = stack[-1]
            top[1] = not top[0]
            top[0] = True
        elif s.startswith('#endif'):
            stack.pop()
        elif all(x[1] for x in stack):
            out.append(line)
    return out


def scan_refs(lines, tu, elf, inventory):
    """{(array, word index): (line, start, end, text, original word, symbol, offset)}: the symbol references of
    one region's draft (data_false_pointers.scan, on lines without conditionals)."""
    act = list(enumerate(lines))
    found, k = {}, 0
    while k < len(act):
        i, line = act[k]
        m = fp.ARRAY.match(line)
        if not m:
            k += 1
            continue
        name, rest = m.group(1), m.group(3)
        body = [(i, ' ' * (len(line) - len(rest)) + rest)]
        while '};' not in body[-1][1]:
            k += 1
            body.append(act[k])
        last_i, last = body[-1]
        body[-1] = (last_i, last[:last.index('};')])
        k += 1
        cands = [x for x in inventory if x['name'] == name and x.get('tu') == tu]
        if len(cands) != 1:
            cands = [x for x in inventory if x['name'] == name]
        if len(cands) != 1:
            continue
        base = int(cands[0]['address'], 16)
        index = 0
        for li, a, b, text in fp.entries(body):
            d = re.match(r'^\[(\d+)\]\s*=\s*(.*)$', text)
            if d:
                index = int(d.group(1))
                a += len(text) - len(d.group(2))
                text = d.group(2)
            t = fp.TOKEN.match(text)
            if t:
                found[(name, index)] = (li, a, a + len(text), text, elf.word(base + 4 * index),
                                        t.group(1), int(t.group(2) or '0', 0))
            index += 1
    return found


def numbers_of(refs, elfs, game):
    """Keys whose word is a number in every region (data_false_pointers.py's rules over all regions)."""
    numbers = set()
    keys = set().union(*[set(x) for x in refs.values()])
    for key in keys:
        have = [(r, refs[r][key]) for r in REGIONS if key in refs[r] and refs[r][key][4] is not None]
        for i in range(len(have)):
            for j in range(i + 1, len(have)):
                (ra, a), (rb, b) = have[i], have[j]
                if a[4] != b[4]:
                    continue
                lo, hi = elfs[rb].text
                if a[3] != b[3] or (lo <= b[4] < hi and b[6] != 0):
                    numbers.add(key)       # named differently in two regions, or inside a function
        if game and any(x[6] != 0 for r, x in have):
            numbers.add(key)               # symbol + offset in a game table: a layout number
    if game:
        tables = {k[0] for k in numbers}
        numbers |= {k for k in keys if k[0] in tables}     # a table of numbers holds no pointers at all
    return numbers


def merge(texts, timing=()):
    """Merge the regions' line lists along the release chain. Returns (lines, has conditionals).
    timing: names of symbols whose European values are the US values rescaled for 50 Hz (config/pal_data.json): a
    difference inside their definition that Europe, France and Germany share is written under DW2_PAL."""
    items = [[line, {'jp'}] for line in texts['jp']]
    for r in ('us', 'eu', 'fr', 'de'):
        p = PARENT[r]
        idx = [k for k, it in enumerate(items) if p in it[1]]
        a, b = [items[k][0] for k in idx], texts[r]
        inserts = []                                   # (position in items, new lines)
        for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(a=a, b=b, autojunk=False).get_opcodes():
            if tag == 'equal':
                for k in range(i2 - i1):
                    items[idx[i1 + k]][1].add(r)
            elif j2 > j1:
                at = (idx[i2 - 1] + 1) if i2 > i1 else (idx[i1] if i1 < len(idx) else len(items))
                inserts.append((at, b[j1:j2]))
        for at, new in sorted(inserts, key=lambda x: -x[0]):
            items[at:at] = [[line, {r}] for line in new]
    out, guarded, k, every, cur = [], False, 0, set(REGIONS), None
    while k < len(items):
        d = DEFINITION.match(items[k][0])
        if d:
            cur = d.group(1)
        elif items[k][0].startswith('};'):
            cur = None
        if items[k][1] == every:
            out.append(items[k][0])
            k += 1
            continue
        e = k
        while e < len(items) and items[e][1] != every:
            e += 1
        c = {r: [it[0] for it in items[k:e] if r in it[1]] for r in REGIONS}
        k = e
        guarded = True
        branches = []
        if c['fr'] == c['de']:
            if c['fr'] != c['eu']:
                branches.append(('DW2_REGION >= DW2_REGION_FR', c['fr']))
        else:
            if c['fr'] != c['eu']:
                branches.append(('DW2_REGION == DW2_REGION_FR', c['fr']))
            if c['de'] != c['eu']:
                branches.append(('DW2_REGION == DW2_REGION_DE', c['de']))
        if c['eu'] != c['us']:
            pal = cur in timing and not branches        # (France and Germany have Europe's lines here)
            branches.append(('DW2_PAL' if pal else 'DW2_REGION >= DW2_REGION_EU', c['eu']))
        if c['us'] != c['jp']:
            branches.append(('DW2_REGION >= DW2_REGION_US', c['us']))
        for n, (cond, body) in enumerate(branches):
            out.append(('#if ' if n == 0 else '#elif ') + cond)
            out += body
        if c['jp']:
            out.append('#else')
            out += c['jp']
        out.append('#endif')
    return out, guarded


def build(regions=REGIONS):
    """{(tu, group): (directory, merged lines, sidecar anonymous lists, per-region texts)} for every data unit."""
    loaded, elfs, invs = {}, {}, {}
    for r in regions:
        img, rows = du.inventory(r)
        du.mark_orphans(r, rows)
        loaded[r] = (img, rows)
        elfs[r] = fp.Elf(du.region_paths(r)[0])
        invs[r] = json.loads(du.region_paths(r)[1].read_text())['symbols']
    tus = collections.OrderedDict()
    for r in regions:
        for row in loaded[r][1]:
            if row['section'] in du.SECTIONS and du.defined_here(row):
                tus.setdefault(row['tu'], row['group'])
        path = du.ANON_PATH.get(r, ROOT / f'config/regions/{r}/data_anonymous.json')
        for a in (json.loads(path.read_text())['pieces'] if path.exists() else []):
            tus.setdefault(a['tu'], a['group'])
    pal_path = ROOT / 'config/pal_data.json'
    pal_data = json.loads(pal_path.read_text())['symbols'] if pal_path.exists() else []
    tmp = Path(tempfile.mkdtemp(prefix='data_regions_'))
    result = collections.OrderedDict()
    for tu, group in tus.items():
        d = du.unit_dir(tu, group)
        side_path = d / '_data.unit.json'
        side = json.loads(side_path.read_text()) if side_path.exists() else None
        flags = side['compile'] if side else du.unit_flags(d)
        if '--small-data' not in flags and any(row['tu'] == tu and row['section'] in ('.sdata', '.sbss')
                                               for r in regions for row in loaded[r][1]):
            flags = flags + ['--small-data', '8']
        g = int(flags[flags.index('--small-data') + 1]) if '--small-data' in flags else 8
        texts, refs = {}, {}
        for r in REGIONS:
            texts[r], refs[r] = [], {}
            if r not in regions:
                continue
            rows = loaded[r][1]
            if not (any(x['tu'] == tu and x['section'] in du.SECTIONS and du.defined_here(x) for x in rows)
                    or du.anonymous_for(r, tu)):
                continue
            f = tmp / f'{r}.c'
            du.draft(r, tu, f, loaded[r], g)
            texts[r] = f.read_text().splitlines()[3:]      # without the header comment (it names the region)
            refs[r] = scan_refs(texts[r], tu, elfs[r], invs[r])
        numbers = numbers_of(refs, elfs, d.relative_to(ROOT).parts[1] != 'library')
        for r in regions:
            edits = sorted((x[:5] for k, x in refs[r].items() if k in numbers and x[4] is not None), reverse=True)
            for li, s, e, text, value in edits:
                line = texts[r][li]
                assert line[s:e] == text, (tu, r, line[s:e], text)
                texts[r][li] = line[:s] + '0x%08x' % value + line[e:]
        if regions != REGIONS:       # a region not drafted takes its parent's text (a partial run, for measuring)
            for r in REGIONS:
                if r not in regions:
                    texts[r] = list(texts[PARENT[r]]) if r in PARENT else []
        body, guarded = merge(texts, {x['name'] for x in pal_data if tu.endswith(x['tu'])})
        head = [f'/* Data of {tu} (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.',
                ' * Pointer words are symbol references; replace the raw arrays with typed definitions',
                ' * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */']
        if guarded:
            head.append('#include "region.h"')
        anon = {}
        for r in regions:
            a = du.anonymous_for(r, tu)
            if a:
                anon[SIDE_KEY[r]] = [dict(symbol=x['symbol'], address=x['address'], size=x['size'],
                                          section=x['section']) for x in a]
        result[tu, group] = (d, head + body, dict(tu=tu, compile=flags, **anon), texts, len(numbers))
    return result


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('cmd', choices=('check', 'write'))
    ap.add_argument('--out')
    ap.add_argument('--regions', default=','.join(REGIONS))
    a = ap.parse_args()
    regions = tuple(r for r in REGIONS if r in a.regions.split(','))
    result = build(regions)
    stats = collections.Counter()
    for (tu, group), (d, lines, side, texts, numbers) in result.items():
        stats['units'] += 1
        stats['with conditionals'] += '#include "region.h"' in lines[:4]
        stats['number words'] += numbers
        src = d / '_data.c'
        if a.cmd == 'check':
            old = src.read_text(encoding='utf-8').split('\n') if src.exists() else None
            for r in regions:
                if old is None:
                    stats['new unit'] += r == regions[0]
                    continue
                try:
                    was = [x for x in active(old, r) if x.strip()]
                except ValueError as err:
                    print('%s: %s' % (src.relative_to(ROOT), err))
                    continue
                now = [x for x in active(lines, r) if x.strip()]
                skip = lambda t: [x for x in t if not x.startswith(('/* Data of', ' * Pointer words', ' * (BUILD_PLAN', '#include "region.h"'))]
                was, now = skip(was), skip(now)
                if was != now:
                    stats['differs ' + r] += 1
                    diff = [x for x in difflib.unified_diff(was, now, 'present', 'merged', lineterm='', n=0)][2:]
                    if stats['differs ' + r] <= (4 if r in ('jp', 'us') else 0):
                        print('%s (%s): %d lines differ' % (src.relative_to(ROOT), r, len(diff)))
                        for x in diff[:8]:
                            print('    ' + x[:160])
                else:
                    stats['same ' + r] += 1
        else:
            out = Path(a.out) / d.relative_to(ROOT) if a.out else d
            out.mkdir(parents=True, exist_ok=True)
            (out / '_data.c').write_text('\n'.join(lines) + '\n', encoding='utf-8', newline='\n')
            (out / '_data.unit.json').write_text(json.dumps(side, indent=1) + '\n', newline='\n')
    print(dict(stats))


if __name__ == '__main__':
    main()
