#!/usr/bin/env python3
"""Native plan Step 9, 64-bit: what a 64-bit (x86-64) compile of the PC build would change (read-only, build guest).

    python3 tools/pc_port/m64_audit.py casts  --out DIR [--jobs 6]     pointer/integer conversions that truncate
    python3 tools/pc_port/m64_audit.py layout --out DIR [--jobs 6] [--region us]   types whose size or alignment moves

casts: every unit the PC link compiles in any of the five releases (each source once, in the first release that
builds it: jp, us, eu, fr, de), the data units included, and port/src, is preprocessed and rewritten as the PC
build does it (pc_syntax / pc_model / cxx_virtual) and compiled with -m64 -fsyntax-only (with --all-regions, in
every release that builds it, so that one release's own #if branches are seen too), keeping only the
diagnostics that a 32-bit pointer would not give: a pointer cast to a narrower integer, an integer cast to a
pointer from a narrower integer, and an implicit pointer/integer conversion. Each is one site (file, line, the
message, the line's text). The 32-bit build compiles the same text without any of them.

layout: like tools/pc_port/layout_audit.py (every structure, union and class defined at file scope in a unit,
sized by the unit's own EE compiler), with the PC side compiled for x86-64. DIR/layout64.json lists every type with
its EE size and alignment and its 64-bit ones, and whether it holds a pointer (its 64-bit size moved, or a member
declared with `*`).
"""
import argparse, collections, concurrent.futures as cf, json, re, struct, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/pc_port'))
import pc_syntax  # noqa: E402
import pc_model  # noqa: E402

REGIONS = ('jp', 'us', 'eu', 'fr', 'de')
import os  # noqa: E402
C_LOCALE = dict(os.environ, LC_ALL='C')     # ASCII quotes in the diagnostics
WARN = re.compile(r'^(.+?):(\d+):(?:\d+:)?\s*(?:warning|error): (.*?)(?: \[(-W[\w-]+|-fpermissive)\])?$')
KEEP = re.compile(r'cast (?:from|to) pointer (?:from|to) integer of different size|cast from .* to .* loses precision'
                  r'|makes (?:integer from pointer|pointer from integer) without a cast'
                  r'|initialization of .* from .* makes|int-conversion|pointer-to-int-cast|int-to-pointer-cast'
                  r'|initializer element is not (?:computable at load time|constant)')


class Args:
    cc, cxx, compile, extra_flag, region = 'gcc', 'g++', False, None, 'jp'


def preprocess(unit, region, m64=True):
    """(text, cxx) of the unit as the PC build compiles it (pc_model's data model, cxx_virtual for C++)."""
    a = Args()
    a.region = region
    src = pc_syntax.sdk_copy(unit)
    u = dict(unit, source=src, build=dict(unit['build'], include=list(unit['build'].get('include', [])) +
                                         [str(Path(unit['source']).parent)]))
    cmd, cxx = pc_syntax.command(u, a)
    mode_end = cmd.index('-w')
    pre = [cmd[0], '-m64' if m64 else '-m32', '-E'] + cmd[mode_end:]
    r = subprocess.run(pre, capture_output=True, text=True, encoding='latin1', cwd=str(ROOT))
    if r.returncode:
        raise RuntimeError('cpp: ' + r.stderr[-300:])
    text = pc_model.rewrite(r.stdout, pc_model.compiler_of(unit['build'].get('args')), cxx)
    if cxx:
        import cxx_virtual
        text = cxx_virtual.rewrite(text)
    return text, cxx, cmd


