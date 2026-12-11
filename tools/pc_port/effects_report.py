#!/usr/bin/env python3
"""effects_report.py: the screen effects that use the picture as an input, and the palettes, from a census run
(docs/pc_port/native/effects/README.md; native plan Step 5).

    python3 tools/pc_port/effects_report.py RUNDIR [--elf RUNDIR/dw2-us.elf]

Reads RUNDIR/gscensus.txt. Its `prim` and `xfer` lines are DW2_GSCENSUS's own (port/src/gs.c); the `fx` lines
come from a scratch build of the effects lane (the hooks are described in the effects README, "Measuring"), not
from main's build:

    fx3 tbp target_bp psm self w|h<<16 draw_fbp opening 0 src      a texture that is a render target's picture
    fx4 tbp psm|tbw<<8|w<<16 cbp|csa<<16 same_slot same_tick opening 0 0 src
                                                                   a paletted texture drawn with other entries
    fx5 sbp w|h<<16 psm x0|y0<<16 opening 0 0 0 0                  sceGsExecStoreImage (GS memory to the game)
    fx6 pmode extwrite extbuf dispfb1 dispfb2 smode2 opening extdata 0
                                                                   the display circuits at a finished frame
    fx7 sbp|sbw<<16 dbp|dbw<<16 w|h<<16 spsm|dpsm<<8 owners 0 opening 0 src
                                                                   a host-to-GS load into a render target's memory
    fx8 sbp|sbw<<16 dbp|dbw<<16 w|h<<16 spsm|dpsm<<8 owners shown opening same_xy src
                                                                   a local-to-local copy
    fx9 tbp psm|tbw<<8|w<<16 cbp|csa<<16 0 0 opening 0 0 src       a paletted texture, first drawn

each followed by `sc SOURCE n COUNT first VBLANK`. SOURCE is the census's source (the data's address with
DW2_GSCENSUS=1; 1 the renderer). Prints counts and descriptions only."""
import argparse, collections, os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from census_report import elf_symbols, namer          # noqa: E402

PSM = {0: 'CT32', 1: 'CT24', 2: 'CT16', 10: 'CT16S', 0x13: 'T8', 0x14: 'T4', 0x1b: 'T8H', 0x24: 'T4HL',
       0x2c: 'T4HH', 0x30: 'Z32', 0x31: 'Z24', 0x32: 'Z16', 0x3a: 'Z16S'}


