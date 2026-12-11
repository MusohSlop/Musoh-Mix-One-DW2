#!/usr/bin/env python3
"""Native plan Step 9, 64-bit: give every view of one object its pointers (build guest; writes a patch).

    python3 tools/pc_port/m64_split.py --views DIR/views64.json --type Unit --sizes 0x1b0-0x250 \
        [--units a.c b.c] [--add 0x80] [--skip 0x7c] --patch OUT.diff

A unit's view of an object pads where it does not know the members (`char pad[0x82]`). With 8-byte pointers the
padding stays as it was while the object's pointers grow, so a view that pads over a pointer of the object stops
agreeing with the views that name it (tools/pc_port/m64_views.py: "hidden pointer"). This tool takes the views of
one object (a type name of views64.json, the views picked by their 32-bit size or by unit), the union of their
pointer members (the object's pointers, as far as any view knows them; --add/--skip adjust it), and in each view's
source splits every padding array that covers one of those pointers into the padding before it, a `void *dw2_pXX`
member and the padding after it. The PS2 text stays as it is: the definition's lines are copied under
`#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1` with the split, the original goes in the `#else` (a definition that
is already in such a PC branch is edited in place). The 32-bit layout does not change (the pointers are 4 bytes and
4-aligned where the padding was); the 64-bit one then agrees across the views. A named member that is not a pointer
over a pointer of the object, a padding array the tool cannot split (not an array, a size it cannot read, the
pointer not on an element boundary), or a definition it cannot find in the unit's own source (a header) is listed
for a hand edit. The patch is a unified diff against the checkout, for `git apply` on the Windows side.
"""
import argparse, collections, difflib, json, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PC_IF = '#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1'
ALIGN = {}   # offset32 -> the alignment the canonical 64-bit layout gives the member there


class _Mark:
    def __mod__(self, at):
        return 'char dw2_a%x[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? %d : 1)))' % (at, ALIGN.get(at, 16))


MARK = _Mark()      # MARK % offset: a zero-length member that aligns the next one in 64-bit only
PAD_NAME = re.compile(r'(?:p|pad|gap|rest|tail|prefix|unk|unknown|unused|skip|fill|filler|res|reserved|dummy|space|'
                      r'blank|hole|m_pad|_|dw2_|x|u|z|r|raw|bytes)[0-9a-fA-F_]*$|(?:pad|gap|unk|dw2_|m_pad|_pad)')


def num(s):
    s = s.strip()
    s = re.sub(r'\b(0[xX][0-9a-fA-F]+|\d+)[uUlL]*\b', lambda m: str(int(m.group(1), 0)), s)
    if not re.fullmatch(r'[\d\s+\-*/()]+', s):
        return None
    try:
        return int(eval(s.replace('/', '//')))
    except Exception:
        return None


def match_brace(t, i):
    """index after the brace matching t[i] == '{'"""
    d = 0
    for j in range(i, len(t)):
        if t[j] == '{':
            d += 1
        elif t[j] == '}':
            d -= 1
            if d == 0:
                return j + 1
    return -1


def pc_context(lines):
    """per line: 'pc' inside a PC branch, 'ps2' inside its #else, '' outside (nesting kept)."""
    out, stack = [], []
    for ln in lines:
        s = ln.strip()
        if re.match(r'#\s*if', s):
            stack.append('pc' if re.match(r'#\s*if\s+defined\s*\(\s*DW2_PLATFORM\s*\)\s*&&\s*DW2_PLATFORM\s*==\s*1', s)
                         or re.match(r'#\s*if\s+DW2_PLATFORM\s*==\s*(1|DW2_PLATFORM_PC)', s) else '?')
            out.append('')
            continue
        if re.match(r'#\s*else', s) and stack:
            stack[-1] = {'pc': 'ps2', '?': '?'}.get(stack[-1], stack[-1])
            out.append('')
            continue
        if re.match(r'#\s*endif', s) and stack:
            stack.pop()
            out.append('')
            continue
        kinds = [k for k in stack if k in ('pc', 'ps2')]
        out.append(kinds[-1] if kinds else '')
    return out


