#!/usr/bin/env python3
"""The 64-bit program's structure views as compiled: their sizes and member offsets from the objects' DWARF.

The game's units view the same C++ object through many per-file structs (padding arrays that encode the PS2
offsets). On x86-64 each view is given its own PC branch, and one wrong pad moves every member after it. This tool
reads the layouts the compiler actually produced (objdump --dwarf=info, the units build with -g) and reports:

  * `layout OBJ [NAME...]`: a struct's size and every member's offset (as the compiler laid it out);
  * `agree DIR`: every struct name that occurs in two or more objects of a link with a member of the same name at
    different offsets: the views that disagree with the others (e.g. an actor view whose `model` sits at 0x138
    where the other views of it have 0x148). Names are per-file, so a report is a lead, not a proof; the
    member names the views share make it a good one.

  * `cross DIR32 DIR64`: the two widths' objects of one release side by side (the same unit in both links): every
    struct name and member that sits at one offset in two objects of the 32-bit link and at different offsets in
    the 64-bit link. The 32-bit views agree as the PS2's do, so such a pair is a 64-bit view that has left the
    others, not two things that share a name. (2026-12-05: CharSelectWork.fog_phase, where draw_charsel's
    `{CselBuff state; int fog_phase[3];}` puts the phases after CselBuff's 16-byte padding on x86-64 and
    init_charsel after `side`.)

A struct with no name of its own is named by its typedef.

    python3 tools/pc_port/m64_dwarf.py layout $OUT/pc64-us/obj/X.o Actor251
    python3 tools/pc_port/m64_dwarf.py agree $OUT/pc64-us/obj [--min 0x100] > LIST
    python3 tools/pc_port/m64_dwarf.py cross $OUT/pc32-us/obj $OUT/pc64-us/obj [--jobs 6] > LIST
"""
import os
import re
import subprocess
import sys
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor

DIE = re.compile(r'^\s*<(\d+)><([0-9a-f]+)>: Abbrev Number: \d+ \((\w+)\)')
ATTR = re.compile(r'^\s*<[0-9a-f]+>\s+(DW_AT_\w+)\s*:\s*(.*)$')
AGGREGATES = ('DW_TAG_structure_type', 'DW_TAG_class_type', 'DW_TAG_union_type')
SKIP = re.compile(r'^(pad|dw2_|__dw2|_vptr|tail|gap|unused|reserved)|boolpad$')


def layouts(obj):
    """{name: (size, [(member, offset)])} for the named aggregates of one object (first definition wins)."""
    out = subprocess.run(['objdump', '--dwarf=info', obj], capture_output=True, text=True).stdout
    cur, stack, types, typedefs = None, {}, [], []
    for line in out.splitlines():
        m = DIE.match(line)
        if m:
            depth, tag = int(m.group(1)), m.group(3)
            for d in [d for d in stack if d >= depth]:
                del stack[d]
            cur = {'tag': tag, 'at': int(m.group(2), 16)}
            if tag in AGGREGATES:
                cur['members'] = []
                types.append(cur)
                stack[depth] = cur
            elif tag in ('DW_TAG_member', 'DW_TAG_inheritance') and depth - 1 in stack:
                stack[depth - 1]['members'].append(cur)
            elif tag == 'DW_TAG_typedef':
                typedefs.append(cur)
            continue
        a = ATTR.match(line)
        if a and cur is not None:
            v = a.group(2).strip()
            if '): ' in v:
                v = v.split('): ', 1)[1]
            cur[a.group(1)] = v
    by_at = {t['at']: t for t in types}
    for td in typedefs:                       # (a struct with no name: its typedef's)
        ref = re.match(r'<0x([0-9a-f]+)>', td.get('DW_AT_type', ''))
        t = by_at.get(int(ref.group(1), 16)) if ref else None
        if t is not None and not t.get('DW_AT_name') and td.get('DW_AT_name'):
            t['DW_AT_name'] = td['DW_AT_name']
    result = {}
    for t in types:
        name = t.get('DW_AT_name')
        if not name or name in result or 'DW_AT_byte_size' not in t or t.get('DW_AT_declaration'):
            continue
        members = []
        for mm in t['members']:
            try:
                off = int(mm.get('DW_AT_data_member_location', ''), 0)
            except ValueError:
                continue
            members.append((mm.get('DW_AT_name', '<base>' if mm['tag'] == 'DW_TAG_inheritance' else '?'), off))
        result[name] = (int(t['DW_AT_byte_size'], 0), members)
    return result