def psm(v):
    return PSM.get(v, '%x' % v)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('rundir')
    ap.add_argument('--elf')
    a = ap.parse_args()
    elf = a.elf or next((os.path.join(a.rundir, f) for f in ('dw2-us.elf', 'dw2-jp.elf', 'dw2-eu.elf', 'dw2-us')
                         if os.path.exists(os.path.join(a.rundir, f))), None)
    name = namer(elf_symbols(elf)) if elf else (lambda x: '%x' % x)
    fx = collections.defaultdict(list)
    dalpha = collections.Counter()
    for line in open(os.path.join(a.rundir, 'gscensus.txt')):
        w = line.split()
        n, first = int(w[w.index('n') + 1]), int(w[w.index('first') + 1])
        src = int(w[w.index('sc') + 1], 16)
        if w[0].startswith('fx'):
            fx[int(w[0][2:])].append(([int(x, 16) for x in w[1:9]], src, n, first))
        elif w[0] == 'prim':
            alpha, test = int(w[w.index('alpha') + 1], 16), int(w[w.index('test') + 1], 16)
            misc = int(w[w.index('misc') + 1], 16)
            attr = int(w[w.index('attr') + 1], 16)
            blend = attr & 0x40
            uses = []
            if blend and ((alpha >> 4) & 3) == 1:
                uses.append('blend by Ad (ALPHA %02x)' % (alpha & 0xff))
            if test & (1 << 14):
                uses.append('destination alpha test (DATM %d)' % ((test >> 15) & 1))
            if misc & 8:
                uses.append('FBA (alpha bit forced)')
            if misc & 4:
                uses.append('PABE')
            for u in uses:
                dalpha[(u, name(src))] += n

    def by(rows, keyf):
        c = collections.Counter()
        firsts = {}
        for k, src, n, first in rows:
            key = keyf(k, src)
            c[key] += n
            firsts[key] = min(first, firsts.get(key, first))
        return c, firsts

    print('== local-to-local copies (fx8): source, from -> to, size, formats, from a target, from the shown buffer, '
          'opening, same place')
    c, f = by(fx[8], lambda k, s: (name(s), '%x/%d' % (k[0] & 0xffff, k[0] >> 16), '%x/%d' % (k[1] & 0xffff, k[1] >> 16),
                                   psm(k[3] & 0xff), psm(k[3] >> 8), bool(k[4] & 0xff), k[5], k[6], k[7]))
    for key, n in c.most_common(30):
        print('  %8d  first %6d  %s' % (n, f[key], key))
    print('  (sizes vary per copy; largest seen: %s)' % (max(((k[2] & 0xffff, k[2] >> 16) for k, s, n, fi in fx[8]),
                                                              default=None),))
    print('== textures that are a render target (fx3): source, texture base, target base, format, drawn into itself, '
          'size, drawn into, opening')
    c, f = by(fx[3], lambda k, s: (name(s), '%x' % k[0], '%x' % k[1], psm(k[2]), k[3], '%dx%d' % (k[4] & 0xffff, k[4] >> 16),
                                   '%x' % k[5], k[6]))
    for key, n in c.most_common(30):
        print('  %8d  first %6d  %s' % (n, f[key], key))
    print('== StoreImage (fx5): base, size, format, at, opening')
    for k, s, n, first in fx[5]:
        print('  %8d  first %6d  %x %dx%d %s at %d,%d opening %d' % (n, first, k[0], k[1] & 0xffff, k[1] >> 16, psm(k[2]),
                                                                    k[3] & 0xffff, k[3] >> 16, k[4]))
    print('== loads into a render target\'s memory (fx7): source, to, size, format, opening')
    c, f = by(fx[7], lambda k, s: (name(s), '%x/%d' % (k[1] & 0xffff, k[1] >> 16), '%dx%d' % (k[2] & 0xffff, k[2] >> 16),
                                   psm(k[3] >> 8), k[6]))
    for key, n in c.most_common(30):
        print('  %8d  first %6d  %s' % (n, f[key], key))
    print('== display circuits at each finished frame (fx6)')
    for k, s, n, first in sorted(fx[6], key=lambda r: r[3]):
        pm = k[0]
        eb = k[2]
        print('  %8d frames, first %6d: PMODE EN1 %d EN2 %d MMOD %d AMOD %d SLBG %d ALP %d; EXTWRITE %d; EXTBUF base %x '
              'width %d FBIN %d WFFMD %d EMODA %d EMODC %d; EXTDATA %08x; DISPFB1 %05x DISPFB2 %05x; SMODE2 %d; opening %d'
              % (n, first, pm & 1, pm >> 1 & 1, pm >> 5 & 1, pm >> 6 & 1, pm >> 7 & 1, pm >> 8 & 255, k[1], eb & 0x3fff,
                 (eb >> 14 & 63) * 64, eb >> 20 & 3, eb >> 22 & 1, eb >> 23 & 3, eb >> 25 & 3, k[7], k[3], k[4], k[5], k[6]))
    print('== paletted textures (fx9 first sight, fx4 drawn with other entries)')
    tex = collections.defaultdict(lambda: {'pal': set(), 'n_other': 0, 'n_anim': 0, 'tick': 0, 'src': set(), 'open': 0})
    for k, s, n, first in fx[9]:
        t = tex[(k[0], k[1] & 0xff, k[1] >> 8 & 0xff)]
        t['pal'].add(k[2]); t['src'].add(name(s)); t['open'] |= k[5] + 1
    for k, s, n, first in fx[4]:
        t = tex[(k[0], k[1] & 0xff, k[1] >> 8 & 0xff)]
        t['pal'].add(k[2]); t['src'].add(name(s)); t['open'] |= k[5] + 1
        if k[3]:
            t['n_anim'] += n
        else:
            t['n_other'] += n
        if k[4]:
            t['tick'] += n
    single = sum(1 for t in tex.values() if not t['n_other'] and not t['n_anim'])
    print('  %d paletted textures drawn; %d always with the same entries' % (len(tex), single))
    bysrc = collections.defaultdict(lambda: [0, 0, 0, 0, 0, set()])
    for (tbp, p, tbw), t in tex.items():
        for sname in t['src']:
            b = bysrc[(sname, t['open'])]
            b[0] += 1
            b[1] += t['n_other'] > 0
            b[2] += t['n_anim'] > 0
            b[3] += t['tick']
            b[4] += t['n_other'] + t['n_anim']
            b[5].add(psm(p))
    print('  by source (opening 1 no, 2 yes, 3 both): textures, with other palettes chosen, with a palette slot '
          'rewritten, changes within one tick, changes, formats')
    for key, b in sorted(bysrc.items(), key=lambda kv: -kv[1][4]):
        print('  %-40s %d  %5d %5d %5d %9d %9d  %s' % (key[0][:40], key[1], b[0], b[1], b[2], b[3], b[4], ','.join(sorted(b[5]))))
    print('  the textures whose palette slot itself was rewritten (animation), largest first:')
    anim = sorted(((t['n_anim'], tbp, p, tbw, t) for (tbp, p, tbw), t in tex.items() if t['n_anim']), reverse=True)
    for n, tbp, p, tbw, t in anim[:20]:
        print('    %8d  base %x %s width %d, palettes %s, from %s' % (n, tbp, psm(p), tbw * 64,
                                                                   ' '.join('%x/%d' % (q & 0xffff, q >> 16) for q in sorted(t['pal'])[:6]),
                                                                   ', '.join(sorted(t['src']))[:60]))
    print('== destination alpha and alpha-bit features in draws (prim lines): use, source, kicks')
    for key, n in dalpha.most_common(30):
        print('  %10d  %s' % (n, key))


if __name__ == '__main__':
    main()
