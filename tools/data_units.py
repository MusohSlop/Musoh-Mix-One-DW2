#!/usr/bin/env python3
"""Data as source (PC port phase 1): inventory of every data symbol, and raw-definition drafts.

    python3 tools/data_units.py inventory [--region jp|us|eu|fr|de] [--objects RUN/output/objects.json]
    python3 tools/data_units.py draft --tu 025_dispunit.c [--region jp] [--out FILE]

`inventory` lists every data symbol of the region executable (from .mdebug local and external symbols,
sizes from .symtab or, where .symtab has none, the gap to the next symbol), with its translation unit,
section and binding, and writes config/data_inventory.json (JP) or config/regions/<r>/data_inventory.json.
With --objects it also reports which bytes are already emitted and verified by matched function objects.

`draft` writes a C file that defines one translation unit's file-scope data byte-exactly: aligned words
as `u_int` arrays whose pointer words are symbol references, other data as bytes, string literals for
anonymous strings that the data points to, and zero data without initialisers. It is a starting point
for typed definitions (BUILD_PLAN.md phase 1 step 3), proved exact by tools/data_check.py.
Read-only on inputs; stdlib only.
"""
import argparse, bisect, collections, csv, json, re, struct, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import mdebug  # noqa: E402

DATA_CLASSES = ('data', 'bss', 'sdata', 'sbss', 'rdata', 'common', 'scommon')
SECTIONS = ('.data', '.rodata', '.sdata', '.sbss', '.bss')
IDENT = re.compile(r'^[A-Za-z_][A-Za-z0-9_]*$')


def region_paths(region):
    if region == 'jp':
        return ROOT / 'inputs/extracted/SLPM_620.05', ROOT / 'config/data_inventory.json'
    cfg = json.loads((ROOT / f'config/regions/{region}/region.json').read_text())
    return ROOT / cfg['elf'], ROOT / f'config/regions/{region}/data_inventory.json'


