#!/usr/bin/env python3
"""Native plan Step 9, 64-bit: a pointer word of a saved or hashed record kept 32 bits wide (build guest).

The army table (group_info: 0x50 bytes per group, the Def pointer at 0x4c) and algo_buff (0x50 bytes, the scenario
row pointer at 0x3c) are copied whole into the suspend block (save_comalgo) and group_info is hashed by the tick
digest, and every view of them steps through them by their PS2 size. On x86-64 such a member keeps a 32-bit offset
instead (include/dw2_fileptr.h: `DW2_REL32(T) name;` declares it, `DW2_REL(x->name)` reads it as the T *,
`DW2_REL_SET(x->name, p)` writes it); on the 32-bit PC build the three are the plain pointer, so its objects stay the
same.

    python3 tools/pc_port/m64_rel32.py decls  --record SIZE:OFF [--record VAR:OFF ...] [--jobs 6] > decls.txt
        every structure of 32-bit size SIZE that declares a pointer member at OFF (or, with a variable's name, the
        structure a variable of that name is declared with, or an array of), in every unit the PC link compiles in
        any of the five releases: `file:line member`, from the -m32 debug information (judge the list: an unrelated
        structure of the same size can match)
    python3 tools/pc_port/m64_rel32.py fix-decls  decls.txt
        rewrites each such declaration line: `T *name` -> `DW2_REL32(T) name` (a line in a PC branch in place,
        any other line duplicated under the PC guard with the PS2 text kept in the #else)
    python3 tools/pc_port/m64_rel32.py errors --members NAME,... [--only SUBSTR ...] [--jobs 6] > errors.txt
        every unit compiled for x86-64 (-fsyntax-only) in the five releases; the error lines that name one of the
        members (`file:line message`): the uses still reading it as a pointer
    python3 tools/pc_port/m64_rel32.py fix-uses errors.txt --members NAME,... [--decls decls.txt]
        rewrites each such line: every read `X->name` / `X.name` -> `DW2_REL(X->name)` in a PC copy of the line
        (a file's names: those its own views and its headers declare, from --decls; else --members); lines that
        assign the member or take its address are listed for a hand edit instead. Run `errors` again after it:
        what is left is for a hand edit.
"""
import argparse, collections, concurrent.futures as cf, os, re, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import pc_syntax  # noqa: E402
import m64_audit  # noqa: E402
import m64_views as mv  # noqa: E402

REGIONS = ('jp', 'us', 'eu', 'fr', 'de')
PC_IF = '#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1'
C_LOCALE = dict(os.environ, LC_ALL='C')


def link_units():
    import pc_link
    seen, jobs = set(), []
    for r in REGIONS:
        for it in pc_link.link_items(r):
            if it.get('group') == 'data':
                continue
            jobs.append((it['unit'], r))
    return jobs


def file_table(obj):
    """{decl_file index: path} of a DWARF 4 object (the line program's file table)."""
    r = subprocess.run(['readelf', '--debug-dump=line', str(obj)], capture_output=True, text=True, encoding='latin1')
    dirs, files, mode = {0: ''}, {}, None
    for line in r.stdout.splitlines():
        s = line.strip()
        if s.startswith('The Directory Table'):
            mode = 'd'
            continue
        if s.startswith('The File Name Table'):
            mode = 'f'
            continue
        if not s:
            if mode == 'f':
                mode = None
            continue
        if mode == 'd':
            m = re.match(r'^(\d+)\s+(.*)$', s)
            if m:
                dirs[int(m.group(1))] = m.group(2)
        elif mode == 'f':
            m = re.match(r'^(\d+)\s+(\d+)\s+\S+\s+\S+\s+(.*)$', s)
            if m:
                d = dirs.get(int(m.group(2)), '')
                files[int(m.group(1))] = os.path.join(d, m.group(3)) if d and not m.group(3).startswith('/') else m.group(3)
    return files


