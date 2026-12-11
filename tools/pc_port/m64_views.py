#!/usr/bin/env python3
"""Native plan Step 9, 64-bit: do the views of one object agree once pointers are 8 bytes? (read-only, build guest)

    python3 tools/pc_port/m64_views.py --out DIR [--jobs 6] [--region us] [--only SUBSTR ...]

Every game unit the PC link builds for the region (C and C++) is preprocessed and rewritten as the PC build does it
(m64_audit.preprocess: pc_syntax, pc_model, cxx_virtual) and compiled twice with debug information, -m32
-malign-double (the PC build's layout, the PS2's) and -m64. From the DWARF of both, every structure, union and class
defined at file scope (an anonymous one under its typedef name) is flattened to its leaf members: path, offset and
size in both builds, and whether the leaf is a pointer.

A type name defined in several units is several views of one object (or, now and then, two objects that share a
name: judge those by hand). The views agree in 64-bit when
  - every member offset that two views both name moves to the same 64-bit offset ("moved apart"),
  - no view covers another view's pointer with a non-pointer member or padding ("hidden pointer": the padding
    stays 4 bytes while the pointer grows to 8, so everything after it disagrees),
  - views of one 32-bit size have one 64-bit size (array strides).
DIR/views64.json has every type with its views and findings; the summary lists the types that disagree, the ones
with the most units first. A type with one view (or identical views) agrees by construction.
"""
import argparse, collections, concurrent.futures as cf, json, re, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import pc_syntax  # noqa: E402
import m64_audit  # noqa: E402

ENTRY = re.compile(r'^\s*<(\d+)><([0-9a-f]+)>: Abbrev Number: \d+ \((DW_TAG_\w+)\)')
ATTR = re.compile(r'^\s*<[0-9a-f]+>\s+(DW_AT_\w+)\s*:\s*(.*)$')
AGG = ('DW_TAG_structure_type', 'DW_TAG_class_type', 'DW_TAG_union_type')
import threading  # noqa: E402
VIEWS, LOCK = {}, threading.Lock()      # (kind, size32, size64, leaves) -> id: each distinct view kept once


def parse_dwarf(text):
    """{die offset: dict(tag, depth, attrs, children[], parent)} of a readelf --debug-dump=info listing."""
    dies, stack, cur = {}, [], None
    for line in text.splitlines():
        m = ENTRY.match(line)
        if m:
            depth, off, tag = int(m.group(1)), int(m.group(2), 16), m.group(3)
            cur = dict(tag=tag, depth=depth, attrs={}, children=[], off=off, parent=None)
            dies[off] = cur
            while stack and stack[-1]['depth'] >= depth:
                stack.pop()
            if stack:
                cur['parent'] = stack[-1]['off']
                stack[-1]['children'].append(off)
            stack.append(cur)
            continue
        m = ATTR.match(line)
        if m and cur is not None:
            cur['attrs'][m.group(1)] = m.group(2).strip()
    return dies


def aname(d):
    v = d['attrs'].get('DW_AT_name')
    if v is None:
        return None
    return v.rsplit(': ', 1)[-1].strip() if v.startswith('(') else v


def aint(d, k, default=None):
    v = d['attrs'].get(k)
    if v is None:
        return default
    m = re.search(r'(-?(?:0x[0-9a-f]+|\d+))\s*$', v)
    if not m:
        m = re.search(r'DW_OP_plus_uconst: (\d+)', v)
        return int(m.group(1)) if m else default
    return int(m.group(1), 0)


def aref(d, k='DW_AT_type'):
    v = d['attrs'].get(k)
    m = v and re.search(r'<0x([0-9a-f]+)>', v)
    return int(m.group(1), 16) if m else None


def strip_type(dies, off):
    seen = 0
    while off is not None and off in dies and seen < 50:
        d = dies[off]
        if d['tag'] in ('DW_TAG_typedef', 'DW_TAG_const_type', 'DW_TAG_volatile_type', 'DW_TAG_restrict_type',
                        'DW_TAG_atomic_type'):
            off = aref(d)
            seen += 1
            continue
        return d
    return None


