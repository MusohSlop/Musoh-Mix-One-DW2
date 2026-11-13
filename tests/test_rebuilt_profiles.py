#!/usr/bin/env python3
"""The rebuilt-from-source profiles are explicit, pinned and non-default.

Probes only (not game-function claims), see status/toolchain_b.md:
- 2.9-ee-990721-divnop: a float divide is "nop; nop; div.s"; the preserved 990721 cc1 emits a bare div.s.
- 2.9-ee-990721-shortloop: a 3-insn counted loop is padded by cc1 with NOPs before the counter update;
  the preserved 990721 cc1 leaves it to the assembler (NOPs right before the back branch).
- 2.9-ee-991111-01-swap: "(float)x; return" ends "mtc1; jr ra; cvt.s.w" (cvt.s.w swapped into the
  delay slot); the preserved 991111a assembler leaves "mtc1; cvt.s.w; jr ra; nop".
- An executable that differs from its pinned SHA-256 is refused.
"""
from pathlib import Path
import json, os, struct, subprocess, sys, tempfile
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from check import Elf
from mips_reloc import section_name

COMPILE = ROOT / 'tools/ee-gcc/compile.py'
TOOLCHAIN = Path(os.environ.get('DW2_EE_TOOLCHAIN', ROOT / 'tools/ee-gcc')).resolve()
NOP, DIV_S = 0, 0x46000003  # div.s with any registers: (w & 0xffe0003f) == DIV_S
passed = []


def words(path):
    obj = Elf(path)
    text = next(i for i in range(len(obj.sections)) if section_name(obj, i) == '.text')
    return [w for w, in struct.iter_unpack('<I', obj.section_bytes(text))]


def build(folder, name, source, *flags):
    c = folder / (name + '.c'); c.write_text(source); o = folder / (name + '.o')
    subprocess.run([sys.executable, str(COMPILE), str(c), '-o', str(o), '--small-data', '8', *flags], check=True)
    return words(o)


with tempfile.TemporaryDirectory(prefix='dw2-rebuilt-') as folder:
    p = Path(folder)
    div = 'float probe_div(float a, float b) { return a / b; }\n'
    for label, cv, prefixed in (('990721', '2.9-ee-990721', False), ('divnop', '2.9-ee-990721-divnop', True)):
        w = build(p, 'div_' + label, div, '--compiler-version', cv, '--assembler-version', '2.9-ee-991111a')
        i = next(k for k, x in enumerate(w) if x & 0xffe0003f == DIV_S)
        assert (w[i - 2:i] == [NOP, NOP]) == prefixed, [hex(x) for x in w]
    passed.append('div.s: 990721 bare, 990721-divnop "nop; nop; div.s"')

    loop = 'extern long gTab[25];\nvoid probe_loop(long v) { int i; long *p = gTab; for (i = 24; i >= 0; i--, p++) *p = v; }\n'
    layout = {}
    for label, cv in (('990721', '2.9-ee-990721'), ('shortloop', '2.9-ee-990721-shortloop')):
        w = build(p, 'loop_' + label, loop, '--compiler-version', cv, '--assembler-version', '2.9-ee-991111a')
        b = next(k for k, x in enumerate(w) if x >> 26 == 1 and (x >> 16) & 31 == 1 and x & 0x8000)  # bgez back branch
        layout[label] = ''.join('N' if x == NOP else 'I' for x in w[b - 4:b])
    assert layout == {'990721': 'INNN', 'shortloop': 'NNNI'}, layout
    passed.append('short loop: 990721 + as991111a pads before the branch, 990721-shortloop pads before the counter update')

    conv = 'float probe_cvt(int x) { return (float)x; }\n'
    tail = {}
    for label, av in (('991111a', '2.9-ee-991111a'), ('swap', '2.9-ee-991111-01-swap')):
        w = build(p, 'cvt_' + label, conv, '--compiler-version', '2.9-ee-990721', '--assembler-version', av)
        tail[label] = [hex(x) for x in w if x][-3:]
    assert tail['991111a'][-1] == '0x3e00008' and tail['swap'][-2] == '0x3e00008' and tail['swap'][-1] == tail['991111a'][-2], tail
    passed.append('branch swap: as991111a "cvt.s.w; jr ra; nop", 991111-01-swap "jr ra; cvt.s.w"')

    # Altered executables are refused by their SHA-256 pins.
    fake = p / 'tools'; (fake / 'ee-gcc').mkdir(parents=True)
    for name in os.listdir(TOOLCHAIN):
        (fake / 'ee-gcc' / name).symlink_to(TOOLCHAIN / name)
    for rel, flags in (('ee-gcc2.9-990721-shortloop/lib/gcc-lib/ee/2.9-ee-990721/cc1', ['--compiler-version', '2.9-ee-990721-shortloop']),
                       ('ee-gcc2.9-991111-01-swap/ee/bin/as', ['--assembler-version', '2.9-ee-991111-01-swap'])):
        bad = fake / 'ee-gcc-variants' / rel; bad.parent.mkdir(parents=True, exist_ok=True)
        raw = bytearray((TOOLCHAIN.parent / 'ee-gcc-variants' / rel).read_bytes()); raw[-1] ^= 1
        bad.write_bytes(raw); bad.chmod(0o755)
        c = p / 'refuse.c'; c.write_text('int probe(void) { return 0; }\n'); o = p / 'refuse.o'; o.unlink(missing_ok=True)
        r = subprocess.run([sys.executable, str(COMPILE), str(c), '-o', str(o), *flags],
                           env=dict(os.environ, DW2_EE_TOOLCHAIN=str(fake / 'ee-gcc')), capture_output=True, text=True)
        assert r.returncode != 0 and 'pinned SHA-256' in r.stderr and not o.exists(), r
    passed.append('altered rebuilt cc1 and gas refused by their SHA-256 pins')
print(json.dumps({'passed': len(passed), 'tests': passed}))
