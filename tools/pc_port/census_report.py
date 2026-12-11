#!/usr/bin/env python3
"""census_report.py: what draws, by the game's own names (docs/pc_port/NATIVE_PLAN.md, Step 0, the packet census).

    python tools/pc_port/census_report.py RUNDIR [--elf RUNDIR/dw2-us.elf] [--top 40]

A run with DW2_GSCENSUS=1 writes gscensus.txt (drawing kicks and transfers) and vucensus.txt (VU1 program starts)
into its folder, each counted by the address of the data the DMA handed on when it happened. This maps every
address to the symbol of the game image that holds it (a packet buffer, a model's data, a unit's own block; heap
data shows as "heap") and adds them up: the list of what is still drawn through packets, largest first. The
native plan's Step 6 starts when it is empty."""
import argparse, bisect, collections, os, struct, sys


def elf_symbols(path):
    """(address, size, name) of the data and function symbols of a 32-bit little-endian ELF"""
    b = open(path, 'rb').read()
    if b[:4] != b'\x7fELF' or b[4] != 1:
        raise SystemExit('%s: not a 32-bit ELF' % path)
    shoff, = struct.unpack_from('<I', b, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', b, 0x2e)
    secs = [struct.unpack_from('<IIIIIIIIII', b, shoff + i * shentsize) for i in range(shnum)]
    out = []
    for s in secs:
        if s[1] != 2:               # SHT_SYMTAB
            continue
        strtab = secs[s[6]]
        for k in range(s[5] // 16):
            name, value, size, info, other, shndx = struct.unpack_from('<IIIBBH', b, s[4] + k * 16)
            if (info & 15) not in (1, 2) or not value:
                continue
            e = b.index(b'\0', strtab[4] + name)
            out.append((value, size, b[strtab[4] + name:e].decode('latin1')))
    out.sort()
    return out


def namer(symbols):
    starts = [s[0] for s in symbols]

    def name(addr):
        if addr >= 0x02000000:              # (DW2_GSCENSUS=sender: the game code's own address)
            i = bisect.bisect_right(starts, addr) - 1
            if i >= 0 and addr - symbols[i][0] < max(symbols[i][1], 0x4000):
                return symbols[i][2] + ' (sent by)'
        addr &= 0x01ffffff
        if not addr:
            return '(chain)'
        if addr == 1:
            return '(renderer: dw2_render.h)'
        i = bisect.bisect_right(starts, addr) - 1
        if i < 0:
            return 'heap %07x' % addr
        a, size, n = symbols[i]
        if size and addr < a + size:
            return n
        if addr - a < 0x400 and not size:
            return n
        return 'heap'
    return name


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('rundir')
    ap.add_argument('--elf')
    ap.add_argument('--top', type=int, default=40)
    a = ap.parse_args()
    elf = a.elf or next((os.path.join(a.rundir, f) for f in ('dw2-us.elf', 'dw2-jp.elf', 'dw2-eu.elf')
                         if os.path.exists(os.path.join(a.rundir, f))), None)
    name = namer(elf_symbols(elf))
    prims, xfers, progs = collections.Counter(), collections.Counter(), collections.Counter()
    starts = collections.defaultdict(collections.Counter)
    gs = os.path.join(a.rundir, 'gscensus.txt')
    for line in open(gs) if os.path.exists(gs) else []:
        w = line.split()
        n = int(w[w.index('n') + 1])
        src = int(w[w.index('sc') + 1], 16)
        (prims if w[0] == 'prim' else xfers)[name(src)] += n
    vu = os.path.join(a.rundir, 'vucensus.txt')
    for line in open(vu) if os.path.exists(vu) else []:
        w = line.split()
        src, start, n = int(w[2], 16), int(w[4], 16), int(w[6])
        progs[name(src)] += n
        if not start & 0x80000000:
            starts[name(src)]['%04x' % start] += n
    keys = sorted(set(prims) | set(xfers) | set(progs), key=lambda k: -(prims[k] + progs[k] * 10 + xfers[k]))
    print('%-40s %12s %10s %8s  programs started (byte address: count)' % ('source', 'GS kicks', 'VU1 runs', 'xfers'))
    for k in keys[:a.top]:
        st = ', '.join('%s: %d' % kv for kv in starts[k].most_common(4))
        print('%-40s %12d %10d %8d  %s' % (k[:40], prims[k], progs[k], xfers[k], st))
    byprog = collections.Counter()
    for k in starts:
        byprog.update(starts[k])
    print('VU1 programs by start (byte address in VU1 micro memory; docs/pc_port/vu1_programs.md):')
    for st, n in byprog.most_common(24):
        print('  %s  %d' % (st, n))
    print('total: %d kicks, %d program runs, %d transfers, %d sources'
          % (sum(prims.values()), sum(progs.values()), sum(xfers.values()), len(keys)))


if __name__ == '__main__':
    main()
