#!/usr/bin/env python3
"""Native plan Step 9, 64-bit: the data units' pointer words as typed definitions (lane native-m64-data).

The data units (`src/**/_data.c`, drafted by tools/data_units.py and merged over the five releases by
tools/data_regions.py) write a pointer word as `(u_int)symbol` in a `u_int` array. That is exact on the PS2 and on a
32-bit PC, and no constant at all on x86-64. This tool gives every such table a type under the PC guard:

    #if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    <the table typed: an array of pointers, an array of rows (a structure per row), or GCC 2.9 vtable entries>
    #else
    <the PS2 text, byte for byte>
    #endif

so the words are real pointers on x86-64 and the 32-bit PC build's bytes stay what they are (a pointer is 4 bytes
there: a row {void *, u_int} is the same two words). The row of a table is found from the words themselves, in
every release the text builds: the shortest repeat in which each column holds only pointers (and zeros) or only
numbers. Vtables (`_vt$...`) take cxx_virtual.py's `struct __dw2_vte {short delta, index; void *fn;}`.

    python3 tools/pc_port/data64.py plan [FILES...]      the tables, their rows and their readers (read-only)
    python3 tools/pc_port/data64.py apply [FILES...]     write the PC branches (skips tables already typed)

FILES default to every data unit of src/game_c and src/game_cpp. A reader of a table that views it by word
(`*(u_int *)(table + n)`, `tbl[k*4+2]`) needs the typed view too: `plan` lists every reference outside the data
units so that each can be checked; `apply` does not touch readers.
"""
import argparse, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PC_IF = '#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1'
DEF = re.compile(r'^(?P<pre>(?:static\s+)?(?:const\s+)?)u_int\s+(?P<name>\w+)\s*\[(?P<n>[^\]]*)\]'
                 r'(?P<asm>\s*__asm__\("[^"]*"\))?(?P<post>\s*=\s*\{\s*)$')
DEF1 = re.compile(r'^(?P<pre>(?:static\s+)?(?:const\s+)?)u_int\s+(?P<name>\w+)\s*\[(?P<n>[^\]]*)\]'
                  r'(?P<asm>\s*__asm__\("[^"]*"\))?\s*=\s*\{(?P<body>.*)\};(?P<tail>.*)$')
DECL = re.compile(r'^(?P<pre>(?:static\s+|extern\s+)?(?:const\s+)?)u_int\s+(?P<name>\w+)\s*\[(?P<n>[^\]]*)\]'
                  r'(?P<asm>\s*__asm__\("[^"]*"\))?\s*;')
REGIONS = ('jp', 'us', 'eu', 'fr', 'de')
VTE = 'struct __dw2_vte { short delta, index; void *fn; };'


def units(files):
    if files:
        return [Path(f) if Path(f).is_absolute() else ROOT / f for f in files]
    return sorted(p for d in ('src/game_c', 'src/game_cpp') for p in (ROOT / d).rglob('_data.c'))


def cond_value(expr, region, pc):
    e = re.sub(r'/\*.*?\*/', '', expr)
    e = re.sub(r'defined\s*\(\s*DW2_PLATFORM\s*\)', '1' if pc else '0', e)
    e = e.replace('DW2_PLATFORM', '1' if pc else '0')
    for k, n in (('DW2_REGION_JP', 0), ('DW2_REGION_US', 1), ('DW2_REGION_EU', 2), ('DW2_REGION_FR', 3),
                 ('DW2_REGION_DE', 4)):
        e = e.replace(k, str(n))
    e = e.replace('DW2_REGION', str(region)).replace('DW2_PAL', '1' if region >= 2 else '0')
    e = e.replace('&&', ' and ').replace('||', ' or ')
    e = re.sub(r'!(?!=)', ' not ', e)
    if re.search(r'[A-Za-z_]\w*', re.sub(r'\b(?:and|or|not)\b', '', e)):
        raise ValueError('condition: ' + expr)
    return bool(eval(e))


