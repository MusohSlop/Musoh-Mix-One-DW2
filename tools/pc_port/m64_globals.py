#!/usr/bin/env python3
"""Native plan Step 9, 64-bit: do the units' views of one global object agree on x86-64? (read-only, build guest)

    python3 tools/pc_port/m64_globals.py PC32 PC64 [--jobs 6] [--only NAME ...]

PC32 and PC64 are pc_link.py --out folders of one tree and one release, built without and with --m64. Every unit
declares the globals it uses through its own struct (a padding array that encodes the PS2 offsets, then the members
it reads). For every global object two or more objects of the link declare with a structure type (and every global
pointer to a structure, reported as *NAME: the views of the object it points to), each declaration's
members are taken from the DWARF of the same object in both links (paired by their member path): its 32-bit offset
and its 64-bit offset. Pointers only grow on x86-64, so over one object the 64-bit shift (64-bit offset minus 32-bit
offset) can only stay or grow from one member to the next, whichever view names it. A view whose shift is smaller
than another view's at a lower 32-bit offset was not given the x86-64 layout (typically a release's own wave unit
with no PC branch, where the US links a legacy copy that has one): it is reported with the member and the view it
disagrees with. A global that only one unit declares as a structure is not checked (compare with m64_views.py,
which checks views by type name).
"""
import argparse, collections, concurrent.futures as cf, re, subprocess, sys
from pathlib import Path

DIE = re.compile(r'^\s*<(\d+)><([0-9a-f]+)>: Abbrev Number: \d+ \((\w+)\)')
ATTR = re.compile(r'^\s*<[0-9a-f]+>\s+(DW_AT_\w+)\s*:\s*(.*)$')
AGG = ('DW_TAG_structure_type', 'DW_TAG_class_type', 'DW_TAG_union_type')
THROUGH = ('DW_TAG_typedef', 'DW_TAG_const_type', 'DW_TAG_volatile_type')


def dies(obj):
    """{offset: die} with children lists, of one object's .debug_info"""
    out = subprocess.run(['objdump', '--dwarf=info', str(obj)], capture_output=True, text=True).stdout
    res, stack, cur = {}, {}, None
    for line in out.splitlines():
        m = DIE.match(line)
        if m:
            depth, off, tag = int(m.group(1)), int(m.group(2), 16), m.group(3)
            cur = {'tag': tag, 'depth': depth, 'kids': []}
            res[off] = cur
            if depth - 1 in stack:
                stack[depth - 1]['kids'].append(cur)
            stack[depth] = cur
            for d in [d for d in stack if d > depth]:
                del stack[d]
            continue
        a = ATTR.match(line)
        if a and cur is not None:
            v = a.group(2).strip()
            if '): ' in v:
                v = v.split('): ', 1)[1]
            cur[a.group(1)] = v
    return res


def ref(v):
    m = re.search(r'<0x([0-9a-f]+)>', v or '')
    return int(m.group(1), 16) if m else None


def num(v):
    try:
        return int(str(v).split()[0], 0)
    except (ValueError, IndexError):
        return None


def leaves(d, t, at, path, out, depth=0):
    """the members of type t at offset at: [(path, offset)] of every named member (structs and arrays of structs
    entered, element 0)"""
    if t is None or depth > 12:
        return
    while t is not None and t['tag'] in THROUGH:
        t = d.get(ref(t.get('DW_AT_type')))
    if t is None:
        return
    if t['tag'] == 'DW_TAG_array_type':
        e = d.get(ref(t.get('DW_AT_type')))
        leaves(d, e, at, path + '[0]', out, depth + 1)
        return
    if t['tag'] not in AGG:
        return
    for k in t['kids']:
        if k['tag'] not in ('DW_TAG_member', 'DW_TAG_inheritance'):
            continue
        o = num(k.get('DW_AT_data_member_location', '0' if t['tag'] == 'DW_TAG_union_type' else None))
        if o is None:
            continue
        p = path + '.' + k.get('DW_AT_name', '<base>')
        out.append((p, at + o))
        leaves(d, d.get(ref(k.get('DW_AT_type'))), at + o, p, out, depth + 1)


def is_agg(d, t):
    while t is not None and t['tag'] in THROUGH:
        t = d.get(ref(t.get('DW_AT_type')))
    return t is not None and t['tag'] in AGG


