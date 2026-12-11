#!/usr/bin/env python3
"""Native plan Step 9, 64-bit: views of one object under different names, found from where they are reached.

    python3 tools/pc_port/m64_roots.py --out DIR [--jobs 6] [--region us] [--only SUBSTR ...] [--show N]

m64_views.py groups the views of an object by their type name. Many views of one object carry other names (a
legacy unit's `Obj`, `Cell`, `Mobj57` for the game's Cobject, fieldObj cell, Mobj), so a view with a raw pad over
a pointer that grew to 8 bytes goes unseen there. This tool groups views by the roots they hang from instead:
  - a global variable, by its name (the variable itself when it is an aggregate or an array of them, else what
    its pointer points to),
  - a function's return value and each argument, by the function's name (what the pointer points to),
and then by unification (Steensgaard): the objects the pointer members at one 32-bit offset of one object's views
point to are again one object. Every unit is compiled as m64_views.py does it (twice, -m32 -malign-double and
-m64, with debug information for every declaration), and each object's views are judged with m64_views.judge:
"moved apart", "hidden pointer", "sizes".

DIR/roots64.json lists every object with several views and its findings, with the roots that reach it; the
summary prints the objects that disagree, the ones with the most units first. Two functions or variables that
share a name in different units (static ones, or the PS2's two CheckPosInBox) merge two objects: judge those by
hand.
"""
import argparse, collections, concurrent.futures as cf, json, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import pc_syntax  # noqa: E402
import m64_audit  # noqa: E402
from m64_views import parse_dwarf, aname, aint, aref, strip_type, type_size, AGG, judge  # noqa: E402

PTR = ('DW_TAG_pointer_type', 'DW_TAG_reference_type', 'DW_TAG_rvalue_reference_type')


def leaves_of(dies, agg):
    """[(path, offset, size, kind, pointee aggregate die or None)] of an aggregate (m64_views.flatten, with the
    aggregate each pointer member points to)."""
    out = []

    def put(t, at, path, depth):
        if t is None:
            out.append((path, at, 0, 'data', None))
            return
        if t['tag'] in AGG:
            n0 = len(out)
            if depth < 12:
                for c in t['children']:
                    m = dies[c]
                    if m['tag'] not in ('DW_TAG_member', 'DW_TAG_inheritance'):
                        continue
                    if 'DW_AT_external' in m['attrs'] or 'DW_AT_declaration' in m['attrs']:
                        continue
                    off = aint(m, 'DW_AT_data_member_location', 0)
                    if 'DW_AT_data_bit_offset' in m['attrs'] and 'DW_AT_data_member_location' not in m['attrs']:
                        off = aint(m, 'DW_AT_data_bit_offset', 0) // 8
                    name = aname(m) or '<anon@%d>' % off
                    put(strip_type(dies, aref(m)), at + off, path + '.' + name if path else name, depth + 1)
            if len(out) == n0:
                out.append((path, at, type_size(dies, t), 'data', None))
            return
        if t['tag'] == 'DW_TAG_array_type':
            e = strip_type(dies, aref(t))
            n = type_size(dies, t)
            es = type_size(dies, e) or 1
            if e is not None and e['tag'] in AGG:
                put(e, at, '%s[0]' % path, depth)
                if n > es:
                    out.append(('%s[1..]' % path, at + es, n - es, 'array', None))
                return
            if e is not None and e['tag'] in PTR:
                out.append((path, at, n, 'ptrs', pointee(dies, e)))
                return
            out.append((path, at, n, 'data', None))
            return
        if t['tag'] in PTR:
            out.append((path, at, type_size(dies, t), 'ptr', pointee(dies, t)))
            return
        out.append((path, at, type_size(dies, t), 'data', None))

    put(agg, 0, '', 0)
    return out


def pointee(dies, ptr):
    t = strip_type(dies, aref(ptr))
    if t is not None and t['tag'] in AGG and 'DW_AT_declaration' not in t['attrs']:
        return t['off']
    return None


