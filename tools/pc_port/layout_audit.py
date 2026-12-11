#!/usr/bin/env python3
"""PC port phase 2: compare structure layouts between the EE build and the PC build (build guest).

    python3 tools/pc_port/layout_audit.py --out DIR [--region jp] [--jobs 10] [--data] [--limit N]

For every unit pc_syntax.py selects, the source is preprocessed twice: as the PS2 build does it (cc.py's cpp for
units with directives, the raw text for the others) and as the PC build does it (host gcc -E plus
pc_model.rewrite). Every struct, union and class *defined at file scope in both* gets a probe appended,
`int __dw2_lay_K[2] = { sizeof(T), __alignof__(T) };`. The EE text is compiled with the unit's own EE
compiler (tools/ee-gcc/compile.py with its sidecar flags), the PC text with the host compiler (-m32
-malign-double), and the two values are read back from each object's symbol table and data.
DIR/summary.json lists every type whose size or alignment differs, by unit. A probe that fails to compile
on either side is reported as such, never as equal.
"""
import argparse, collections, concurrent.futures as cf, json, os, re, struct, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import verify_all  # noqa: E402
import pc_model  # noqa: E402
import pc_syntax  # noqa: E402

TAG = re.compile(r'\b(struct|union|class)\s+([A-Za-z_]\w*)\s*(?::[^{;()]*)?\{')


def strip_strings(t):
    return re.sub(r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'', '""', t)


def toplevel_tags(text):
    """Tags defined at brace depth 0 (not inside a function, namespace or other type), not templates."""
    t = strip_strings(re.sub(r'^\s*#.*$', '', text, flags=re.M))
    depth_at = []
    depth, last = 0, 0
    marks = []
    for m in re.finditer(r'[{}]', t):
        marks.append((m.start(), m.group()))
    found = set()
    di = 0
    for m in TAG.finditer(t):
        while di < len(marks) and marks[di][0] < m.start():
            depth += 1 if marks[di][1] == '{' else -1
            di += 1
        if depth != 0:
            continue
        before = t[max(0, m.start() - 40):m.start()]
        if re.search(r'template\s*<[^>]*>\s*$', before):
            continue
        found.add((m.group(1), m.group(2)))
    return found


def probe(tags, cxx):
    lines = ['']
    for k, (kind, name) in enumerate(tags):
        lines.append('int __dw2_lay_%d[2] = { sizeof(%s %s), __alignof__(%s %s) };' % (k, kind, name, kind, name))
    return '\n'.join(lines) + '\n'


