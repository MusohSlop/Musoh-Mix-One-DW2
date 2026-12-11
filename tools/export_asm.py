#!/usr/bin/env python3
"""Export one original function as GNU-as text for m2c (or other asm consumers).

usage: export_asm.py ADDRESS|NAME [-o OUT.s] [--no-data]

Disassembles with the pinned binutils (mips:5900), then rewrites the output the
way m2c expects: `$`-prefixed registers, `.L<addr>` branch labels, `jal sym`,
%hi/%lo pairs for lui-based addresses and %gp_rel for $gp accesses (symbols from
.symtab plus .mdebug statics in config/tu_map.json; unnamed targets get D_<addr>).
Referenced read-only data (.rodata/.lit4/.lit8) is emitted as .word lines so
m2c can resolve float literals and jump tables (words pointing into the function
become .L labels). R5900-only instructions (MMI, lq/sq, COP2) are passed through
unchanged; m2c either supports them or reports them as errors in its output.
$8-$11 are written a4-a7 (EE EABI argument registers) unless --o32-names.
Run m2c as: m2c.py -t mipsee-gcc-c OUT.s
This is a drafting aid only: nothing it produces counts as a match.
"""
import argparse, bisect, json, re, struct, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ELF = ROOT / 'inputs/extracted/SLPM_620.05'
OBJDUMP = [sys.executable, str(ROOT / 'tools/mips-binutils/run.py'), 'objdump']

GPRS = ('zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 '
        't8 t9 k0 k1 gp sp s8 fp ra').split()
NO_GPR_DEST = set('''sb sh sw sd sq swl swr sdl sdr swc1 sdc1 sqc2 mtc1 dmtc1 ctc1 mtc0 ctc2 qmtc2
  mthi mtlo mthi1 mtlo1 mtsa mtsab mtsah jr j jal jalr b bal beq bne beql bnel beqz bnez beqzl bnezl
  bgez bgtz blez bltz bgezl bgtzl blezl bltzl bgezal bltzal bc1t bc1f bc1tl bc1fl bc0t bc0f bc2t bc2f
  mult multu div divu mult1 multu1 div1 divu1 madd maddu madd1 maddu1 teq tne sync sync.l sync.p
  syscall break cache pref nop ei di eret'''.split())
LOADSTORE_BASE = re.compile(r'^(-?\d+)\((\w+)\)$')


