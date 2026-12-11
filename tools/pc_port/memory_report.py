#!/usr/bin/env python3
"""Native plan Step 9: write the per-site lists of docs/pc_port/native/memory/ from the audits (build guest).

    python3 tools/pc_port/ps2_address_audit.py --out A
    python3 tools/pc_port/m64_audit.py casts --out M ; python3 tools/pc_port/m64_audit.py layout --out M
    python3 tools/pc_port/memory_report.py --audit A --m64 M [--docs docs/pc_port/native/memory]

Writes scratchpad.md, mirrors.md, registers.md, cache.md, pointers64.md, data64.md and layouts64.md: one row per
site (file:line, the function, what it does, the proposed change, when). README.md and port.md are written by hand.
The proposals come from the rules in this file (by kind of site, file and function); a site the rules do not know
says so.
"""
import argparse, collections, json, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import ps2_address_audit as A  # noqa: E402

MAIN_FILES = ('port/src/gs.c', 'port/src/gs_gpu.h', 'port/src/render.c', 'port/src/dmac.c',
              'port/src/vu.c', 'port/include/dw2_render.h')
PACKET = re.compile(r'Pk\w*\(|\btags?\b|tags?\[|code\[|[Pp]acket|[Dd]ma|DMA|[Vv]if|VIF|[Gg]if|GIF|MADR|[Qq]wc|QWC'
                    r'|0x[1-7]0000000|sceGs|\bp\[\d\]\s*=\s*0x|Engine|SR_MODEL|ImagePacket|Transfer|LoadPacket')
FUNCS = {}


def func_of(path, line):
    """The function around a line of a repository file (ps2_address_audit's brace tracker)."""
    p = ROOT / path
    if p not in FUNCS:
        try:
            t = A.strip(p.read_text(encoding='latin1'))
            FUNCS[p] = (A.line_starts(t), A.functions_by_offset(A.blank_prepro(t)))
        except OSError:
            FUNCS[p] = ([0], [])
    starts, funcs = FUNCS[p]
    if not 0 < line <= len(starts):
        return None
    off = starts[line] - 2 if line < len(starts) else starts[-1]       # the line's end: inside a one-line body too
    return next((n for a, b, n in funcs if a <= off < b), None)


def md_escape(s):
    return (s or '').replace('|', '\\|').replace('\n', ' ').strip()


def table(rows, cols):
    out = ['| ' + ' | '.join(cols) + ' |', '|' + '---|' * len(cols)]
    for r in rows:
        out.append('| ' + ' | '.join(md_escape(str(r.get(c, ''))) for c in cols) + ' |')
    return out


def where(s):
    return '%s:%d' % (s['file'], s['line'])


def owner(f):
    if f in MAIN_FILES or re.match(r'port/src/native_\w+\.c$', f):
        return 'main'
    return 'any'


# ------------------------------------------------------------------ PS2 address sites

