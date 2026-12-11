#!/usr/bin/env python3
"""Native plan Step 9, 64-bit: is every global as large as the units that use it think? (read-only, build guest)

    python3 tools/pc_port/m64_extern_sizes.py [--region us ...] [--jobs 6] [--m32]

Every unit the PC link compiles for the region (the game units, the libraries built for PC and the data units) is
preprocessed as the PC build does it (m64_audit.preprocess) and compiled for x86-64 with debug information. From
the DWARF, each global variable's definition (its size) and each unit's declaration of it that the unit uses (the
size of the type it declares) are collected. A declaration larger than the definition is a unit that reads or
writes past the variable: on the PS2 and the 32-bit PC the two agree, so it is a pointer the definition keeps in a
4-byte word (`u_int p[1] = {0}` in a data unit for a variable the game declares `T *p`) or a structure that grew.
--m32 runs the same check for the 32-bit PC build (it should list nothing).

Prints `NAME def SIZE (UNIT) < decl SIZE (UNIT, TYPE)` for each such variable, the largest declaration first.

    python3 tools/pc_port/m64_extern_sizes.py --fix LIST [LIST ...]

reads such listings (all five releases') and gives each variable a data unit defines with zeros the room of its
x86-64 object: under `#if <PC> && __SIZEOF_POINTER__ == 8` the definition (and the unit's own `extern` of it) is
`u_int NAME[W] __attribute__((aligned(16)))`, W words being the x86-64 declaration's size where it is exactly twice
the PS2 size (pointers only), else the larger of the largest x86-64 declaration and twice the PS2 size plus 16
bytes (a structure whose views may still change); the PS2 text stays in the #else, so the 32-bit build
compiles it as before. A definition that holds other values than zeros, or lies inside another conditional, is
listed for a hand edit.
"""
import argparse, collections, concurrent.futures as cf, os, re, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import pc_syntax  # noqa: E402
import m64_audit  # noqa: E402
import m64_views as mv  # noqa: E402


def type_name(dies, off, depth=0):
    d = dies.get(off)
    if d is None or depth > 8:
        return '?'
    n = mv.aname(d)
    t = d['tag']
    if t == 'DW_TAG_pointer_type':
        return type_name(dies, mv.aref(d), depth + 1) + ' *'
    if t in ('DW_TAG_typedef', 'DW_TAG_base_type', 'DW_TAG_structure_type', 'DW_TAG_union_type',
             'DW_TAG_class_type', 'DW_TAG_enumeration_type') and n:
        return n
    if t == 'DW_TAG_array_type':
        return type_name(dies, mv.aref(d), depth + 1) + '[]'
    if t in ('DW_TAG_const_type', 'DW_TAG_volatile_type'):
        return type_name(dies, mv.aref(d), depth + 1)
    return n or t.replace('DW_TAG_', '')


def var_size(dies, d):
    t = mv.strip_type(dies, mv.aref(d))
    if t is None:
        return None
    if t['tag'] == 'DW_TAG_pointer_type':
        return mv.aint(t, 'DW_AT_byte_size', None)
    return mv.type_size(dies, t) or None


def stride_of(dies, d):
    """the step of the variable's elements: an array's element size, or a pointer's target size (a structure,
    union or class; or an array of them); None for anything else"""
    t = mv.strip_type(dies, mv.aref(d))
    if t is None:
        return None
    if t['tag'] == 'DW_TAG_array_type':
        e = mv.strip_type(dies, mv.aref(t))
        subs = [dies[c] for c in t['children'] if dies[c]['tag'] == 'DW_TAG_subrange_type']
        size = mv.type_size(dies, e) if e is not None else None
        if size and len(subs) > 1:          # (a two-dimensional array steps by its rows)
            for s in subs[1:]:
                n = mv.aint(s, 'DW_AT_upper_bound', None)
                size = size * (n + 1) if n is not None else None
                if size is None:
                    break
        return size
    if t['tag'] == 'DW_TAG_pointer_type':
        e = mv.strip_type(dies, mv.aref(t))
        if e is not None and e['tag'] in ('DW_TAG_structure_type', 'DW_TAG_union_type', 'DW_TAG_class_type'):
            return mv.type_size(dies, e)
    return None


