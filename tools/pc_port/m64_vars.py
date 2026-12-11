#!/usr/bin/env python3
"""Native plan Step 9, 64-bit: every view of one global's bytes, unit by unit (read-only, build guest).

    python3 tools/pc_port/m64_vars.py --var maindata:0x3e30:0x3e34 [--var NAME:LO:HI ...] [--region us ...]
                                      [--min-size N [--exact]] [--jobs 6] [--only SUBSTR ...]

Every game unit the PC link builds for the region is preprocessed as the PC build does it (m64_audit.preprocess)
and compiled -m32 with debug information. For each variable named with --var (a definition or an extern
declaration), the leaves of its type that overlap [LO, HI) are printed with their 32-bit offset, size and kind
(ptr, ptrs, data, array), and whether the unit's text uses the name at all. A view reached by a cast
(`(T *)&maindata`, `maindata + 0x3e30`) has no variable of that type: --min-size N also prints every file-scope
aggregate of the unit whose 32-bit size is at least N (with --exact: is N, the views of a record such as the
army table's 0x50-byte group) with a leaf over [LO, HI) (judge those by hand), and the
text lines that name the variable next to a number in [LO, HI) are printed as `text`.
"""
import argparse, concurrent.futures as cf, re, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import pc_syntax  # noqa: E402
import m64_audit  # noqa: E402
import m64_views as mv  # noqa: E402


def dwarf32(text, cxx, work):
    src = work / ('v.ii' if cxx else 'v.i')
    src.write_text(text, encoding='latin1')
    obj = work / 'v.o'
    flags = pc_syntax.CXX_FLAGS if cxx else pc_syntax.C_FLAGS
    cmd = ['g++' if cxx else 'gcc', '-m32', '-malign-double', '-w', '-fpermissive', '-g', '-gdwarf-4',
           '-fno-eliminate-unused-debug-types', '-O0', '-c', '-x', 'c++-cpp-output' if cxx else 'cpp-output'] + \
        flags + [str(src), '-o', str(obj)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError('compile failed: ' + r.stderr[-300:])
    r = subprocess.run(['readelf', '--debug-dump=info', str(obj)], capture_output=True, text=True, encoding='latin1')
    return mv.parse_dwarf(r.stdout)


def leaves_of(dies, t):
    out = []
    mv.put_type(dies, t, 0, '', out, 0)
    return out


def over(leaves, lo, hi):
    return [(p, o, s, k) for p, o, s, k in leaves if s and o < hi and lo < o + s]


def one(job):
    unit, region, wants, min_size, exact = job
    work = Path(tempfile.mkdtemp(prefix='mv_'))
    rows = []
    try:
        text, cxx, _ = m64_audit.preprocess(unit, region, m64=False)
        names = {n for n, _, _ in wants}
        if not any(re.search(r'\b%s\b' % re.escape(n), text) for n in names) and not min_size:
            return rows
        dies = dwarf32(text, cxx, work)
        for off, d in dies.items():
            if d['tag'] != 'DW_TAG_variable':
                continue
            nm = mv.aname(d)
            for n, lo, hi in wants:
                if nm != n:
                    continue
                t = mv.strip_type(dies, mv.aref(d))
                for p, o, s, k in over(leaves_of(dies, t), lo, hi):
                    rows.append(('var', n, p, o, s, k))
        if min_size:
            for name, v in mv.types_of(dies).items():
                if v['size'] < min_size or (exact and v['size'] != min_size):
                    continue
                for n, lo, hi in wants:
                    for p, o, s, k in over(v['leaves'], lo, hi):
                        rows.append(('type', name, p, o, s, k))
        for i, line in enumerate(text.splitlines()):
            for n, lo, hi in wants:
                if not re.search(r'\b%s\b' % re.escape(n), line):
                    continue
                for m in re.finditer(r'\b(0x[0-9a-fA-F]+|\d+)\b', line):
                    v = int(m.group(1), 0)
                    if lo <= v < hi:
                        rows.append(('text', n, line.strip()[:160], v, 0, ''))
                        break
    except Exception as e:
        rows.append(('error', '', str(e)[-200:], 0, 0, ''))
    finally:
        for f in work.iterdir():
            f.unlink()
        work.rmdir()
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--var', action='append', required=True, help='NAME:LO:HI')
    ap.add_argument('--region', nargs='*', default=['us'])
    ap.add_argument('--min-size', type=lambda s: int(s, 0), default=0)
    ap.add_argument('--exact', action='store_true', help='--min-size is the exact 32-bit size of the types listed')
    ap.add_argument('--jobs', type=int, default=6)
    ap.add_argument('--only', nargs='*')
    a = ap.parse_args()
    wants = []
    for v in a.var:
        n, lo, hi = v.split(':')
        wants.append((n, int(lo, 0), int(hi, 0)))
    for region in a.region:
        items = pc_syntax.units_for(['game_c', 'game_cpp'], region)
        if a.only:
            items = [i for i in items if any(s in str(i['unit']['source']) for s in a.only)]
        with cf.ThreadPoolExecutor(a.jobs) as ex:
            res = list(ex.map(one, [(i["unit"], region, wants, a.min_size, a.exact) for i in items]))
        for i, rows in zip(items, res):
            src = str(i['unit']['source']).replace(str(ROOT) + '/', '')
            for kind, n, p, o, s, k in sorted(set(rows), key=lambda r: (r[0], r[1], r[3], r[2])):
                if kind == 'text':
                    print('%s %s text %s  %s' % (region, src, n, p))
                elif kind == 'error':
                    print('%s %s error %s' % (region, src, p))
                else:
                    print('%s %s %s %s %s 0x%x %d %s' % (region, src, kind, n, p or '<whole>', o, s, k))


if __name__ == '__main__':
    main()