def cast_one(job):
    kind, unit, region = job
    res = dict(source=str(unit['source']), region=region, sites=[])
    try:
        if kind == 'port':
            src = Path(unit['source'])
            cmd = ['gcc', '-m64', '-fsyntax-only', '-fpermissive', '-nostdinc', '-I', str(ROOT / 'port/include'),
                   '-I', str(ROOT / 'include'), '-D', 'DW2_PLATFORM=1', '-D', 'DW2_REGION=1', '-msse2', str(src)]
            r = subprocess.run(cmd, capture_output=True, text=True, encoding='utf-8', errors='replace', cwd=str(ROOT), env=C_LOCALE)
        else:
            text, cxx, _ = preprocess(unit, region)
            with tempfile.NamedTemporaryFile('w', suffix='.ii' if cxx else '.i', delete=False, encoding='latin1') as f:
                f.write(text)
                name = f.name
            flags = pc_syntax.CXX_FLAGS if cxx else pc_syntax.C_FLAGS
            cmd = ['g++' if cxx else 'gcc', '-m64', '-fsyntax-only', '-x', 'c++-cpp-output' if cxx else 'cpp-output'] + \
                flags + ['-fpermissive', '-Wint-to-pointer-cast', name]
            r = subprocess.run(cmd, capture_output=True, text=True, encoding='utf-8', errors='replace', cwd=str(ROOT), env=C_LOCALE)
            Path(name).unlink()
        seen = set()
        for line in r.stderr.splitlines():
            m = WARN.match(line)
            if not m or not KEEP.search(line):
                continue
            f, ln, msg = m.group(1), int(m.group(2)), m.group(3)
            p = Path(f)
            if not p.is_absolute():
                p = (ROOT / p)
            try:
                rel = str(Path(os.path.abspath(p)).relative_to(ROOT))
            except ValueError:
                rel = f
            key = (rel, ln, msg)
            if key in seen:
                continue
            seen.add(key)
            res['sites'].append(dict(file=rel, line=ln, msg=msg))
        res['status'] = 'ok' if r.returncode == 0 else 'error'
        if r.returncode:
            res['error'] = '\n'.join(l for l in r.stderr.splitlines() if ': error:' in l)[:600]
    except Exception as e:
        res.update(status='error', error=str(e)[-400:])
    return res


def casts(a):
    import pc_link
    jobs, done = [], set()
    for r in REGIONS:
        for it in pc_link.link_items(r):
            p = os.path.abspath(it['unit']['source'])
            key = (p, r) if a.all_regions else p
            if key in done:
                continue
            done.add(key)
            jobs.append(('game', it['unit'], r))
    for p in sorted((ROOT / 'port/src').rglob('*.c')):
        jobs.append(('port', dict(source=p), 'us'))
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(cast_one, jobs))
    sites, texts = {}, {}
    for r in res:
        for s in r['sites']:
            k = (s['file'], s['line'])
            if k in sites:
                sites[k]['n'] += 1
                continue
            fp = ROOT / s['file']
            if fp not in texts:
                try:
                    texts[fp] = fp.read_text(encoding='latin1').split('\n')
                except OSError:
                    texts[fp] = []
            lines = texts[fp]
            text = lines[s['line'] - 1].strip() if 0 < s['line'] <= len(lines) else ''
            sites[k] = dict(s, text=text[:240], region=r['region'], n=1)
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    errs = [dict(source=r['source'], error=r.get('error')) for r in res if r['status'] == 'error']
    (out / 'casts64.json').write_text(json.dumps(dict(units=len(res), errors=errs, sites=sorted(
        sites.values(), key=lambda s: (s['file'], s['line']))), indent=1) + '\n')
    print('units:', len(res), ' compile errors:', len(errs), ' sites:', len(sites))
    c = collections.Counter(s['file'].split('/')[1] if s['file'].startswith('src/') else s['file'].split('/')[0]
                            for s in sites.values())
    print(' by area:', dict(c))