def decl_one(job):
    unit, region, records = job
    out = []
    work = Path(tempfile.mkdtemp(prefix='r32_'))
    try:
        text, cxx, _ = m64_audit.preprocess(unit, region, m64=False)
        src = work / ('v.ii' if cxx else 'v.i')
        src.write_text(text, encoding='latin1')
        obj = work / 'v.o'
        flags = pc_syntax.CXX_FLAGS if cxx else pc_syntax.C_FLAGS
        cmd = ['g++' if cxx else 'gcc', '-m32', '-malign-double', '-w', '-fpermissive', '-g', '-gdwarf-4',
               '-fno-eliminate-unused-debug-types', '-O0', '-c', '-x', 'c++-cpp-output' if cxx else 'cpp-output'] + \
            flags + [str(src), '-o', str(obj)]
        r = subprocess.run(cmd, capture_output=True, text=True, cwd=str(ROOT))
        if r.returncode:
            return [('error', str(unit['source']), r.stderr[-200:])]
        r = subprocess.run(['readelf', '--debug-dump=info', str(obj)], capture_output=True, text=True, encoding='latin1')
        dies = mv.parse_dwarf(r.stdout)
        files = file_table(obj)
        by_var = {}             # aggregate DIE -> member offsets wanted (the type of a variable named by --var)
        for off, d in dies.items():
            if d['tag'] != 'DW_TAG_variable':
                continue
            for size, at in records:
                if size == mv.aname(d):
                    t = mv.strip_type(dies, mv.aref(d))
                    while t is not None and t['tag'] == 'DW_TAG_array_type':
                        t = mv.strip_type(dies, mv.aref(t))
                    if t is not None and t['tag'] in mv.AGG:
                        by_var.setdefault(t['off'], set()).add(at)
        for off, d in dies.items():
            if d['tag'] not in mv.AGG or 'DW_AT_declaration' in d['attrs']:
                continue
            size = mv.aint(d, 'DW_AT_byte_size', 0)
            for c in d['children']:
                m = dies[c]
                if m['tag'] != 'DW_TAG_member':
                    continue
                at = mv.aint(m, 'DW_AT_data_member_location', 0)
                if (size, at) not in records and at not in by_var.get(off, ()):
                    continue
                t = mv.strip_type(dies, mv.aref(m))
                if t is None or t['tag'] != 'DW_TAG_pointer_type':
                    continue
                f = files.get(mv.aint(m, 'DW_AT_decl_file', -1), '?')
                out.append(('decl', os.path.normpath(os.path.join(str(ROOT), f)), mv.aint(m, 'DW_AT_decl_line', 0),
                            mv.aname(m)))
    except Exception as e:
        out.append(('error', str(unit['source']), str(e)[-200:]))
    finally:
        for f in work.iterdir():
            f.unlink()
        work.rmdir()
    return out


def rel(p):
    try:
        return str(Path(p).resolve().relative_to(ROOT))
    except ValueError:
        return str(p)


def cmd_decls(a):
    records = set()
    for r in a.record:
        s, o = r.split(':')
        records.add((int(s, 0) if s[0].isdigit() else s, int(o, 0)))
    jobs = [(u, r, records) for u, r in link_units()]
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(decl_one, jobs))
    seen = set()
    for rows in res:
        for row in rows:
            if row[0] == 'error':
                print('# error', rel(row[1]), row[2].replace('\n', ' '))
                continue
            k = (rel(row[1]), row[2], row[3])
            if k not in seen:
                seen.add(k)
    for f, ln, name in sorted(seen):
        print('%s:%d %s' % (f, ln, name))


def guard_state(lines):
    """Per line: 'pc' inside a PC branch, 'ps2' inside the PS2 branch of a PC test, '' elsewhere."""
    st, res = [], []
    for line in lines:
        s = line.strip()
        if s.startswith('#if'):
            pc = s.startswith(PC_IF)
            neg = s.startswith('#if !(defined(DW2_PLATFORM)')
            st.append(['pc' if pc else ('ps2' if neg else ''), pc or neg])
            res.append('')
            continue
        if s.startswith('#el') and st:
            if st[-1][1]:
                st[-1][0] = {'pc': 'ps2', 'ps2': 'pc'}.get(st[-1][0], '')
            res.append('')
            continue
        if s.startswith('#endif') and st:
            st.pop()
            res.append('')
            continue
        cur = ''
        for k, _ in st:
            if k:
                cur = k
        res.append(cur)
    return res


INCLUDE = '#include "dw2_fileptr.h"   /* DW2_REL32: a saved record\'s pointer word on x86-64 */'


def add_include(lines):
    first = next((i for i, l in enumerate(lines) if 'DW2_REL' in l and 'dw2_fileptr.h' not in l), len(lines))
    if any('dw2_fileptr.h' in l for l in lines[:first]):
        return lines
    i = 0
    while i < len(lines) and (lines[i].startswith('/*') and '*/' in lines[i] or lines[i].startswith('#ifndef')
                              or lines[i].startswith('#define DW2_') or lines[i].startswith('//')):
        i += 1
    return lines[:i] + [PC_IF, INCLUDE, '#endif'] + lines[i:]


def read_lines(p):
    raw = Path(p).read_bytes().decode('latin1')
    crlf = '\r\n' in raw
    return raw.replace('\r\n', '\n').split('\n'), crlf


def write_lines(p, lines, crlf):
    text = '\n'.join(lines)
    if crlf:
        text = text.replace('\n', '\r\n')
    Path(p).write_bytes(text.encode('latin1'))