def type_size(dies, d):
    if d is None:
        return 0
    s = aint(d, 'DW_AT_byte_size')
    if s is not None:
        return s
    if d['tag'] == 'DW_TAG_array_type':
        n = 1
        for c in d['children']:
            cd = dies[c]
            if cd['tag'] == 'DW_TAG_subrange_type':
                ub = aint(cd, 'DW_AT_upper_bound')
                cnt = aint(cd, 'DW_AT_count')
                if ub is not None and (ub < 0 or ub >= 0x7fffffff):
                    ub = -1         # a zero-length array (g++ writes the bound as -1 unsigned)
                n *= (cnt if cnt is not None else (ub + 1 if ub is not None else 0))
        return n * type_size(dies, strip_type(dies, aref(d)))
    return 0


def flatten(dies, agg, base, prefix, out, depth=0):
    """Leaves of an aggregate DIE: (path, offset, size, kind) with kind 'ptr' or 'data'."""
    if depth > 12:
        return
    for c in agg['children']:
        m = dies[c]
        if m['tag'] not in ('DW_TAG_member', 'DW_TAG_inheritance'):
            continue
        if 'DW_AT_external' in m['attrs'] or 'DW_AT_declaration' in m['attrs']:
            continue        # a static member
        off = aint(m, 'DW_AT_data_member_location', 0)
        if 'DW_AT_data_bit_offset' in m['attrs'] and 'DW_AT_data_member_location' not in m['attrs']:
            off = aint(m, 'DW_AT_data_bit_offset', 0) // 8
        name = aname(m) or ('<%s>' % (aname(strip_type(dies, aref(m)) or {'attrs': {}}) or 'base')
                            if m['tag'] == 'DW_TAG_inheritance' else '<anon@%d>' % off)
        t = strip_type(dies, aref(m))
        path = prefix + name
        put_type(dies, t, base + off, path, out, depth)


