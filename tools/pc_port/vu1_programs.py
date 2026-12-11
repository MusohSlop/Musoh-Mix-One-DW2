#!/usr/bin/env python3
"""Inventory and disassemble the VU microprograms in a DW2 executable.

Read-only. Python stdlib only; run with `python -I`. Walks the DMA/VIF
packets that dvp-as emitted into .vutext and .vudata, lists every MPG
upload (ELF address, VU address, size), names each program from the ELF
symbol table, and disassembles the VU micro-mode code. The listing goes to
--out (keep it outside the repository: it is derived from game code).

    python -I tools/pc_port/vu1_programs.py inputs/extracted/SLUS_200.79 \
        --summary --out <scratch>/vu1_listing.txt
"""
import argparse, struct
from collections import defaultdict

# ---------------------------------------------------------------- ELF
class Elf:
    def __init__(self, path):
        d = self.d = open(path, 'rb').read()
        if d[:6] != b'\x7fELF\x01\x01':
            raise SystemExit('expected ELF32 LE')
        shoff, = struct.unpack_from('<I', d, 0x20)
        shnum, shstr = struct.unpack_from('<HH', d, 0x30)
        S = [struct.unpack_from('<10I', d, shoff + i * 40) for i in range(shnum)]
        st = S[shstr]; tab = d[st[4]:st[4] + st[5]]
        nm = lambda o, t: t[o:t.index(b'\0', o)].decode('latin1')
        self.sec = {}
        for i, s in enumerate(S):
            self.sec[nm(s[0], tab)] = dict(index=i, type=s[1], addr=s[3], off=s[4], size=s[5])
        self.syms = defaultdict(list)       # addr -> [(name, section, size)]
        sym = [s for s in S if s[1] == 2][0]
        strs = S[sym[6]]; stb = d[strs[4]:strs[4] + strs[5]]
        names = {v['index']: k for k, v in self.sec.items()}
        for i in range(sym[5] // 16):
            o, v, sz, info, oth, sx = struct.unpack_from('<IIIBBH', d, sym[4] + i * 16)
            n = nm(o, stb)
            if not n or n.startswith(('.dma.', '.vif.', '.vu.')):
                continue
            self.syms[v].append((n, names.get(sx, ''), sz))

    def word(self, sec, addr):
        s = self.sec[sec]
        return struct.unpack_from('<I', self.d, s['off'] + addr - s['addr'])[0]

    def overlays(self):
        """.DVP.ovlytab rows: (name, elf address, vu byte address)."""
        t = self.sec['.DVP.ovlytab']; s = self.sec['.DVP.ovlystrtab']
        rows = []
        for i in range(0, t['size'], 12):
            no, ea, va = struct.unpack_from('<III', self.d, t['off'] + i)
            o = s['off'] + no - s['addr']
            rows.append((self.d[o:self.d.index(b'\0', o)].decode(), ea, va))
        return rows

# ---------------------------------------------------------------- VU disassembler
BC = 'xyzw'

def dest(w):
    m = (w >> 21) & 15
    return ''.join(c for c, b in zip('xyzw', (8, 4, 2, 1)) if m & b)

def vf(n): return 'vf%02d' % n
def vi(n): return 'vi%02d' % n

def simm(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v

UPPER = {}
for i, op in enumerate(['add', 'sub', 'madd', 'msub', 'max', 'mini', 'mul']):
    for b in range(4):
        UPPER[i * 4 + b] = (op + BC[b], 'bc')
UPPER.update({0x1c: ('mulq', 'q'), 0x1d: ('maxi', 'i'), 0x1e: ('muli', 'i'), 0x1f: ('minii', 'i'),
              0x20: ('addq', 'q'), 0x21: ('maddq', 'q'), 0x22: ('addi', 'i'), 0x23: ('maddi', 'i'),
              0x24: ('subq', 'q'), 0x25: ('msubq', 'q'), 0x26: ('subi', 'i'), 0x27: ('msubi', 'i'),
              0x28: ('add', '3'), 0x29: ('madd', '3'), 0x2a: ('mul', '3'), 0x2b: ('max', '3'),
              0x2c: ('sub', '3'), 0x2d: ('msub', '3'), 0x2e: ('opmsub', '3'), 0x2f: ('mini', '3')})
UPPER2 = {}
for i, op in enumerate(['adda', 'suba', 'madda', 'msuba']):
    for b in range(4):
        UPPER2[i * 4 + b] = (op + BC[b], 'abc')
for b in range(4):
    UPPER2[0x10 + b] = ('itof' + ('0', '4', '12', '15')[b], 'cvt')
    UPPER2[0x14 + b] = ('ftoi' + ('0', '4', '12', '15')[b], 'cvt')
    UPPER2[0x18 + b] = ('mula' + BC[b], 'abc')
UPPER2.update({0x1c: ('mulaq', 'aq'), 0x1d: ('abs', 'cvt'), 0x1e: ('mulai', 'ai'), 0x1f: ('clipw', 'clip'),
               0x20: ('addaq', 'aq'), 0x21: ('maddaq', 'aq'), 0x22: ('addai', 'ai'), 0x23: ('maddai', 'ai'),
               0x24: ('subaq', 'aq'), 0x25: ('msubaq', 'aq'), 0x26: ('subai', 'ai'), 0x27: ('msubai', 'ai'),
               0x28: ('adda', 'a3'), 0x29: ('madda', 'a3'), 0x2a: ('mula', 'a3'),
               0x2c: ('suba', 'a3'), 0x2d: ('msuba', 'a3'), 0x2e: ('opmula', 'a3'), 0x2f: ('nop', 'nop')})

def upper(w):
    flags = ''.join(f for f, b in zip('IEMDT', (31, 30, 29, 28, 27)) if w >> b & 1)
    ft, fs, fd = (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31
    op = w & 63; d = dest(w)
    if op >= 0x3c:
        e = UPPER2.get(((w >> 6) & 31) * 4 + (w & 3))
        if not e:
            return '?upper %08x' % w, flags
        n, k = e
        if k == 'nop': s = 'nop'
        elif k == 'abc': s = '%s.%s ACC, %s, %s%s' % (n[:-1], d, vf(fs), vf(ft), n[-1])
        elif k == 'cvt': s = '%s.%s %s, %s' % (n, d, vf(ft), vf(fs))
        elif k == 'aq': s = '%s.%s ACC, %s, Q' % (n[:-1], d, vf(fs))
        elif k == 'ai': s = '%s.%s ACC, %s, I' % (n[:-1], d, vf(fs))
        elif k == 'a3': s = '%s.%s ACC, %s, %s' % (n, d, vf(fs), vf(ft))
        else: s = 'clipw.xyz %s, %s' % (vf(fs), vf(ft))
        return s, flags
    e = UPPER.get(op)
    if not e:
        return '?upper %08x' % w, flags
    n, k = e
    if k == 'bc': s = '%s.%s %s, %s, %s%s' % (n[:-1], d, vf(fd), vf(fs), vf(ft), n[-1])
    elif k == 'q': s = '%s.%s %s, %s, Q' % (n[:-1], d, vf(fd), vf(fs))
    elif k == 'i': s = '%s.%s %s, %s, I' % (n[:-1], d, vf(fd), vf(fs))
    else: s = '%s.%s %s, %s, %s' % (n, d, vf(fd), vf(fs), vf(ft))
    return s, flags

LOWER2 = {0x30: 'move', 0x31: 'mr32', 0x34: 'lqi', 0x35: 'sqi', 0x36: 'lqd', 0x37: 'sqd',
          0x38: 'div', 0x39: 'sqrt', 0x3a: 'rsqrt', 0x3b: 'waitq', 0x3c: 'mtir', 0x3d: 'mfir',
          0x3e: 'ilwr', 0x3f: 'iswr', 0x40: 'rnext', 0x41: 'rget', 0x42: 'rinit', 0x43: 'rxor',
          0x64: 'mfp', 0x68: 'xtop', 0x69: 'xitop', 0x6c: 'xgkick',
          0x70: 'esadd', 0x71: 'ersadd', 0x72: 'eleng', 0x73: 'erleng', 0x74: 'eatanxy',
          0x75: 'eatanxz', 0x76: 'esum', 0x78: 'esqrt', 0x79: 'ersqrt', 0x7a: 'ercpr',
          0x7b: 'waitp', 0x7c: 'esin', 0x7d: 'eatan', 0x7e: 'eexp'}
BRANCH = {0x20: 'b', 0x21: 'bal', 0x28: 'ibeq', 0x29: 'ibne', 0x2c: 'ibltz', 0x2d: 'ibgtz',
          0x2e: 'iblez', 0x2f: 'ibgez'}
FC = {0x10: 'fceq', 0x11: 'fcset', 0x12: 'fcand', 0x13: 'fcor'}
FS = {0x14: 'fseq', 0x15: 'fsset', 0x16: 'fsand', 0x17: 'fsor'}
FM = {0x18: 'fmeq', 0x1a: 'fmand', 0x1b: 'fmor'}

def lower(w, pc, label):
    """pc = VU byte address of this pair; label(vu_addr) -> text."""
    if w == 0x8000033c:
        return 'nop', None
    op = w >> 25
    it, is_, id_ = (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31
    ft, fs = it, is_
    d = dest(w); i11 = simm(w & 0x7ff, 11)
    fsf = BC[(w >> 21) & 3]; ftf = BC[(w >> 23) & 3]
    if op == 0x00: return 'lq.%s %s, %d(%s)' % (d, vf(ft), i11, vi(is_)), None
    if op == 0x01: return 'sq.%s %s, %d(%s)' % (d, vf(fs), i11, vi(it)), None
    if op == 0x04: return 'ilw.%s %s, %d(%s)' % (d, vi(it), i11, vi(is_)), None
    if op == 0x05: return 'isw.%s %s, %d(%s)' % (d, vi(it), i11, vi(is_)), None
    if op in (0x08, 0x09):
        imm = ((w >> 21) & 15) << 11 | (w & 0x7ff)
        return '%s %s, %s, 0x%x' % ('iaddiu' if op == 8 else 'isubiu', vi(it), vi(is_), imm), None
    if op in FC:
        if op == 0x11: return 'fcset 0x%06x' % (w & 0xffffff), None
        return '%s vi01, 0x%06x' % (FC[op], w & 0xffffff), None
    if op in FS:
        imm = ((w >> 21) & 1) << 11 | (w & 0x7ff)
        if op == 0x15: return 'fsset 0x%03x' % imm, None
        return '%s %s, 0x%03x' % (FS[op], vi(it), imm), None
    if op in FM: return '%s %s, %s' % (FM[op], vi(it), vi(is_)), None
    if op == 0x1c: return 'fcget %s' % vi(it), None
    if op in BRANCH:
        tgt = pc + 8 + i11 * 8
        n = BRANCH[op]
        if op == 0x20: a = ''
        elif op == 0x21: a = vi(it) + ', '
        elif op in (0x28, 0x29): a = '%s, %s, ' % (vi(it), vi(is_))
        else: a = vi(is_) + ', '
        return '%s %s%s' % (n, a, label(tgt)), tgt
    if op == 0x24: return 'jr %s' % vi(is_), None
    if op == 0x25: return 'jalr %s, %s' % (vi(it), vi(is_)), None
    if op == 0x40:
        f = w & 63
        if f == 0x30: return 'iadd %s, %s, %s' % (vi(id_), vi(is_), vi(it)), None
        if f == 0x31: return 'isub %s, %s, %s' % (vi(id_), vi(is_), vi(it)), None
        if f == 0x32: return 'iaddi %s, %s, %d' % (vi(it), vi(is_), simm(id_, 5)), None
        if f == 0x34: return 'iand %s, %s, %s' % (vi(id_), vi(is_), vi(it)), None
        if f == 0x35: return 'ior %s, %s, %s' % (vi(id_), vi(is_), vi(it)), None
        if f >= 0x3c:
            n = LOWER2.get(((w >> 6) & 31) * 4 + (w & 3))
            if not n: return '?lower %08x' % w, None
            if n in ('move', 'mr32'): return '%s.%s %s, %s' % (n, d, vf(ft), vf(fs)), None
            if n == 'lqi': return 'lqi.%s %s, (%s++)' % (d, vf(ft), vi(is_)), None
            if n == 'sqi': return 'sqi.%s %s, (%s++)' % (d, vf(fs), vi(it)), None
            if n == 'lqd': return 'lqd.%s %s, (--%s)' % (d, vf(ft), vi(is_)), None
            if n == 'sqd': return 'sqd.%s %s, (--%s)' % (d, vf(fs), vi(it)), None
            if n in ('div', 'rsqrt'): return '%s Q, %s%s, %s%s' % (n, vf(fs), fsf, vf(ft), ftf), None
            if n == 'sqrt': return 'sqrt Q, %s%s' % (vf(ft), ftf), None
            if n in ('waitq', 'waitp'): return n, None
            if n == 'mtir': return 'mtir %s, %s%s' % (vi(it), vf(fs), fsf), None
            if n == 'mfir': return 'mfir.%s %s, %s' % (d, vf(ft), vi(is_)), None
            if n in ('ilwr', 'iswr'): return '%s.%s %s, (%s)' % (n, d, vi(it), vi(is_)), None
            if n in ('rnext', 'rget'): return '%s.%s %s, R' % (n, d, vf(ft)), None
            if n in ('rinit', 'rxor'): return '%s R, %s%s' % (n, vf(fs), fsf), None
            if n == 'mfp': return 'mfp.%s %s, P' % (d, vf(ft)), None
            if n in ('xtop', 'xitop'): return '%s %s' % (n, vi(it)), None
            if n == 'xgkick': return 'xgkick %s' % vi(is_), None
            if n in ('esadd', 'ersadd', 'eleng', 'erleng', 'eatanxy', 'eatanxz', 'esum'):
                return '%s P, %s' % (n, vf(fs)), None
            return '%s P, %s%s' % (n, vf(fs), fsf), None
    return '?lower %08x' % w, None

# ---------------------------------------------------------------- DMA / VIF walk
DMA_ID = ['refe', 'cnt', 'next', 'ref', 'refs', 'call', 'ret', 'end']
VIF = {0x00: 'NOP', 0x01: 'STCYCL', 0x02: 'OFFSET', 0x03: 'BASE', 0x04: 'ITOP', 0x05: 'STMOD',
       0x06: 'MSKPATH3', 0x07: 'MARK', 0x10: 'FLUSHE', 0x11: 'FLUSH', 0x13: 'FLUSHA',
       0x14: 'MSCAL', 0x15: 'MSCALF', 0x17: 'MSCNT', 0x20: 'STMASK', 0x30: 'STROW',
       0x31: 'STCOL', 0x4a: 'MPG', 0x50: 'DIRECT', 0x51: 'DIRECTHL'}

def walk(elf, sec):
    """Yield events from the packet stream filling a section, in address order."""
    s = elf.sec[sec]; a = s['addr']; end = s['addr'] + s['size']
    while a + 16 <= end:
        t0 = elf.word(sec, a); t1 = elf.word(sec, a + 4)
        qwc = t0 & 0xffff; tid = (t0 >> 28) & 7
        yield ('dma', a, DMA_ID[tid], qwc, t1)
        body_end = a + 16 + qwc * 16
        p = a + 8
        while p < body_end:
            c = elf.word(sec, p); cmd = (c >> 24) & 0x7f; num = (c >> 16) & 0xff; imm = c & 0xffff
            name = VIF.get(cmd, 'UNPACK' if cmd >= 0x60 else '?%02x' % cmd)
            if cmd == 0x4a:
                n = num or 256
                yield ('mpg', p, imm * 8, n, p + 4)
                p += 4 + n * 8
            elif cmd in (0x50, 0x51):
                q = imm or 65536
                yield ('vif', p, name, c)
                p += 4 + q * 16
            elif cmd in (0x30, 0x31):
                yield ('vif', p, name, c); p += 20
            elif cmd == 0x20:
                yield ('vif', p, name, c); p += 8
            elif cmd >= 0x60:
                vn, vl = (cmd >> 2) & 3, cmd & 3
                n = num or 256
                if vn == 3 and vl == 3:
                    nbytes = n * 2
                else:
                    nbytes = n * (vn + 1) * (4, 2, 1)[vl] if vl < 3 else 0
                nbytes = (nbytes + 3) & ~3
                yield ('vif', p, 'UNPACK', c)
                p += 4 + nbytes
            else:
                yield ('vif', p, name, c); p += 4
        a = body_end

def programs(elf):
    """One entry per DMA chain that starts at a sized (16-byte) global symbol."""
    out = []
    for sec in ('.vutext', '.vudata'):
        cur = None
        for ev in walk(elf, sec):
            if ev[0] == 'dma':
                names = [n for n, sn, sz in elf.syms.get(ev[1], []) if not n.startswith('_$') and n]
                if names or cur is None:
                    cur = dict(section=sec, start=ev[1], names=names, tags=[], mpgs=[], vif=[])
                    out.append(cur)
                cur['tags'].append((ev[1], ev[2], ev[3]))
            elif ev[0] == 'mpg':
                cur['mpgs'].append(dict(vif_at=ev[1], vu=ev[2], count=ev[3], code=ev[4]))
            else:
                cur['vif'].append((ev[1], ev[2], ev[3]))
    return out

def labels_for(elf, m):
    lab = {}
    for i in range(m['count']):
        for n, sn, sz in elf.syms.get(m['code'] + i * 8, []):
            if n.startswith('_$'):
                lab.setdefault(m['vu'] + i * 8, []).append(n[2:])
    return lab

def listing(elf, prog, f):
    f.write('\n==== %s  [%s 0x%x]\n' % (', '.join(prog['names']) or '(unnamed)', prog['section'], prog['start']))
    for a, kind, qwc in prog['tags']:
        f.write('  dma %-4s qwc=%d at 0x%x\n' % (kind, qwc, a))
    for a, name, c in prog['vif']:
        f.write('  vif %-7s %08x at 0x%x\n' % (name, c, a))
    lab = {}
    for m in prog['mpgs']:
        for k, v in labels_for(elf, m).items():
            lab.setdefault(k, []).extend(v)
    for m in prog['mpgs']:
        L = lambda v: lab[v][0] if v in lab else 'vu_%04x' % v
        f.write('  -- MPG to VU 0x%04x..0x%04x (%d instr) from ELF 0x%x\n'
                % (m['vu'], m['vu'] + m['count'] * 8, m['count'], m['code']))
        for i in range(m['count']):
            ea = m['code'] + i * 8; vu = m['vu'] + i * 8
            lo = elf.word(prog['section'], ea); up = elf.word(prog['section'], ea + 4)
            for n in lab.get(vu, []):
                f.write('%s:\n' % n)
            us, fl = upper(up)
            if 'I' in fl:
                ls = 'loi %r' % struct.unpack('<f', struct.pack('<I', lo))[0]
            else:
                ls, _ = lower(lo, vu, L)
            f.write('  %04x  %-38s %-34s %s\n' % (vu, us, ls, fl))

KEYS = ('xgkick', 'clipw', 'div', 'rsqrt', 'sqrt', 'esin', 'eatan', 'ercpr', 'ersqrt', 'eexp',
        'esqrt', 'xtop', 'xitop', 'fcand', 'fcor', 'lqi', 'sqi', 'jr', 'bal', 'jalr')

def stats(elf, m, sec):
    c = defaultdict(int)
    for i in range(m['count']):
        ea = m['code'] + i * 8
        lo = elf.word(sec, ea); up = elf.word(sec, ea + 4)
        us, fl = upper(up)
        if 'E' in fl: c['E'] += 1
        c[us.split('.')[0].split(' ')[0]] += 1
        if 'I' not in fl:
            ls, _ = lower(lo, 0, lambda v: '')
            c[ls.split('.')[0].split(' ')[0]] += 1
    return c

def vcallms(elf, functions_csv):
    """Count COP2 vcallms/vcallmsr in .text by VU0 entry address and calling unit."""
    import bisect, csv
    rows = sorted((int(r['address'], 16), r['tu'], r['group']) for r in csv.DictReader(open(functions_csv)))
    starts = [r[0] for r in rows]
    s = elf.sec['.text']; out = defaultdict(lambda: defaultdict(int))
    for a in range(s['addr'], s['addr'] + s['size'], 4):
        w = elf.word('.text', a)
        if w & 0xfe00003f in (0x4a000038, 0x4a000039):
            r = rows[bisect.bisect_right(starts, a) - 1]
            key = 'vcallmsr (CMSAR0)' if w & 1 else 'vcallms 0x%03x' % (((w >> 6) & 0x7fff) * 8)
            out[key]['%s [%s]' % (r[1], r[2])] += 1
    return out

def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('elf'); ap.add_argument('--out'); ap.add_argument('--summary', action='store_true')
    ap.add_argument('--vcallms', metavar='FUNCTIONS_CSV',
                    help='also list vcallms entry addresses by calling unit (e.g. config/regions/us/functions.csv)')
    a = ap.parse_args()
    elf = Elf(a.elf)
    if a.vcallms:
        for k, units in sorted(vcallms(elf, a.vcallms).items()):
            print('%s total=%d: %s' % (k, sum(units.values()),
                  ', '.join('%s x%d' % (u, n) for u, n in sorted(units.items(), key=lambda x: -x[1]))))
    progs = programs(elf)
    if a.summary:
        print('overlays (.DVP.ovlytab):')
        for n, ea, va in elf.overlays():
            print('  %-45s elf 0x%06x vu 0x%04x' % (n, ea, va))
        print('packet blocks:')
        for p in progs:
            nm = ','.join(p['names']) or '(unnamed 0x%x)' % p['start']
            vifs = ' '.join('%s:%08x' % (n, c) for _, n, c in p['vif'] if n != 'NOP')
            tags = ' '.join('%s/%d' % (k, q) for _, k, q in p['tags'])
            print('  %s [%s 0x%x] dma %s %s' % (nm, p['section'], p['start'], tags, vifs))
            for m in p['mpgs']:
                st = stats(elf, m, p['section'])
                bad = sum(v for k, v in st.items() if k.startswith('?'))
                print('      MPG vu 0x%04x-0x%04x %4d instr E=%d %s%s' % (
                    m['vu'], m['vu'] + m['count'] * 8, m['count'], st.get('E', 0),
                    ' '.join('%s=%d' % (k, st[k]) for k in KEYS if st.get(k)),
                    ' UNDECODED=%d' % bad if bad else ''))
    if a.out:
        with open(a.out, 'w', newline='\n') as f:
            for p in progs:
                listing(elf, p, f)

if __name__ == '__main__':
    main()