def views(obj):
    """{global name: {path: offset}} of the globals one object declares or defines with a structure type"""
    d = dies(obj)
    res = {}
    for die in d.values():
        if die['tag'] != 'DW_TAG_variable' or die['depth'] != 1:
            continue
        name = die.get('DW_AT_name')
        t = d.get(ref(die.get('DW_AT_type')))
        if not name and 'DW_AT_specification' in die:
            spec = d.get(ref(die['DW_AT_specification']))
            name, t = spec and spec.get('DW_AT_name'), spec and d.get(ref(spec.get('DW_AT_type')))
        if not name or 'DW_AT_external' not in die and 'DW_AT_declaration' not in die:
            continue
        p = t
        while p is not None and p['tag'] in THROUGH:
            p = d.get(ref(p.get('DW_AT_type')))
        if p is not None and p['tag'] == 'DW_TAG_pointer_type' and is_agg(d, d.get(ref(p.get('DW_AT_type')))):
            name, t = '*' + name, d.get(ref(p.get('DW_AT_type')))     # a global pointer: the views of what it points to
        elif not is_agg(d, t):
            continue
        out = []
        leaves(d, t, 0, '', out)
        res[name] = dict(out)
    return res


def pair(o32, o64):
    try:
        v32, v64 = views(o32), views(o64)
    except Exception as e:  # noqa: BLE001
        return o64.name, {}, str(e)
    res = {}
    for g, l64 in v64.items():
        l32 = v32.get(g)
        if l32:
            res[g] = sorted((l32[p], l64[p], p) for p in l64 if p in l32)
    return o64.name, res, None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('pc32')
    ap.add_argument('pc64')
    ap.add_argument('--jobs', type=int, default=6)
    ap.add_argument('--only', nargs='*')
    a = ap.parse_args()
    objs = [Path(l.strip()) for l in open(Path(a.pc64) / 'objects.txt') if '/obj/' in l]
    work = [(Path(a.pc32) / 'obj' / o.name, o) for o in objs if (Path(a.pc32) / 'obj' / o.name).exists()]
    print('m64_globals: %d objects in both links (of %d)' % (len(work), len(objs)), file=sys.stderr)
    by = collections.defaultdict(dict)          # global -> object -> [(off32, off64, path)]
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        for name, res, err in ex.map(lambda w: pair(*w), work):
            if err:
                print('m64_globals: %s: %s' % (name, err), file=sys.stderr)
            for g, l in res.items():
                if l and (not a.only or g in a.only):
                    by[g][name] = l
    bad = 0
    for g in sorted(by):
        if len(by[g]) < 2:
            continue
        pts = sorted((o32, o64 - o32, obj, p) for obj, l in by[g].items() for o32, o64, p in l)
        best, worst = None, []             # the largest shift seen below each point, and its view
        at = collections.defaultdict(dict)  # one 32-bit offset taken to two 64-bit ones by two views
        for o32, sh, obj, p in pts:
            at[o32].setdefault(sh, (obj, p))
        for o32, shs in at.items():
            if len(shs) > 1:
                (s0, (b0, p0)), (s1, (b1, p1)) = sorted(shs.items())[0], sorted(shs.items())[-1]
                if b0 != b1:
                    worst.append((o32, s0, b0, p0, (s1, o32, b1, p1)))
        for o32, sh, obj, p in pts:
            if best and sh < best[0] and o32 > best[1] and obj != best[2]:
                worst.append((o32, sh, obj, p, best))
            if best is None or sh > best[0] or (sh == best[0] and obj == best[2]):
                best = (sh, o32, obj, p)
        if not worst:
            continue
        bad += 1
        objs_bad = collections.OrderedDict()
        for o32, sh, obj, p, b in worst:
            objs_bad.setdefault(obj, (o32, sh, p, b))
        print('%s: %d views; %d disagree' % (g, len(by[g]), len(objs_bad)))
        for obj, (o32, sh, p, b) in objs_bad.items():
            print('    %s: %s at %#x shifted %+#x, but %s at %#x is shifted %+#x in %s'
                  % (obj, p, o32, sh, b[3], b[1], b[0], b[2]))
    print('m64_globals: %d globals declared as structures in two or more objects, %d disagree'
          % (sum(1 for g in by if len(by[g]) >= 2), bad), file=sys.stderr)


if __name__ == '__main__':
    main()
