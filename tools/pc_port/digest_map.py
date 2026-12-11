#!/usr/bin/env python3
"""The 64-bit program's digest map: how its state reads as the 32-bit program's (build guest).

    python3 tools/pc_port/digest_map.py --link32 PC32 --exe32 LIN32/dw2-us --link64 PC64 --exe64 LIN64/dw2-us \
        --out MAP.txt

PC32 and PC64 are pc_link.py --out folders of one tree built without and with --m64, EXE32/EXE64 the Linux programs
port/host_linux/build.sh linked from them. MAP.txt is what port/src/digest64.c reads (DW2_WIDEMAP=MAP.txt):

  * the hashed objects (platform.c digest): maindata, group_info and gPlayerData, laid out alike in both programs
    when their sizes are (checked), and the unit groups at unit_group, 145 of them, from the DWARF of the
    UnitGroup the battle code declares (unit_algo_one.c: its views agree in 64-bit, lane native-m64-types): every
    member at its 32-bit and its 64-bit offset, the pointers apart;
  * every symbol both programs define, by name (local names that occur several times paired in order): its place
    in the 64-bit program (from its first address) and the 32-bit program's canonical address (heap.c
    dw2_canon_word: data from 0x00200000, code from 0x13000000, as the window build had them).

Then a 64-bit lockstep run with DW2_DIGEST, DW2_WIDEMAP=MAP.txt and DW2_ALLOCMAP=the allocation log of a 32-bit
run of the same pad script (DW2_ALLOCLOG) writes the digest the 32-bit run wrote, tick for tick, wherever the two
programs computed the same game.

With --win64 WIN64/dw2-us.exe (the 64-bit Windows program of the same --link64 folder) the symbols' places are the
Windows program's (offsets from its own __executable_start, pc_win.py): its digest under Wine, with that map and
the same DW2_ALLOCMAP, is the 32-bit program's too, so it compares with both Linux programs tick for tick.
"""
import argparse, collections, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import m64_views  # noqa: E402

HASHED = (('maindata', 0x3e00), ('group_info', 0x9f60), ('gPlayerData', 0x30))
# the type that lays out an object whose 64-bit definition is larger (a data unit sizes it for its largest view,
# lane native-m64-data): a unit that declares it, and the type's name there
TYPES = {'maindata': ('027_grpalgo_battle_algo.c', 'MainData'),
         'gPlayerData': ('007_gmain_GameMain.c', 'PlayerData')}
# an object that is an array of records holding DW2_REL32 words (dw2_fileptr.h: 4 bytes in both programs, a pointer
# in the 32-bit one, its target's offset from group_info in the 64-bit one; seg kind r): the record type, element by
# element
ARRAYS = {'group_info': ('042_maindata_init_army_data.c', 'GroupInfo')}
GROUPS, GROUP32 = 145, 5344


def nm(exe, tool='nm'):
    """[(name, address, size, type)] of a program's defined symbols"""
    out = subprocess.run([tool, '-S', '--defined-only', exe], capture_output=True, text=True).stdout
    res = []
    for l in out.splitlines():
        p = l.split()
        if len(p) == 4:
            res.append((p[3], int(p[0], 16), int(p[1], 16), p[2]))
        elif len(p) == 3:
            res.append((p[2], int(p[0], 16), 0, p[1]))
    return res


def win_symbols(exe, linux64):
    """The 64-bit Windows program's symbols as nm() gives them, each with the size of the same symbol in the 64-bit
    Linux program (a PE symbol table has no sizes; both are linked from one pc_link.py folder, so an object has one
    layout in both): a name defined several times (local names) is paired in address order. Names the two programs
    define a different number of times keep size 0 (the program's own range symbols, __executable_start and the
    rest, are among them)."""
    win = nm(exe, 'x86_64-w64-mingw32-nm')
    occ = collections.defaultdict(list)
    for n, v, z, t in linux64:
        occ[n].append(v)
    sizes = {}
    for n, v, z, t in linux64:
        sizes[(n, v)] = z
    wocc = collections.defaultdict(list)
    for n, v, z, t in win:
        wocc[n].append((v, t))
    res = []
    for n, vs in wocc.items():
        lv = sorted(occ.get(n, ()))
        for k, (v, t) in enumerate(sorted(vs)):
            z = sizes.get((n, lv[k]), 0) if len(lv) == len(vs) else 0
            res.append((n, v, z, t))
    return res