def elf_values(path, count):
    """{k: (size, align)} of the __dw2_lay_k arrays in an ELF32 little-endian object."""
    d = path.read_bytes()
    shoff, = struct.unpack_from('<I', d, 0x20)
    n, si = struct.unpack_from('<HH', d, 0x30)
    secs = [struct.unpack_from('<10I', d, shoff + 40 * i) for i in range(n)]
    out = {}
    for s in secs:
        if s[1] != 2:
            continue
        strtab = secs[s[6]]
        for i in range(s[5] // 16):
            nm, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', d, s[4] + 16 * i)
            name = d[strtab[4] + nm:d.index(b'\0', strtab[4] + nm)].decode('latin1')
            m = re.match(r'__dw2_lay_(\d+)$', name)
            if not m or shndx == 0 or shndx >= len(secs):
                continue
            sec = secs[shndx]
            if sec[1] == 8:
                continue
            a, b = struct.unpack_from('<II', d, sec[4] + val)
            out[int(m.group(1))] = (a, b)
    return out


def ee_text(unit, region):
    b = unit['build']
    src = Path(unit['source'])
    if b.get('tool') == 'sdk':
        src = pc_syntax.sdk_copy(unit)
    text = src.read_text(encoding='latin1')
    if b.get('tool') in ('cc', 'sdk') or verify_all.DIRECTIVE.search(text):
        cmd = ['cpp', '-P', '-undef', '-nostdinc', '-I', str(ROOT / 'include'), '-I', str(Path(unit['source']).parent)]
        for d in b.get('include', []):
            cmd += ['-I', d]
        for d in b.get('defines', []):
            cmd.append('-D' + d)
        if region != 'jp':
            cmd.append('-D' + json.loads((ROOT / f'config/regions/{region}/region.json').read_text())['define'])
        cmd.append(str(src))
        r = subprocess.run(cmd, capture_output=True, text=True, encoding='latin1')
        if r.returncode:
            raise RuntimeError('EE cpp failed: ' + r.stderr[-300:])
        text = r.stdout
    return text


def ee_compile(text, unit, work):
    b = unit['build']
    args = [a for a in b.get('args', [])]
    cxx = Path(unit['source']).suffix in ('.cpp', '.cc') or 'c++' in args or '--language=c++' in args
    src = work / ('ee.ii' if cxx else 'ee.c')   # compile.py compiles the text as given (no cpp)
    src.write_text(text, encoding='latin1')
    obj = work / 'ee.o'
    cmd = [sys.executable, str(ROOT / 'tools/ee-gcc/compile.py'), str(src), '-o', str(obj)] + args
    if cxx and not any(a in ('c++', '--language=c++') for a in args):
        cmd += ['--language', 'c++']
    env = dict(os.environ)
    env.setdefault('DW2_EE_TOOLCHAIN', str(ROOT / 'tools/ee-gcc'))
    r = subprocess.run(cmd, capture_output=True, text=True, env=env, cwd=str(work))
    if r.returncode or not obj.exists():
        raise RuntimeError('EE compile failed: ' + (r.stderr or r.stdout)[-400:])
    return obj


def pc_compile(text, cxx, work, cc, cxxc):
    src = work / ('pc.ii' if cxx else 'pc.i')
    src.write_text(text, encoding='latin1')
    obj = work / 'pc.o'
    flags = pc_syntax.CXX_FLAGS if cxx else pc_syntax.C_FLAGS
    cmd = [cxxc if cxx else cc, '-m32', '-malign-double', '-w', '-c', '-x', 'c++-cpp-output' if cxx else 'cpp-output'] + \
        flags + [str(src), '-o', str(obj)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError('PC compile failed: ' + r.stderr[-400:])
    return obj


def audit_one(item, args):
    unit = item['unit']
    work = Path(tempfile.mkdtemp(prefix='lay_'))
    res = dict(unit=unit['id'], source=str(unit['source']))
    try:
        cmd, cxx = pc_syntax.command(dict(unit, source=pc_syntax.sdk_copy(unit),
                                          build=dict(unit['build'], include=list(unit['build'].get('include', [])) +
                                                     [str(Path(unit['source']).parent)])), args)
        mode_end = cmd.index('-w')
        r = subprocess.run(cmd[:2] + ['-E'] + cmd[mode_end:], capture_output=True, text=True, encoding='latin1')
        if r.returncode:
            raise RuntimeError('PC cpp failed: ' + r.stderr[-300:])
        pc_text = (pc_model.rewrite(r.stdout, pc_model.compiler_of(unit['build'].get('args')), cxx) if args.use_model
                   else r.stdout)
        if cxx and args.use_model:
            import cxx_virtual             # as the PC build compiles it: GCC 2.9's object model
            pc_text = cxx_virtual.rewrite(pc_text)
        ee = ee_text(unit, args.region)
        tags = sorted(toplevel_tags(ee) & toplevel_tags(pc_text))
        res['types'] = len(tags)
        if not tags:
            res['status'] = 'none'
            return res
        p = probe(tags, cxx)
        ev = elf_values(ee_compile(ee + p, unit, work), len(tags))
        pv = elf_values(pc_compile(pc_text + p, cxx, work, args.cc, args.cxx), len(tags))
        diffs = []
        for k, (kind, name) in enumerate(tags):
            if k not in ev or k not in pv:
                diffs.append(dict(type='%s %s' % (kind, name), ee=ev.get(k), pc=pv.get(k), note='missing value'))
            elif ev[k] != pv[k]:
                diffs.append(dict(type='%s %s' % (kind, name), ee=ev[k], pc=pv[k]))
        res.update(status='differ' if diffs else 'same', diffs=diffs)
    except Exception as e:
        res.update(status='error', error=str(e)[-500:])
    finally:
        for f in work.iterdir():
            f.unlink()
        work.rmdir()
    return res


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', required=True)
    ap.add_argument('--region', default='jp')
    ap.add_argument('--jobs', type=int, default=10)
    ap.add_argument('--limit', type=int)
    ap.add_argument('--data', action='store_true')
    ap.add_argument('--cc', default='gcc')
    ap.add_argument('--cxx', default='g++')
    ap.add_argument('--no-model', dest='use_model', action='store_false',
                    help='compare against the PC compiler without pc_model (and with -malign-double still on)')
    a = ap.parse_args()
    a.compile, a.extra_flag, a.model = False, None, True
    items = pc_syntax.units_for(['game_c', 'game_cpp'], a.region)
    if a.data:
        for p in sorted((ROOT / 'src').rglob('_data.c')):
            side = json.loads(p.with_name('_data.unit.json').read_text())
            items.append(dict(unit=dict(id='data:' + str(p.relative_to(ROOT)), source=p,
                                        build=dict(tool='cc', args=side.get('compile', []))), group='data'))
    if a.limit:
        items = items[:a.limit]
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(lambda i: audit_one(i, a), items))
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    (out / 'summary.json').write_text(json.dumps(dict(region=a.region, units=res), indent=1) + '\n')
    c = collections.Counter(r['status'] for r in res)
    print('units:', len(res), dict(c), ' types probed:', sum(r.get('types', 0) for r in res))
    by = collections.Counter()
    for r in res:
        for d in r.get('diffs', []):
            by[(d['type'], tuple(d['ee'] or ()), tuple(d['pc'] or ()))] += 1
    print('distinct differing types:', len(by))
    for (t, e, p), n in by.most_common(40):
        print(f'  {n:4} {t}: EE {e} PC {p}')
    errs = collections.Counter(r['error'].split(':')[0] for r in res if r['status'] == 'error')
    print('errors:', dict(errs))


if __name__ == '__main__':
    main()