def put_type(dies, t, at, path, out, depth):
    if t is None:
        out.append((path, at, 0, 'data'))
        return
    if t['tag'] in AGG:
        n0 = len(out)
        flatten(dies, t, at, path + '.', out, depth + 1)
        if len(out) == n0:
            out.append((path, at, type_size(dies, t), 'data'))
        return
    if t['tag'] == 'DW_TAG_array_type':
        e = strip_type(dies, aref(t))
        n = type_size(dies, t)
        es = type_size(dies, e) or 1
        if e is not None and e['tag'] in AGG:
            count = max(1, n // es)
            put_type(dies, e, at, '%s[0]' % path, out, depth)     # the first element; the stride as a leaf
            if count > 1:
                out.append(('%s[1..]' % path, at + es, n - es, 'array'))
            return
        if e is not None and e['tag'] in ('DW_TAG_pointer_type', 'DW_TAG_reference_type', 'DW_TAG_ptr_to_member_type'):
            out.append((path, at, n, 'ptrs'))       # an array of pointers
            return
        out.append((path, at, n, 'data'))
        return
    kind = 'ptr' if t['tag'] in ('DW_TAG_pointer_type', 'DW_TAG_reference_type', 'DW_TAG_ptr_to_member_type',
                                 'DW_TAG_rvalue_reference_type') else 'data'
    out.append((path, at, type_size(dies, t), kind))


def types_of(dies):
    """{name: (size, align?, leaves)} for the file-scope aggregates (depth 1; C++ nested ones as A::B)."""
    res = {}

    def qual(d):
        names = []
        while d is not None and d['depth'] >= 1:
            if d['tag'] in AGG + ('DW_TAG_namespace',):
                names.append(aname(d) or '')
            d = dies.get(d['parent']) if d['parent'] is not None else None
        return '::'.join(reversed(names))

    for off, d in dies.items():
        if d['tag'] in AGG and 'DW_AT_declaration' not in d['attrs']:
            nm = aname(d)
            if not nm:
                continue
            par = dies.get(d['parent']) if d['parent'] is not None else None
            if par is not None and par['tag'] not in AGG + ('DW_TAG_compile_unit', 'DW_TAG_namespace'):
                continue        # inside a function
            key = qual(d)
        elif d['tag'] == 'DW_TAG_typedef' and d['depth'] == 1:
            t = dies.get(aref(d))
            if t is None or t['tag'] not in AGG or aname(t) or 'DW_AT_declaration' in t['attrs']:
                continue
            key, d = aname(d), t
        else:
            continue
        leaves = []
        flatten(dies, d, 0, '', leaves)
        kind = {'DW_TAG_structure_type': 'struct', 'DW_TAG_class_type': 'class', 'DW_TAG_union_type': 'union'}[d['tag']]
        res[key] = dict(kind=kind, size=aint(d, 'DW_AT_byte_size', 0), leaves=leaves)
    return res


def compile_dwarf(text, cxx, m64, work):
    # -femit-class-debug-always: a class with virtuals is described in every unit, not only where its key function is
    src = work / ('v.ii' if cxx else 'v.i')
    src.write_text(text, encoding='latin1')
    obj = work / 'v.o'
    flags = pc_syntax.CXX_FLAGS if cxx else pc_syntax.C_FLAGS
    cmd = ['g++' if cxx else 'gcc', '-m64' if m64 else '-m32'] + ([] if m64 else ['-malign-double']) + \
        ['-w', '-fpermissive', '-g', '-gdwarf-4', '-fno-eliminate-unused-debug-types'] + \
        (['-femit-class-debug-always'] if cxx else []) + \
        ['-O0', '-c', '-x',
         'c++-cpp-output' if cxx else 'cpp-output'] + flags + [str(src), '-o', str(obj)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError('compile (%s) failed: %s' % ('-m64' if m64 else '-m32', r.stderr[-400:]))
    r = subprocess.run(['readelf', '--debug-dump=info', str(obj)], capture_output=True, text=True,
                       encoding='latin1')
    return types_of(parse_dwarf(r.stdout))


def unit_one(job):
    unit, region = job
    work = Path(tempfile.mkdtemp(prefix='v64_'))
    res = dict(unit=unit['id'], source=str(unit['source']), types={})
    try:
        t32, cxx, _ = m64_audit.preprocess(unit, region, m64=False)
        t64, _, _ = m64_audit.preprocess(unit, region, m64=True)
        a = compile_dwarf(t32, cxx, False, work)
        b = compile_dwarf(t64, cxx, True, work)
        for name, v in a.items():
            w = b.get(name)
            if w is None:
                continue
            l64 = {p: (o, s, k) for p, o, s, k in w['leaves']}
            leaves = []
            for p, o, s, k in v['leaves']:
                x = l64.get(p)
                if x is None:
                    continue
                leaves.append((p, o, s, x[0], x[1], k))
            view = (v['kind'], v['size'], w['size'], tuple(leaves))
            with LOCK:
                res['types'][name] = VIEWS.setdefault(view, len(VIEWS))
        res['status'] = 'ok'
    except Exception as e:
        res.update(status='error', error=str(e)[-500:])
    finally:
        for f in work.iterdir():
            f.unlink()
        work.rmdir()
    return res


def judge(views):
    """Findings for one type name: views = [(unit, dict(size32, size64, leaves))]."""
    sig = collections.OrderedDict()
    for u, v in views:
        k = (v['size32'], v['size64'], tuple(v['leaves']))
        sig.setdefault(k, []).append(u)
    distinct = [(units, dict(size32=k[0], size64=k[1], leaves=k[2])) for k, units in sig.items()]
    found = []
    if len(distinct) < 2:
        return distinct, found
    def empty(v):       # an empty class (size 1) or one with only a vtable pointer: nothing to disagree about
        return v['size32'] <= 1 or (v['size32'] <= 4 and all(p.endswith('__vptr') or s <= 1
                                                              for p, o, s, o64, s64, k in v['leaves']))
    at = collections.defaultdict(set)       # offset32 -> {offset64}
    for units, v in distinct:
        if empty(v):
            continue
        for p, o, s, o64, s64, k in v['leaves']:
            if s:                           # (a zero-length marker: where it sits does not matter)
                at[o].add(o64)
    for o in sorted(at):
        if len(at[o]) > 1:
            found.append(dict(kind='moved apart', off32=o, off64=sorted(at[o])))
    ptrs = {}                               # (offset32, bytes) of each view's pointers, first view naming it
    for i, (units, v) in enumerate(distinct):
        if empty(v):
            continue
        for p, o, s, o64, s64, k in v['leaves']:
            if k in ('ptr', 'ptrs'):
                ptrs.setdefault((o, s if k == 'ptrs' else 4), (i, p))
    for i, (units, v) in enumerate(distinct):
        if empty(v):
            continue
        for (po, ps), (j, pp) in sorted(ptrs.items()):
            for p, lo, s, o64, s64, k in v['leaves']:
                if k == 'array' or s == 0 or lo >= po + ps or po >= lo + s:
                    continue            # no overlap
                if k in ('ptr', 'ptrs') and (po - lo) % 4 == 0:
                    continue            # pointer over pointer
                found.append(dict(kind='hidden pointer', off32=max(po, lo), view=units[0], member=p,
                                  pointer=pp, pointer_view=distinct[j][0][0]))
                break
    sizes = collections.defaultdict(set)
    for units, v in distinct:
        if not empty(v):
            sizes[v['size32']].add(v['size64'])
    for s32, s64 in sizes.items():
        if len(s64) > 1:
            found.append(dict(kind='sizes', size32=s32, size64=sorted(s64)))
    return distinct, found


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', required=True)
    ap.add_argument('--jobs', type=int, default=6)
    ap.add_argument('--region', default='us')
    ap.add_argument('--only', nargs='*', help='only units whose source path contains one of these')
    ap.add_argument('--type', nargs='*', help='print these types\' views in full')
    ap.add_argument('--keep-all', action='store_true',
                    help='keep every type\'s distinct views in views64.json (to find one object under other names)')
    a = ap.parse_args()
    items = pc_syntax.units_for(['game_c', 'game_cpp'], a.region)
    if a.only:
        items = [i for i in items if any(s in str(i['unit']['source']) for s in a.only)]
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(unit_one, [(i['unit'], a.region) for i in items]))
    byid = {i: dict(kind=k[0], size32=k[1], size64=k[2], leaves=k[3]) for k, i in VIEWS.items()}
    by = collections.defaultdict(list)
    for r in res:
        for name, i in r.get('types', {}).items():
            by[name].append((Path(r['source']).name, byid[i]))
    rows = []
    for name, views in by.items():
        distinct, found = judge(views)
        units = sorted({u for u, _ in views})
        ptr = any(k in ('ptr', 'ptrs') for _, v in views for *_, k in v['leaves'])
        rows.append(dict(type=name, units=units, views=len(distinct), pointer=ptr,
                         sizes32=sorted({v['size32'] for _, v in views}),
                         sizes64=sorted({v['size64'] for _, v in views}),
                         findings=found,
                         distinct=[dict(units=u, size32=v['size32'], size64=v['size64'],
                                        leaves=[list(x) for x in v['leaves']]) for u, v in distinct]
                         if found or a.keep_all or a.type and name in a.type else []))
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    errs = [dict(unit=r['unit'], error=r.get('error')) for r in res if r['status'] == 'error']
    (out / 'views64.json').write_text(json.dumps(dict(region=a.region, units=len(res), errors=errs,
                                                      types=sorted(rows, key=lambda r: r['type'])), indent=0) + '\n')
    bad = [r for r in rows if r['findings']]
    print('units:', len(res), ' errors:', len(errs), ' types:', len(rows), ' with several views:',
          sum(r['views'] > 1 for r in rows), ' disagree in 64-bit:', len(bad))
    for r in sorted(bad, key=lambda r: (-len(r['units']), r['type'])):
        c = collections.Counter(f['kind'] for f in r['findings'])
        print('  %-40s units %3d views %2d  %s' % (r['type'][:40], len(r['units']), r['views'],
                                                  ', '.join('%s %d' % kv for kv in sorted(c.items()))))
    for e in errs[:20]:
        print('  error', e['unit'], (e['error'] or '')[:200].replace('\n', ' '))
    for t in a.type or []:
        for r in rows:
            if r['type'] == t:
                for f in r['findings'][:40]:
                    print('   ', t, f)
                for d in r['distinct']:
                    print('   view', d['units'][:4], d['size32'], d['size64'])
                    for p, o, s, o64, s64, k in d['leaves']:
                        print('      %6x %4d -> %6x %4d %-4s %s' % (o, s, o64, s64, k, p))


if __name__ == '__main__':
    main()