def leaves(dies, t, at, path, out, depth=0):
    """(path, offset, size, 'ptr' or 'data') of every member, arrays of structures element by element"""
    if t is None or depth > 16:
        return
    if t['tag'] in m64_views.AGG:
        if any(dies[c]['tag'] == 'DW_TAG_member' and m64_views.aname(dies[c]) == 'dw2_off' for c in t['children']):
            out.append((path, at, 4, 'rel'))         # a DW2_REL32 word (dw2_fileptr.h, the 64-bit program)
            return
        if any(dies[c]['tag'] == 'DW_TAG_member' and m64_views.aname(dies[c]) == 'dw2_hoff' for c in t['children']):
            out.append((path, at, 4, 'heap'))        # a DW2_HEAP32 word (dw2_fileptr.h: a heap offset plus one)
            return
        for c in t['children']:
            m = dies[c]
            if m['tag'] not in ('DW_TAG_member', 'DW_TAG_inheritance') or 'DW_AT_external' in m['attrs'] \
                    or 'DW_AT_declaration' in m['attrs']:
                continue
            off = m64_views.aint(m, 'DW_AT_data_member_location', 0)
            name = m64_views.aname(m) or '<anon@%d>' % c
            leaves(dies, m64_views.strip_type(dies, m64_views.aref(m)), at + off, path + '.' + name, out, depth + 1)
        return
    size = m64_views.type_size(dies, t)
    if t['tag'] == 'DW_TAG_array_type':
        e = m64_views.strip_type(dies, m64_views.aref(t))
        es = m64_views.type_size(dies, e) or 1
        if e is not None and (e['tag'] in m64_views.AGG or e['tag'] in ('DW_TAG_pointer_type', 'DW_TAG_reference_type')):
            for i in range(size // es):
                leaves(dies, e, at + i * es, '%s[%d]' % (path, i), out, depth + 1)
            return
        out.append((path, at, size, 'data'))
        return
    kind = 'ptr' if t['tag'] in ('DW_TAG_pointer_type', 'DW_TAG_reference_type') else 'data'
    out.append((path, at, size, kind))


def type_leaves(obj, name):
    text = subprocess.run(['readelf', '--debug-dump=info', obj], capture_output=True, text=True,
                          encoding='latin1').stdout
    dies = m64_views.parse_dwarf(text)
    for off, d in dies.items():
        if d['tag'] == 'DW_TAG_typedef' and m64_views.aname(d) == name:
            t = m64_views.strip_type(dies, m64_views.aref(d))
            out = []
            leaves(dies, t, 0, '', out)
            return m64_views.type_size(dies, t), out
    raise SystemExit('digest_map: no type %s in %s' % (name, obj))


def find_object(link, part):
    objs = sorted((Path(link) / 'obj').glob('*%s*.o' % part))
    if not objs:
        raise SystemExit('digest_map: no object of %s in %s/obj' % (part, link))
    return str(objs[0])


def segments(l32, l64):
    """the parts of one element: ('c' | 'p', off32, off64, len32), adjacent copies merged"""
    by64 = {p: (o, s, k) for p, o, s, k in l64}
    segs = []
    for p, o, s, k in sorted(l32, key=lambda x: x[1]):
        if p not in by64:
            raise SystemExit('digest_map: %s has no 64-bit member' % p)
        o64, s64, k64 = by64[p]
        if k64 == 'rel':
            if not (k == 'ptr' and s == 4):
                raise SystemExit('digest_map: %s is a DW2_REL32 word in 64-bit and not a pointer in 32-bit' % p)
            segs.append(['r', o, o64, 4])
        elif k64 == 'heap':
            if not (k == 'ptr' and s == 4):
                raise SystemExit('digest_map: %s is a DW2_HEAP32 word in 64-bit and not a pointer in 32-bit' % p)
            segs.append(['h', o, o64, 4])
        elif k == 'ptr' or k64 == 'ptr':
            if not (k == 'ptr' and k64 == 'ptr' and s == 4 and s64 == 8):
                raise SystemExit('digest_map: %s is a pointer in one program only (%s %d, %s %d)' % (p, k, s, k64, s64))
            segs.append(['p', o, o64, 4])
        elif s != s64:
            raise SystemExit('digest_map: %s has %d bytes in 32-bit and %d in 64-bit' % (p, s, s64))
        elif segs and segs[-1][0] == 'c' and segs[-1][1] + segs[-1][3] == o and segs[-1][2] + segs[-1][3] == o64:
            segs[-1][3] += s
        elif s:
            segs.append(['c', o, o64, s])
    return segs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--link32', required=True)
    ap.add_argument('--exe32', required=True)
    ap.add_argument('--link64', required=True)
    ap.add_argument('--exe64', required=True)
    ap.add_argument('--win64', help='the 64-bit Windows program (port/host_windows/build.sh from the --link64 '
                    'folder): the symbols\' places are taken from it, their sizes from --exe64')
    ap.add_argument('--out', required=True)
    a = ap.parse_args()
    Path(a.out).unlink(missing_ok=True)          # (no map of another build is left behind when this one fails)
    s32, s64 = nm(a.exe32), nm(a.exe64)
    if a.win64:
        s64 = win_symbols(a.win64, s64)
    at32 = {n: v for n, v, z, t in s32}
    at64 = {n: v for n, v, z, t in s64}
    lines = ['# GENERATED by tools/pc_port/digest_map.py from %s and %s' % (a.exe32, a.exe64)]
    # the three objects of the data units: alike when their sizes are
    size32 = {n: z for n, v, z, t in s32}
    size64 = {n: z for n, v, z, t in s64}
    for k, (name, length) in enumerate(HASHED):
        if name in ARRAYS:
            part, tname = ARRAYS[name]
            t32, m32 = type_leaves(find_object(a.link32, part), tname)
            t64, m64 = type_leaves(find_object(a.link64, part), tname)
            if length % t32 or size64.get(name) != length // t32 * t64:
                raise SystemExit('digest_map: %s is not an array of %s (%#x bytes, element %#x / %#x)'
                                 % (name, tname, length, t32, t64))
            segs_k = segments(m32, m64)
            lines.append('obj %d %x %x %x %d' % (k, length, t32, t64, length // t32))
            lines += ['seg %s %x %x %x' % tuple(s) for s in segs_k]
            print('digest_map: %s laid out as %d %s (%#x -> %#x bytes, %d parts, %d DW2_REL32 words)'
                  % (name, length // t32, tname, t32, t64, len(segs_k), sum(1 for s in segs_k if s[0] == 'r')))
            continue
        if size32.get(name) == size64.get(name):
            lines += ['obj %d %x 0 0 0' % (k, length), 'seg c 0 0 %x' % length]
            continue
        if name not in TYPES:
            raise SystemExit('digest_map: %s has %s bytes in 32-bit and %s in 64-bit: its layout needs a type (TYPES)'
                             % (name, size32.get(name), size64.get(name)))
        part, tname = TYPES[name]
        t32, m32 = type_leaves(find_object(a.link32, part), tname)
        t64, m64 = type_leaves(find_object(a.link64, part), tname)
        segs_k = [s for s in segments(m32, m64) if s[1] < length]
        segs_k = [s[:3] + [min(s[3], length - s[1])] for s in segs_k]
        lines.append('obj %d %x 0 0 0' % (k, length))
        lines += ['seg %s %x %x %x' % tuple(s) for s in segs_k]
        print('digest_map: %s laid out by %s (%#x -> %#x bytes, %d parts, %d pointers in the hashed %#x)'
              % (name, tname, t32, t64, len(segs_k), sum(1 for s in segs_k if s[0] == 'p'), length))
    # the unit groups
    g32, l32 = type_leaves(find_object(a.link32, 'unit_algo_one.c'), 'UnitGroup')
    g64, l64 = type_leaves(find_object(a.link64, 'unit_algo_one.c'), 'UnitGroup')
    if g32 != GROUP32:
        raise SystemExit('digest_map: UnitGroup is %#x bytes in 32-bit, the digest hashes %#x' % (g32, GROUP32))
    segs = segments(l32, l64)
    lines.append('obj 3 %x %x %x %d' % (GROUPS * GROUP32, GROUP32, g64, GROUPS))
    lines += ['seg %s %x %x %x' % tuple(s) for s in segs]
    # the symbols: the 32-bit program's canonical address of each (heap.c dw2_canon_word)
    e32, c32, ce32, d32, end32 = (at32[n] for n in ('__executable_start', '__dw2_code_start', '__dw2_code_end',
                                                    '__dw2_data_start', '_end'))
    e64 = at64['__executable_start']

    def canon32(v):
        if d32 <= v < end32:
            return v - e32 + 0x00200000
        if c32 <= v < ce32:
            return v - c32 + 0x13000000
        return None
    occ32, occ64 = collections.defaultdict(list), collections.defaultdict(list)
    for n, v, z, t in s32:
        occ32[n].append((v, z))
    for n, v, z, t in s64:
        occ64[n].append((v, z))
    rows, skipped = {}, 0
    for n, l64v in occ64.items():
        l32v = occ32.get(n)
        if not l32v or len(l32v) != len(l64v) or n.startswith(('__dw2_', '_GLOBAL_OFFSET')):
            skipped += 1
            continue
        for (v64, z64), (v32, z32) in zip(sorted(l64v), sorted(l32v)):
            c = canon32(v32)
            if c is None or v64 < e64:
                continue
            off = v64 - e64
            if off not in rows or rows[off][0] < z64:
                rows[off] = (z64, c, z32)
    for off in sorted(rows):
        z64, c, z32 = rows[off]
        lines.append('sym %x %x %x %x' % (off, z64, c, z32))
    Path(a.out).write_text('\n'.join(lines) + '\n')
    np = sum(1 for s in segs if s[0] == 'p')
    print('digest_map: %s: the unit group %#x -> %#x bytes (%d parts, %d pointers), %d symbols (%d names in one '
          'program only or not alike)' % (a.out, g32, g64, len(segs), np, len(rows), skipped))


if __name__ == '__main__':
    main()