def target(dies, t):
    """The aggregate a root stands for: the aggregate itself, an array's element, or a pointer's pointee."""
    t = strip_type(dies, t)
    while t is not None and t['tag'] == 'DW_TAG_array_type':
        t = strip_type(dies, aref(t))
    if t is None:
        return None
    if t['tag'] in AGG:
        return t['off'] if 'DW_AT_declaration' not in t['attrs'] else None
    if t['tag'] in PTR:
        return pointee(dies, t)
    return None


def roots_of(dies):
    """{root key: aggregate die} of a unit: globals and functions at file scope."""
    res = {}
    for off, d in dies.items():
        if d['depth'] != 1:
            continue
        if d['tag'] == 'DW_TAG_variable':
            nm = d['attrs'].get('DW_AT_linkage_name') or aname(d)
            if not nm:
                continue
            nm = nm.rsplit(': ', 1)[-1].strip() if nm.startswith('(') else nm
            a = target(dies, aref(d))
            if a is not None:
                res[('var', nm)] = a
        elif d['tag'] == 'DW_TAG_subprogram':
            nm = d['attrs'].get('DW_AT_linkage_name') or aname(d)
            if not nm:
                continue
            nm = nm.rsplit(': ', 1)[-1].strip() if nm.startswith('(') else nm
            a = target(dies, aref(d))
            if a is not None:
                res[('ret', nm)] = a
            i = 0
            for c in d['children']:
                p = dies[c]
                if p['tag'] != 'DW_TAG_formal_parameter':
                    continue
                if 'DW_AT_artificial' in p['attrs']:
                    continue        # this
                a = target(dies, aref(p))
                if a is not None:
                    res[('arg', nm, i)] = a
                i += 1
    return res