UNIT = re.compile(r'_[0-9a-f]{8}\.o$')


def cross(d32, d64, jobs):
    """`cross`: members at one offset in two 32-bit objects and at different offsets in the same two 64-bit ones."""
    def units(d):
        return {UNIT.sub('', f): os.path.join(d, f) for f in os.listdir(d) if f.endswith('.o')}
    u32, u64 = units(d32), units(d64)
    both = sorted(set(u32) & set(u64))
    with ProcessPoolExecutor(jobs) as ex:
        l32 = dict(zip(both, ex.map(layouts, [u32[u] for u in both], chunksize=16)))
        l64 = dict(zip(both, ex.map(layouts, [u64[u] for u in both], chunksize=16)))
    seen = defaultdict(list)                  # (name, member) -> [(unit, off32, off64)]
    for u in both:
        for name, (size, members) in l32[u].items():
            if name not in l64[u]:
                continue
            m64 = {}
            for m, off in l64[u][name][1]:
                m64.setdefault(m, off)
            done = set()
            for m, off in members:
                if m in ('<base>', '?') or SKIP.search(m) or m in done or m not in m64:
                    continue
                done.add(m)
                seen[(name, m)].append((u, off, m64[m]))
    n = 0
    for (name, m), rows in sorted(seen.items()):
        by32 = defaultdict(list)
        for u, o32, o64 in rows:
            by32[o32].append((u, o64))
        for o32, us in sorted(by32.items()):
            offs = defaultdict(list)
            for u, o64 in us:
                offs[o64].append(u)
            if len(offs) < 2:
                continue
            n += 1
            print('%s.%s: 32-bit %#x in %d; 64-bit %s' % (name, m, o32, len(us), '; '.join(
                '%#x in %d (%s)' % (o, len(fs), fs[0]) for o, fs in sorted(offs.items(), key=lambda x: -len(x[1])))))
    print('%d members agree in 32-bit and not in 64-bit (%d units in both links)' % (n, len(both)), file=sys.stderr)
    return 0


def main(argv):
    if len(argv) >= 2 and argv[0] == 'layout':
        want = set(argv[2:])
        for name, (size, members) in sorted(layouts(argv[1]).items()):
            if want and name not in want:
                continue
            print('%s %#x' % (name, size))
            for m, off in members:
                print('    %#-8x %s' % (off, m))
        return 0
    if len(argv) >= 2 and argv[0] == 'agree':
        minsize = int(argv[argv.index('--min') + 1], 0) if '--min' in argv else 0
        d = argv[1]
        seen = defaultdict(lambda: defaultdict(lambda: defaultdict(list)))   # name -> member -> offset -> objs
        for f in sorted(os.listdir(d)):
            if not f.endswith('.o'):
                continue
            for name, (size, members) in layouts(os.path.join(d, f)).items():
                if size < minsize:
                    continue
                for m, off in members:
                    if m in ('<base>', '?') or SKIP.search(m):
                        continue
                    seen[name][m][off].append(f)
        n = 0
        for name in sorted(seen):
            for m in sorted(seen[name]):
                offs = seen[name][m]
                if len(offs) < 2:
                    continue
                n += 1
                print('%s.%s: %s' % (name, m, '; '.join('%#x in %d (%s)' % (o, len(fs), fs[0])
                                                        for o, fs in sorted(offs.items(), key=lambda x: -len(x[1])))))
        print('%d members disagree' % n, file=sys.stderr)
        return 0
    if len(argv) >= 3 and argv[0] == 'cross':
        return cross(argv[1], argv[2], int(argv[argv.index('--jobs') + 1]) if '--jobs' in argv else 6)
    print(__doc__, file=sys.stderr)
    return 2


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