def propose_address(s):
    """(proposal, when) for one site of ps2_address_audit."""
    f, cat, b = s['file'], s['cat'], s['build']
    if b == 'ps2-branch':
        return 'nothing: the PS2 branch of a PC guard', 'done'
    if b == 'replaced-by-port':
        return 'nothing: port/src defines the function again, this copy is not the one the PC runs', 'done'
    if s['regions'] == 'header-unused':
        return 'nothing: no unit of the PC build includes this header', 'done'
    if b == 'pc-branch':
        return 'already the PC branch', 'done'
    if cat == 'spr-frame':
        if f.startswith('artifacts/') and s['func'] == 'check_hit_part':
            return ('nothing: its PC copy reads `dw2_frame_parity` (pc_syntax.py PC_SDK_PATCH, the archive text '
                    'unchanged)', 'done')
        if f.startswith('port/'):
            return ('read `dw2_frame_parity` (the variable that replaces the word), in the same change as the game '
                    'sites', 'now, with main (native_*.c)')
        if s['text'].lstrip().startswith('#') or 'define' in s['text']:
            return ('define the macro as `DW2_FRAME_PARITY` (ps2mem.h: `dw2_frame_parity` on the PC, '
                    '`*(int *)0x70003ffc` on the PS2)', 'now, one change for every site (Step 9.2)')
        if s['note'].startswith('macro'):
            return 'nothing here: follows its macro\'s definition', 'with the macro'
        return '`*(int *)0x70003ffc` becomes `DW2_FRAME_PARITY`', 'now, one change for every site (Step 9.2)'
    if cat == 'spr-link':
        return 'done: dw2_stage_link_start / STAGE_LINK_FULL (port memory)', 'done (this lane)'
    if cat == 'spr-other' or cat == 'range':
        if f.startswith('port/'):
            return ('the SPR bit of a DMA address (a source in the scratchpad): goes with the DMA model', 'Step 6 (main)')
        if 'stageclp' in f:
            return 'done: STAGE_LINK_FULL compares with the last node', 'done (this lane)'
        return 'library code: goes with the library unit', 'Step 6'
    if cat == 'mirror':
        if 'set_main_graph' in f:
            return 'done: &gDBuff itself on the PC', 'done (this lane)'
        if f.startswith('port/'):
            return 'a DMA address made from a pointer: goes with the DMA model', 'Step 6 (main)'
        return 'library DMA set-up (MADR = physical address): goes with the library unit', 'Step 6'
    if cat == 'hw':
        if f.startswith('src/library/') or (f.startswith('include/') and not 0x12000000 <= int(s['value'] or '0', 16) < 0x12002000):
            return ('SDK register access compiled for the PC: drop the unit from pc_link PC_LIBRARY_TUS when nothing '
                    'calls it (its registers are ps2mem.c pages until then)', 'Step 6')
        if f.startswith('port/src/ps2mem.c'):
            return 'the page mapping itself: unmap when the last reader is gone', 'Step 9.1 / 9.7'
        if f.startswith('port/'):
            return 'the port\'s model of the register: goes with its hardware', 'Step 6 (main)' if owner(f) == 'main' else 'Step 6'
        if 0x12000000 <= int(s['value'] or '0', 16) < 0x12002000:
            return ('a GS privileged register (PMODE, SMODE2, DISPFB, DISPLAY, BGCOLOR, CSR): the display state as a '
                    'renderer call, CSR\'s FIELD bit from the platform (dw2_gs_field)', 'Step 6')
        return 'a register outside the GS page: replace with the platform\'s value', 'Step 9.1'
    if cat == 'cache':
        if re.search(r'\bi?(FlushCache|SyncDCache|InvalidDCache)\s*\(\s*(int|void)?\s*\)', s.get('text') or ''):
            return 'nothing: a declaration, no call (the PC build calls none: nm -u, native plan 9.3)', 'done'
        return 'delete the call under the PC guard (FlushCache and its relatives are empty on the PC)', 'now (Step 9.3)'
    return 'not classified', '?'