def dwarf(text, cxx, m64, work):
    src = work / ('v.ii' if cxx else 'v.i')
    src.write_text(text, encoding='latin1')
    obj = work / 'v.o'
    flags = pc_syntax.CXX_FLAGS if cxx else pc_syntax.C_FLAGS
    cmd = ['g++' if cxx else 'gcc', '-m64' if m64 else '-m32'] + ([] if m64 else ['-malign-double']) + \
        ['-w', '-fpermissive', '-g', '-gdwarf-4', '-fno-eliminate-unused-debug-types',
         '-fno-eliminate-unused-debug-symbols'] + (['-femit-class-debug-always'] if cxx else []) + \
        ['-O0', '-c', '-x', 'c++-cpp-output' if cxx else 'cpp-output'] + flags + [str(src), '-o', str(obj)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError('compile (%s) failed: %s' % ('-m64' if m64 else '-m32', r.stderr[-400:]))
    r = subprocess.run(['readelf', '--debug-dump=info', str(obj)], capture_output=True, text=True,
                       encoding='latin1')
    return parse_dwarf(r.stdout)


def unit_one(job):
    """nodes: [view], edges: [(node, offset32, node)], roots: {key: node} of one unit."""
    unit, region = job
    work = Path(tempfile.mkdtemp(prefix='r64_'))
    res = dict(unit=unit['id'], source=str(unit['source']), nodes=[], edges=[], roots={})
    try:
        t32, cxx, _ = m64_audit.preprocess(unit, region, m64=False)
        t64, _, _ = m64_audit.preprocess(unit, region, m64=True)
        d32, d64 = dwarf(t32, cxx, False, work), dwarf(t64, cxx, True, work)
        r32, r64 = roots_of(d32), roots_of(d64)
        node = {}                       # (die32, die64) -> index

        def visit(a, b, hops):
            k = (a, b)
            if k in node:
                return node[k]
            l32, l64 = leaves_of(d32, d32[a]), leaves_of(d64, d64[b])
            by = {p: (o, s, k_, t) for p, o, s, k_, t in l64}
            leaves, kids = [], []
            for p, o, s, k_, t in l32:
                x = by.get(p)
                if x is None:
                    continue
                leaves.append((p, o, s, x[0], x[1], k_))
                if t is not None and x[3] is not None and k_ in ('ptr', 'ptrs'):
                    kids.append((o, t, x[3]))
            i = node[k] = len(res['nodes'])
            res['nodes'].append(dict(name=aname(d32[a]) or '', size32=aint(d32[a], 'DW_AT_byte_size', 0),
                                     size64=aint(d64[b], 'DW_AT_byte_size', 0), leaves=leaves))
            if hops < 6:
                for o, ta, tb in kids:
                    res['edges'].append((i, o, visit(ta, tb, hops + 1)))
            return i

        for key, a in r32.items():
            b = r64.get(key)
            if b is not None:
                res['roots']['\x1f'.join(map(str, key))] = visit(a, b, 0)
        res['status'] = 'ok'
    except Exception as e:
        res.update(status='error', error=str(e)[-500:])
    finally:
        for f in work.iterdir():
            f.unlink()
        work.rmdir()
    return res


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', required=True)
    ap.add_argument('--jobs', type=int, default=6)
    ap.add_argument('--region', default='us')
    ap.add_argument('--only', nargs='*', help='only units whose source path contains one of these')
    ap.add_argument('--show', type=int, default=60, help='objects to print')
    a = ap.parse_args()
    items = pc_syntax.units_for(['game_c', 'game_cpp'], a.region)
    if a.only:
        items = [i for i in items if any(s in str(i['unit']['source']) for s in a.only)]
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(unit_one, [(i['unit'], a.region) for i in items]))
    # union-find over (unit index, node)
    parent = {}

    def find(x):
        while parent.get(x, x) != x:
            parent[x] = parent.get(parent[x], parent[x])
            x = parent[x]
        return x

    def union(x, y):
        x, y = find(x), find(y)
        if x != y:
            parent[y] = x
            return True
        return False

    first = {}
    for ui, r in enumerate(res):
        for key, n in r.get('roots', {}).items():
            if key in first:
                union(first[key], (ui, n))
            else:
                first[key] = (ui, n)
    kids = collections.defaultdict(list)       # node -> [(offset32, node)]
    for ui, r in enumerate(res):
        for n, o, m in r.get('edges', []):
            kids[(ui, n)].append((o, (ui, m)))
    changed = True
    while changed:
        changed = False
        at = {}
        for x, ks in kids.items():
            c = find(x)
            for o, y in ks:
                k = (c, o)
                if k in at:
                    changed |= union(at[k], y)
                else:
                    at[k] = y
    comps = collections.defaultdict(list)
    for ui, r in enumerate(res):
        for n in range(len(r.get('nodes', []))):
            comps[find((ui, n))].append((ui, n))
    names = collections.defaultdict(set)
    for key, x in first.items():
        names[find(x)].add(key.replace('\x1f', ' '))
    rows = []
    for c, members in comps.items():
        views = []
        for ui, n in members:
            v = res[ui]['nodes'][n]
            views.append(('%s:%s' % (Path(res[ui]['source']).name, v['name']),
                          dict(size32=v['size32'], size64=v['size64'], leaves=[tuple(x) for x in v['leaves']])))
        distinct, found = judge(views)
        if len(distinct) < 2:
            continue
        rows.append(dict(units=sorted({u for u, _ in views}), views=len(distinct),
                         roots=sorted(names.get(c, ()))[:40], findings=found,
                         distinct=[dict(units=u, size32=v['size32'], size64=v['size64'],
                                        leaves=[list(x) for x in v['leaves']]) for u, v in distinct]))
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    errs = [dict(unit=r['unit'], error=r.get('error')) for r in res if r['status'] == 'error']
    (out / 'roots64.json').write_text(json.dumps(dict(region=a.region, units=len(res), errors=errs, objects=rows),
                                                 indent=0) + '\n')
    bad = sorted([r for r in rows if r['findings']], key=lambda r: -len(r['units']))
    print('units:', len(res), ' errors:', len(errs), ' objects with several views:', len(rows),
          ' disagree in 64-bit:', len(bad))
    for r in bad[:a.show]:
        cnt = collections.Counter(f['kind'] for f in r['findings'])
        print('  units %4d views %3d  %-40s %s' % (len(r['units']), r['views'], ', '.join(r['roots'][:3])[:40],
                                                  ', '.join('%s %d' % kv for kv in sorted(cnt.items()))))
    for e in errs[:20]:
        print('  error', e['unit'], (e['error'] or '')[:200].replace('\n', ' '))


if __name__ == '__main__':
    main()