def elf64_values(path):
    d = path.read_bytes()
    shoff, = struct.unpack_from('<Q', d, 0x28)
    n, si = struct.unpack_from('<HH', d, 0x3c)
    secs = [struct.unpack_from('<IIQQQQIIQQ', d, shoff + 64 * i) for i in range(n)]
    out = {}
    for s in secs:
        if s[1] != 2:
            continue
        strtab = secs[s[6]]
        for i in range(s[5] // 24):
            nm, info, other, shndx, val, size = struct.unpack_from('<IBBHQQ', d, s[4] + 24 * i)
            name = d[strtab[4] + nm:d.index(b'\0', strtab[4] + nm)].decode('latin1')
            m = re.match(r'__dw2_lay_(\d+)$', name)
            if not m or shndx == 0 or shndx >= len(secs) or secs[shndx][1] == 8:
                continue
            out[int(m.group(1))] = struct.unpack_from('<II', d, secs[shndx][4] + val)
    return out


def layout_one(job):
    import layout_audit as L
    unit, region = job
    work = Path(tempfile.mkdtemp(prefix='lay64_'))
    res = dict(unit=unit['id'], source=str(unit['source']))
    try:
        pc_text, cxx, _ = preprocess(unit, region)
        ee = L.ee_text(unit, region)
        tags = sorted(L.toplevel_tags(ee) & L.toplevel_tags(pc_text))
        res['types'] = []
        if not tags:
            res['status'] = 'none'
            return res
        p = L.probe(tags, cxx)
        ev = L.elf_values(L.ee_compile(ee + p, unit, work), len(tags))
        src = work / ('pc.ii' if cxx else 'pc.i')
        src.write_text(pc_text + p, encoding='latin1')
        obj = work / 'pc64.o'
        flags = pc_syntax.CXX_FLAGS if cxx else pc_syntax.C_FLAGS
        r = subprocess.run(['g++' if cxx else 'gcc', '-m64', '-w', '-fpermissive', '-c', '-x',
                            'c++-cpp-output' if cxx else 'cpp-output'] + flags + [str(src), '-o', str(obj)],
                           capture_output=True, text=True)
        if r.returncode:
            raise RuntimeError('PC64 compile failed: ' + r.stderr[-400:])
        pv = elf64_values(obj)
        for k, (kind, name) in enumerate(tags):
            body = re.search(r'\b%s\s+%s\s*(?::[^{;()]*)?\{(.*?)\}' % (kind, re.escape(name)), ee, re.S)
            res['types'].append(dict(type='%s %s' % (kind, name), ee=ev.get(k), pc64=pv.get(k),
                                     star=bool(body and '*' in re.sub(r'/\*.*?\*/', '', body.group(1), flags=re.S))))
        res['status'] = 'ok'
    except Exception as e:
        res.update(status='error', error=str(e)[-500:])
    finally:
        for f in work.iterdir():
            f.unlink()
        work.rmdir()
    return res


def layout(a):
    items = pc_syntax.units_for(['game_c', 'game_cpp'], a.region)
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(layout_one, [(i['unit'], a.region) for i in items]))
    types = {}
    for r in res:
        for t in r.get('types', []):
            e = types.setdefault(t['type'], dict(type=t['type'], ee=set(), pc64=set(), star=False, units=[]))
            e['ee'].add(tuple(t['ee'] or ()))
            e['pc64'].add(tuple(t['pc64'] or ()))
            e['star'] |= t['star']
            e['units'].append(Path(r['source']).name)
    rows = []
    for e in types.values():
        rows.append(dict(type=e['type'], ee=sorted(e['ee']), pc64=sorted(e['pc64']), star=e['star'],
                         moved=e['ee'] != e['pc64'], units=sorted(set(e['units']))))
    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    errs = [dict(unit=r['unit'], error=r.get('error')) for r in res if r['status'] == 'error']
    (out / 'layout64.json').write_text(json.dumps(dict(region=a.region, units=len(res), errors=errs,
                                                       types=sorted(rows, key=lambda r: r['type'])), indent=1) + '\n')
    print('units:', len(res), ' errors:', len(errs), ' types:', len(rows), ' moved in 64-bit:',
          sum(r['moved'] for r in rows), ' with a pointer member:', sum(r['star'] for r in rows))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('mode', choices=('casts', 'layout'))
    ap.add_argument('--out', required=True)
    ap.add_argument('--jobs', type=int, default=6)
    ap.add_argument('--region', default='us')
    ap.add_argument('--all-regions', action='store_true',
                    help='casts: compile each source in every release that builds it (its own #if branches)')
    a = ap.parse_args()
    casts(a) if a.mode == 'casts' else layout(a)


if __name__ == '__main__':
    main()