def find_defs(text, name):
    """[(start, end)] of the definitions of type NAME (struct/union/class NAME {...} or typedef struct {...} NAME)."""
    res = []
    for m in re.finditer(r'\b(struct|union|class)\b\s*(\w*)\s*(?:__attribute__\s*\(\(.*?\)\)\s*)?(?::[^{;()]*)?\{', text):
        if m.group(2) in ('__attribute__',):
            continue
        b = m.end() - 1
        e = match_brace(text, b)
        if e < 0:
            continue
        tail = re.match(r'[^;{}]*;', text[e:])
        tail_s = tail.group(0) if tail else ''
        named = m.group(2) == name
        if not named and m.group(2) == '':
            line_start = text.rfind('\n', 0, m.start()) + 1
            pre = text[max(0, m.start() - 20):m.start()]
            named = 'typedef' in pre and re.search(r'(?:^|[\s,*])%s\s*(?:\[[^\]]*\]\s*)?[,;]' % re.escape(name), tail_s) is not None
        if named:
            res.append((m.start(), e + len(tail_s), b, e))
    return res


def split_decl(body, name, lo, size, ptrs):
    """(new body, None) or (None, reason): split padding array NAME in a struct body around the pointers."""
    m = None
    for mm in re.finditer(r'\b%s\s*\[([^\]]*)\]' % re.escape(name), body):
        m = mm
        break
    if not m:
        return None, 'padding %s not found as an array' % name
    n = num(m.group(1))
    if not n or size % n:
        return None, 'cannot read the size of %s[%s]' % (name, m.group(1))
    esz = size // n
    # the declaration: from the previous ';' '{' '}' to the declarator
    st = max(body.rfind(';', 0, m.start()), body.rfind('{', 0, m.start()), body.rfind('}', 0, m.start())) + 1
    decl = body[st:m.start()]
    first = decl.split(',')[0]
    sm = re.match(r'^(?P<spec>\s*.*?[\w)])\s*(?P<d>(?:\*\s*)*\b\w+\s*(?:\[[^\]]*\]\s*)*)$', first, re.S) if ',' in decl \
        else re.match(r'^(?P<spec>\s*.*?[\w)])\s*$', first, re.S)
    if not sm:
        return None, 'cannot read the type of %s' % name
    spec = bare(sm.group('spec'))
    if re.fullmatch(r'(?:(?:unsigned|signed)\s+)?char|u8|s8|u_char|uchar|UCHAR|BYTE|u_int8_t|uint8_t|int8_t', spec) and esz != 1:
        return None, '%s[%s] is not %d bytes here (another region\'s definition, or split already)' % (name, m.group(1), size)
    pieces, cur = [], lo
    for p in sorted(ptrs, key=lambda x: (x if isinstance(x, int) else x[1], isinstance(x, int))):
        at = p if isinstance(p, int) else p[1]
        if (at - cur) % esz or at % 4:
            return None, 'offset 0x%x not on an element of %s' % (at, name)
        if isinstance(p, int) and at == cur and pieces and pieces[-1][0] == 'ptr' and pieces[-1][2] + 4 * pieces[-1][1] == p:
            pieces[-1] = ('ptr', pieces[-1][1] + 1, pieces[-1][2])     # a run of pointers: one array
            cur = p + 4
            continue
        pieces.append(('pad', (at - cur) // esz, cur))
        if isinstance(p, int):
            pieces.append(('ptr', 1, p))
            cur = p + 4
        else:
            pieces.append(('align', at, at))
            cur = at
    if (lo + size - cur) % esz:
        return None, 'tail of %s not whole elements' % name
    pieces.append(('pad', (lo + size - cur) // esz, cur))
    more = body[m.end():].lstrip().startswith(',')       # the declarator list goes on after the padding
    out = '%s[%d]' % (name, pieces[0][1])                  # the first piece keeps the name (even as [0])
    for i, (k, v, at) in enumerate(pieces[1:], 1):
        if k == 'ptr':
            out += '; void *dw2_p%x' % at + ('[%d]' % v if v > 1 else '')
        elif k == 'align':
            out += '; ' + MARK % v
        elif v or (more and i == len(pieces) - 1):
            out += '; %s dw2_%s_%x[%d]' % (spec, name, at, v)
    return body[:m.start()] + out + body[m.end():], None


def mark_before(body, name, at):
    """(new body, None) or (None, reason): put the alignment marker for offset AT before member NAME."""
    m = re.search(r'(?<![\w.>])(\**\s*)%s\b(?!\s*\()' % re.escape(name), body)
    if not m:
        return None, 'member %s not found' % name
    st = max(body.rfind(';', 0, m.start()), body.rfind('{', 0, m.start()), body.rfind('}', 0, m.start())) + 1
    decl = body[st:m.start()]
    if ',' not in decl:
        lead = len(decl) - len(decl.lstrip())
        return body[:st + lead] + MARK % at + '; ' + body[st + lead:], None
    first = decl.split(',')[0]
    sm = re.match(r'^(?P<spec>\s*.*?[\w)])\s*(?P<d>(?:\*\s*)*\b\w+\s*(?:\[[^\]]*\]\s*)*)$', first, re.S)
    if not sm:
        return None, 'cannot read the type of %s' % name
    cut = body.rfind(',', 0, m.start())
    return body[:cut] + '; ' + MARK % at + '; ' + bare(sm.group('spec')) + ' ' + body[cut + 1:].lstrip(), None


def bare(spec):
    """a declaration's type specifier without the comments and line breaks before it"""
    spec = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', spec, flags=re.S)
    spec = re.sub(r'\b(?:public|private|protected)\s*:', ' ', spec)
    return ' '.join(spec.split())


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--views', required=True)
    ap.add_argument('--type', required=True)
    ap.add_argument('--sizes', help='32-bit sizes of the views to take: LO-HI (hex or decimal) or a list a,b,c')
    ap.add_argument('--units', nargs='*', help='only views seen in these units (file names)')
    ap.add_argument('--not-units', nargs='*', default=[], help='leave the views of these units out')
    ap.add_argument('--add', nargs='*', default=[], help='more pointer offsets (32-bit)')
    ap.add_argument('--skip', nargs='*', default=[], help='pointer offsets not to give the views')
    ap.add_argument('--patch', required=True)
    ap.add_argument('--align', action='store_true', help='also give every view the 64-bit alignments the most '
                    'aligned views have (zero-length 64-bit-only aligned markers), so the offsets agree')
    ap.add_argument('--align-at', nargs='*', default=[], metavar='OFF[:N]',
                    help='64-bit alignments to give at these 32-bit offsets (N, default 16), besides --align\'s')
    ap.add_argument('--struct-align', type=int, default=0, metavar='N',
                    help='give every view an N-byte alignment in 64-bit (a marker as its first member), so the '
                    'object\'s size and a derived class\'s first member agree')
    ap.add_argument('--write', metavar='PRISTINE', help='also edit the files in place (this checkout, on the guest), '
                    'keeping each file as it was first under PRISTINE/ (for one combined diff of several runs)')
    a = ap.parse_args()
    d = json.loads(Path(a.views).read_text())

    def size_ok(s, sizes):
        if not sizes:
            return True
        if '-' in sizes:
            lo, hi = (int(x, 0) for x in sizes.split('-'))
            return lo <= s <= hi
        return s in [int(x, 0) for x in sizes.split(',')]
    views = []
    for spec in a.type.split():            # NAME or NAME:SIZES, several names for one object
        mm = re.match(r'(.*?)(?::((?:0x)?[0-9a-fA-F][0-9a-fA-Fx,-]*))?$', spec)
        name, sizes = mm.group(1), mm.group(2) or ''
        row = next((r for r in d['types'] if r['type'] == name), None)
        if row is None or not row['distinct']:
            print('   (no views of %s in %s: not in this release, or run m64_views.py --type %s)' % (name, a.views, name))
            continue
        for v in row['distinct']:
            if size_ok(v['size32'], sizes or a.sizes) and (not a.units or any(u in a.units for u in v['units'])):
                views.append(dict(v, tname=name))
    for v in views:
        v['units'] = [u for u in v['units'] if u not in a.not_units and (not a.units or u in a.units)]
    views = [v for v in views if v['units']]
    ptrs = collections.OrderedDict()
    for v in views:
        for p, o, s, o64, s64, k in v['leaves']:
            if k == 'ptr':
                ptrs.setdefault(o, []).append('%s (%s)' % (p, v['units'][0]))
            elif k == 'ptrs':
                for q in range(o, o + s, 4):
                    ptrs.setdefault(q, []).append('%s (%s)' % (p, v['units'][0]))
    for x in a.add:
        ptrs.setdefault(int(x, 0), []).append('--add')
    for x in a.skip:
        ptrs.pop(int(x, 0), None)
    P = sorted(ptrs)
    runs = []                       # runs of consecutive pointers, printed as one range
    for p in P:
        if runs and runs[-1][1] + 4 == p:
            runs[-1][1] = p
        else:
            runs.append([p, p])
    print('%s: %d views, pointers at %s' % (a.type, len(views), ', '.join(
        '0x%x' % r[0] if r[0] == r[1] else '0x%x-0x%x' % tuple(r) for r in runs)))
    for r in runs:
        print('   0x%x%s  %s' % (r[0], '' if r[0] == r[1] else '-0x%x' % r[1], '; '.join(ptrs[r[0]][:4])))
    pset = set(P)

    def canon(o):
        """the 64-bit offset of 32-bit offset O in the canonical layout: the pointers 8 bytes, ALIGN applied"""
        c, last = 0, 0
        for e in sorted(e for e in pset | set(ALIGN) if e <= o):
            c += e - last
            last = e
            if e in ALIGN:
                c = -(-c // ALIGN[e]) * ALIGN[e]
            if e in pset:
                c = -(-c // 8) * 8
                if e < o:
                    c += 8
                    last = e + 4
        return c + (o - last)
    if a.align:
        for _ in range(64):
            grew = False
            for v in views:
                for path, o, s, o64, s64, k in v['leaves']:
                    if k == 'array' or o in ALIGN:
                        continue
                    c = canon(o)
                    if o64 > c:
                        al = 16 if o64 % 16 == 0 else 8 if o64 % 8 == 0 else 4
                        ALIGN[o] = al
                        grew = True
                        break
                if grew:
                    break
            if not grew:
                break
        print('   aligned in 64-bit at %s' % ', '.join('0x%x (%d)' % kv for kv in sorted(ALIGN.items())))
    for x in a.align_at:
        off, _, al = x.partition(':')
        ALIGN[int(off, 0)] = int(al or '16', 0)
    align = ALIGN
    # the source file of each unit name
    files = {}
    for f in list((ROOT / 'src').rglob('*.c')) + list((ROOT / 'src').rglob('*.cpp')):
        files.setdefault(f.name, []).append(f)
    patches, manual, covered = [], [], {}
    for v in views:
        need = collections.defaultdict(list)     # padding member -> pointers inside it
        for p in P:
            for path, o, s, o64, s64, k in v['leaves']:
                if k == 'array' or not (o <= p < o + s):
                    continue
                if k in ('ptr', 'ptrs') and (p - o) % 4 == 0:
                    break
                if '.' in path or '[' in path or not PAD_NAME.match(path):
                    covered.setdefault((','.join(v['units'][:3]), v['tname'], path, o, s), []).append(p)
                else:
                    need[(path, o, s)].append(p)
                break
        for at, al in sorted(align.items()):
            vpos = None
            for path, o, s, o64, s64, k in v['leaves']:
                if k != 'array' and o <= at < o + s:
                    vpos = (path, o, s, o64, k)
                    break
            if vpos is None:
                continue
            path, o, s, o64, k = vpos
            if o == at and o64 == canon(at):
                continue            # the view puts it there already
            if '.' in path or '[' in path:
                manual.append('%s: %s alignment at 0x%x inside member %s' % (','.join(v['units'][:3]), v['tname'], at, path))
            elif o == at:
                need[('mark', path, at)].append(('a', at))
            elif PAD_NAME.match(path):
                need[(path, o, s)].append(('a', at))
            else:
                manual.append('%s: %s alignment at 0x%x inside member %s' % (','.join(v['units'][:3]), v['tname'], at, path))
        if not need and not a.struct_align:
            continue
        for u in v['units']:
            cands = [f for f in files.get(u, []) if 'artifacts' not in f.parts] or files.get(u, [])
            if len(cands) != 1:
                manual.append('%s: source file not found once (%d)' % (u, len(cands)))
                continue
            f = cands[0]
            heads = [f] + [ROOT / 'include' / h for h in re.findall(r'#\s*include\s*"([^"]+)"', f.read_text(encoding='latin1'))
                           if (ROOT / 'include' / h).is_file()]
            for f in heads:             # the unit, then the headers it includes from include/
                raw = f.read_bytes()
                text = raw.decode('latin1')
                defs = find_defs(text, v['tname'])
                lines_ctx = pc_context(text.split('\n'))
                line_of = lambda pos: text.count('\n', 0, pos)
                defs = [x for x in defs if lines_ctx[line_of(x[0])] != 'ps2']
                if defs:
                    break
            if not defs:
                manual.append('%s: no definition of %s in the unit (a header?)' % (u, v['tname']))
                continue
            new_text = text
            for (s0, s1, b, e) in sorted(defs, reverse=True):
                body = new_text[b:e]
                done = [x for pp in need.values() for x in pp
                        if re.search(r'\bdw2_%s%x\b' % (('p', x) if isinstance(x, int) else ('a', x[1])), body)]
                if done:
                    continue        # split already (by the run for another release)
                ok = True
                for key, pp in sorted(need.items(), key=lambda kv: -kv[0][2] if kv[0][0] == 'mark' else -kv[0][1]):
                    if key[0] == 'mark':
                        nb, why = mark_before(body, key[1], key[2]) if 'dw2_a%x[' % key[2] not in body else (body, None)
                    else:
                        path, o, s = key
                        nb, why = split_decl(body, path, o, s, pp)
                    if nb is None:
                        manual.append('%s: %s' % (u, why))
                        ok = False
                        break
                    body = nb
                if not ok:
                    continue
                if a.struct_align and 'dw2_a0[' not in body:
                    ALIGN[0] = a.struct_align       # the whole object that aligned in 64-bit (its size rounds up)
                    body = body[:1] + ' ' + MARK % 0 + ';' + body[1:]
                if body == new_text[b:e]:
                    continue
                ls = new_text.rfind('\n', 0, s0) + 1
                le = new_text.find('\n', s1)
                le = len(new_text) if le < 0 else le
                old_lines = new_text[ls:le]
                new_lines = new_text[ls:b] + body + new_text[e:le]
                if lines_ctx[line_of(s0)] == 'pc':
                    rep = new_lines
                else:
                    nl = '\r\n' if old_lines.endswith('\r') or '\r\n' in text[:2000] else '\n'
                    ol = old_lines[:-1] if old_lines.endswith('\r') else old_lines
                    nlns = new_lines[:-1] if new_lines.endswith('\r') else new_lines
                    rep = PC_IF + nl + nlns + nl + '#else' + nl + ol + nl + '#endif' + ('\r' if nl == '\r\n' else '')
                new_text = new_text[:ls] + rep + new_text[le:]
            if new_text != text:
                rel = str(f.relative_to(ROOT))
                diff = difflib.unified_diff(text.splitlines(True), new_text.splitlines(True), 'a/' + rel, 'b/' + rel)
                patches.append(''.join(diff))
                print('   edit %s' % rel)
                if a.write:
                    keep = Path(a.write) / rel
                    if not keep.exists():
                        keep.parent.mkdir(parents=True, exist_ok=True)
                        keep.write_bytes(raw)
                    f.write_bytes(new_text.encode('latin1'))
    Path(a.patch).write_text(''.join(patches), encoding='latin1')
    print('%d files in %s' % (len(patches), a.patch))
    for (us, tname, path, o, s), pp in covered.items():
        manual.insert(0, '%s: %s covers %s 0x%x%s (member %s at 0x%x, %d bytes)' % (
            us, tname, 'pointer' if len(pp) == 1 else '%d pointers' % len(pp), pp[0],
            '' if len(pp) == 1 else '-0x%x' % pp[-1], path, o, s))
    for m in manual:
        print('   BY HAND', m)


if __name__ == '__main__':
    main()
