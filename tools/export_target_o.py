#!/usr/bin/env python3
"""Build a relocatable target object for one original function (decomp-permuter target.o).

usage: export_target_o.py ADDRESS|NAME -o target.o [--asm-out target.s] [--region us]

--region R exports from that region's executable (config/regions/R/region.json "elf", e.g. SLUS_200.79)
with its own symbols and addresses (ADDRESS is then the region address); default Japan, unchanged.

Exports the function with tools/export_asm.py in canonical form (objdump -M no-aliases,
o32 register names, symbolized %hi/%lo/%gp_rel/jal, unnamed rodata/literals as local labels
in their original sections), reassembles it with the pinned binutils `as` (-march=r5900,
noreorder), then verifies that every .text byte equals the original executable with only
relocation fields masked. Exit 1 if that verification fails. The object is a scoring
target only; matches are decided by tools/check.py alone.
"""
import argparse, json, struct, subprocess, sys, tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import export_asm  # noqa: E402

AS = [sys.executable, str(export_asm.ROOT / 'tools/mips-binutils/run.py'), 'as']
PRELUDE = """.macro glabel label
    .global \\label
    .type \\label, @function
    \\label:
.endm
"""
MASK = {4: 0x03ffffff, 5: 0xffff, 6: 0xffff, 7: 0xffff, 8: 0xffff}  # R_MIPS_26/HI16/LO16/GPREL16/LITERAL


def text_and_relocs(path):
    d = Path(path).read_bytes()
    shoff, = struct.unpack_from('<I', d, 32)
    shnum, shstr = struct.unpack_from('<HH', d, 48)
    sh = [struct.unpack_from('<IIIIIIIIII', d, shoff + i * 40) for i in range(shnum)]
    name = lambda i: d[sh[shstr][4] + sh[i][0]:].split(b'\0', 1)[0].decode()
    ti = next(i for i in range(shnum) if name(i) == '.text')
    text = bytearray(d[sh[ti][4]:sh[ti][4] + sh[ti][5]])
    relocs = []
    for s in sh:
        if s[1] == 9 and s[7] == ti:  # SHT_REL for .text
            for k in range(s[5] // 8):
                off, info = struct.unpack_from('<II', d, s[4] + k * 8)
                relocs.append((off, info & 0xff))
    return text, relocs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('func')
    ap.add_argument('-o', required=True)
    ap.add_argument('--asm-out')
    ap.add_argument('--region', help='region build to export from (config/regions/<region>/region.json); default Japan')
    a = ap.parse_args()
    elf = export_asm.ELF
    if a.region:
        cfg = json.loads((export_asm.ROOT / 'config/regions' / a.region / 'region.json').read_text())
        elf = export_asm.ROOT / cfg['elf']
    asm, _, info = export_asm.export(a.func, canonical=True, elf=None if elf == export_asm.ELF else elf)
    body = asm.index(f'glabel {info["name"]}\n')
    cut = asm.find('\n\n.section ', body)  # data blocks follow the function text
    cut = len(asm) if cut < 0 else cut
    asm = PRELUDE + asm[:cut] + f'\n.size {info["name"]}, {info["size"]}\n' + asm[cut:]
    if a.asm_out:
        Path(a.asm_out).write_text(asm)
    with tempfile.TemporaryDirectory() as t:
        src = Path(t) / 'target.s'
        src.write_text(asm)
        r = subprocess.run(AS + ['-march=r5900', '-EL', '-G0', '-mno-pdr', '-mabi=eabi', '-mno-shared', '-call_nonpic', '-o', a.o, str(src)],
                           capture_output=True, text=True)
    if r.returncode:
        sys.stderr.write(r.stderr)
        raise SystemExit('assembly failed')
    text, relocs = text_and_relocs(a.o)
    data = elf.read_bytes()
    off = next(s for s in export_asm.read_elf(elf)[1] if s['name'] == '.text')
    orig = data[off['off'] + info['start'] - off['addr']:][:info['size']]
    if len(text) < info['size']:
        raise SystemExit(f'assembled .text is {len(text)} bytes, expected {info["size"]}')
    masks = {}
    for o, t in relocs:
        if t not in MASK:
            raise SystemExit(f'unexpected relocation type {t} at {o:#x}')
        masks[o] = masks.get(o, 0) | MASK[t]
    bad = []
    for k in range(0, info['size'], 4):
        x, = struct.unpack_from('<I', text, k)
        y, = struct.unpack_from('<I', orig, k)
        m = ~masks.get(k, 0) & 0xffffffff
        if x & m != y & m:
            bad.append(f'{k:#x}: assembled {x:08x} original {y:08x}')
    if bad:
        sys.stderr.write('\n'.join(bad) + '\n')
        raise SystemExit(f'{len(bad)} word(s) differ from the original after masking relocations')
    print(f'{info["name"]} {info["start"]:#x} {info["size"]}B: {len(relocs)} relocations, '
          f'all other bits equal original')


if __name__ == '__main__':
    main()