def read_elf(path):
    d = path.read_bytes()
    shoff, = struct.unpack_from('<I', d, 32)
    shnum, shstr = struct.unpack_from('<HH', d, 48)
    sh = [struct.unpack_from('<IIIIIIIIII', d, shoff + i * 40) for i in range(shnum)]
    strtab = lambda off, i: d[sh[i][4] + off:].split(b'\0', 1)[0].decode('latin1')
    secs = [dict(name=strtab(s[0], shstr), type=s[1], flags=s[2], addr=s[3], off=s[4], size=s[5])
            for s in sh]
    syms = {}
    for i, s in enumerate(sh):
        if s[1] != 2:
            continue
        for j in range(s[5] // 16):
            nm, val, size, info, oth, shn = struct.unpack_from('<IIIBBH', d, s[4] + j * 16)
            name = strtab(nm, s[6])
            if not name or shn == 0 or (info & 0xf) in (3, 4) or name.startswith(('gcc2_compiled', '.')):
                continue
            prev = syms.get(val)
            rank = ((info & 0xf) in (1, 2), info >> 4 != 0)  # typed beats NOTYPE, global beats local
            if prev is None or rank > prev[3]:
                syms[val] = (name, size, info & 0xf, rank)
    syms = {v: s[:3] for v, s in syms.items()}
    return d, secs, syms


def export(func, o32_names=False, no_data=False, canonical=False, elf=None):
    """Return (asm_text, bindings_dict, info). canonical: objdump -M no-aliases, o32 names and
    unnamed data as local labels in their original section names (for reassembling a target .o).
    elf: another executable (a region build, e.g. inputs/extracted/SLUS_200.79); default Japan."""
    if canonical:
        o32_names = True
    elf = Path(elf) if elf else ELF
    data, secs, syms = read_elf(elf)
    if elf == ELF:  # config/tu_map.json data names are Japanese addresses
        tu = json.loads((ROOT / 'config/tu_map.json').read_text())
        for u in tu['units']:
            for x in u.get('data', []):
                syms.setdefault(int(x['address'], 16), (x['name'], 0, 1))
    gp = next(v for v, s in syms.items() if s[0] == '_gp')
    funcs = {v: s for v, s in syms.items() if s[2] == 2}
    if re.fullmatch(r'(0x)?[0-9a-fA-F]+', func):
        start = int(func, 16)
    else:
        start = next(v for v, s in funcs.items() if s[0] == func)
    name, size, _ = funcs[start]
    end = start + size
    addrs = sorted(syms)
    def section(addr):
        return next((s for s in secs if s['flags'] & 2 and s['addr'] <= addr < s['addr'] + s['size']
                     and s['addr']), None)

    def symref(addr):
        if start <= addr < end:
            return None
        i = bisect.bisect_right(addrs, addr) - 1
        if i >= 0:
            base = addrs[i]
            nm, sz, _ = syms[base]
            if addr == base:
                return nm
            lit = section(addr) and section(addr)['name'] in ('.lit4', '.lit8')
            if section(base) is section(addr) and (addr - base < sz or (sz == 0 and not lit and
                                                   not nm.startswith('D_') and addr - base < 0x1000)):
                return f'{nm}+0x{addr - base:x}'
        s = section(addr)
        if s is None:
            return None
        syms[addr] = (('func_' if s['flags'] & 4 else 'D_') + f'{addr:08x}', 0, 1)
        bisect.insort(addrs, addr)
        return syms[addr][0]

    out = subprocess.run(OBJDUMP + ['-d', '-z', '-m', 'mips:5900'] + (['-M', 'no-aliases'] if canonical else []) + [f'--start-address={start:#x}',
                                    f'--stop-address={end:#x}', str(elf)],
                         check=True, capture_output=True, text=True).stdout
    ins = []
    for line in out.splitlines():
        m = re.match(r'^\s*([0-9a-f]+):\s+([0-9a-f]{8})\s+(\S+)\s*(.*)$', line)
        if m:
            ops = [o.strip() for o in m.group(4).split(',')] if m.group(4) else []
            ins.append([int(m.group(1), 16), int(m.group(2), 16), m.group(3), ops])
    if not ins or ins[-1][0] != end - 4:
        raise SystemExit('disassembly incomplete')

    labels = set()
    rodata_refs = set()

    ee_names = {'t0': 'a4', 't1': 'a5', 't2': 'a6', 't3': 'a7'}  # EABI arg regs $8-$11 (m2c mipsee)

    def reg(o):
        return '$' + (o if o32_names else ee_names.get(o, o)) if o in GPRS else o

    # pass 1: branch/jump targets
    for x in ins:
        mn, ops = x[2], x[3]
        if mn in ('jal', 'j', 'b', 'bal') or mn.startswith('b') and ops and re.match(r'^[0-9a-f]+ <', ops[-1]):
            tgt = int(ops[-1].split()[0], 16)
            if start <= tgt < end:
                labels.add(tgt)
                ops[-1] = f'.L{tgt:08x}'
            else:
                ops[-1] = symref(tgt) or f'0x{tgt:x}'
    # pass 2: %hi/%lo and %gp_rel
    pending = {}  # reg -> index of lui
    hi_sym = {}
    for i, x in enumerate(ins):
        mn, ops = x[2], x[3]
        base = None
        if mn == 'addiu' and len(ops) == 3:
            base, imm, slot = ops[1], ops[2], 2
        elif ops and LOADSTORE_BASE.match(ops[-1]):
            imm, base = LOADSTORE_BASE.match(ops[-1]).groups()
            slot = -1
        if base == 'gp':
            addr = (gp + int(imm, 0)) & 0xffffffff
            s = symref(addr)
            if s:
                ops[slot] = f'%gp_rel({s})(gp)' if slot == -1 else f'%gp_rel({s})'
                rodata_refs.add(addr)
        elif base in pending:
            li = pending[base]
            addr = ((ins[li][1] & 0xffff) << 16) + ((int(imm, 0) + 0x8000 & 0xffff) - 0x8000)
            addr &= 0xffffffff
            s = symref(addr)
            if s:
                hi_sym.setdefault(li, s)
                lo = f'%lo({s})'
                ops[slot] = f'{lo}({base})' if slot == -1 else lo
                rodata_refs.add(addr)
        # destination tracking
        if mn == 'lui':
            pending[ops[0]] = i
        elif ops and ops[0] in GPRS and mn not in NO_GPR_DEST:
            pending.pop(ops[0], None)
        if mn in ('jal', 'jalr'):
            for r in ('v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7', 't8', 't9', 'at', 'ra'):
                pending.pop(r, None)
    for li, s in hi_sym.items():
        ins[li][3][1] = f'%hi({s})'
    if canonical:
        for x in ins:
            x[3] = [re.sub(r'\b(D_[0-9a-f]{8})\b', r'.L\1', o) for o in x[3]]

    dlines = []
    if not no_data:
        emitted = set()
        for ref in sorted(rodata_refs):
            i = bisect.bisect_right(addrs, ref) - 1
            base = addrs[i]
            s = section(base)
            if s is None or s['flags'] & 1 and s['name'] not in ('.lit4', '.lit8') or base in emitted:
                continue
            if s['type'] == 8:
                continue
            emitted.add(base)
            nxt = addrs[i + 1] if i + 1 < len(addrs) else base + 16
            sz = syms[base][1] or min(nxt - base, {'.lit4': 4, '.lit8': 8}.get(s['name'], 256))
            sz = min(sz, s['addr'] + s['size'] - base) & ~3
            if canonical:
                if not syms[base][0].startswith('D_'):
                    continue  # named data stays an undefined external, like in a candidate object
                dlines += ['', f'.section {s["name"]}', f'.L{syms[base][0]}:']
            else:
                dlines += ['', '.section .rodata', f'glabel {syms[base][0]}']
            for k in range(0, sz, 4):
                w, = struct.unpack_from('<I', data, s['off'] + base - s['addr'] + k)
                if start <= w < end and w % 4 == 0:
                    labels.add(w)
                    dlines.append(f'.word .L{w:08x}')
                else:
                    dlines.append(f'.word 0x{w:08X}')
    lines = ['.set noat', '.set noreorder', '.set gp=64', '', '.section .text, "ax"', '',
             f'glabel {name}']
    for addr, word, mn, ops in ins:
        if addr in labels:
            lines.append(f'.L{addr:08x}:')
        ops = [re.sub(r'\((\w+)\)$', lambda m: f'({reg(m.group(1))})' if m.group(1) in GPRS else m.group(0),
                      reg(o)) for o in ops]
        lines.append(f'/* {addr:06X} {word:08X} */ {mn:<9s} ' + ', '.join(ops))
    lines += dlines
    b = {}
    if True:
        for ref in rodata_refs:
            s = section(ref)
            nm = syms.get(ref, ('',))[0]
            if s and (s['name'] in ('.lit4', '.lit8') or s['name'] == '.rodata' and nm.startswith('D_')):
                off = ref - s['addr']
                if off < b.get(s['name'], {}).get('offset', 1 << 30):
                    b[s['name']] = dict(section=s['name'], offset=off)
    return '\n'.join(lines) + '\n', dict(sections=b), dict(name=name, start=start, size=size)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('func')
    ap.add_argument('-o')
    ap.add_argument('--no-data', action='store_true')
    ap.add_argument('--o32-names', action='store_true',
                    help='keep objdump t0-t3 for $8-$11 (default renames them a4-a7 as m2c -t mipsee expects)')
    ap.add_argument('--bindings', help='write check.py --bindings JSON mapping candidate .lit4/.lit8 '
                    '(and .rodata, for unnamed rodata) to the lowest such address this function '
                    'references; only a hint for single-function objects, check.py verifies the data')
    a = ap.parse_args()
    text, b, _ = export(a.func, o32_names=a.o32_names, no_data=a.no_data)
    if a.bindings:
        Path(a.bindings).write_text(json.dumps(b) + '\n')
    if a.o:
        Path(a.o).write_text(text)
    else:
        sys.stdout.write(text)


if __name__ == '__main__':
    main()
