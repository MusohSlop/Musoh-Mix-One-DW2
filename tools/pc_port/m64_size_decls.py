#!/usr/bin/env python3
"""Native plan Step 9, 64-bit: the game's own declarations of the C library's size_t functions (build guest).

    python3 tools/pc_port/m64_size_decls.py [--write DIR] [paths...]

Many game units declare memset, memcpy, memmove, qsort, ... themselves, with `unsigned int` (or `unsigned`, `int`)
where the C library takes a size_t. On i386 the two are the same type; on x86-64 size_t is 8 bytes and the upper
half of a register that the caller filled with a 4-byte value is undefined, so the library may read a size of
several gigabytes (pc_link.py --m64, stage 2b: 'widen'). This tool finds every such declaration in the game's
sources and headers (src/, include/) and gives the PC compile `__SIZE_TYPE__` there (the compiler's own name for
size_t: `unsigned int` on i386, so the 32-bit program is unchanged). The PS2 text stays as it is: the declaration's
line is copied under `#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1` with the size types replaced, the original
goes in the `#else`; a declaration already in such a PC branch is edited in place, one in the #else of one is left
(its PC branch has its own). With --write DIR the edited files are written under DIR (repo-relative paths, the
file's own line ends); without it the tool lists what it would change. Declarations it cannot edit (spanning lines,
inside a macro) are listed for a hand edit; unprototyped declarations (`void *memset();`) are listed too: their
calls pass an `int` size whose upper half is undefined on x86-64.
"""
import argparse, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PC_IF = '#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1'

# the parameters (0-based) that are a size_t in the C library (abi_shims.LIBC64)
SIZE_SLOTS = {
    'memcpy': (2,), 'memmove': (2,), 'memset': (2,), 'memcmp': (2,), 'memchr': (2,),
    'strncpy': (2,), 'strncmp': (2,), 'strncat': (2,),
    'snprintf': (1,), 'vsnprintf': (1,),
    'qsort': (1, 2), 'bsearch': (2, 3), 'fread': (1, 2), 'fwrite': (1, 2), 'read': (2,), 'write': (2,),
}
NAME = re.compile(r'\b(%s)\s*\(' % '|'.join(SIZE_SLOTS))
# what may stand before the function's name in its declaration (from the start of the statement)
DECL_PREFIX = re.compile(r'(?:extern\s*(?:"C"\s*)?)?(?:static\s+)?(?:inline\s+)?(?:const\s+)?'
                         r'(?:void|int|char|unsigned\s+int|unsigned|size_t|long|signed\s+int)\s*\**\s*$'
                         r'|(?:\)|\w)\s*,\s*\**\s*$')
NARROW = re.compile(r'^\s*(?:const\s+)?(unsigned\s+int|unsigned\s+long|unsigned|signed\s+int|signed|int|u_int|uint|'
                    r'u32|unsigned\s+short|short)\b')


def pc_context(lines):
    """per line: 'pc' inside a PC branch, 'ps2' inside its #else, '' outside (as m64_split.py)."""
    out, stack = [], []
    for ln in lines:
        s = ln.strip()
        if re.match(r'#\s*if', s):
            stack.append('pc' if re.match(r'#\s*if\s+defined\s*\(\s*DW2_PLATFORM\s*\)\s*&&\s*DW2_PLATFORM\s*==\s*1', s)
                         or re.match(r'#\s*if\s+DW2_PLATFORM\s*==\s*(1|DW2_PLATFORM_PC)', s) else '?')
            out.append('')
            continue
        if re.match(r'#\s*el', s) and stack:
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


def split_params(t):
    """top-level comma split of a parameter list's text"""
    out, d, cur = [], 0, ''
    for ch in t:
        if ch in '([':
            d += 1
        elif ch in ')]':
            d -= 1
        if ch == ',' and d == 0:
            out.append(cur)
            cur = ''
        else:
            cur += ch
    out.append(cur)
    return out