def cmd_fix_decls(a):
    by = collections.defaultdict(list)
    for line in Path(a.list).read_text().splitlines():
        if not line or line.startswith('#'):
            continue
        loc, name = line.split()
        f, ln = loc.rsplit(':', 1)
        by[f].append((int(ln), name))
    for f, items in sorted(by.items()):
        lines, crlf = read_lines(ROOT / f)
        state = guard_state(lines)
        todo = collections.defaultdict(set)
        for ln, name in items:
            todo[ln - 1].add(name)
        new, changed = [], 0
        for i, line in enumerate(lines):
            if i not in todo:
                new.append(line)
                continue
            fixed = line
            for name in todo[i]:
                pat = re.compile(r'((?:\b(?:const|volatile|unsigned|signed|struct|union)\s+)*\b[A-Za-z_]\w*)\s*\*\s*(%s)\s*([;,])' % re.escape(name))
                fixed, n = pat.subn(lambda m: 'DW2_REL32(%s) %s%s' % (m.group(1), m.group(2), m.group(3)), fixed, count=1)
                if not n:
                    print('HAND %s:%d %s: %s' % (f, i + 1, name, line.strip()[:160]))
            if fixed == line:
                new.append(line)
                continue
            changed += 1
            if state[i] == 'pc':
                new.append(fixed)
            elif state[i] == 'ps2':
                print('HAND %s:%d (in a PS2 branch): %s' % (f, i + 1, line.strip()[:160]))
                new.append(line)
            else:
                new += [PC_IF, fixed, '#else', line, '#endif']
        if changed:
            write_lines(ROOT / f, add_include(new), crlf)
            print('fixed %s: %d' % (f, changed))


ERR = re.compile(r'^(.+?):(\d+):(?:\d+:)?\s*error: (.*)$')


def err_one(job):
    unit, region = job
    try:
        text, cxx, _ = m64_audit.preprocess(unit, region, m64=True)
        with tempfile.NamedTemporaryFile('w', suffix='.ii' if cxx else '.i', delete=False, encoding='latin1') as fh:
            fh.write(text)
            name = fh.name
        flags = pc_syntax.CXX_FLAGS if cxx else pc_syntax.C_FLAGS
        cmd = ['g++' if cxx else 'gcc', '-m64', '-fsyntax-only', '-x', 'c++-cpp-output' if cxx else 'cpp-output'] + \
            flags + ['-fpermissive', name]
        r = subprocess.run(cmd, capture_output=True, text=True, encoding='utf-8', errors='replace', cwd=str(ROOT),
                           env=C_LOCALE)
        Path(name).unlink()
        out = []
        for line in r.stderr.splitlines():
            m = ERR.match(line)
            if m:
                out.append((rel(os.path.join(str(ROOT), m.group(1))), int(m.group(2)), m.group(3)))
        return out
    except Exception as e:
        return [(str(unit['source']), 0, 'tool: ' + str(e)[-200:])]


def cmd_errors(a):
    jobs = link_units()
    if a.only:
        jobs = [j for j in jobs if any(s in str(j[0]['source']) for s in a.only)]
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(err_one, jobs))
    seen = set()
    for (u, r), rows in zip(jobs, res):
        for f, ln, msg in rows:
            k = (f, ln, msg)
            if k in seen:
                continue
            seen.add(k)
            print('%s:%d %s [%s]' % (f, ln, msg, r))


def postfix_start(s, i):
    """Start of the postfix expression that ends just before s[i] (where `->name` or `.name` begins)."""
    j = i
    while True:
        k = j
        while k > 0 and s[k - 1] == ' ':
            k -= 1
        if k > 0 and (s[k - 1].isalnum() or s[k - 1] == '_'):
            while k > 0 and (s[k - 1].isalnum() or s[k - 1] == '_'):
                k -= 1
            j = k
        elif k > 0 and s[k - 1] in ')]':
            close = s[k - 1]
            opn = '(' if close == ')' else '['
            depth, k = 0, k - 1
            while k >= 0:
                if s[k] == close:
                    depth += 1
                elif s[k] == opn:
                    depth -= 1
                    if depth == 0:
                        break
                k -= 1
            if k < 0:
                return None
            j = k
            if close == ')':
                # a call `f(...)` continues with its name; a parenthesised expression stands alone
                m = k
                while m > 0 and s[m - 1] == ' ':
                    m -= 1
                if m > 0 and (s[m - 1].isalnum() or s[m - 1] == '_'):
                    w = m
                    while w > 0 and (s[w - 1].isalnum() or s[w - 1] == '_'):
                        w -= 1
                    if s[w:m] in ('if', 'while', 'for', 'switch', 'return', 'sizeof'):
                        return j
                    j = w
            # an index `a[...]` continues with what it indexes
            if close == ']':
                continue
        else:
            return j if j < i else None
        # before the element: another `.`/`->`, or the start
        k = j
        while k > 0 and s[k - 1] == ' ':
            k -= 1
        if k >= 2 and s[k - 2:k] == '->':
            j = k - 2
            continue
        if k >= 1 and s[k - 1] == '.' and not (k >= 2 and s[k - 2].isdigit()):
            j = k - 1
            continue
        return j        # (a `)` before a name ends an if's condition or a cast: not part of the expression)


