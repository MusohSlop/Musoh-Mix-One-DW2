#!/usr/bin/env python3
"""The option screen's work area (`ocp`, include/047_option.h) in the 64-bit program: does every unit's view of it
agree with one map? (build guest, read-only; Daniel's report of 2026-12-06: the 64-bit Options screen crashed.)

    python3 tools/pc_port/ocp_views.py [--region us] [--jobs 6] [-v]

Every unit that names `ocp` is preprocessed as the PC build does it (m64_audit.preprocess), once for the 32-bit
program and once for the 64-bit one. In each, every structure at file scope that is a view of the work area (larger
than 0x20000 bytes) and the type `ocp` points to get offsetof probes for their members, compiled to assembly
(-m32 / -m64) and read back. Each member's 32-bit offset f is then mapped to where the 64-bit work area keeps it:

    before the message lists (OC_OFS(0x38eec + OC_GROW))   f
    the lists (OC_LISTS of {int flags; pointer head})       entry i, word w: L64 + 16 i + (w ? 8 : 0)
    the pool (OC_PACKETS messages of 96 bytes, `next` 92)    message j, byte b: P64 + 104 j + (b < 92 ? b : b + 4)
    after the pool                                           f + the lists' and the pool's growth

(L64: the lists' start rounded up to 8, as a 64-bit view of them aligns it.) A member whose 64-bit offset is not
the mapped one is a view that disagrees with the others: listed, and the exit status is 1. Members inside the
option model's block (OC_OFS(0x36980) to OC_OFS(0x38d68): its model, motion and drawing state, which the 64-bit
program keeps apart from the work area, oc_model.h) are listed when a view still places something there.
"""
import argparse, concurrent.futures as cf, re, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import pc_syntax  # noqa: E402
import m64_audit  # noqa: E402

# a structure is a view of the work area when ocp is declared as a pointer to it, or cast to one
VIEW_USE = r'\b%s\s*\*\s*ocp\b|\(\s*(?:struct\s+)?%s\s*\*\s*\)\s*\(?\s*ocp\b'
KW = {'struct', 'union', 'enum', 'unsigned', 'signed', 'const', 'volatile', 'int', 'char', 'short', 'long', 'float',
      'double', 'void', 'typedef', 'extern', 'static', '__attribute__', 'aligned', 'packed'}


def strip(t):
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
    t = re.sub(r'"(?:\\.|[^"\\])*"', '""', t)
    return t


def block(t, i):
    """index after the brace block that starts at t[i] == '{'"""
    d = 0
    for j in range(i, len(t)):
        if t[j] == '{':
            d += 1
        elif t[j] == '}':
            d -= 1
            if not d:
                return j + 1
    return len(t)


def no_attr(s):
    while True:
        m = re.search(r'__attribute__\s*\(\(', s)
        if not m:
            return s
        d, j = 0, m.end() - 2
        for j in range(m.end() - 2, len(s)):
            if s[j] == '(':
                d += 1
            elif s[j] == ')':
                d -= 1
                if not d:
                    break
        s = s[:m.start()] + s[j + 1:]


def members(body):
    """top-level member names of a struct body (rough C declarator parsing, enough for these views)"""
    out, i, depth, cur = [], 0, 0, ''
    body = no_attr(body)
    while i < len(body):
        c = body[i]
        if c == '{':
            j = block(body, i)
            cur += ' {} '
            i = j
            continue
        if c == ';':
            decl = cur.strip()
            cur = ''
            i += 1
            if not decl:
                continue
            decl = re.sub(r'\{\}', ' ', decl)
            decl = re.sub(r'\[[^\]]*\]', '', decl)
            # function pointers: (*name)(...)
            fp = re.findall(r'\(\s*\*\s*([A-Za-z_]\w*)\s*\)', decl)
            if fp:
                out += fp
                continue
            for part in decl.split(','):
                if re.search(r':\s*\w+\s*$', part):                # a bit-field: no offsetof
                    continue
                ids = [x for x in re.findall(r'[A-Za-z_]\w*', part) if x not in KW]
                if ids:
                    out.append(ids[-1])
            continue
        cur += c
        i += 1
    return out