def active_lines(lines, region, pc):
    """For each line, whether the preprocessor keeps it (region, platform); directive lines are False."""
    out, stack = [], []          # stack of [this branch on, some branch taken, parent on]
    on = True
    for ln in lines:
        s = ln.strip()
        m = re.match(r'#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)', s)
        if not m:
            out.append(on)
            continue
        out.append(False)
        d, rest = m.groups()
        if d in ('ifdef', 'ifndef'):
            v = (d == 'ifndef')      # only include guards; no data unit uses them for content
            stack.append([v, v, on]); on = on and v
        elif d == 'if':
            v = cond_value(rest, region, pc)
            stack.append([v, v, on]); on = on and v
        elif d == 'elif':
            top = stack[-1]
            v = (not top[1]) and cond_value(rest, region, pc)
            top[0] = v; top[1] = top[1] or v; on = top[2] and v
        elif d == 'else':
            top = stack[-1]
            v = not top[1]
            top[0] = v; top[1] = True; on = top[2] and v
        else:
            top = stack.pop()
            on = top[2]
    return out


def split_words(text):
    """Top-level comma-separated items of an initializer fragment (strings and parentheses respected)."""
    items, cur, depth, i = [], [], 0, 0
    while i < len(text):
        c = text[i]
        if c == '"':
            j = i + 1
            while text[j] != '"':
                j += 2 if text[j] == '\\' else 1
            cur.append(text[i:j + 1]); i = j + 1; continue
        if c == '/' and text[i:i + 2] == '/*':
            j = text.index('*/', i) + 2
            i = j; continue
        if c in '([':
            depth += 1
        elif c in ')]':
            depth -= 1
        if c == ',' and depth == 0:
            items.append(''.join(cur).strip()); cur = []
        else:
            cur.append(c)
        i += 1
    last = ''.join(cur).strip()
    if last:
        items.append(last)
    return [x for x in items if x]


def word_kind(w):
    w = re.sub(r'^\[\s*\d+\s*\]\s*=\s*', '', w)
    if w.startswith('(u_int)'):
        return 'str' if w[7:].lstrip().startswith('"') else 'ptr'
    try:
        v = int(w, 0)
    except ValueError:
        return 'expr'
    return 'zero' if v == 0 else 'num'


class Table:
    def __init__(self, path, lines, i, m, oneline=None):
        self.path, self.start, self.name, self.m, self.oneline = path, i, m.group('name'), m, oneline
        j = i
        while oneline is None and lines[j].strip() != '};':
            j += 1
        self.end = j             # the first closing brace in the text
        self.last = j            # the last line a release reads as this table's (its body can run through
        self.words = {}          # other releases' branches to a later brace); region -> word kinds by position
        self.raw = {}

    def collect(self, lines, act, region):
        if not act[self.start]:
            return
        pos, kinds, raw = 0, {}, {}
        body = []
        if self.oneline is not None:
            body = [self.oneline]
        else:
            k = self.start + 1
            while not (act[k] and lines[k].strip() == '};'):
                if act[k]:
                    body.append(lines[k])
                k += 1
            self.last = max(self.last, k)
        for ln in body:
            for w in split_words(ln):
                d = re.match(r'^\[\s*(\d+)\s*\]\s*=\s*', w)
                if d:
                    pos = int(d.group(1))
                kinds[pos] = word_kind(w)
                raw[pos] = w
                pos += 1
        n = self.m.group('n').strip()
        size = int(n, 0) if n else (max(kinds) + 1 if kinds else 0)
        self.words[region] = [kinds.get(p, 'zero') for p in range(size)]
        self.raw[region] = raw

    def has_pointer(self):
        return any(k in ('ptr', 'str') for ws in self.words.values() for k in ws)

    def row(self):
        """(stride, column kinds) common to every release, or (None, reason)."""
        if self.name in ROWS:
            return ROWS[self.name]
        if self.name.startswith('sym__vt_'):
            return 2, ['vte']
        sizes = {len(w) for w in self.words.values()}
        top = min(sizes)
        for s in range(1, top + 1):
            if any(n % s for n in sizes):
                continue
            cols, ok = [set() for _ in range(s)], True
            for ws in self.words.values():
                for p, k in enumerate(ws):
                    cols[p % s].add(k)
            res = []
            for c in cols:
                if c & {'ptr', 'str'}:
                    if c - {'ptr', 'str', 'zero'}:
                        ok = False; break
                    res.append('void *' if 'ptr' in c else 'char *')
                else:
                    if 'expr' in c:
                        ok = False; break
                    res.append('u_int')
            if ok:
                return s, res
        return None, 'no column split (a column mixes pointers and numbers)'