def wrap_reads(line, names):
    """(new line, problems): each read of `X->name` / `X.name` wrapped in DW2_REL(...)."""
    pat = re.compile(r'(->|\.)\s*(%s)\b' % '|'.join(re.escape(n) for n in names))
    out, pos, problems = '', 0, []
    spans = []
    for m in pat.finditer(line):
        rest = line[m.end():]
        if re.match(r'\s*=[^=]', rest) or re.match(r'\s*(\+\+|--)', rest):
            problems.append('assigns ' + m.group(2))
            continue
        st = postfix_start(line, m.start())
        if st is None:
            problems.append('no expression for ' + m.group(2))
            continue
        if line[:st].rstrip().endswith('&') and not line[:st].rstrip().endswith('&&'):
            problems.append('address of ' + m.group(2))
            continue
        spans.append((st, m.end()))
    # a chain naming two of the names (`algo_buff.door->door[i]`, `g->data->state`): the inner one is wrapped (the
    # x86-64 compile that follows tells when that was the wrong one)
    spans.sort(key=lambda s: (s[1], s[0]))
    kept = []
    for st, en in spans:
        if kept and st < kept[-1][1]:
            continue
        kept.append((st, en))
    for st, en in kept:
        out += line[pos:st] + 'DW2_REL(' + line[st:en] + ')'
        pos = en
    out += line[pos:]
    return out, problems


def members_of(decls):
    """{file: {member}}: the rewritten members each source or header declares (a decls list)."""
    res = collections.defaultdict(set)
    for line in Path(decls).read_text().splitlines():
        if line and not line.startswith('#'):
            loc, name = line.split()
            res[loc.rsplit(':', 1)[0]].add(name)
    return res


def file_members(f, lines, decl_members, fallback):
    """The members a file's uses can name: its own views' and those of the headers it includes."""
    names = set(decl_members.get(f, ()))
    for h, ms in decl_members.items():
        if h.startswith('include/') and any('#include "%s"' % h[len('include/'):] in l for l in lines):
            names |= ms
    return sorted(names) or fallback


def cmd_fix_uses(a):
    fallback = a.members.split(',')
    decl_members = members_of(a.decls) if a.decls else {}
    by = collections.defaultdict(set)
    for line in Path(a.list).read_text().splitlines():
        m = re.match(r'^(\S+?):(\d+) ', line)
        if m and not line.startswith('#'):
            by[m.group(1)].add(int(m.group(2)))
    for f, lns in sorted(by.items()):
        p = ROOT / f
        if not p.exists():
            continue
        lines, crlf = read_lines(p)
        names = file_members(f, lines, decl_members, fallback)
        state = guard_state(lines)
        new, changed = [], 0
        for i, line in enumerate(lines):
            if i + 1 not in lns:
                new.append(line)
                continue
            fixed, problems = wrap_reads(line, names)
            if problems:
                print('HAND %s:%d %s: %s' % (f, i + 1, ', '.join(problems), line.strip()[:200]))
            if fixed == line:
                new.append(line)
                continue
            if line.rstrip().endswith('\\'):
                print('HAND %s:%d (a macro line): %s' % (f, i + 1, line.strip()[:200]))
                new.append(line)
                continue
            changed += 1
            if state[i] == 'pc':
                new.append(fixed)
            elif state[i] == 'ps2':
                print('HAND %s:%d (in a PS2 branch): %s' % (f, i + 1, line.strip()[:200]))
                new.append(line)
            else:
                new += [PC_IF, fixed, '#else', line, '#endif']
        if changed:
            write_lines(p, add_include(new), crlf)
            print('fixed %s: %d' % (f, changed))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('decls')
    p.add_argument('--record', action='append', required=True)
    p.add_argument('--jobs', type=int, default=6)
    p = sub.add_parser('fix-decls')
    p.add_argument('list')
    p = sub.add_parser('errors')
    p.add_argument('--only', nargs='*')
    p.add_argument('--jobs', type=int, default=6)
    p = sub.add_parser('fix-uses')
    p.add_argument('list')
    p.add_argument('--members', required=True, help='the member names, where --decls names none for a file')
    p.add_argument('--decls', help='the decls list: each file\'s members are its own views\' and its headers\'')
    a = ap.parse_args()
    {'decls': cmd_decls, 'fix-decls': cmd_fix_decls, 'errors': cmd_errors, 'fix-uses': cmd_fix_uses}[a.cmd](a)


if __name__ == '__main__':
    main()