def views(text):
    """(how to name it, member names) of every top-level struct, and the type ocp points to"""
    t = strip(text)
    res = []
    for m in re.finditer(r'\b(typedef\s+)?(struct|union)\s*([A-Za-z_]\w*)?\s*\{', t):
        if t[:m.start()].count('{') != t[:m.start()].count('}'):
            continue
        j = block(t, m.end() - 1)
        body = t[m.end():j - 1]
        tail = t[j:j + 200]
        name = None
        if m.group(1):
            n = re.match(r'\s*(?:__attribute__\s*\(\(.*?\)\)\s*)?([A-Za-z_]\w*)', tail)
            name = n.group(1) if n else None
        if not name and m.group(3):
            name = '%s %s' % (m.group(2), m.group(3))
        if not name:
            n = re.match(r'\s*\*\s*ocp\s*;', tail)
            if n:
                name = '__typeof__(*ocp)'
        if name:
            short = name.split()[-1]
            if name.startswith('__typeof__') or re.search(
                    VIEW_USE % (short, short), t):
                res.append((name, members(body)))
    if re.search(r'\bextern\s+(?:struct\s+)?[A-Za-z_]\w*\s*\*\s*ocp\s*;', t) and \
            not re.search(r'\bextern\s+(?:unsigned\s+char|u8|char)\s*\*\s*ocp\s*;', t):
        res.append(('__typeof__(*ocp)', None))
    return res


def probe_asm(text, m64, items, cxx):
    """compile text + probes; {key: value}"""
    lines = []
    for k, expr in items:
        lines.append('const unsigned long __dw2_ov_%d = (unsigned long)(%s);' % (k, expr))
    work = Path(tempfile.mkdtemp(prefix='ocpv_'))
    try:
        src = work / ('p.ii' if cxx else 'p.i')
        src.write_text(text + '\n' + '\n'.join(lines) + '\n', encoding='latin1')
        flags = pc_syntax.CXX_FLAGS if cxx else pc_syntax.C_FLAGS
        r = subprocess.run(['g++' if cxx else 'gcc'] + (['-m64'] if m64 else ['-m32', '-malign-double']) + ['-w', '-fpermissive', '-S', '-x',
                            'c++-cpp-output' if cxx else 'cpp-output'] + flags + [str(src), '-o', str(work / 'p.s')],
                           capture_output=True, text=True)
        if r.returncode:
            raise RuntimeError(r.stderr[-600:])
        s = (work / 'p.s').read_text(encoding='latin1')
    finally:
        for f in work.iterdir():
            f.unlink()
        work.rmdir()
    out = {}
    for m in re.finditer(r'__dw2_ov_(\d+):\s*\n\s*\.(long|quad|zero)\s+(-?\d+)', s):
        out[int(m.group(1))] = 0 if m.group(2) == 'zero' else int(m.group(3))
    return out


# views whose member starts are not the words that matter: probe these instead (OCommandMsgSetAnime's lists start
# one word in, {head, the next entry's flags}; its 64-bit view takes the entries whole)
INSTEAD = {'Option92': {'message': ['message[0].head', 'message[1].head', 'message[200].head']}}
PADDING = ('pad', 'prefix', 'gap', 'header', 'tail', 'dw2_')
CONSTS = ['OC_OFS(0x38eec + OC_GROW)', 'OC_LISTS', 'OC_PACKETS', 'OC_OFS(0x36980)', 'OC_OFS(0x38d68)']


def one(job):
    unit, region = job
    res = dict(source=str(unit['source']), views=[], problems=[])
    try:
        t32, cxx, _ = m64_audit.preprocess(unit, region, m64=False)
        if not re.search(r'\bocp\b', strip(t32)):
            res['skip'] = True
            return res
        t64, _, _ = m64_audit.preprocess(unit, region, m64=True)
        v32 = {n: ms for n, ms in views(t32)}
        v64 = {n: ms for n, ms in views(t64)}
        # the region's constants, from a probe unit including the header alone
        items, keys = [], {}
        k = 0
        for name, ms in v64.items():
            if name not in v32:
                continue
            items.append((k, 'sizeof(%s)' % name)); keys[k] = (name, None); k += 1
            for mb in (ms or []):
                if mb in (v32[name] or []):
                    for m2 in INSTEAD.get(name, {}).get(mb, [mb]):
                        items.append((k, '__builtin_offsetof(%s, %s)' % (name, m2))); keys[k] = (name, m2); k += 1
        if not items:
            return res
        a = probe_asm(t32, False, items, cxx)
        b = probe_asm(t64, True, items, cxx)
        sizes32 = {keys[i][0]: a[i] for i in a if keys[i][1] is None}
        for i, (name, mb) in keys.items():
            if mb is None or sizes32.get(name, 0) < 0x20000:
                continue
            res['views'].append((name, mb, a.get(i), b.get(i)))
    except Exception as e:
        res['error'] = str(e)[-600:]
    return res


