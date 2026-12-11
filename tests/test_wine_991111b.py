#!/usr/bin/env python3
"""The 991111b/r4 Windows profiles are explicit, pinned, non-default and combine with the QEMU tools.

Probes only (not game-function claims):
  * the compile.py pins equal tools/ee-gcc-variants/PROVENANCE-991111b-r4.json and the files on disk;
  * cc1.exe, as.exe and Ps2EeAs.exe run under wine, alone and mixed with the 990721 frontend and
    the 991111a assembler;
  * a short reorder-mode loop is padded by as 991111b exactly as by as 991111a (NOPs before the
    back branch), and left unpadded by the default 991111 assembler;
  * the default profile is unchanged by the explicit 991111b choices (same object as before);
  * an altered as.exe is refused by its SHA-256 pin, and no object is written.
Skipped (exit 0, "skipped") when wine is not installed.
"""
from pathlib import Path
import hashlib, importlib.util, json, os, shutil, struct, subprocess, sys, tempfile
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from check import Elf
from mips_reloc import section_name

COMPILE = ROOT / 'tools/ee-gcc/compile.py'
SOURCE = '/* Assembler probe only. */\nvoid clear_probe(long *p, int n) { while (n-- > 0) *p++ = 0; }\n'
passed = []
if not shutil.which('wine'):
    print(json.dumps({'skipped': 'wine not installed'}))
    sys.exit(0)

spec = importlib.util.spec_from_file_location('compile_py', COMPILE)
compile_py = importlib.util.module_from_spec(spec); spec.loader.exec_module(compile_py)
provenance = json.loads((ROOT / 'tools/ee-gcc-variants/PROVENANCE-991111b-r4.json').read_text())
pinned = {t['path']: t['sha256'] for t in provenance['tools']}
variant = ROOT / 'tools/ee-gcc-variants' / compile_py.WINE_VARIANT
for relative, digest in compile_py.WINE_TOOLS.values():
    path = 'tools/ee-gcc-variants/%s/%s' % (compile_py.WINE_VARIANT, relative)
    assert pinned[path] == digest, path
    assert hashlib.sha256((variant / relative).read_bytes()).hexdigest() == digest, path
passed.append('compile.py pins == PROVENANCE-991111b-r4.json == files (%d tools)' % len(compile_py.WINE_TOOLS))


def text_words(path):
    obj = Elf(path)
    text = next(i for i in range(len(obj.sections)) if section_name(obj, i) == '.text')
    return [w for w, in struct.iter_unpack('<I', obj.section_bytes(text))]


def build(folder, label, *extra):
    o = folder / (label + '.o')
    subprocess.run([sys.executable, str(COMPILE), str(folder / 'probe.c'), '-o', str(o), '--small-data', '8', *extra],
                   check=True, capture_output=True)
    return text_words(o)


with tempfile.TemporaryDirectory(prefix='dw2-wine991111b-') as folder:
    p = Path(folder); (p / 'probe.c').write_text(SOURCE)
    old = {}
    for cc in ('2.9-ee-990721', '2.9-ee-991111b-r4'):
        for asv in ('2.9-ee-991111', '2.9-ee-991111a', '2.9-ee-991111b', 'sn-ps2eeas'):
            old[cc, asv] = build(p, '%s_%s' % (cc, asv), '--compiler-version', cc, '--assembler-version', asv)
    passed.append('all 8 combinations of {990721, 991111b-r4} cc1 x {991111, 991111a, 991111b, sn-ps2eeas} build')
    # 990721 leaves the 4-word loop short: as 991111a and 991111b pad it identically, the default does not.
    assert old['2.9-ee-990721', '2.9-ee-991111b'] == old['2.9-ee-990721', '2.9-ee-991111a']
    assert old['2.9-ee-990721', '2.9-ee-991111b'].count(0) > old['2.9-ee-990721', '2.9-ee-991111'].count(0)
    passed.append('as 991111b pads the 990721 short loop exactly like as 991111a; the default as does not')
    # The 991111b/r4 frontend already lengthens the loop itself, so every 2.9 GNU assembler agrees.
    assert old['2.9-ee-991111b-r4', '2.9-ee-991111'] == old['2.9-ee-991111b-r4', '2.9-ee-991111b'] == old['2.9-ee-991111b-r4', '2.9-ee-991111a']
    passed.append('991111b/r4 cc1 output assembles identically with as 991111, 991111a and 991111b')
    # Defaults are untouched by the new choices.
    default = build(p, 'default')
    assert default == build(p, 'explicit', '--compiler-version', '2.9-ee-991111', '--assembler-version', '2.9-ee-991111')
    passed.append('default profile == explicit 991111/991111')
    # An altered as.exe must be refused.
    fake = p / 'tools'; (fake / 'ee-gcc').mkdir(parents=True)
    for name in os.listdir(ROOT / 'tools/ee-gcc'):
        (fake / 'ee-gcc' / name).symlink_to(ROOT / 'tools/ee-gcc' / name)
    relative = compile_py.WINE_TOOLS['as'][0]
    bad = fake / 'ee-gcc-variants' / compile_py.WINE_VARIANT / relative; bad.parent.mkdir(parents=True)
    raw = bytearray((variant / relative).read_bytes()); raw[-1] ^= 1
    bad.write_bytes(raw); bad.chmod(0o755)
    env = dict(os.environ, DW2_EE_TOOLCHAIN=str(fake / 'ee-gcc'))
    r = subprocess.run([sys.executable, str(COMPILE), str(p / 'probe.c'), '-o', str(p / 'bad.o'), '--assembler-version', '2.9-ee-991111b'],
                       env=env, capture_output=True, text=True)
    assert r.returncode != 0 and 'pinned SHA-256' in r.stderr and not (p / 'bad.o').exists(), r
    passed.append('altered as.exe refused by its SHA-256 pin')
print(json.dumps({'passed': len(passed), 'tests': passed}))