def scan(path, every=False):
    """(lines, tables): the definitions that hold a pointer word in some release (all of them with every=True),
    one Table per definition text (a table written once per release group is several)."""
    text = path.read_bytes().decode('latin1')
    lines = text.splitlines(keepends=True)
    tables = []
    for i, ln in enumerate(lines):
        m = DEF.match(ln.rstrip('\r\n'))
        if m:
            tables.append(Table(path, lines, i, m))
            continue
        m = DEF1.match(ln.rstrip('\r\n'))
        if m:
            tables.append(Table(path, lines, i, m, oneline=m.group('body')))
    for r, reg in enumerate(REGIONS):
        act = active_lines(lines, r, True)
        for t in tables:
            t.collect(lines, act, reg)
    named = {t.name for t in tables if t.has_pointer()}
    return lines, [t for t in tables if every or t.has_pointer()], named


def merged(tables, name):
    """One Table-like view of every definition text of `name` (each release's words from the text it builds)."""
    ts = [t for t in tables if t.name == name]
    v = Table.__new__(Table)
    v.name, v.words = name, {}
    for t in ts:
        v.words.update(t.words)
    return v


def groups(lines):
    """For each preprocessor directive line: (index of its group's #if, index of its #endif)."""
    out, stack = {}, []
    for k, ln in enumerate(lines):
        m = re.match(r'\s*#\s*(if|ifdef|ifndef|elif|else|endif)\b', ln)
        if not m:
            continue
        d = m.group(1)
        if d.startswith('if'):
            stack.append([k])
        else:
            stack[-1].append(k)
        if d == 'endif':
            g = stack.pop()
            for x in g:
                out[x] = (g[0], g[-1])
    return out


def balanced(lines, grp, s, e):
    while True:
        s0, e0 = s, e
        for k in range(s, e + 1):
            if k in grp:
                s, e = min(s, grp[k][0]), max(e, grp[k][1])
        if (s, e) == (s0, e0):
            return s, e


def split_header(m):
    pre = m.group('pre')
    return ('static ' if 'static' in pre else ''), ('const' in pre), m.group('name'), m.group('n').strip(), \
        m.group('asm') or ''


