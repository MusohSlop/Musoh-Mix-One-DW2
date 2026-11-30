#!/usr/bin/env python3
"""Turn the VU1 microprograms of a DW2 executable into C for the PC build (port/src/vu.c).

The PC build runs VU1 programs in an interpreter, pair by pair. Each program is fixed data in the executable,
so it can be compiled ahead: this writes one C function per program in which every pair is a call of the
interpreter's own (always-inline) pair routine with the pair's two words as constants. The C compiler folds
the decoding away and what is left is the pair's arithmetic. The semantics stay the interpreter's because the
code is the interpreter's.

What this file works out itself is only the control flow (which pairs follow a branch, where a program ends)
and which results' MAC flags nothing can read (the interpreter keeps every FMAC result for four pairs in case a
flag instruction follows; most never are read, and keeping them is a large part of a pair's cost).

    python3 tools/pc_port/vu_compile.py ELF --out DIR/vu_compiled.h [--report]

The output is derived from game code: it is written into the build directory, never into the repository.
port/src/vu.c uses a compiled program only while the microprogram memory holds exactly the words it was made
from, and DW2_VUC=check runs every program both ways and reports the first difference.
"""
import argparse, struct, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import vu1_programs as vp

MASK = 16384 - 1          # VU1 micro memory, bytes

# ---- the upper instruction: does it leave MAC flags? (the tables of port/src/vu.c upper() and fmac_form())
OPK = [0, 0, 0, 0, 1, 1, 1, 1, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 2, 2, 2, 2, 2, 5, 2, 6,
       0, 3, 0, 3, 1, 4, 1, 4, 0, 3, 2, 5, 1, 4, -2, 6, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1]

def sets_flags(hi):
    if hi == 0x000002ff:
        return False
    f = hi & 63
    if f < 0x3c:
        k = OPK[f]
        return k == -2 or (k >= 0 and k not in (5, 6))
    s = ((hi >> 6) & 31) << 2 | (hi & 3)
    if 0x10 <= s <= 0x17 or s in (0x1d, 0x1f, 0x2f):
        return False                         # ITOF, FTOI, ABS, CLIP, NOP
    if s == 0x2e:
        return True                          # OPMULA
    return s < 0x10 or 0x18 <= s < 0x1c or s in (0x1c, 0x1e, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
                                                  0x28, 0x29, 0x2a, 0x2c, 0x2d)

# ---- the lower instruction: branches and flag readers
STATIC_BRANCH = (0x20, 0x21, 0x28, 0x29, 0x2c, 0x2d, 0x2e, 0x2f)
ALWAYS = (0x20, 0x21)
INDIRECT = (0x24, 0x25)
FLAG_READ = (0x14, 0x16, 0x17, 0x18, 0x1a, 0x1b)       # FSEQ FSAND FSOR FMEQ FMAND FMOR
STATUS_READ = (0x14, 0x16, 0x17)
FLAG_SYNC = (0x15,)                                    # FSSET

class Pair:
    def __init__(self, pc, lo, hi):
        self.pc, self.lo, self.hi = pc, lo, hi
        self.imm = bool(hi & 0x80000000)               # the lower word is the I register's value
        self.end = bool(hi & 0x40000000)
        op = None if self.imm or (lo & 0x80000000) else lo >> 25
        self.branch = None                             # None, ('s', target, always) or ('i',)
        if op in STATIC_BRANCH:
            i11 = lo & 0x7ff
            if i11 & 0x400:
                i11 -= 0x800
            self.branch = ('s', (pc + 8 + i11 * 8) & MASK, op in ALWAYS)
        elif op in INDIRECT:
            self.branch = ('i',)
        self.reads = op in FLAG_READ
        self.status = op in STATUS_READ
        self.sync = op in FLAG_SYNC
        self.sets = sets_flags(hi)                     # (the I/E/M/D/T bits are above the fields it reads)