def write_addresses(sites, notaddr, docs):
    by = collections.defaultdict(list)
    for s in sites:
        p, w = propose_address(s)
        r = dict(site=where(s), function=s['func'] or '-', regions=s['regions'], text=s['text'][:140],
                 change=p, when=w, how=s['note'] if s['note'].startswith('macro') else '')
        by[s['cat']].append(r)
    cols = ['site', 'function', 'regions', 'text', 'change', 'when']
    counts = {}

    def section(name, cats, title, intro):
        rows = [r for c in cats for r in by.get(c, [])]
        rows.sort(key=lambda r: (r['when'].startswith('done'), r['site']))
        open_rows = [r for r in rows if not r['when'].startswith('done')]
        counts[name] = (len(rows), len(open_rows), collections.Counter(r['when'] for r in rows))
        L = ['# ' + title, '', 'Generated by `tools/pc_port/memory_report.py` from `tools/pc_port/ps2_address_audit.py` '
             '(see [README.md](README.md)). One row per site.', '', intro, '',
             '%d sites, %d still to change. By when: %s.' % (len(rows), len(open_rows), ', '.join(
                 '%s %d' % (k, v) for k, v in sorted(counts[name][2].items()))), '']
        L += table(rows, cols + (['how'] if name == 'scratchpad' else []))
        (docs / (name + '.md')).write_text('\n'.join(L) + '\n', encoding='utf-8')
    section('scratchpad', ['spr-frame', 'spr-link', 'spr-other'], 'The scratchpad (0x70000000)',
            'The PC build keeps two things there: the frame parity word at 0x70003ffc (which of the two packet '
            'buffers is being built; read and written by the game and by the natives) and, until this lane\'s change, '
            'the stage clipper\'s draw-link list. "how" names the macro a site reads the word through.')
    section('mirrors', ['mirror', 'range'], 'Uncached mirrors, kernel segment, address-range tests',
            'A pointer ORed with 0x20000000 / 0x30000000 (uncached / uncached-accelerated), masked to its physical '
            'address for a DMA register, given the scratchpad bit 0x80000000, or tested for the 0x70000000 window. '
            'DMA tag words that only look like these (0x30000000 ref, 0x70000000 end, OR\'d with a count) are not '
            'sites: %d such numbers were seen and set aside.' % sum(v for k, v in notaddr.items() if 'mirror' in k or 'scratchpad' in k))
    section('registers', ['hw'], 'Hardware register pages (0x10000000 EE, 0x11000000 VU, 0x12000000 GS)',
            'A literal register address, or a macro that names one, used as an address. %d numbers in the register '
            'range that are not addresses (DMA cnt tags, GIF and VIF codes) were set aside.' % sum(v for k, v in notaddr.items() if 'register' in k))
    section('cache', ['cache'], 'Cache calls (FlushCache, SyncDCache, InvalidDCache)',
            'Empty functions on the PC (port/src/platform.c). Step 9.3 deletes the calls under the PC guard; nothing '
            'depends on it.')
    return counts


# ------------------------------------------------------------------ 64-bit

def classify64(s):
    t, f = s['text'], s['file']
    if f.startswith('port/'):
        if owner(f) == 'main':
            return 'port, main', 'a PS2 address kept as u32 in the port\'s hardware model: goes with Step 6', 'Step 6 (main)'
        return 'port', 'a game pointer kept as a 32-bit PS2 address (the u32 model): uintptr_t or a pointer type', 'Step 9'
    if re.search(r'\+=\s*\(\s*(?:u_?int|unsigned(?:\s+int)?|u32|U32|int)\s*\)', t) or \
            re.search(r'->(?:data|offset4|parts_offset|address)\s*=\s*\(', t):
        return ('file offset made a pointer', 'the 32-bit field keeps the file offset; the pointer is computed where '
                'it is read (`DW2_FILE_PTR(base, field)`, the plain field on the PS2)', 'now (64-bit)')
    if PACKET.search(t):
        return 'packet word', 'an address in a DMA/VIF/GIF word: the packet goes in Step 6, the native command holds the pointer', 'Step 6'
    if re.search(r'\(\s*(?:\w+\s*)\*\s*\)\s*\(.*\+\s*\(\s*(?:u_?int|unsigned(?:\s+int)?|int|u32|U32|s32)\s*\)', t) or \
            re.search(r'\(\s*(?:u_?int|unsigned(?:\s+int)?|int|u32|U32)\s*\)\s*[\w.\->&\[\]]+\s*\+', t) or \
            re.search(r'\+\s*\(\s*(?:u_?int|unsigned(?:\s+int)?|int|u32|U32|s32)\s*\)\s*[\w.\->&\[\]]+', t):
        return 'pointer arithmetic in an integer', '`(char *)base + n` (or uintptr_t) under the PC guard', 'now (64-bit)'
    if re.search(r'[=!]=\s*0\b|!=\s*0|\(int\)\w+\s*!=', t):
        return 'pointer tested as a number', 'test the pointer itself', 'now (64-bit)'
    if re.search(r'[<>]=?', t):
        return 'pointer compared as a number', 'compare as pointers or uintptr_t', 'now (64-bit)'
    return 'pointer kept in an integer', 'a pointer-sized field or variable (uintptr_t / a pointer type)', 'now (64-bit)'


