#!/usr/bin/env python3
"""Rewrite 128-bit zero stores `x = 0` as `x = (T){0}` where the PC compile rejects them (PC port phase 2).

    python3 tools/pc_port/zero128_fix.py sites SRC... > sites.json        (build guest: find the sites with GCC)
    python3 tools/pc_port/zero128_fix.py apply sites.json                  (this checkout: rewrite them)

The EE's 128-bit integer becomes a 16-byte vector on the PC (-D TI=V4SI), which a scalar 0 cannot be assigned
to. `(T){0}` compiles to the same EE code as `= 0` (2.9-ee-990721, 991111, 991111-01, checked) and is a vector
zero on the PC, so one spelling serves both and needs no #if (legacy sources are not preprocessed). Only the
exact sites GCC reports are changed. After `apply`, legacy sources need their source_sha256 refreshed in
config/units.json (done here), and the PS2 proof must be rerun.
"""
import hashlib, json, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def sites(srcs):
    sys.path.insert(0, str(ROOT / 'tools'))
    sys.path.insert(0, str(ROOT / 'tools/pc_port'))
    import pc_syntax
    out = set()
    want = {str(Path(s).resolve()) for s in srcs}
    items = [i for g in (['game_c', 'game_cpp'], ['library']) for i in pc_syntax.units_for(g, 'us')]
    for it in items:
        if str(Path(it['unit']['source']).resolve()) not in want:
            continue
        class A:
            cc, cxx, region, extra_flag, compile, model = 'gcc', 'g++', 'us', None, False, False
        unit = it['unit']
        src = pc_syntax.sdk_copy(unit)
        if src != Path(unit['source']):
            unit = dict(unit, source=src)
        cmd, cxx = pc_syntax.command(unit, A)
        r = subprocess.run(cmd + ['-fno-diagnostics-show-caret', '-fdiagnostics-column-unit=byte'], capture_output=True, text=True)
        for l in r.stderr.splitlines():
            m = re.match(r"(.*?):(\d+):(\d+): error: incompatible types when assigning to type .(\w+). ", l)
            if m:
                out.add((str(Path(m.group(1)).resolve().relative_to(ROOT)), int(m.group(2)), int(m.group(3)), m.group(4)))
    print(json.dumps(sorted(out)))


def apply(path):
    by = {}
    for f, l, c, t in json.loads(Path(path).read_text()):
        by.setdefault(f.replace('\\', '/'), []).append((l, c, t))
    rx = re.compile(r'=\s*0(?=\s*[;,)])')
    changed = []
    for f, lst in by.items():
        p = ROOT / f
        lines = p.read_bytes().decode('latin1').split('\n')
        for l, c, t in sorted(lst, key=lambda x: (x[0], -x[1])):
            s = lines[l - 1]
            m = rx.search(s, max(0, c - 2))
            if not m and len(rx.findall(s)) == 1:      # a column counted in display units (tabs)
                m = rx.search(s)
            if not m:
                raise SystemExit('no zero store at %s:%d:%d' % (f, l, c))
            k = m.end() - 1
            lines[l - 1] = s[:k] + '(%s){0}' % t + s[k + 1:]
        p.write_bytes('\n'.join(lines).encode('latin1'))
        changed.append(f)
    units = ROOT / 'config/units.json'
    doc = json.loads(units.read_text())
    n = 0
    for u in doc['units']:
        src = 'src/legacy/slot-%s/%s' % (u['slot'], u['source'])
        if src in changed:
            u['source_sha256'] = hashlib.sha256((ROOT / src).read_bytes()).hexdigest()
            n += 1
    if n:
        units.write_text(json.dumps(doc, indent=1) + '\n', newline='\n')
    print('rewrote %d sites in %d files; %d legacy hashes refreshed' % (sum(len(v) for v in by.values()), len(changed), n))


if __name__ == '__main__':
    if sys.argv[1] == 'sites':
        sites(sys.argv[2:])
    else:
        apply(sys.argv[2])