def units_of(elf):
    """The programs: each run of MPG uploads to consecutive VU1 addresses inside one packet block."""
    out = []
    for prog in vp.programs(elf):
        name = (prog['names'] or ['unnamed_%x' % prog['start']])[0]
        if name.startswith('VU0'):
            continue                                   # VU0's resident program (4 KB unit, run through VCALLMS)
        run = None
        for m in prog['mpgs']:
            words = [(elf.word(prog['section'], m['code'] + i * 8), elf.word(prog['section'], m['code'] + i * 8 + 4))
                     for i in range(m['count'])]
            if run and run['start'] + len(run['words']) * 8 == m['vu']:
                run['words'] += words
            else:
                run = dict(name=name, start=m['vu'], words=words)
                out.append(run)
    seen = {}
    for u in out:                                       # unique C names
        k = seen.get(u['name'], 0)
        seen[u['name']] = k + 1
        u['cname'] = '%s_%x' % (''.join(c if c.isalnum() else '_' for c in u['name']), u['start'])
        u['pairs'] = [Pair(u['start'] + i * 8, lo, hi) for i, (lo, hi) in enumerate(u['words'])]
    return out


def refuse(u):
    """Shapes the generated control flow does not cover (the interpreter keeps such a program)."""
    P = u['pairs']
    for i, p in enumerate(P):
        prev = P[i - 1] if i else None
        if prev and prev.branch and p.branch:
            return 'a branch in a delay slot at %04x' % p.pc
        if prev and prev.branch and p.end:
            return 'the E bit in a delay slot at %04x' % p.pc
        if p.status:
            return 'reads the status register at %04x (every result\'s sticky bits count)' % p.pc
    if P[-1].branch or P[-1].end:
        return 'its last pair has a delay slot outside it'
    return None


def dead_flags(u):
    """For each pair: True when its upper instruction's MAC flags can be read by nothing.

    A flag instruction in pair j reads the newest FMAC result that is at least four pairs old. So the result of
    pair i is read at age a (pairs after i) when a >= 4 and no later result is older than four pairs by then, that
    is: none came at an age <= a - 4. Followed here along every path from i, with the branch delay slots; leaving
    the program, an indirect jump, FSSET and the end of a run (where everything on its way lands, and the next run
    may read it) count as a read while the result is still the newest."""
    P = u['pairs']
    n = len(P)
    index = {p.pc: k for k, p in enumerate(P)}
    dead = [False] * n
    for i, p0 in enumerate(P):
        if not p0.sets:
            continue
        # how pair i was reached: by a jump, or after pair i - 1 (whose branch, or E bit, then acts after i)
        contexts = {(None, False)}
        if i:
            for pd in pends(P, i - 1, index):
                contexts.add((pd, P[i - 1].end))
        live = False
        stack = []
        for pend_in, ending_in in contexts:
            if ending_in or pend_in == 'out':
                live = True                            # the run ends, or control leaves, with this result the newest
                break
            nxt = pend_in if pend_in is not None else i + 1
            for np in pends(P, i, index):
                stack.append((nxt, 1, None, np, p0.end))
        seen = set()
        # a state: the pair to execute, its age, the age of the first later result (or None), and what the pair
        # before it left: a pending branch (None, a pair index, 'out') and whether it had the E bit
        while stack and not live:
            k, age, kill, pend_in, ending_in = stack.pop()
            if kill is not None and age >= kill + 4:
                continue                               # nothing can read it any more
            key = (k, min(age, 4), None if kill is None else kill + 4 - age, pend_in, ending_in)
            if key in seen:
                continue
            seen.add(key)
            if k < 0 or k >= n:
                live = True                            # left the program while still readable
                break
            p = P[k]
            if p.reads and age >= 4 and (kill is None or kill > age - 4):
                live = True
                break
            if p.sync and kill is None:
                live = True
                break
            nk = age if (p.sets and kill is None) else kill
            if ending_in:                              # this pair was the delay slot after the E bit: the run ends
                if nk is None:
                    live = True
                continue
            if pend_in == 'out':
                if nk is None or age + 1 < nk + 4:
                    live = True
                continue
            nxt = pend_in if pend_in is not None else k + 1
            for np in pends(P, k, index):
                stack.append((nxt, age + 1, nk, np, p.end))
        dead[i] = not live
    return dead


def pends(P, k, index):
    """What pair k leaves pending for after its delay slot: [None] (no branch), targets, or 'out'."""
    b = P[k].branch
    if not b:
        return [None]
    if b[0] == 'i':
        return ['out']
    t = index.get(b[1], 'out')
    return [t] if b[2] else [t, None]


