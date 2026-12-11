#!/usr/bin/env python3
"""Native plan Step 9 preparation: every use of a PS2 address in the PC build's sources (read-only).

    python3 tools/pc_port/ps2_address_audit.py --out DIR [--regions jp,us,eu,fr,de]

Scans the sources the PC link compiles in the given releases (pc_link.link_items: game units, the SDK libraries
built for the PC, the data units), the game headers (include/) and the port (port/), with comments removed, for

  spr-frame    the scratchpad word 0x70003ffc (which of the two frame packet buffers is being built), as a literal
               or through a macro that names it;
  spr-link     the stage clipper's draw-link list at 0x70000000..0x70002260 (037_stageclp: NowDtLink);
  spr-other    any other scratchpad address 0x70000000..0x70003fff used as an address;
  mirror       uncached mirrors: a pointer ORed with 0x20000000 / 0x30000000, or a pointer masked to its
               physical address, and kernel-segment addresses (0x80000000.., 0xa0000000..);
  hw           the hardware register pages: 0x10000000.. (timers, IPU, GIF, VIF, DMA, INTC, SIF),
               0x11000000.. (VU memory), 0x12000000.. (GS privileged registers), as literals or through a macro
               that names one;
  range        a pointer compared or masked as a number to decide which PS2 window it is in;
  cache        FlushCache / iFlushCache / SyncDCache / InvalidDCache (empty on the PC).

Each hit is one site: file, line, the enclosing function, the releases that compile the file, the text.
DMA tag words (0x10000000 cnt, 0x30000000 ref, 0x70000000 end, OR'd with a count) and other numbers that only look
like addresses are counted under `not-address` so the totals can be checked, never listed as work.
DIR/sites.json gets every site; the docs under docs/pc_port/native/memory/ are written from it by hand.
Needs the extracted inputs only for nothing: it reads sources (stdlib only, plus the project's link selection).
"""
import argparse, collections, json, os, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))

HEX = r'0[xX][0-9a-fA-F]+'


def strip(text):
    """Comments and string/char literals blanked, newlines kept (line numbers stay)."""
    def blank(m):
        s = m.group(0)
        if s.startswith('/'):
            return re.sub(r'[^\n]', ' ', s)
        return s[0] + re.sub(r'[^\n]', ' ', s[1:-1]) + s[-1]
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'', blank, text, flags=re.S)


FUNC_HEAD = re.compile(r'([A-Za-z_$][\w$:~]*)\s*\([^;{}]*\)\s*(?:const\s*)?(?:__attribute__\s*\(\(.*?\)\)\s*)?$', re.S)


def functions_by_offset(t):
    """[(start, end, name)] of the bodies at brace depth 0 that follow a `name(...)` head."""
    out, depth, start, name = [], 0, 0, None
    for m in re.finditer(r'[{}]', t):
        if m.group() == '{':
            if depth == 0:
                head = t[max(0, m.start() - 400):m.start()]
                head = head.split(';')[-1].split('}')[-1]
                f = FUNC_HEAD.search(head.rstrip())
                name = f.group(1) if f and f.group(1) not in ('if', 'for', 'while', 'switch', 'return', 'sizeof') else None
                start = m.start()
            depth += 1
        else:
            depth -= 1
            if depth == 0 and name:
                out.append((start, m.end(), name))
                name = None
            depth = max(depth, 0)
    return out


def line_starts(t):
    s = [0]
    for m in re.finditer('\n', t):
        s.append(m.end())
    return s


def hexval(s):
    return int(s, 16)


def region_of(v):
    if 0x70000000 <= v < 0x70004000:
        return 'scratchpad'
    if 0x10000000 <= v < 0x10010000:
        return 'ee-registers'
    if 0x11000000 <= v < 0x11010000:
        return 'vu-memory'
    if 0x12000000 <= v < 0x12002000:
        return 'gs-registers'
    return None


DEFINE = re.compile(r'^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)(\([^)]*\))?[ \t]+(.*(?:\\\n.*)*)', re.M)
POINTER_CAST = re.compile(r'\(\s*(?:volatile\s+|const\s+|unsigned\s+|signed\s+|struct\s+)*[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)?\s*\*+\s*\)\s*\(?\s*$')
TAG_OR = re.compile(r'(?:' + HEX + r')\s*\|\s*\(?|\|\s*(?:' + HEX + r')')