def one(job):
    unit, region, m32 = job
    work = Path(tempfile.mkdtemp(prefix='xs_'))
    out = []
    try:
        text, cxx, _ =m64_audit.preprocess(unit, region, m64=not m32)
        s = work / ('v.ii' if cxx else 'v.i')
        s.write_text(text, encoding='latin1')
        obj = work / 'v.o'
        flags = pc_syntax.CXX_FLAGS if cxx else pc_syntax.C_FLAGS
        cmd = ['g++' if cxx else 'gcc', '-m32' if m32 else '-m64'] + (['-malign-double'] if m32 else []) + \
            ['-w', '-fpermissive', '-g', '-gdwarf-4', '-O0', '-c', '-x', 'c++-cpp-output' if cxx else 'cpp-output'] + \
            flags + [str(s), '-o', str(obj)]
        r = subprocess.run(cmd, capture_output=True, text=True, cwd=str(ROOT))
        if r.returncode:
            return [('error', str(unit['source']), r.stderr[-200:], 0, '')]
        r = subprocess.run(['readelf', '--debug-dump=info', str(obj)], capture_output=True, text=True, encoding='latin1')
        dies = mv.parse_dwarf(r.stdout)
        for off, d in dies.items():
            if d['tag'] != 'DW_TAG_variable' or d['depth'] != 1:
                continue
            spec = dies.get(mv.aref(d, 'DW_AT_specification')) if 'DW_AT_specification' in d['attrs'] else None
            named = spec or d       # a definition after an `extern` names its declaration (DW_AT_specification)
            name = named['attrs'].get('DW_AT_linkage_name') or named['attrs'].get('DW_AT_MIPS_linkage_name')
            name = name.rsplit(': ', 1)[-1].strip() if name else mv.aname(named)
            if not name:
                continue
            size = var_size(dies, d if mv.aref(d) is not None else named)
            if size is None:
                continue
            decl = 'DW_AT_declaration' in d['attrs']
            if not decl and 'DW_AT_external' not in named['attrs'] and \
                    not str(unit['source']).endswith('_data.c'):
                continue            # a static: no other unit sees it (a data unit's statics are the game's
                                    # globals: the PC link makes them global, tools/pc_port/pc_statics.py)
            out.append(('decl' if decl else 'def', name, size, str(unit['source']), type_name(dies, mv.aref(d))))
            if not str(unit['source']).endswith('_data.c'):
                st = stride_of(dies, d if mv.aref(d) is not None else named)
                if st and st > 1:
                    out.append(('stride', name, st, str(unit['source']), type_name(dies, mv.aref(d))))
    except Exception as e:
        out.append(('error', str(unit['source']), str(e)[-200:], 0, ''))
    finally:
        for f in work.iterdir():
            f.unlink()
        work.rmdir()
    return out


PC64 = '#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8'
LINE = re.compile(r'^\S+ (\S+) def (\d+) \((\S+)\) < decl (\d+) ')


def fix(lists):
    need = {}                   # name -> (def bytes, largest declaration, data unit)
    for f in lists:
        for line in Path(f).read_text().splitlines():
            m = LINE.match(line)
            if not m:
                continue
            name, d, unit, decl = m.group(1), int(m.group(2)), m.group(3), int(m.group(4))
            if not unit.endswith('/_data.c'):
                print('HAND %s: defined in %s, not a data unit' % (name, unit))
                continue
            od = need.get(name)
            need[name] = (max(d, od[0]) if od else d, max(decl, od[1]) if od else decl, unit)
    byunit = collections.defaultdict(dict)
    for name, v in need.items():
        byunit[v[2]][name] = v
    for unit, names in sorted(byunit.items()):
        p = ROOT / unit
        raw = p.read_bytes().decode('latin1')
        nl = '\r\n' if '\r\n' in raw else '\n'
        lines = raw.split(nl)
        _, done = rewrite(unit, lines, names, None)       # which definitions can grow
        out, done = rewrite(unit, lines, names, done)     # then their `extern`s with them
        if done:
            p.write_bytes(nl.join(out).encode('latin1'))
        print('fixed %s: %d of %d' % (unit, len(done), len(names)))