def typed_decl(m, stride, cols):
    """The declarator of a typed table (without ' = {' or ';')."""
    st, const, name, n, asm = split_header(m)
    if cols == ['vte']:
        size = '%d' % (int(n, 0) // 2) if n else ''
        return '%s%sstruct __dw2_vte %s[%s]%s' % (st, 'const ' if const else '', name, size, asm)
    if stride == 1:
        return '%s%s%s%s[%s]%s' % (st, cols[0], 'const ' if const else '', name, n, asm)
    if n:
        v = int(n, 0)
        if v % stride:
            raise ValueError('%s: %d words, row of %d' % (name, v, stride))
        n = '%d' % (v // stride)
    return '%s%sstruct dw2_row_%s %s[%s]%s' % (st, 'const ' if const else '', name, name, n, asm)


def typed_body(body_lines, name, stride, cols, rows):
    if cols == ['vte']:
        words = []
        for ln in body_lines:
            if ln.lstrip().startswith('#'):
                raise ValueError('a directive inside a vtable')
            words += split_words(ln)
        if len(words) % 2:
            raise ValueError('odd vtable')
        rows = []
        for k in range(0, len(words), 2):
            w = int(words[k], 0)
            fn = words[k + 1]
            fn = fn[7:].strip() if fn.startswith('(u_int)') else fn
            if fn in ('0', '0x00000000'):
                fn = '0'
            d, x = w & 0xffff, w >> 16
            d, x = d - 0x10000 if d >= 0x8000 else d, x - 0x10000 if x >= 0x8000 else x
            rows.append('{ %d, %d, %s }' % (d, x, fn))
        return ''.join('    ' + ', '.join(rows[k:k + 2]) + (',' if k + 2 < len(rows) else '') + '\n'
                       for k in range(0, len(rows), 2))
    out = []
    for ln in body_lines:
        h = DEF.match(ln.rstrip('\r\n'))
        if h:            # a header for another release group (this table's or another), sharing the closing brace
            n = h.group('name')
            if n not in rows or n in NUMBERS:
                raise ValueError('a header of %s inside %s' % (n, name))
            stride, cols = rows[n]
            out.append(typed_decl(h, stride, cols) + ' = {' + ln[len(ln.rstrip('\r\n')):])
            continue
        if not ln.lstrip().startswith('#') and re.search(r'\[\s*\d+\s*\]\s*=', ln) and len(cols) > 1:
            raise ValueError('a designator in a table of rows')
        out.append(re.sub(r'\(u_int\)\s*', '', ln) if not ln.lstrip().startswith('#') else ln)
    return ''.join(out)


MARK = '/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */'


def apply_file(path):
    lines, tables, named = scan(path, every=True)
    named = set(named)
    if not named or any(MARK in ln for ln in lines):
        return None
    nl = '\r\n' if lines[0].endswith('\r\n') else '\n'
    rows = {n: merged(tables, n).row() for n in sorted(named)}
    for n, (s, cols) in rows.items():
        if s is None and n not in NUMBERS:
            raise ValueError('%s: %s' % (n, cols))
    grp = groups(lines)
    defs = [t for t in tables if t.name in named]
    spans = []
    for t in defs:
        s = t.start - 1 if t.start > 0 and lines[t.start - 1].lstrip().startswith('/* .') else t.start
        spans.append(balanced(lines, grp, s, max(t.end, t.last)))
    spans.sort()
    merged_spans = []
    for s, e in spans:
        if merged_spans and s <= merged_spans[-1][1]:
            merged_spans[-1][1] = max(merged_spans[-1][1], e)
        else:
            merged_spans.append([s, e])
    byline = {t.start: t for t in defs}
    out = []
    k = 0
    prelude_at = max(i for i, ln in enumerate(lines[:40]) if re.match(r'typedef|#include', ln)) + 1
    structs = []
    if any(cols == ['vte'] for s, cols in rows.values()):
        structs.append('struct __dw2_vte { short delta, index; void *fn; };   /* cxx_virtual.py\'s vtable entry */')
    for n, (s, cols) in rows.items():
        if n not in NUMBERS and s and s > 1 and cols != ['vte']:
            structs.append('struct dw2_row_%s { %s };' % (n, ' '.join(
                '%s%s;' % (c if c.endswith('*') else c + ' ', 'w%d' % i) for i, c in enumerate(cols))))
    starts = {s: e for s, e in merged_spans}
    while k < len(lines):
        if k == prelude_at:
            out.append(PC_IF + nl + MARK + nl + ''.join(x + nl for x in structs) + '#endif' + nl)
        ln = lines[k]
        if k in starts:
            e = starts[k]
            span = lines[k:e + 1]
            num64 = all(byline[j].name in NUMBERS for j in range(k, e + 1) if j in byline)
            pc = []
            j = k
            cur = None           # the typed table whose words the lines are (the last header seen)
            while j <= e:
                t = byline.get(j)
                if t is not None and t.oneline is not None:
                    s, cols = rows[t.name]
                    tail = DEF1.match(lines[j].rstrip('\r\n')).group('tail')
                    pc.append(typed_decl(t.m, s, cols) + ' = {' + re.sub(r'\(u_int\)\s*', '', t.oneline) + '};' +
                              tail + nl)
                    j += 1
                    continue
                if t is not None and (t.name in NUMBERS or rows[t.name][1] == ['vte']):
                    if t.last != t.end:
                        raise ValueError('%s: its words run through other branches' % t.name)
                    if t.name in NUMBERS:
                        pc.append(lines[j])
                        pc.append('    0   /* 64-bit: a sector number; the first value is never read */' + nl)
                    else:
                        s, cols = rows[t.name]
                        pc.append(typed_decl(t.m, s, cols) + ' = {' + nl)
                        pc.append(typed_body(lines[j + 1:t.end], t.name, s, cols, rows))
                    pc.append(lines[t.end])
                    j = t.end + 1
                    cur = None
                    continue
                if t is not None:
                    cur = t.name
                    pc.append(typed_body([lines[j]], t.name, *rows[t.name], rows))
                    j += 1
                    continue
                h = DEF.match(lines[j].rstrip('\r\n'))
                if h:            # an untyped table: its words are numbers
                    cur = None
                    pc.append(lines[j])
                elif cur is not None:
                    pc.append(typed_body([lines[j]], cur, *rows[cur], rows))
                else:
                    if '(u_int)' in lines[j] and not lines[j].lstrip().startswith('#'):
                        # a word of a table whose header is in another branch (each release's words follow its
                        # own branches): the table it belongs to is typed, so it is a pointer there
                        pc.append(re.sub(r'\(u_int\)\s*', '', lines[j]))
                    else:
                        pc.append(lines[j])
                j += 1
            cond = PC_IF + (' && __SIZEOF_POINTER__ == 8' if num64 else '')
            out.append(cond + nl + ''.join(pc) + '#else' + nl + ''.join(span) + '#endif' + nl)
            k = e + 1
            continue
        d = DECL.match(ln.rstrip('\r\n'))
        if d and d.group('name') in named:
            n = d.group('name')
            if n in NUMBERS:
                out.append(ln)
            else:
                s, cols = rows[n]
                pre = d.group('pre')
                ext = 'extern ' if 'extern' in pre else ''
                fake = DEF.match('%su_int %s[%s]%s = {' % (pre.replace('extern', '').lstrip(), n, d.group('n'),
                                                         d.group('asm') or ''))
                out.append(PC_IF + nl + ext + typed_decl(fake, s, cols) + ';' + nl + '#else' + nl + ln + '#endif' + nl)
            k += 1
            continue
        out.append(ln)
        k += 1
    path.write_bytes(''.join(out).encode('latin1'))
    return rows


def apply(a):
    for p in units(a.files):
        try:
            rows = apply_file(p)
        except ValueError as e:
            print('%s: not typed: %s' % (p.relative_to(ROOT), e))
            continue
        if rows:
            print('%s: %s' % (p.relative_to(ROOT), ', '.join(
                '%s %s' % (n, 'number (64-bit 0)' if n in NUMBERS else 'vtable' if c == ['vte'] else
                           ('%s[]' % c[0].strip()) if s == 1 else '{%s}' % ', '.join(c))
                for n, (s, c) in rows.items())))


# Rows the words alone do not show (a column whose every word is zero looks like a pointer column at stride 1), and
# words that hold a number whose first value the PS2 compiler wrote as a pointer: from the readers.
ROWS = {
    # 057_movie: {MovieId id (the name, then InitSnd's sector number); U size} (InitSnd.c `Movie`, msPlayMovie.c)
    'sMovieInfo': (2, ['char *', 'u_int']),
}
NUMBERS = {
    # 045_msnd: sector numbers (InitSnd sets them from sceCdSearchFile before any read); the PS2's first value is
    # the name's address, which nothing reads. 64-bit: 0; the 32-bit PC build keeps the PS2 text.
    'g_seLocation', 'g_bgmLocation',
}


def readers(names):
    """Every reference to each name outside the data units (src/game_c, src/game_cpp, src/legacy, include)."""
    pat = re.compile(r'\b(%s)\b' % '|'.join(sorted(map(re.escape, names), key=len, reverse=True))) if names else None
    out = {n: [] for n in names}
    if not pat:
        return out
    files = [p for d in ('src/game_c', 'src/game_cpp', 'src/legacy', 'include')
             for p in (ROOT / d).rglob('*') if p.suffix in ('.c', '.cpp', '.h', '.hpp') and p.name != '_data.c']
    for p in files:
        try:
            t = p.read_text(encoding='latin1')
        except OSError:
            continue
        if not pat.search(t):
            continue
        for k, ln in enumerate(t.split('\n'), 1):
            for m in set(pat.findall(ln)):
                out[m].append('%s:%d: %s' % (p.relative_to(ROOT), k, ln.strip()[:200]))
    return out


def plan(a):
    allt = []
    for p in units(a.files):
        _, tables, named = scan(p, every=True)
        allt += [(p, t, merged(tables, t.name)) for t in tables if t.name in named]
    rd = readers({t.name for _, t, _ in allt if not t.name.startswith('sym__vt_')}) if not a.no_readers else {}
    seen = set()
    for p, t, v in allt:
        if (p, t.name) in seen:
            continue
        seen.add((p, t.name))
        s, cols = v.row()
        sizes = sorted({len(w) for w in v.words.values()})
        kind = 'number' if t.name in NUMBERS else 'vtable' if cols == ['vte'] else ('pointers' if s == 1 else 'rows')
        print('%s:%d %s words %s %s stride %s %s' % (p.relative_to(ROOT), t.start + 1, t.name, sizes, kind, s, cols))
        for r in rd.get(t.name, []):
            print('    ' + r)


def check(a):
    """Compile every data unit for the PC in every release, 32-bit and x86-64: errors, and conversions between
    pointers and integers (the 64-bit compile check; m64_audit.py casts compiles each unit in one release only)."""
    import subprocess
    keep = re.compile(r'error|int-conversion|pointer-to-int-cast|int-to-pointer-cast|not computable|not constant'
                      r'|different size|makes (?:integer|pointer)')
    bad = 0
    for p in units(a.files):
        for r, reg in enumerate(REGIONS):
            for m in ('-m32', '-m64'):
                cmd = ['gcc', m, '-fsyntax-only', '-I', str(ROOT / 'include'), '-DDW2_PLATFORM=1',
                       '-DDW2_REGION=%d' % r, '-Dstatic=', '-Wint-conversion', '-Wpointer-to-int-cast', str(p)]
                res = subprocess.run(cmd, capture_output=True, text=True, env=dict(__import__('os').environ,
                                                                                    LC_ALL='C'))
                hits = [l for l in res.stderr.splitlines() if keep.search(l) and ': ' in l]
                if res.returncode or hits:
                    bad += 1
                    print('%s %s %s:' % (p.relative_to(ROOT), reg, m))
                    for l in hits[:6]:
                        print('    ' + l.replace(str(ROOT) + '/', ''))
    print('data units checked:', len(units(a.files)), ' failing (unit, release, width):', bad)
    return bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('mode', choices=('plan', 'apply', 'check'))
    ap.add_argument('files', nargs='*')
    ap.add_argument('--no-readers', action='store_true')
    a = ap.parse_args()
    if a.mode == 'plan':
        plan(a)
    elif a.mode == 'check':
        sys.exit(1 if check(a) else 0)
    else:
        apply(a)


if __name__ == '__main__':
    main()