class Image:
    """Section headers, .symtab and .mdebug data symbols of one executable."""

    def __init__(self, path):
        self.data = e = path.read_bytes()
        shoff, = struct.unpack_from('<I', e, 0x20)
        n, si = struct.unpack_from('<HH', e, 0x30)
        raw = [struct.unpack_from('<10I', e, shoff + 40 * i) for i in range(n)]
        def s(tab, o):
            return e[tab + o:e.index(b'\0', tab + o)].decode('latin1')
        self.sections = {}
        for r in raw:
            self.sections[s(raw[si][4], r[0])] = dict(type=r[1], addr=r[3], off=r[4], size=r[5], link=r[6])
        st = self.sections['.symtab']
        strtab = raw[st['link']][4]
        self.symtab = []
        for i in range(st['size'] // 16):
            name, value, size, info, other, shndx = struct.unpack_from('<IIIBBH', e, st['off'] + 16 * i)
            if name:
                self.symtab.append(dict(name=s(strtab, name), value=value, size=size, type=info & 15, bind=info >> 4))
        self.files = mdebug.decode(e)

    def section_of(self, a):
        for name, x in self.sections.items():
            if x['addr'] and x['type'] in (1, 8) and x['addr'] <= a < x['addr'] + x['size'] and not name.startswith('.DVP'):
                return name
        return None

    def read(self, a, n):
        sec = self.sections[self.section_of(a)]
        if sec['type'] == 8:
            return bytes(n)
        o = sec['off'] + a - sec['addr']
        return self.data[o:o + n]


def functions_table(region):
    """Function rows with translation unit names, keyed by address."""
    rows = {}
    if region == 'jp':
        for u in json.loads((ROOT / 'config/tu_map.json').read_text())['units']:
            for f in u['functions']:
                rows[int(f['address'], 16)] = dict(name=f['name'], size=f['size'], tu=u['tu'], group=u['group'])
    else:
        for r in csv.DictReader((ROOT / f'config/regions/{region}/functions.csv').open()):
            rows[int(r['address'], 0)] = dict(name=r['name'], size=int(r['size']), tu=r['tu'], group=r['group'])
    return rows


def inventory(region):
    elf_path, out = region_paths(region)
    img = Image(elf_path)
    funcs = functions_table(region)
    fd_unit = {}
    for f in img.files:
        for p in f['procs']:
            if p['address'] in funcs:
                fd_unit[f['fd']] = funcs[p['address']]['tu'], funcs[p['address']]['group']
                break
    def unit_of(fd):
        if fd in fd_unit:
            return fd_unit[fd]
        path = next((f['file'] for f in img.files if f['fd'] == fd), '')
        return 'data-only ' + (path.split('/')[-1] or '?'), mdebug.group(path, 0) if path else 'unknown'
    syms = {}
    for f in img.files:
        for d in f['data']:
            name = d['name'].split(':')[0]          # a few local names keep a stabs suffix ("tiny:S12")
            syms.setdefault((d['address'], name), dict(name=name, address=d['address'], cls=d['class'],
                                                           fd=f['fd'], bind='local'))
    off, _ = mdebug.section(img.data, '.mdebug')
    h = dict(zip(mdebug.HDR, struct.unpack_from('<HH23I', img.data, off)))
    for i in range(h['iextMax']):
        _, ifd, iss, value, b = struct.unpack_from('<HhiII', img.data, h['cbExtOffset'] + 16 * i)
        sc = (b >> 6) & 31
        if mdebug.SC.get(sc) not in DATA_CLASSES or ifd < 0:
            continue
        o = h['cbSsExtOffset'] + iss
        name = img.data[o:img.data.index(b'\0', o)].decode('latin1')
        key = (value, name)
        if key in syms:
            syms[key]['bind'] = 'global'
        else:
            syms[key] = dict(name=name, address=value, cls=mdebug.SC[sc], fd=ifd, bind='global')
    sizes = {}
    for s in img.symtab:
        if s['type'] == 1 and s['size']:
            sizes[(s['value'], s['name'])] = s['size']
    rows = sorted(syms.values(), key=lambda r: (r['address'], r['name']))
    by_sec = collections.defaultdict(list)
    for r in rows:
        r['section'] = img.section_of(r['address'])
        r['tu'], r['group'] = unit_of(r['fd'])
        by_sec[r['section']].append(r)
    for sec, rs in by_sec.items():
        if sec is None:
            continue
        end = img.sections[sec]['addr'] + img.sections[sec]['size']
        addrs = sorted({r['address'] for r in rs})
        for r in rs:
            size = sizes.get((r['address'], r['name']))
            if size:
                r['size'], r['size_from'] = size, 'symtab'
            else:
                i = bisect.bisect_right(addrs, r['address'])
                r['size'] = (addrs[i] if i < len(addrs) else end) - r['address']
                r['size_from'] = 'gap'
            r['function_static'] = '.' in r['name']
            # C++ type_info nodes and exception frame tables are emitted by the compiler, not defined in source.
            r['compiler_generated'] = r['name'].startswith('__ti') or r['name'] in ('__FRAME_BEGIN__', '__EXCEPTION_TABLE__')
    return img, rows


def coverage(img, objects):
    cov = collections.defaultdict(set)
    for o in json.loads(Path(objects).read_text()):
        for f in o['functions']:
            for c in f['checker'].get('owned_data', []):
                if c['status'] == 'MATCH':
                    a = int(c['original_address'], 16)
                    cov[img.section_of(a)].update(range(a, a + c['size']))
    return cov


def cmd_inventory(a):
    img, rows = inventory(a.region)
    _, out = region_paths(a.region)
    cov = coverage(img, a.objects) if a.objects else None
    for r in rows:
        if cov is not None and r['section']:
            n = sum(1 for x in range(r['address'], r['address'] + r['size']) if x in cov[r['section']])
            r['covered_by_functions'] = n
    data = dict(region=a.region, source=str(region_paths(a.region)[0].relative_to(ROOT)).replace('\\', '/'),
                symbols=[dict(name=r['name'], address='%#x' % r['address'], size=r['size'], size_from=r['size_from'] if 'size_from' in r else None,
                              section=r['section'], cls=r['cls'], bind=r['bind'], tu=r['tu'], group=r['group'],
                              function_static=r.get('function_static', False),
                              orphan_static=r.get('function_static', False) and 'covered_by_functions' in r
                              and r['covered_by_functions'] < r['size'],
                              compiler_generated=r.get('compiler_generated', False),
                              **({'covered_by_functions': r['covered_by_functions']} if 'covered_by_functions' in r else {}))
                         for r in rows])
    out.write_text(json.dumps(data, indent=1) + '\n', newline='\n')
    print('wrote', out.relative_to(ROOT))
    for sec in SECTIONS + ('.lit4',):
        x = img.sections[sec]
        named = sum(r['size'] for r in rows if r['section'] == sec)
        line = f"{sec:8} size {x['size']:7}  named symbols {sum(1 for r in rows if r['section'] == sec):4} ({named} B)"
        if cov is not None:
            line += f"  verified by function objects {len(cov[sec]):7} B ({100 * len(cov[sec]) / x['size']:.1f}%)"
        print(line)


# ---------------------------------------------------------------- drafts

def c_string(raw):
    out = []
    for b in raw:
        ch = chr(b)
        if ch == '"' or ch == '\\':
            out.append('\\' + ch)
        elif 0x20 <= b < 0x7f and not (out and out[-1].startswith('\\') and out[-1][1:].isdigit() and ch in '01234567'):
            out.append(ch)
        elif ch == '\n':
            out.append('\\n')
        else:
            out.append('\\%03o' % b)
    return '"' + ''.join(out) + '"'


def compact(items, words):
    """Initializer body: trailing zeros dropped, runs of 8+ zero words skipped with `[index] =`
    (a GNU C designator; the array size stays explicit, so the bytes do not change)."""
    def zero(k):
        return not words[k] and not items[k].startswith('(')
    last = max((k for k in range(len(words)) if not zero(k)), default=-1)
    if last < 0:
        return '0'
    out, line, k, skip = [], [], 0, False
    while k <= last:
        if zero(k):
            run = k
            while run <= last and zero(run):
                run += 1
            if run - k >= 8:
                if line:
                    out.append(', '.join(line))
                    line = []
                k, skip = run, True
                continue
        line.append((f'[{k}] = ' if skip else '') + items[k])
        skip = False
        if len(line) == 4:
            out.append(', '.join(line))
            line = []
        k += 1
    if line:
        out.append(', '.join(line))
    return ',\n    '.join(out)


def cname(name, used):
    """C identifier for a symbol; names that are not identifiers (C++ mangling) keep their exact
    assembler name through a declaration label (`__asm__("name")`, a symbol name, not inline code).
    `used` maps names to identifiers already given in this file, so a name always gets the same one."""
    if IDENT.match(name):
        return name, ''
    if name not in used:
        ident = 'sym_' + re.sub(r'[^A-Za-z0-9_]', '_', name)
        while ident in used.values():
            ident += '_'
        used[name] = ident
    return used[name], f' __asm__("{name}")'


def defined_here(r):
    """A data source defines file-scope data, and function-local statics that no function source
    defines ("orphans": the function source binds them by address instead of defining them)."""
    if r.get('compiler_generated'):
        return False
    return not r['function_static'] or r.get('orphan_static', False)


def mark_orphans(region, rows):
    """Mark function statics not fully proven by function objects (needs an inventory made with --objects)."""
    path = region_paths(region)[1]
    if not path.exists():
        return
    known = {(r['name'], int(r['address'], 16)): r.get('covered_by_functions')
             for r in json.loads(path.read_text())['symbols']}
    for r in rows:
        if r['function_static'] and r['section'] in SECTIONS:
            c = known.get((r['name'], r['address']))
            r['orphan_static'] = c is not None and c < r['size']


def draft(region, tu, out, loaded=None, small=8):
    if loaded is None:
        loaded = inventory(region)
        mark_orphans(region, loaded[1])
    img, rows = loaded
    funcs = functions_table(region)
    fstart = sorted(funcs)
    mine = [r for r in rows if r['tu'] == tu and r['section'] in SECTIONS]
    if not mine:
        raise SystemExit(f'no data symbols for {tu} in {region}')
    # Every addressable thing a pointer word may name.
    globals_by_addr = collections.defaultdict(list)
    for r in rows:
        if r['section']:
            globals_by_addr[r['address']].append(r)
    data_starts = sorted(globals_by_addr)
    named = {}
    used = {}
    externs = {}
    todo = []
    strings = {}

    def ref(v, here):
        """C expression for pointer value v, or None when v is not a resolvable address."""
        if v in funcs:
            f = funcs[v]
            ident, label = cname(f['name'], used)
            externs.setdefault(f['name'], f'extern u_char {ident}[]{label};')
            return f'(u_int){ident}'
        sec = img.section_of(v)
        if sec == '.text':
            i = bisect.bisect_right(fstart, v) - 1
            if i >= 0 and v < fstart[i] + funcs[fstart[i]]['size']:
                f = funcs[fstart[i]]
                ident, label = cname(f['name'], used)
                externs.setdefault(f['name'], f'extern u_char {ident}[]{label};')
                return f'(u_int){ident} + {v - fstart[i]:#x}'
            return None
        if sec not in SECTIONS + ('.lit4', '.gcc_except_table'):
            return None
        i = bisect.bisect_right(data_starts, v) - 1
        cand = [r for r in globals_by_addr[data_starts[i]]] if i >= 0 else []
        cand = [r for r in cand if v < r['address'] + max(r['size'], 1) and r['section'] == sec]
        if cand:
            r = sorted(cand, key=lambda r: (r['function_static'], r['bind'] != 'global'))[0]
            delta = v - r['address']
            if r['tu'] == tu and r in mine and defined_here(r):
                ident = named[r['name']] if r['name'] in named else cname(r['name'], used)[0]
            elif r['bind'] == 'global':
                ident, label = cname(r['name'], used)
                externs.setdefault(r['name'], f'extern u_char {ident}[]{label};')
            else:
                todo.append(f'{here}: pointer to static {r["name"]} of {r["tu"]} (+{delta:#x})')
                return None
            return f'(u_int){ident}' + (f' + {delta:#x}' if delta else '')
        if sec in ('.rodata', '.sdata'):
            # Anonymous read-only data (short literals sit in .sdata under -G 8): a string literal if NUL-terminated printable/Shift-JIS bytes.
            raw = img.read(v, 4096)
            n = raw.find(b'\0')
            if n >= 0 and all(b >= 0x20 or b in (9, 10, 13, 0x1b) for b in raw[:n]):
                strings[v] = raw[:n]
                return f'(u_int){c_string(raw[:n])}'
        todo.append(f'{here}: pointer {v:#x} into anonymous {sec}')
        return None

    forward = []
    for r in mine:
        if not defined_here(r):
            continue
        ident, label = cname(r['name'], used)
        named[r['name']] = ident
        if r['section'] in ('.sdata', '.sbss') and r['size_from'] == 'gap' and r['size'] > small:
            r['size'] = small       # the gap also holds unnamed small data; the symbol itself fits -G
        word = r['section'] not in ('.bss', '.sbss') and r['address'] % 4 == 0 and r['size'] % 4 == 0
        r['ctype'] = 'u_int' if word else 'u_char'
        n = r['size'] // 4 if word else r['size']
        storage = 'extern ' if r['bind'] == 'global' else 'static '
        const = 'const ' if r['section'] == '.rodata' else ''
        # GCC 2.9 puts an array sized by its initializer (`x[] = {...}`) in .data/.rodata even when it is no
        # larger than -G, and an explicitly sized one in small data: an original small object outside small
        # data was written unsized.
        r['unsized'] = r['section'] in ('.data', '.rodata') and r['size'] <= small
        dim = '' if r['unsized'] else n
        if r['section'] in ('.bss', '.sbss') and r['bind'] == 'global' and r['cls'] in ('bss', 'sbss'):
            continue   # a prior declaration makes GCC 2.9 ignore the definition's section attribute
        forward.append(f'{storage}{const}{r["ctype"]} {ident}[{dim}]{label};')

    lines = []
    for r in mine:
        if not defined_here(r):
            what = 'function-local static, defined by its function source' if r['function_static'] else \
                'emitted by the compiler (C++ type_info node or exception frame table)'
            lines.append(f'/* {r["name"]} ({r["section"]}, {r["size"]} B): {what} */')
            continue
        ident, label = named[r['name']], cname(r['name'], used)[1]
        storage = '' if r['bind'] == 'global' else 'static '
        const = 'const ' if r['section'] == '.rodata' else ''
        size = r['size']
        # No address in the note: it differs between regions and would split merged sources needlessly.
        note = f'/* {r["section"]} {size} B{"" if r["size_from"] == "symtab" else ", size from next symbol"} */'
        if r['section'] in ('.bss', '.sbss'):
            if r['cls'] in ('common', 'scommon'):
                lines.append(f'{note}\nu_char {ident}[{size}]{label};')
            elif r['bind'] == 'global':
                # GCC 2.9 C makes an uninitialised global a common (or, with -fno-common, .data): a global the
                # original kept in its own unit's zero section is placed there by name.
                lines.append(f'{note}\nu_char {ident}[{size}]{label} __attribute__((section("{r["section"]}")));')
            else:
                lines.append(f'{note}\n{storage}u_char {ident}[{size}]{label};')
            continue
        raw = img.read(r['address'], size)
        if r['address'] % 4 == 0 and size % 4 == 0:
            words = struct.unpack(f'<{size // 4}I', raw)
            items = []
            for k, w in enumerate(words):
                e = ref(w, f'{r["name"]}+{4 * k:#x}') if w else None
                items.append(e if e else f'{w:#010x}')
            body = ', '.join(items) if r.get('unsized') else compact(items, words)
            dim = '' if r.get('unsized') else len(words)
            lines.append(f'{note}\n{storage}{const}u_int {ident}[{dim}]{label} = {{\n    {body}\n}};')
        else:
            body = ',\n    '.join(', '.join('%#04x' % b for b in raw[i:i + 12]) for i in range(0, len(raw), 12))
            dim = '' if r.get('unsized') else size
            lines.append(f'{note}\n{storage}{const}u_char {ident}[{dim}]{label} = {{\n    {body}\n}};')
    head = [f'/* Data of {tu} ({region.upper()}), drafted by tools/data_units.py: raw byte-exact definitions.',
            ' * Pointer words are symbol references; replace the raw arrays with typed definitions',
            ' * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */',
            'typedef unsigned int u_int;', 'typedef unsigned char u_char;', '']
    if todo:
        head += ['/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):'] + \
                [f' *   {t}' for t in todo] + [' */', '']
    anon_lines = []
    for a in anonymous_for(region, tu):
        addr, size, sec = int(a['address'], 16), a['size'], a['section']
        raw = img.read(addr, size)
        ident = a['symbol']
        note = (f'/* {addr:#x} {sec} {size} B: unnamed and referenced by no code (an unused literal the compiler '
                f'emitted); defined here, bound to its address by _data.unit.json */')
        if a['kind'] == 'string':
            text_ = c_string(raw[:-1])
            if sec == '.rodata' and size <= small:
                # A short string initialiser goes to small data even unsized; a brace list stays in .rodata.
                body = ', '.join('%#04x' % b for b in raw)
                anon_lines.append(f'{note}\nconst char {ident}[] = {{ {body} }};   /* {text_} */')
            elif sec == '.rodata':
                anon_lines.append(f'{note}\nconst char {ident}[] = {text_};')        # unsized: stays in .rodata
            else:
                anon_lines.append(f'{note}\nchar {ident}[{size}] = {text_};')        # sized: small data
        else:
            words = struct.unpack(f'<{size // 4}I', raw)
            items = [ref(w, f'{ident}+{4 * k:#x}') or f'{w:#010x}' if w else '0x00000000' for k, w in enumerate(words)]
            const = 'const ' if sec == '.rodata' else ''
            dim = '' if sec == '.rodata' and size <= small else len(words)
            anon_lines.append(f'{note}\n{const}u_int {ident}[{dim}] = {{ {", ".join(items)} }};')
    text = '\n'.join(head + sorted(externs.values()) + [''] + forward + [''] + lines + anon_lines) + '\n'
    Path(out).write_text(text, newline='\n') if out else sys.stdout.write(text)
    return len(mine), len(todo)


ANON_PATH = {'jp': ROOT / 'config/data_anonymous.json'}


def anonymous_for(region, tu):
    path = ANON_PATH.get(region, ROOT / f'config/regions/{region}/data_anonymous.json')
    if not path.exists():
        return []
    return [a for a in json.loads(path.read_text())['pieces'] if a['tu'] == tu]


def cmd_anonymous(a):
    """Unnamed, unreferenced non-zero data still retained by a --data link: split into pieces and assign
    each to the unit owning the nearest preceding data symbol of its section (units are contiguous)."""
    img, rows = inventory(a.region)
    layout = json.loads(Path(a.layout).read_text())
    by_sec = collections.defaultdict(list)
    for r in rows:
        if r['section'] in ('.data', '.rodata', '.sdata') and not r.get('compiler_generated'):
            by_sec[r['section']].append((r['address'], r['tu'], r['group']))
    for v in by_sec.values():
        v.sort()
    pieces = []
    for e in layout:
        if e['origin'] != 'retained_reference':
            continue
        for sec in ('.data', '.rodata', '.sdata'):
            x = img.sections[sec]
            lo, hi = max(e['offset'], x['off']), min(e['offset'] + e['size'], x['off'] + x['size'])
            if lo >= hi:
                continue
            base = x['addr'] - x['off']
            raw = img.data[lo:hi]
            i = 0
            while i < len(raw):
                if not raw[i]:
                    i += 1
                    continue
                j = i
                while j < len(raw) and raw[j]:
                    j += 1
                start = base + lo + i
                text = all(b >= 0x20 or b in (9, 10, 13, 0x1b) for b in raw[i:j]) and j < len(raw)
                if text and start % 4 == 0 and j - i <= 3:
                    # three bytes and a zero, word-aligned: an address (a code or data pointer), not text
                    word = struct.unpack_from('<I', img.data, lo + i)[0]
                    text = img.section_of(word) is None
                if text:
                    piece = (start, j - i + 1, 'string')
                else:
                    ws = start & ~3
                    we = (base + lo + j + 3) & ~3
                    piece = (ws, we - ws, 'words')
                    j = we - base - lo
                keys = [t[0] for t in by_sec[sec]]
                k = bisect.bisect_right(keys, piece[0]) - 1
                owner = by_sec[sec][k] if k >= 0 else by_sec[sec][0]
                pieces.append(dict(address=hex(piece[0]), size=piece[1], section=sec, kind=piece[2],
                                   tu=owner[1], group=owner[2], symbol='anon_%x' % piece[0]))
                i = j
    out = ANON_PATH.get(a.region, ROOT / f'config/regions/{a.region}/data_anonymous.json')
    out.write_text(json.dumps(dict(region=a.region, layout=str(a.layout).replace('\\', '/'), pieces=pieces), indent=1) + '\n',
                   newline='\n')
    print(f'{len(pieces)} pieces, {sum(p["size"] for p in pieces)} bytes, {len({p["tu"] for p in pieces})} units ->',
          out.relative_to(ROOT))


DEFAULT_FLAGS = ['--small-data', '8', '--compiler-version', '2.9-ee-990721', '--assembler-version', '2.9-ee-991111a']


def unit_dir(tu, group):
    """Directory of a translation unit's sources; data-only and header file descriptors get src/<group>/_data/<name>."""
    base = tu.rsplit('.', 1)[0]
    d = ROOT / 'src' / group / base
    if d.is_dir():
        return d
    return ROOT / 'src' / (group if group in ('game_c', 'game_cpp', 'library') else 'library') / '_data' / re.sub(r'[^A-Za-z0-9_.]', '_', tu)


def unit_flags(d):
    """The most common compile flags of the unit's function sidecars, without language selection."""
    counts = collections.Counter()
    for p in d.glob('*.unit.json'):
        if p.name == '_data.unit.json':
            continue
        try:
            c = json.loads(p.read_text()).get('compile') or []
        except ValueError:
            continue
        keep, skip = [], False
        for x in c:
            if skip:
                skip = False
                continue
            if x == '--language':
                skip = True
                continue
            if x.startswith('--language='):
                continue
            keep.append(x)
        counts[tuple(keep)] += 1
    return list(counts.most_common(1)[0][0]) if counts else list(DEFAULT_FLAGS)


def draft_all(region, overwrite=False):
    img, rows = inventory(region)
    mark_orphans(region, rows)
    tus = collections.OrderedDict()
    for r in rows:
        if r['section'] in SECTIONS and defined_here(r):
            tus.setdefault(r['tu'], r['group'])
    path =ANON_PATH.get(region, ROOT / f'config/regions/{region}/data_anonymous.json')
    for a in (json.loads(path.read_text())['pieces'] if path.exists() else []):
        tus.setdefault(a['tu'], a['group'])
    written = skipped = 0
    for tu, group in tus.items():
        d = unit_dir(tu, group)
        src = d / '_data.c'
        if src.exists() and not overwrite:
            skipped += 1
            continue
        d.mkdir(parents=True, exist_ok=True)
        flags = unit_flags(d)
        if '--small-data' not in flags and any(r['tu'] == tu and r['section'] in ('.sdata', '.sbss') for r in rows):
            flags += ['--small-data', '8']   # the unit's functions build without -G; its data used small data
        g = int(flags[flags.index('--small-data') + 1]) if '--small-data' in flags else 8
        n, t = draft(region, tu, src, (img, rows), g)
        side = dict(tu=tu, compile=flags)
        anon = anonymous_for(region, tu)
        if anon:
            side['anonymous'] = [dict(symbol=x['symbol'], address=x['address'], size=x['size'], section=x['section'])
                                 for x in anon]
        (d / '_data.unit.json').write_text(json.dumps(side, indent=1) + '\n', newline='\n')
        written += 1
    print(f'{written} drafts written, {skipped} existing kept')


def merge_regions(jp, us):
    """One source for Japan and the US: lines both drafts share once, differing runs as
    `#if DW2_REGION >= DW2_REGION_US` (US) / `#else` (Japan) / `#endif` (include/region.h chain)."""
    import difflib
    out, guarded = [], False
    sm = difflib.SequenceMatcher(a=jp, b=us, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal':
            out += jp[i1:i2]
            continue
        guarded = True
        out.append('#if DW2_REGION >= DW2_REGION_US')
        out += us[j1:j2]
        if i2 > i1:
            out.append('#else')
            out += jp[i1:i2]
        out.append('#endif')
    return out, guarded


def draft_regions(overwrite_flags=True):
    """Draft every unit for Japan and the US and write the merged source plus its sidecar."""
    import tempfile
    loaded = {}
    for region in ('jp', 'us'):
        img, rows = inventory(region)
        mark_orphans(region, rows)
        loaded[region] = (img, rows)
    tus = collections.OrderedDict()
    for region in ('jp', 'us'):
        for r in loaded[region][1]:
            if r['section'] in SECTIONS and defined_here(r):
                tus.setdefault(r['tu'], r['group'])
        path = ANON_PATH.get(region, ROOT / f'config/regions/{region}/data_anonymous.json')
        for a in (json.loads(path.read_text())['pieces'] if path.exists() else []):
            tus.setdefault(a['tu'], a['group'])
    tmp = Path(tempfile.mkdtemp(prefix='data_regions_'))
    stats = collections.Counter()
    for tu, group in tus.items():
        d = unit_dir(tu, group)
        d.mkdir(parents=True, exist_ok=True)
        flags = unit_flags(d)
        if '--small-data' not in flags and any(r['tu'] == tu and r['section'] in ('.sdata', '.sbss')
                                               for reg in loaded for r in loaded[reg][1]):
            flags += ['--small-data', '8']
        g = int(flags[flags.index('--small-data') + 1]) if '--small-data' in flags else 8
        texts = {}
        for region in ('jp', 'us'):
            rows = loaded[region][1]
            has = any(r['tu'] == tu and r['section'] in SECTIONS and defined_here(r) for r in rows) or \
                anonymous_for(region, tu)
            if not has:
                texts[region] = []
                continue
            f = tmp / f'{region}.c'
            draft(region, tu, f, loaded[region], g)
            lines = f.read_text().splitlines()
            texts[region] = lines[3:]        # drop the three-line header comment (it names the region)
        body, guarded = merge_regions(texts['jp'], texts['us'])
        head = [f'/* Data of {tu} (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.',
                ' * Pointer words are symbol references; replace the raw arrays with typed definitions',
                ' * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */']
        if guarded:
            head.append('#include "region.h"')
        (d / '_data.c').write_text('\n'.join(head + body) + '\n', newline='\n')
        side = dict(tu=tu, compile=flags)
        for region, key in (('jp', 'anonymous'), ('us', 'anonymous_us')):
            anon = anonymous_for(region, tu)
            if anon:
                side[key] = [dict(symbol=x['symbol'], address=x['address'], size=x['size'], section=x['section'])
                             for x in anon]
        (d / '_data.unit.json').write_text(json.dumps(side, indent=1) + '\n', newline='\n')
        stats['guarded' if guarded else 'same'] += 1
        stats['jp only' if not texts['us'] else 'us only' if not texts['jp'] else 'both'] += 1
    print(f'{len(tus)} units: {dict(stats)}')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    i = sub.add_parser('inventory')
    i.add_argument('--region', default='jp')
    i.add_argument('--objects')
    d = sub.add_parser('draft')
    d.add_argument('--region', default='jp')
    d.add_argument('--tu', required=True)
    d.add_argument('--out')
    an = sub.add_parser('anonymous')
    an.add_argument('--region', default='jp')
    an.add_argument('--layout', required=True)
    sub.add_parser('draft-regions')
    da = sub.add_parser('draft-all')
    da.add_argument('--region', default='jp')
    da.add_argument('--overwrite', action='store_true')
    a = ap.parse_args()
    if a.cmd == 'inventory':
        cmd_inventory(a)
    elif a.cmd == 'anonymous':
        cmd_anonymous(a)
    elif a.cmd == 'draft-regions':
        draft_regions()
    elif a.cmd == 'draft-all':
        draft_all(a.region, a.overwrite)
    else:
        n, t = draft(a.region, a.tu, a.out)
        print(f'{n} symbols, {t} unresolved pointer words', file=sys.stderr)


if __name__ == '__main__':
    main()