def edit_line(line):
    """(new line or None, [(name, why)]) for one source line: its size_t declarations with __SIZE_TYPE__"""
    notes, pieces, pos = [], [], 0
    for m in NAME.finditer(line):
        if m.start() < pos:
            continue
        name = m.group(1)
        start = max(line.rfind(';', 0, m.start()), line.rfind('{', 0, m.start()), line.rfind('}', 0, m.start()))
        prefix = line[start + 1:m.start()]
        if not DECL_PREFIX.search(prefix.strip() + ' ') and not DECL_PREFIX.search(prefix.rstrip()):
            continue                                    # a call, not a declaration
        if not DECL_PREFIX.search(prefix):
            continue
        # the parameter list
        i, d = m.end() - 1, 0
        for j in range(i, len(line)):
            if line[j] == '(':
                d += 1
            elif line[j] == ')':
                d -= 1
                if d == 0:
                    break
        else:
            notes.append((name, 'spans lines'))
            continue
        if line[j + 1:].lstrip()[:1] not in (';', ','):
            continue                                    # a definition (or a declaration that goes on: by hand)
        params = split_params(line[i + 1:j])
        if params == [''] or [p.strip() for p in params] == ['']:
            notes.append((name, 'unprototyped'))
            continue
        if not all(re.search(r'\b(void|int|char|unsigned|const|size_t|short|long|u_int|uint|struct)\b|\*|\.\.\.', p)
                   for p in params):
            continue                                    # arguments of a call
        changed = False
        for k in SIZE_SLOTS[name]:
            if k >= len(params):
                continue
            nm = NARROW.match(params[k])
            if nm and '*' not in params[k]:
                lead = params[k][:len(params[k]) - len(params[k].lstrip())]
                rest = params[k][nm.end():]
                params[k] = lead + '__SIZE_TYPE__' + rest
                changed = True
        if changed:
            pieces.append(line[pos:i + 1] + ','.join(params))
            pos = j
    if not pieces:
        return None, notes
    return ''.join(pieces) + line[pos:], notes


def process(path, rel):
    raw = path.read_bytes()
    text = raw.decode('latin1')
    nl = '\r\n' if '\r\n' in text else '\n'
    lines = text.split(nl)
    ctx = pc_context(lines)
    out, changes, notes = [], [], []
    for n, ln in enumerate(lines):
        if not NAME.search(ln) or ctx[n] == 'ps2' or (n and lines[n - 1].rstrip().endswith('\\')):
            out.append(ln)
            continue
        new, why = edit_line(ln)
        notes += [(rel, n + 1, nm, w) for nm, w in why]
        if new is None:
            out.append(ln)
            continue
        changes.append((rel, n + 1, ln.strip(), new.strip()))
        if ctx[n] == 'pc':
            out.append(new)
        else:
            out += [PC_IF, new, '#else', ln, '#endif']
    return (nl.join(out).encode('latin1') if changes else None), changes, notes


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('paths', nargs='*', help='files to scan (default: src/ and include/)')
    ap.add_argument('--write', help='write the edited files under this folder (repo-relative paths)')
    a = ap.parse_args()
    files = [Path(p) for p in a.paths]
    if not files:
        # the game's units (src/library is the SDK's, not in the PC program) and the headers they include
        files = sorted(p for p in (ROOT / 'src').rglob('*') if p.suffix in ('.c', '.cpp', '.h', '.inc')
                       and p.is_file() and 'library' not in p.relative_to(ROOT / 'src').parts[:1])
        used = set()
        for p in files:
            used |= set(re.findall(r'#\s*include\s*[<"]([^">]+)[">]', p.read_text(encoding='latin1')))
        heads = sorted(p for p in (ROOT / 'include').rglob('*') if p.suffix in ('.h', '.inc') and p.is_file())
        for p in heads:                 # (headers included by headers)
            used |= set(re.findall(r'#\s*include\s*[<"]([^">]+)[">]', p.read_text(encoding='latin1')))
        files += [p for p in heads if p.relative_to(ROOT / 'include').as_posix() in used or p.name in used]
    total, notes_all = 0, []
    for p in files:
        p = p if p.is_absolute() else ROOT / p
        rel = p.relative_to(ROOT).as_posix()
        data, changes, notes = process(p, rel)
        notes_all += notes
        for c in changes:
            print('%s:%d: %s  ->  %s' % c)
        total += len(changes)
        if data is not None and a.write:
            dst = Path(a.write) / rel
            dst.parent.mkdir(parents=True, exist_ok=True)
            dst.write_bytes(data)
    for rel, n, nm, w in notes_all:
        print('NOTE %s:%d: %s: %s' % (rel, n, nm, w))
    print('%d declarations changed, %d notes' % (total, len(notes_all)))


if __name__ == '__main__':
    sys.exit(main())