def sdk_name(path, built):
    """A /tmp/pc_sdk_*/X.c copy of an SDK-assisted unit: its repository path."""
    if '/pc_sdk_' not in path:
        return path
    name = Path(path).name
    return next((b for b in built if b.endswith('/' + name)), path)


def write_64(casts, layout, docs):
    built = [s for s in (ROOT / 'artifacts/sdk_assisted').rglob('*.c')] if (ROOT / 'artifacts').exists() else []
    built = [str(b.relative_to(ROOT)) for b in built]
    code, data = [], collections.defaultdict(list)
    for s in casts['sites']:
        s = dict(s, file=sdk_name(s['file'], built))
        if s['file'].endswith('_data.c'):
            data[s['file']].append(s)
            continue
        kind, change, when = classify64(s)
        code.append(dict(site=where(s), function=func_of(s['file'], s['line']) or '-', kind=kind,
                         text=s['text'][:140], change=change, when=when, n=s.get('n', 1)))
    code.sort(key=lambda r: (r['when'], r['kind'], r['site']))
    c = collections.Counter(r['kind'] for r in code)
    w = collections.Counter(r['when'] for r in code)
    L = ['# 64-bit: pointer and integer conversions', '',
         'Generated by `tools/pc_port/memory_report.py` from `tools/pc_port/m64_audit.py casts`: every unit the PC '
         'link compiles in the five releases (each source once) and port/src, compiled for x86-64; a row is a line '
         'with a conversion that a 64-bit pointer truncates or widens (GCC: "cast from pointer to integer of '
         'different size", "cast to pointer from integer of different size", "loses precision", int-conversion). '
         'The data units are in [data64.md](data64.md).', '',
         '%d lines. By kind: %s. By when: %s.' % (len(code), ', '.join('%s %d' % kv for kv in c.most_common()),
                                                 ', '.join('%s %d' % kv for kv in sorted(w.items()))), '',
         'Units that did not compile for x86-64 (their sites may be missing):', '']
    for e in casts.get('errors', []):
        if not e['source'].endswith('_data.c'):
            L.append('- `%s`: %s' % (sdk_name(e['source'], built).replace(str(ROOT) + '/', ''),
                                     md_escape((e.get('error') or '').split('\n')[0].split(': error: ')[-1])[:160]))
    L.append('')
    L += table(code, ['site', 'function', 'kind', 'text', 'change', 'when'])
    (docs / 'pointers64.md').write_text('\n'.join(L) + '\n', encoding='utf-8')
    # data units
    drows = []
    for f, ss in sorted(data.items()):
        for s in ss:
            drows.append(dict(site=where(s), words=s.get('n', 1), text=s['text'][:120]))
    L = ['# 64-bit: pointer words in the data units', '',
         'Generated by `tools/pc_port/memory_report.py`. The data units (`src/**/_data.c`, drafted by '
         '`tools/data_units.py`) write a pointer word as `(u_int)symbol + offset` in a `u_int` array, which is exact '
         'on the PS2 and on a 32-bit PC; for x86-64 it is no constant at all (GCC: "initializer element is not '
         'constant"). Change, for every row: the table gets its type (a structure with pointer members, or an array '
         'of pointers), written by the drafting tool from the inventory\'s owners (BUILD_PLAN.md phase 1 step 3), '
         'so the words become real pointers; the PS2 bytes stay the same. When: now, independent of Step 6; '
         'tables that are DMA packets (GIF/VIF words) can wait for Step 6, which deletes them.', '',
         '%d lines in %d files, %d conversions (a line can hold several words).' % (
             len(drows), len(data), sum(r['words'] for r in drows)), '']
    L += table(drows, ['site', 'words', 'text'])
    (docs / 'data64.md').write_text('\n'.join(L) + '\n', encoding='utf-8')
    # layouts
    types = layout['types']
    moved = [t for t in types if t['moved']]
    views = [t for t in types if len(t['ee']) > 1]
    L = ['# 64-bit: structure layouts', '',
         'Generated by `tools/pc_port/memory_report.py` from `tools/pc_port/m64_audit.py layout` (region %s, %d units): '
         'every structure, union and class defined at file scope in a game unit, sized by the unit\'s own EE '
         'compiler and by GCC for x86-64. A type name can have several definitions (a unit\'s partial view of an '
         'object, with padding where it does not know the members): all sizes are listed.' % (layout['region'], layout['units']),
         '', '- %d type names; %d change size or alignment in 64-bit; %d have a pointer member.' % (
             len(types), len(moved), sum(t['star'] for t in types)),
         '- %d type names have more than one EE size (partial views). A view with padding sized for 4-byte pointers '
         'stops matching the object it looks at once the object\'s own pointers grow: every view of an object that '
         'holds pointers has to become one definition (or the object keeps 4-byte pointer fields) before -m64.' % len(views),
         '- Change, for every moved type: in memory only, nothing (it may grow) once every view of it is the same '
         'definition; read from a file, laid over a buffer, or saved to the memory card: 32-bit offset fields behind '
         'accessor macros (BUILD_PLAN.md 5.1) and a size assertion (the first ones are in init_vertex_anim, '
         'init_briefing_object, InitSelectCharaModels, init_event_motion).', '']
    rows = [dict(type=t['type'], ee='; '.join('%d/%d' % tuple(x) for x in t['ee'] if x),
                 x64='; '.join('%d/%d' % tuple(x) for x in t['pc64'] if x), pointer='yes' if t['star'] else '',
                 views=len(t['ee']), units=', '.join(t['units'][:4]) + (' +%d' % (len(t['units']) - 4) if len(t['units']) > 4 else ''))
            for t in moved]
    L += ['## Types that move in 64-bit (size/alignment, EE then x86-64)', '']
    L += table(rows, ['type', 'ee', 'x64', 'pointer', 'views', 'units'])
    L += ['', 'Units that did not compile for the probe: ' + ', '.join('`%s`' % e['unit'] for e in layout.get('errors', []))]
    (docs / 'layouts64.md').write_text('\n'.join(L) + '\n', encoding='utf-8')
    return len(code), c, w, len(drows), sum(r["words"] for r in drows), len(data), len(moved), len(views)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--audit', required=True)
    ap.add_argument('--m64', required=True)
    ap.add_argument('--docs', default=str(ROOT / 'docs/pc_port/native/memory'))
    a = ap.parse_args()
    docs = Path(a.docs)
    docs.mkdir(parents=True, exist_ok=True)
    au = json.loads((Path(a.audit) / 'sites.json').read_text())
    counts = write_addresses(au['sites'], au['not_address'], docs)
    for k, (n, o, w) in counts.items():
        print('%-10s %4d sites, %4d open; %s' % (k, n, o, dict(w)))
    casts = json.loads((Path(a.m64) / 'casts64.json').read_text())
    layout = json.loads((Path(a.m64) / 'layout64.json').read_text())
    n, c, w, dl, dw, df, moved, views = write_64(casts, layout, docs)
    print('pointers64 %d lines; %s; %s' % (n, dict(c), dict(w)))
    print('data64 %d lines, %d words, %d files; layouts: %d moved, %d with several views' % (dl, dw, df, moved, views))


if __name__ == '__main__':
    main()
