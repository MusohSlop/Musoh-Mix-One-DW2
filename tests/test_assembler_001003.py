#!/usr/bin/env python3
"""The 2.10-ee-001003-1 assembler profile is explicit, pinned and non-default.

Encoding probe only (not a game-function claim): VSQRT Q,vf1x is 0x4a2103bd
with --assembler-version 2.10-ee-001003-1 and 0x4a0103bd with the unchanged
default 991111 assembler. A toolchain whose 001003 assembler differs from its
pinned SHA-256 must be refused.
"""
from pathlib import Path
import json, os, shutil, struct, subprocess, sys, tempfile
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from check import Elf
from mips_reloc import section_name

COMPILE = ROOT / 'tools/ee-gcc/compile.py'
SOURCE = '/* Assembler encoding probe only. */\nvoid vsqrt_probe(void) { __asm__ volatile ("vsqrt Q, vf1x"); }\n'
passed = []


def first_word(path):
    # The probe's only VSQRT (any bit-21 value); the assembler may move it into a delay slot.
    obj = Elf(path)
    text = next(i for i in range(len(obj.sections)) if section_name(obj, i) == '.text')
    found = [w for w, in struct.iter_unpack('<I', obj.section_bytes(text)) if w & ~(1 << 21) == 0x4a0103bd]
    assert len(found) == 1, [hex(w) for w, in struct.iter_unpack('<I', obj.section_bytes(text))]
    return found[0]


with tempfile.TemporaryDirectory(prefix='dw2-as001003-') as folder:
    p = Path(folder); c = p / 'probe.c'; c.write_text(SOURCE)
    words = {}
    for label, extra in (('default', []), ('001003', ['--assembler-version', '2.10-ee-001003-1'])):
        o = p / (label + '.o')
        subprocess.run([sys.executable, str(COMPILE), str(c), '-o', str(o), *extra], check=True)
        words[label] = first_word(o)
    assert words == {'default': 0x4a0103bd, '001003': 0x4a2103bd}, {k: hex(v) for k, v in words.items()}
    passed.append('VSQRT: default 991111 0x4a0103bd, 2.10-ee-001003-1 0x4a2103bd')
    # A toolchain tree whose 001003 assembler is altered must be refused.
    fake = p / 'tools'; (fake / 'ee-gcc').mkdir(parents=True)
    for name in os.listdir(ROOT / 'tools/ee-gcc'):
        (fake / 'ee-gcc' / name).symlink_to(ROOT / 'tools/ee-gcc' / name)
    bad = fake / 'ee-gcc-variants/ee-gcc2.96/ee/bin/as'; bad.parent.mkdir(parents=True)
    raw = bytearray((ROOT / 'tools/ee-gcc-variants/ee-gcc2.96/ee/bin/as').read_bytes()); raw[-1] ^= 1
    bad.write_bytes(raw); bad.chmod(0o755)
    env = dict(os.environ, DW2_EE_TOOLCHAIN=str(fake / 'ee-gcc'))
    r = subprocess.run([sys.executable, str(COMPILE), str(c), '-o', str(p / 'bad.o'), '--assembler-version', '2.10-ee-001003-1'],
                       env=env, capture_output=True, text=True)
    assert r.returncode != 0 and 'pinned SHA-256' in r.stderr and not (p / 'bad.o').exists(), r
    passed.append('altered 001003 assembler refused by its SHA-256 pin')
print(json.dumps({'passed': len(passed), 'tests': passed}))