def emit(units, src_name):
    L = ['/* GENERATED by tools/pc_port/vu_compile.py from %s: the VU1 microprograms as calls of the' % src_name,
         '   interpreter\'s pair routine with constant words (port/src/vu.c, "compiled programs"). Derived from game',
         '   code: a build product, not a source. */']
    table = []
    notes = []
    for u in units:
        why = refuse(u)
        if why:
            notes.append((u, why))
            continue
        P = u['pairs']
        dead = dead_flags(u)
        index = {p.pc: k for k, p in enumerate(P)}
        cn = u['cname']
        end = u['start'] + len(P) * 8
        L.append('static const u32 vuc_code_%s[] = {' % cn)
        for k in range(0, len(P), 4):
            L.append('    ' + ' '.join('0x%08xu, 0x%08xu,' % (p.lo, p.hi) for p in P[k:k + 4]))
        L.append('};')
        L.append('static int vuc_fn_%s(vu *v, u32 pc)' % cn)
        L.append('{')
        L.append('    int br = 0, ending = 0, fuel = 2000000;')
        L.append('    u32 pn = v->pairno;')
        L.append('    long bt = -1, t;')
        L.append('again:')
        L.append('    switch (pc) {')
        for p in P:
            L.append('    case 0x%04x: goto L%04x;' % (p.pc, p.pc))
        L.append('    default: v->pc = pc; v->pairno = pn; return 0;')
        L.append('    }')
        for k, p in enumerate(P):
            prev = P[k - 1] if k else None
            L.append('L%04x:' % p.pc)
            sync = (p.sets and not dead[k]) or p.reads or p.sync
            L.append('    t = vuc_pair(v, 0x%04xu, 0x%08xu, 0x%08xu, %d, &pn, %d);' % (p.pc, p.lo, p.hi, 1 if dead[k] else 0, 1 if sync else 0))
            if prev and prev.end:
                L.append('    if (ending) { v->pc = 0x%04xu; v->pairno = pn; return 1; }' % ((p.pc + 8) & MASK))
            if p.end:
                L.append('    ending = 1;')
            if prev and prev.branch:
                if prev.branch[0] == 's':
                    T = prev.branch[1]
                    if T in index:
                        L.append('    if (br) { br = 0; if (--fuel < 0) { v->pc = 0x%04xu; v->pairno = pn; return 2; } goto L%04x; }' % (T, T))
                    else:
                        L.append('    if (br) { v->pc = 0x%04xu; v->pairno = pn; return 0; }' % T)
                else:
                    L.append('    if (bt >= 0) { pc = (u32)bt & %du; bt = -1; if (--fuel < 0) { v->pc = pc; v->pairno = pn; return 2; } goto again; }' % MASK)
            if p.branch:
                L.append('    br = t >= 0;' if p.branch[0] == 's' else '    bt = t;')
        L.append('    (void)t; (void)bt; (void)br; (void)ending;')
        L.append('    v->pc = 0x%04xu;' % (end & MASK))
        L.append('    v->pairno = pn;')
        L.append('    return 0;')
        L.append('}')
        table.append('    { "%s", 0x%04xu, 0x%04xu, vuc_code_%s, vuc_fn_%s },' % (u['name'], u['start'], end, cn, cn))
        u['dead'] = sum(dead)
        u['setters'] = sum(1 for p in P if p.sets)
    L.append('static const struct vuc_unit vuc_units[] = {')
    L += table
    L.append('};')
    L.append('#define VUC_UNITS %d' % len(table))
    return '\n'.join(L) + '\n', notes


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('elf')
    ap.add_argument('--out', required=True)
    ap.add_argument('--report', action='store_true')
    a = ap.parse_args()
    elf = vp.Elf(a.elf)
    units = units_of(elf)
    text, notes = emit(units, Path(a.elf).name)
    Path(a.out).write_text(text)
    done = [u for u in units if 'dead' in u]
    print('vu_compile: %d programs, %d pairs; flags kept for %d of %d results; left to the interpreter: %d'
          % (len(done), sum(len(u['pairs']) for u in done), sum(u['setters'] - u['dead'] for u in done),
             sum(u['setters'] for u in done), len(notes)))
    if a.report:
        for u in done:
            print('  %-28s %04x-%04x %4d pairs, flags kept %d of %d' % (u['name'], u['start'], u['start'] + len(u['pairs']) * 8,
                                                                 len(u['pairs']), u['setters'] - u['dead'], u['setters']))
    for u, why in notes:
        print('  not compiled: %s at %04x: %s' % (u['name'], u['start'], why))


if __name__ == '__main__':
    main()