def consts(ref, region, m64):
    """the work area's constants as the header gives them (a probe source beside the option units, built as ref)"""
    src = Path(ref['source']).parent / '__ocp_views_probe.c'
    src.write_text('#include "047_option.h"\n' + ''.join(
        'const unsigned long __dw2_ov_%d = (unsigned long)(%s);\n' % (k, e) for k, e in enumerate(CONSTS)))
    try:
        text, cxx, _ = m64_audit.preprocess(dict(ref, source=str(src)), region, m64=m64)
    finally:
        src.unlink()
    return probe_asm(text, m64, [], cxx)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--region', default='us')
    ap.add_argument('--jobs', type=int, default=6)
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    items = [i for i in pc_syntax.units_for(['game_c'], a.region)
             if '/047_option/' in str(i['unit']['source']).replace('\\', '/') or
             'ocp' in Path(i['unit']['source']).read_text(encoding='latin1', errors='replace')]
    # the constants: OptionInit's own text (it includes the whole header)
    ref = [i for i in items if Path(i['unit']['source']).name == 'OptionInit.c'][0]['unit']
    c32 = consts(ref, a.region, False)
    c64 = consts(ref, a.region, True)
    L0, LISTS, PACKETS, M0, M1 = (c32[i] for i in range(5))
    P0 = L0 + LISTS * 8
    PE = P0 + PACKETS * 96
    L64 = (L0 + 7) // 8 * 8
    P64 = L64 + LISTS * 16
    E64 = P64 + PACKETS * 104

    def mapped(f):
        if f < L0:
            return f
        if f == L0:
            return (L0, L64)
        if f < P0:
            return L64 + (f - L0) // 8 * 16 + (8 if (f - L0) % 8 else 0)
        if f < PE:
            b = (f - P0) % 96
            return P64 + (f - P0) // 96 * 104 + (b if b < 92 else b + 4)
        return E64 + (f - PE)

    print('region %s: lists at %#x (%d), pool %#x-%#x (%d), model block %#x-%#x; 64-bit: lists %#x, pool %#x, '
          'after %#x; OC_OFS in the 64-bit header: lists %#x, model block %#x-%#x'
          % (a.region, L0, LISTS, P0, PE, PACKETS, M0, M1, L64, P64, E64, c64[0], c64[3], c64[4]))
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(one, [(i['unit'], a.region) for i in items]))
    bad = errs = nviews = 0
    for r in res:
        if r.get('skip'):
            continue
        if r.get('error'):
            errs += 1
            print('ERROR %s: %s' % (Path(r['source']).name, r['error'][-300:].replace('\n', ' | ')))
            continue
        names = {v[0] for v in r['views']}
        nviews += len(names)
        for name, mb, f32, f64 in r['views']:
            if f32 is None or f64 is None:
                errs += 1
                print('ERROR %s %s.%s: no offset read (%s, %s)' % (Path(r['source']).name, name, mb, f32, f64))
                continue
            # the start of padding is no word the game reads: only the members after it are compared
            if mb.startswith(PADDING):
                continue
            want = mapped(f32)
            inblock = M0 <= f32 < M1
            if (f64 not in want if isinstance(want, tuple) else f64 != want) or inblock:
                want = want[-1] if isinstance(want, tuple) else want
                bad += 1
                print('%s %s.%s: 32-bit %#x, 64-bit %#x, map %#x%s' % (Path(r['source']).name, name, mb, f32, f64, want,
                                                                     ' (in the model block)' if inblock else ''))
            elif a.v:
                want = want[-1] if isinstance(want, tuple) else want
                print('ok %s %s.%s %#x -> %#x' % (Path(r['source']).name, name, mb, f32, f64))
    print('ocp_views %s: %d units, %d views, %d members off the map, %d errors'
          % (a.region, sum(1 for r in res if not r.get('skip')), nviews, bad, errs))
    sys.exit(1 if bad or errs else 0)


if __name__ == '__main__':
    main()
