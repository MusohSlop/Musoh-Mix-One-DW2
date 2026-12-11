#!/usr/bin/env python3
"""Are two pc_link.py builds the same program? (build guest)

    python3 tools/pc_port/obj_compare.py A_LINK_DIR B_LINK_DIR [--jobs 6]

Compares every object of the two links (objects.txt, the same units in the same order) with its debug information
stripped: the code with its relocations and every section's contents (objcopy --strip-debug; objdump -dr -s), and
the generated files the hosts link with (aliases.ld, aliases_inner.ld, pc.ld, link_flags.txt). Prints the objects
that differ (first lines of the difference) and a count. A change that must leave the 32-bit program as it is
(native plan section 13, "64-bit": the -m64 switch) is proven so.
"""
import argparse, concurrent.futures as cf, difflib, os, subprocess, sys, tempfile
from pathlib import Path


def text(obj, tmp):
    fd, s = tempfile.mkstemp(suffix='.o', dir=tmp)
    os.close(fd)
    s = Path(s)
    r = subprocess.run(['objcopy', '--strip-debug', obj, str(s)], capture_output=True, text=True)
    if r.returncode:
        return 'objcopy failed: ' + r.stderr
    out = subprocess.run(['objdump', '-dr', '-s', str(s)], capture_output=True, text=True).stdout
    s.unlink()
    return '\n'.join(l for l in out.splitlines() if not l.startswith(str(s)) and 'file format' not in l)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('a')
    ap.add_argument('b')
    ap.add_argument('--jobs', type=int, default=6)
    a = ap.parse_args()
    A, B = Path(a.a), Path(a.b)

    def objects(d):
        """objects.txt's paths, in this folder (a link folder may have been moved: its last object is port/stubs.o)"""
        objs = (d / 'objects.txt').read_text().split()
        was = Path(objs[-1]).parent.parent
        return [str(d / Path(o).relative_to(was)) if Path(o).is_relative_to(was) else o for o in objs]
    oa, ob = objects(A), objects(B)
    na, nb = [Path(x).name for x in oa], [Path(x).name for x in ob]
    if na != nb:
        print('objects.txt: the links have other objects or another order (%d against %d); only in the first: %s; '
              'only in the second: %s' % (len(oa), len(ob), sorted(set(na) - set(nb))[:10], sorted(set(nb) - set(na))[:10]))
    by_b = dict(zip(nb, ob))
    pairs = [(x, by_b[n]) for n, x in zip(na, oa) if n in by_b]       # (the objects both links have, by name)
    tmp = tempfile.mkdtemp(prefix='objcmp_')

    def one(p):
        x, y = p
        tx, ty = text(x, tmp), text(y, tmp)
        if tx == ty:
            return None
        d = list(difflib.unified_diff(tx.splitlines(), ty.splitlines(), lineterm='', n=0))
        return (Path(x).name, d[2:8])
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        diffs = [r for r in ex.map(one, pairs) if r]
    for name in ('aliases.ld', 'aliases_inner.ld', 'pc.ld', 'link_flags.txt', 'stubs.c', 'abi_shims.c',
                 'dtor_shims.c', 'game_ctors.c'):
        fa, fb = A / name, B / name
        if fa.exists() != fb.exists() or (fa.exists() and fa.read_text() != fb.read_text()):
            diffs.append((name, ['(the file differs)']))
    for name, d in diffs:
        print('DIFFERS', name)
        for l in d:
            print('   ', l[:160])
    print('%d of %d objects identical (debug information stripped)%s' % (
        len(pairs) - sum(1 for n, d in diffs if n.endswith('.o')), len(pairs),
        '' if not diffs else '; %d differ' % len(diffs)))
    os.rmdir(tmp)
    sys.exit(1 if diffs else 0)


if __name__ == '__main__':
    main()