def address_macros(paths):
    """{(name, defining file): (kind, value, where)} for every #define whose body uses a scratchpad or register
    address as an address (a pointer cast in front of it), or another such macro (of the same file or a header)."""
    found = {}
    texts = {}
    for p in paths:
        try:
            texts[p] = strip(p.read_text(encoding='latin1'))
        except OSError:
            continue
    for _ in range(3):                       # macros built on macros
        for p, t in texts.items():
            for m in DEFINE.finditer(t):
                name, body = m.group(1), m.group(3)
                rel = str(p.relative_to(ROOT))
                if (name, rel) in found:
                    continue
                for h in re.finditer(HEX, body):
                    v = hexval(h.group())
                    kind = region_of(v)
                    if v == 0x70003ffc:
                        kind = 'spr-frame'
                    if kind and (POINTER_CAST.search(body[:h.start()]) or re.search(r'\(\s*' + re.escape(h.group()) + r'\s*\+', body)):
                        found[(name, rel)] = (kind, v, '%s:%d' % (rel, t.count('\n', 0, m.start()) + 1))
                        break
                else:
                    for n in re.findall(r'[A-Za-z_]\w*', body):
                        src = next((k for k in found if k[0] == n and n != name and
                                    (k[1] == rel or k[1].startswith(('include/', 'port/include/')))), None)
                        if src:
                            found[(name, rel)] = (found[src][0], found[src][1], '%s:%d' % (rel, t.count('\n', 0, m.start()) + 1))
                            break
    return found


CACHE = re.compile(r'\b(i?FlushCache|i?SyncDCache|i?InvalidDCache)\s*\(')
MIRROR = re.compile(r'\|\s*(0x[23]0000000|0x[ab]0000000|0x80000000)u?\b|\b(0x[23]0000000|0x[ab]0000000)u?\s*\|'
                    r'|&\s*(0x0fffffff|0x1fffffff|0x01ffffff|0x00ffffff)u?\b')
# the other operand is a pointer turned into a number: `(u_int)p | 0x20000000`, `((u_int)&x & 0x0fffffff)`, ...
_NUM = r'\(\s*(?:u_?int|unsigned(?:\s+int)?|int|U32|u32|uint32_t|uintptr_t)\s*\)'
MIRROR_PTR = re.compile(_NUM + r'\s*\(?\s*&?\s*[\w.\->\[\]]+\s*\)?\s*\)?\s*[|&]\s*0x[0-9a-f]{8}'
                        r'|0x[23ab]0000000u?\s*\|\s*' + _NUM + r'\s*&'
                        r'|&\s*0x0fffffffu?\s*\)\s*\|\s*0x80000000', re.I)
PTRISH = re.compile(r'\(\s*(?:u_?int|unsigned(?:\s+int)?|int|u32|U32|s32|uint|unsigned\s+long|u_long|long)\s*\)\s*&?\s*[A-Za-z_(]'
                    r'|\(\s*int\s*\)\s*&|\(\s*u_int\s*\)\s*&|\(\s*unsigned\s+int\s*\)\s*&')
RANGE = re.compile(r'&\s*0x70000000\s*\)\s*==\s*0x70000000|>=?\s*0x700000[0-9a-f]{2}\b|<=?\s*0x7000[0-9a-f]{4}\b'
                   r'|\(\s*(?:u_?int|unsigned(?:\s+int)?|int)\s*\)\s*\w+\s*[<>]=?\s*0x[0-9a-f]{7,8}\b'
                   r'|\bid\s*>=\s*0x70000000u?', re.I)


def platform_lines(t):
    """Per line (1-based list index): 'pc' inside a branch only the PC build compiles, 'ps2' inside one only the
    PS2 build compiles, None elsewhere (from #if / #ifdef conditions on DW2_PLATFORM)."""
    def sense(cond):
        if 'DW2_PLATFORM' not in cond:
            return None
        c = re.sub(r'\s+', '', cond)
        if re.search(r'^!\(.*DW2_PLATFORM|!defined\(?DW2_PLATFORM|DW2_PLATFORM!=(1|DW2_PLATFORM_PC)|DW2_PLATFORM==0', c):
            return 'ps2'
        if re.search(r'DW2_PLATFORM==(1|DW2_PLATFORM_PC)|^defined\(?DW2_PLATFORM\)?$', c):
            return 'pc'
        return None
    state, stack = [None], []
    for line in t.split('\n'):
        d = re.match(r'\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)', line)
        if d:
            kind, rest = d.groups()
            if kind in ('if', 'ifdef', 'ifndef'):
                s = sense(('defined ' + rest) if kind == 'ifdef' else ('!defined ' + rest) if kind == 'ifndef' else rest)
                stack.append(s)
            elif kind in ('else', 'elif') and stack:
                s = stack[-1]
                stack[-1] = {'pc': 'ps2', 'ps2': 'pc'}.get(s) if kind == 'else' else None
            elif kind == 'endif' and stack:
                stack.pop()
            state.append(None)
            continue
        cur = next((s for s in reversed(stack) if s), None)
        state.append(cur)
    return state


