#!/usr/bin/env python3
"""sem.py REF.c CAND.c [CAND2.c ...]: semantic check of KMakeSp drafts. Takes the region between the KPutsSetRGBAll line and
`if (mode)` from each file, strips the zero-byte FAKEMATCH devices, compiles REF and each CAND as x86 functions in one
harness (gcc -O1, uninitialized use = error) and compares the sprite bytes and `id` over random kc states.
Prints `OK file` or `BAD file reason`. Exit 1 if any BAD. Import: sem.check(ref_region, cand_region) -> (ok, why)."""
import sys, os, re, subprocess, tempfile
HDR = '/home/dw2/wt/s2/include/044_kanji.h'
def decls(txt):
    a = txt.index('void KMakeSp('); a = txt.index('{', a) + 1
    return ''.join(l for l in txt[a:txt.index('    if (!force')].splitlines(True) if 'Glyph' not in l)
def region(txt):
    a = txt.index('    KPutsSetRGBAll'); a = txt.index('\n', a) + 1
    return txt[a:txt.index('    if (mode)')]
def strip(r):
    # hard-register locals (s3 r?? HI pins): drop `register` and asm("$N")
    r = re.sub(r'(?<![\w])register\s+', '', r); r = re.sub(r'\s*(?:__asm__|asm)\s*\(\s*"\$\d+"\s*\)', '', r)
    r = re.sub(r'__asm__\s*\(\s*""\s*:\s*"\+r"\s*\(\s*\w+\s*\)\s*\)\s*;', ';', r)
    r = re.sub(r'__asm__\s*\(\s*""[^;]*\)\s*;', ';', r)
    r = re.sub(r'\{\s*int\s+(?:t,\s*)?dmy\s*=[^;]*;\s*\}', ';', r)
    return r
_types = None
def types():
    global _types
    if _types is None:
        h = open(HDR).read()
        a = h.index('typedef struct SpAnim'); b = h.index('} KanjiContext;') + len('} KanjiContext;')
        _types = ('typedef unsigned long long u64;\n' + h[a:b] + '\n'
                  'typedef struct GsprmUV { short u, v; int pad; } GsprmUV;\n'
                  'typedef struct { unsigned int x:16, y:16; unsigned int z:32; } BXYZ;\n'
                  'typedef struct { u64 rgbaq; GsprmUV uv; BXYZ xyz; } BVtx;\n'
                  'typedef struct { u64 tex0, prim; BVtx vertex[4]; } GlyphSprite;\n'
                  'enum { GLYPH_COLUMNS = 42, GLYPH_SIZE = 24 };\n'
                  'KanjiContext kc; volatile int gScreenX, gScreenY, gResV_div;\n')
    return _types
FN = '''unsigned int %s(GlyphSprite *sprite) {
%s
%s
    return id;
}
'''
MAIN = r'''
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static unsigned rs = 12345;
static int rnd(int lo, int hi) { rs = rs * 1103515245u + 12345u; return lo + (int)((rs >> 8) % (unsigned)(hi - lo + 1)); }
static int pick(void) { switch (rnd(0, 3)) { case 0: return rnd(-8, 8); case 1: return rnd(-3000, 3000); case 2: return rnd(0, 64); default: return (int)(rs * 2654435761u); } }
int main(void) {
    static GlyphSprite a, b;
    for (int n = 0; n < 40000; n++) {
        kc.x = pick(); kc.y = pick(); kc.cursor_x = pick(); kc.cursor_y = pick(); kc.last_x = pick(); kc.last_y = pick();
        kc.offset_x = pick(); kc.offset_y = pick(); kc.moji_w = pick(); kc.moji_h = pick();
        kc.sp_enabled = rnd(0, 255);
        kc.sprite[kc.sp_enabled].first = rnd(0, 3) ? rnd(0, 2000) : pick(); kc.sprite[kc.sp_enabled].last = rnd(0, 3) ? rnd(0, 2000) : pick();
        gScreenX = pick(); gScreenY = pick(); do gResV_div = rnd(0, 1) ? rnd(1, 4) : pick(); while (gResV_div == 0 || gResV_div == -1);
        memset(&a, 0x5a, sizeof a); memset(&b, 0x5a, sizeof b);
        unsigned ia = ref(&a), ib = cand(&b);
        if (ia != ib || memcmp(&a, &b, sizeof a)) { printf("DIFF %d\n", n); return 1; }
    }
    printf("SAME\n"); return 0;
}
'''
D0 = '    int left, top, right, bottom; unsigned int id; int first, last; int u0, v0, u1, v1;\n'
def check(rref, rcand, dref=D0, dcand=D0):
    src = types() + FN % ('ref', dref, strip(rref)) + FN % ('cand', dcand, strip(rcand)) + MAIN
    d = tempfile.mkdtemp(prefix='sem_', dir='/tmp')
    try:
        open(d + '/h.c', 'w').write(src)
        r = subprocess.run(['gcc', '-O1', '-std=gnu99', '-w', '-Werror=uninitialized', '-Werror=maybe-uninitialized',
                            '-o', d + '/h', d + '/h.c'], capture_output=True, text=True)
        if r.returncode: return False, 'compile: ' + ' '.join(r.stderr.split()[:30])
        r = subprocess.run([d + '/h'], capture_output=True, text=True, timeout=30)
        return r.returncode == 0, r.stdout.strip()
    finally:
        subprocess.run(['rm', '-rf', d])
if __name__ == '__main__':
    t = open(sys.argv[1]).read(); ref, dref = region(t), decls(t); bad = 0
    for f in sys.argv[2:]:
        t = open(f).read(); ok, why = check(ref, region(t), dref, decls(t))
        print(('OK ' if ok else 'BAD ') + f + ('' if ok else ' ' + why)); bad |= not ok
    sys.exit(bad)