def rewrite(unit, lines, names, allowed):
    """(lines, names grown): allowed None is a dry pass (no messages, every `extern` taken)."""
    say = print if allowed is not None else (lambda *x: None)
    depth, out, i, done = 0, [], 0, set()
    while i < len(lines):
        ln = lines[i]
        s = ln.strip()
        if s.startswith('#if'):
            depth += 1
        elif s.startswith('#endif'):
            depth -= 1
        st = re.match(r'^static\s+u_(?:char|int)\s+(\w+)\s*\[(\d+)\]\s*;\s*$', ln)
        if st and st.group(1) in names:
            # a data unit's static (zeros; its tentative declaration and its definition alike): the game's global
            # (pc_statics.py), grown as an u_int array
            d, decl, _ = names[st.group(1)]
            words = decl // 4 if decl == 2 * d else (max(decl, 2 * d + 16) + 15) // 16 * 4
            if depth:
                say('HAND %s:%d %s: inside a conditional' % (unit, i + 1, st.group(1)))
                out.append(ln)
            else:
                out += [PC64, 'static u_int %s[%d] __attribute__((aligned(16)));   /* x86-64: declared up to %d '
                              'bytes (tools/pc_port/m64_extern_sizes.py) */' % (st.group(1), words, decl),
                        '#else', ln, '#endif']
                done.add(st.group(1))
            i += 1
            continue
        m = re.match(r'^(extern\s+)?(static\s+)?u_int\s+(\w+)\s*\[([^\]]*)\](\s*__asm__\("([^"]*)"\))?\s*(=\s*\{\s*)?(.*)$',
                     ln)
        static = m and m.group(2) or ''         # (a data unit's static with its zeros: as an extern-visible global)
        m = m and re.match(r'^(extern\s+)?u_int\s+(\w+)\s*\[([^\]]*)\](\s*__asm__\("([^"]*)"\))?\s*(=\s*\{\s*)?(.*)$',
                           re.sub(r'^static\s+', '', ln))
        name = m and (m.group(5) or m.group(2))
        if not m or name not in names:
            out.append(ln)
            i += 1
            continue
        d, decl, _ = names[name]
        # pointers only (the declaration exactly twice the PS2 size): their size; else room to spare
        words = decl // 4 if decl == 2 * d else (max(decl, 2 * d + 16) + 15) // 16 * 4
        if depth:
            say('HAND %s:%d %s: inside a conditional' % (unit, i + 1, name))
            out.append(ln)
            i += 1
            continue
        if m.group(1):                                  # the unit's own `extern` of it
            if allowed is not None and name not in allowed:
                out.append(ln)
                i += 1
                continue
            out += [PC64, 'extern u_int %s[%d]%s __attribute__((aligned(16)));' % (m.group(2), words, m.group(4) or ''),
                    '#else', ln, '#endif']
            i += 1
            continue
        j = i
        body = m.group(7)
        while '};' not in lines[j]:
            j += 1
            body += ' ' + lines[j]
        vals = [w.strip() for w in body.split('};')[0].replace('{', ' ').split(',') if w.strip()]
        if not all(re.fullmatch(r'0x0+|0', w) for w in vals):
            say('HAND %s:%d %s: holds values (%s...)' % (unit, i + 1, name, ', '.join(vals[:4])))
            out += lines[i:j + 1]
            i = j + 1
            continue
        out += [PC64, '/* x86-64: room for the 64-bit object, declared up to %d bytes (tools/pc_port/'
                      'm64_extern_sizes.py) */' % decl,
                static + 'u_int %s[%d]%s __attribute__((aligned(16))) = {' % (m.group(2), words, m.group(4) or ''),
                '    0', '};', '#else']
        out += lines[i:j + 1] + ['#endif']
        done.add(name)
        i = j + 1
    return out, done


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--region', nargs='*', default=['us'])
    ap.add_argument('--jobs', type=int, default=6)
    ap.add_argument('--m32', action='store_true')
    ap.add_argument('--fix', nargs='*')
    a = ap.parse_args()
    if a.fix:
        fix(a.fix)
        return
    import pc_link
    for region in a.region:
        jobs = [(it['unit'], region, a.m32) for it in pc_link.link_items(region)]
        with cf.ThreadPoolExecutor(a.jobs) as ex:
            res = list(ex.map(one, jobs))
        defs, decls = {}, collections.defaultdict(list)
        strides = collections.defaultdict(lambda: collections.defaultdict(set))   # name -> stride -> units
        for rows in res:
            for kind, name, size, src, tname in rows:
                if kind == 'error':
                    print('%s error %s %s' % (region, os.path.relpath(name, ROOT), size.replace('\n', ' ')[:160]))
                elif kind == 'stride':
                    strides[name][size].add('%s (%s)' % (os.path.basename(src), tname))
                elif kind == 'def':
                    defs.setdefault(name, (size, src))
                else:
                    decls[name].append((size, src, tname))
        bad = []
        for name, (size, src) in defs.items():
            big = [x for x in decls.get(name, ()) if x[0] > size]
            if big:
                big.sort(key=lambda x: -x[0])
                bad.append((name, size, src, big))
        print('%s: %d definitions, %d declared larger than defined' % (region, len(defs), len(bad)))
        for name, size, src, big in sorted(bad):
            s, u, t = big[0]
            print('%s %s def %d (%s) < decl %d (%s, %s)%s' % (
                region, name, size, os.path.relpath(src, ROOT), s, os.path.relpath(u, ROOT), t,
                '' if len(big) == 1 else ' and %d more units' % (len(big) - 1)))
        # Steps: the units that index a global array (or step a global pointer) with elements of different sizes
        # (in 32-bit they agree, or the PS2 would not run): a view of an object with pointers that does not know
        # them (`unsigned char data[32]` for a 0x30-byte model on x86-64) steps to the wrong element.
        odd = {n: s for n, s in strides.items() if len(s) > 1}
        print('%s: %d globals stepped with different element sizes' % (region, len(odd)))
        for name in sorted(odd):
            print('%s STRIDE %s %s' % (region, name, '; '.join(
                '%d: %s' % (k, ', '.join(sorted(v)[:4]) + (' +%d' % (len(v) - 4) if len(v) > 4 else ''))
                for k, v in sorted(odd[name].items()))))


if __name__ == '__main__':
    main()