PREPRO = re.compile(r'^[ \t]*#.*(?:\\\n.*)*', re.M)


def blank_prepro(t):
    """Preprocessor lines and the second and later branches of each #if chain blanked (so that braces balance
    for finding function heads), newlines kept."""
    out, stack = [], []                       # stack: True while inside a later branch of that level
    for line in t.split('\n'):
        d = re.match(r'\s*#\s*(\w+)', line)
        if d and d.group(1) in ('if', 'ifdef', 'ifndef'):
            stack.append(False)
        elif d and d.group(1) in ('else', 'elif') and stack:
            stack[-1] = True
        elif d and d.group(1) == 'endif' and stack:
            stack.pop()
        out.append(' ' * len(line) if any(stack) else line)
    return PREPRO.sub(lambda m: re.sub(r'[^\n]', ' ', m.group(0)), '\n'.join(out))


def scan_file(p, macros, regions, sites, notaddr):
    raw = p.read_text(encoding='latin1')
    t = strip(raw)
    starts = line_starts(t)
    funcs = functions_by_offset(blank_prepro(t))
    plat = platform_lines(t)
    rel = str(p.relative_to(ROOT)) if p.is_relative_to(ROOT) else str(p)
    raw_lines = raw.split('\n')

    def where(off):
        import bisect
        ln = bisect.bisect_right(starts, off)
        fn = next((n for a, b, n in funcs if a <= off < b), None)
        return ln, fn

    def add(cat, off, note, value=None):
        ln, fn = where(off)
        key = (rel, ln, cat)
        if key in seen:
            return
        seen.add(key)
        text = raw_lines[ln - 1].strip() if ln - 1 < len(raw_lines) else ''
        if len(text) > 240:                       # one-line sources: keep the part around the hit
            col = off - starts[ln - 1]
            text = '...' + text[max(0, col - 110):col + 110] + '...'
        sites.append(dict(cat=cat, file=rel, line=ln, func=fn, regions=regions, note=note, text=text,
                          build={'pc': 'pc-branch', 'ps2': 'ps2-branch'}.get(plat[ln] if ln < len(plat) else None, 'both'),
                          value=('0x%08x' % value) if value is not None else None))
    seen = set()
    # literal addresses
    for h in re.finditer(r'(?<![\w.])' + HEX + r'[uUlL]*', t):
        v = hexval(re.match(HEX, h.group()).group())
        kind = region_of(v)
        if v == 0x70003ffc:
            kind = 'spr-frame'
        if not kind and v not in (0x20000000, 0x30000000):
            continue
        before = t[max(0, h.start() - 160):h.start()]
        after = t[h.end():h.end() + 40]
        line_before = before.split('\n')[-1]
        if kind == 'spr-frame':
            add('spr-frame', h.start(), 'literal', v)
            continue
        if kind == 'scratchpad':
            if POINTER_CAST.search(before) or re.search(r'\bNowDtLink\b', line_before + after) or RANGE.search(line_before + h.group() + after):
                cat = 'spr-link' if (re.search(r'NowDtLink|StageLink|stglink', line_before + after, re.I) or
                                     '037_stageclp' in rel) else 'spr-other'
                if RANGE.search(line_before + h.group() + after) and 'NowDtLink' not in line_before + after:
                    cat = 'range'
                add(cat, h.start(), 'literal', v)
            else:
                notaddr['scratchpad-valued number (DMA end tag, sound word, flags)'] += 1
            continue
        if kind in ('ee-registers', 'vu-memory', 'gs-registers'):
            if POINTER_CAST.search(before) or re.search(r'\(\s*$', before) and re.match(r'\s*\+', after) \
                    or re.search(r'(?:DW2_REG(?:32|64)|REG|map_fixed|page|reg)\s*\(\s*$', before, re.I):
                add('hw', h.start(), kind, v)
            else:
                notaddr['register-valued number (DMA cnt tag, GIF/VIF code, flags)'] += 1
            continue
    # mirrors and kernel segment: only where the other operand is a pointer turned into a number
    for m in MIRROR.finditer(t):
        ln, _ = where(m.start())
        line = t[starts[ln - 1]:starts[ln] if ln < len(starts) else len(t)]
        if MIRROR_PTR.search(line):
            add('mirror', m.start(), m.group(0).strip(), None)
        else:
            notaddr['mirror-valued number (tag, flag bit)'] += 1
    for m in RANGE.finditer(t):
        ln, _ = where(m.start())
        add('range', m.start(), m.group(0).strip(), None)
    for m in CACHE.finditer(t):
        line_text = t[starts[where(m.start())[0] - 1]:m.start()]
        if re.match(r'^\s*#\s*define', line_text) or re.search(r'\b(?:void|int)\s+$', line_text):
            continue                    # a declaration or definition, not a call
        add('cache', m.start(), m.group(1), None)
    # macros that name an address
    # a macro defined in a source file names an address in that file only; one from a header wherever it is used
    macros = {k[0]: v for k, v in macros.items() if k[1] == rel or k[1].startswith(('include/', 'port/include/'))}
    if macros:
        names = re.compile(r'\b(' + '|'.join(sorted(map(re.escape, macros), key=len, reverse=True)) + r')\b')
        for m in names.finditer(t):
            line_text = t[starts[where(m.start())[0] - 1]:m.start()]
            if re.match(r'^\s*#\s*(define|undef|ifn?def|if)', line_text):
                continue
            kind, v, at = macros[m.group(1)]
            cat = {'spr-frame': 'spr-frame', 'scratchpad': 'spr-other'}.get(kind, 'hw')
            add(cat, m.start(), 'macro %s (%s)' % (m.group(1), at), v)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', required=True)
    ap.add_argument('--regions', default='jp,us,eu,fr,de')
    a = ap.parse_args()
    import pc_link
    by_file = collections.OrderedDict()
    for r in a.regions.split(','):
        for it in pc_link.link_items(r):
            p = Path(os.path.abspath(it['unit']['source']))   # (not resolve(): the SDK-assisted sources are links)
            by_file.setdefault(p, []).append(r)
    files = list(by_file.items())
    # the headers the built sources include (by name, transitively)
    inc = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.M)
    headers = {p.name: p for d in ('include', 'port/include') for p in (ROOT / d).rglob('*.h')}
    used, todo = set(), [p for p, _ in files]
    while todo:
        p = todo.pop()
        try:
            names = inc.findall(p.read_text(encoding='latin1'))
        except OSError:
            continue
        for n in names:
            h = headers.get(Path(n).name)
            if h and h not in used:
                used.add(h)
                todo.append(h)
    for d in ('include', 'port/include', 'port/src', 'port/host_linux', 'port/host_windows'):
        for p in sorted((ROOT / d).rglob('*')):
            if p.suffix in ('.c', '.h', '.cpp', '.inc') and Path(os.path.abspath(p)) not in by_file:
                files.append((Path(os.path.abspath(p)), ['port'] if d.startswith('port') else
                              ['header'] if p in used else ['header-unused']))
    macros = address_macros([p for p, _ in files])
    sites, notaddr = [], collections.Counter()
    for p, regs in files:
        scan_file(p, macros, ','.join(regs) if len(regs) < 5 else 'all', sites, notaddr)
    # an SDK library function the port defines again is not the one the PC program runs (pc_link stage 3)
    port_defs = set()
    for p in sorted((ROOT / 'port/src').rglob('*.c')):
        port_defs |= {n for _, _, n in functions_by_offset(blank_prepro(strip(p.read_text(encoding='latin1'))))}
    for s in sites:
        if s['file'].startswith('src/library/') and s['func'] in port_defs:
            s['build'] = 'replaced-by-port'
    print('sites by build:', dict(collections.Counter(s['build'] for s in sites)))
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    (out / 'sites.json').write_text(json.dumps(dict(macros={'%s@%s' % k: list(v) for k, v in macros.items()},
                                                    not_address=dict(notaddr), sites=sites), indent=1) + '\n')
    c = collections.Counter(s['cat'] for s in sites)
    print('files:', len(files), ' macros naming an address:', len(macros))
    print('sites:', dict(c))
    for cat in sorted(c):
        fs = {(s['file'], s['func']) for s in sites if s['cat'] == cat}
        print('  %-10s %5d sites, %4d functions, %4d files' % (cat, c[cat], len(fs), len({f for f, _ in fs})))
    print('not addresses:', dict(notaddr))


if __name__ == '__main__':
    main()
