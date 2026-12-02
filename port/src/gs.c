/* port/src/gs.c: a software Graphics Synthesizer and the VIF1 front end (PC build only).

   The DMA controller (dmac.c) hands this file the GIF channel's data (PATH3); vu.c hands it VIF1 DIRECT/DIRECTHL
   payloads (PATH2) through dw2_gif_data and VU1 XGKICKs (PATH1) through dw2_gs_xgkick.

   GIF: PACKED, REGLIST and IMAGE tags. GS: the drawing registers of both contexts, host-to-local and local-to-
   local transfers, and a rasterizer for points, lines, triangles (list/strip/fan) and sprites with Gouraud
   colour, STQ/UV texturing (PSMCT32/24/16/16S, PSMT8/8H/4/4HL/4HH with CLUT, CSM1 and CSM2), TFX, alpha test,
   destination alpha test, depth test and write, alpha blending, FBA, fog, scissor, FBMSK and COLCLAMP.
   Local memory is 4 MB with the GS's page/block/column swizzles, so data written in one format and read in
   another (the usual PS2 tricks) comes out as on the hardware.

   This is the reference renderer: headless and exact before fast. With DW2_FRAMES=DIR in the environment, the
   displayed frame (PMODE/DISPFB/DISPLAY privileged registers at 0x12000000) is written to DIR/frameNNNNN.png
   every DW2_FRAME_EVERY vertical blanks (default 30). */
#include "ps2mem.h"
#include "dw2_host.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef int s32;

char *getenv(const char *name);
struct dw2_ts { long tv_sec, tv_nsec; };
int nanosleep(const struct dw2_ts *req, struct dw2_ts *rem);
static void gs_sync(void);
long long dw2_now_us(void);
extern unsigned int dw2_times[8];
int snprintf(char *out, unsigned int size, const char *format, ...);
/* A short wait between threads: spin first (the other side is usually microseconds away), then sleep. A 20 us
   nanosleep takes far longer than 20 us (timer slack; half a millisecond on Windows; more in a virtual machine),
   and the renderer waits like this many times per frame. The spin is kept to about a tenth of a millisecond: a
   thread with nothing to do spins that long each time its work ends, and thirty thousand turns were a
   millisecond of a whole core, sixty times a second, for each thread. */
#define SPINS 3000u
/* The naps grow while nothing happens: the given length, then twice that, up to half a millisecond. A thread with
   nothing to do then wakes two thousand times a second instead of fourteen thousand (Linux gives a 20 us nap
   back after about 70 us; Windows gives any short nap back after half a millisecond already). */
#define NAP_MAX 500000
static __inline__ void nap_grown(const struct dw2_ts *nap, unsigned int naps)
{
    struct dw2_ts t = *nap;
    t.tv_nsec = naps < 6 ? nap->tv_nsec << naps : NAP_MAX;
    if (t.tv_nsec > NAP_MAX)
        t.tv_nsec = NAP_MAX;
    nanosleep(&t, 0);
}
static __inline__ void relax(unsigned int *spins, const struct dw2_ts *nap)
{
    if (++*spins < SPINS) {
        __asm__ volatile("pause");
        return;
    }
    nap_grown(nap, *spins - SPINS);
}
int atoi(const char *s);
int open(const char *path, int flags, ...);
long write(int fd, const void *buf, unsigned int n);
int close(int fd);
void dw2_log(const char *a, const char *b);
static int ifloor(float f) { int i = (int)f; return i - (f < (float)i); }

/* ---------------------------------------------------------------- local memory and its swizzles */

static u32 *vram;                     /* 4 MB as words (gs_init) */
void *dw2_big_alloc(unsigned int size);

static const u8 block32[4][8] = { { 0, 1, 4, 5, 16, 17, 20, 21 }, { 2, 3, 6, 7, 18, 19, 22, 23 },
                                  { 8, 9, 12, 13, 24, 25, 28, 29 }, { 10, 11, 14, 15, 26, 27, 30, 31 } };
static const u8 block32z[4][8] = { { 24, 25, 28, 29, 8, 9, 12, 13 }, { 26, 27, 30, 31, 10, 11, 14, 15 },
                                   { 16, 17, 20, 21, 0, 1, 4, 5 }, { 18, 19, 22, 23, 2, 3, 6, 7 } };
static const u8 block16[8][4] = { { 0, 2, 8, 10 }, { 1, 3, 9, 11 }, { 4, 6, 12, 14 }, { 5, 7, 13, 15 },
                                  { 16, 18, 24, 26 }, { 17, 19, 25, 27 }, { 20, 22, 28, 30 }, { 21, 23, 29, 31 } };
static const u8 block16s[8][4] = { { 0, 2, 16, 18 }, { 1, 3, 17, 19 }, { 8, 10, 24, 26 }, { 9, 11, 25, 27 },
                                   { 4, 6, 20, 22 }, { 5, 7, 21, 23 }, { 12, 14, 28, 30 }, { 13, 15, 29, 31 } };
static const u8 block16z[8][4] = { { 24, 26, 16, 18 }, { 25, 27, 17, 19 }, { 28, 30, 20, 22 }, { 29, 31, 21, 23 },
                                   { 8, 10, 0, 2 }, { 9, 11, 1, 3 }, { 12, 14, 4, 6 }, { 13, 15, 5, 7 } };
static const u8 block16sz[8][4] = { { 24, 26, 8, 10 }, { 25, 27, 9, 11 }, { 16, 18, 0, 2 }, { 17, 19, 1, 3 },
                                    { 28, 30, 12, 14 }, { 29, 31, 13, 15 }, { 20, 22, 4, 6 }, { 21, 23, 5, 7 } };
static const u8 column32[8][8] = {
    { 0, 1, 4, 5, 8, 9, 12, 13 }, { 2, 3, 6, 7, 10, 11, 14, 15 }, { 16, 17, 20, 21, 24, 25, 28, 29 },
    { 18, 19, 22, 23, 26, 27, 30, 31 }, { 32, 33, 36, 37, 40, 41, 44, 45 }, { 34, 35, 38, 39, 42, 43, 46, 47 },
    { 48, 49, 52, 53, 56, 57, 60, 61 }, { 50, 51, 54, 55, 58, 59, 62, 63 } };
static const u8 column16[8][16] = {
    { 0, 2, 8, 10, 16, 18, 24, 26, 1, 3, 9, 11, 17, 19, 25, 27 },
    { 4, 6, 12, 14, 20, 22, 28, 30, 5, 7, 13, 15, 21, 23, 29, 31 },
    { 32, 34, 40, 42, 48, 50, 56, 58, 33, 35, 41, 43, 49, 51, 57, 59 },
    { 36, 38, 44, 46, 52, 54, 60, 62, 37, 39, 45, 47, 53, 55, 61, 63 },
    { 64, 66, 72, 74, 80, 82, 88, 90, 65, 67, 73, 75, 81, 83, 89, 91 },
    { 68, 70, 76, 78, 84, 86, 92, 94, 69, 71, 77, 79, 85, 87, 93, 95 },
    { 96, 98, 104, 106, 112, 114, 120, 122, 97, 99, 105, 107, 113, 115, 121, 123 },
    { 100, 102, 108, 110, 116, 118, 124, 126, 101, 103, 109, 111, 117, 119, 125, 127 } };
/* 8-bit and 4-bit columns, generated: a block is four columns of four rows; a row's pixels take the column's
   PSMCT32 words in order (x XOR 4 on the row pairs that swap), the byte/nibble lane from x / 8 and row / 2. */
static u16 column8[16][16], column4[16][32];

static void make_columns(void)
{
    int y, x;
    if (!vram)
        vram = dw2_big_alloc(4u << 20);
    for (y = 0; y < 16; y++) {
        int c = y >> 2, r = y & 3, swap = (r >> 1) ^ (c & 1);
        for (x = 0; x < 16; x++) {
            int i = swap ? ((x & 7) ^ 4) : (x & 7);
            column8[y][x] = (u16)(column32[2 * c + (r & 1)][i] * 4 + (((x >> 3) << 1) | (r >> 1)));
        }
        for (x = 0; x < 32; x++) {
            int i = swap ? ((x & 7) ^ 4) : (x & 7);
            column4[y][x] = (u16)(column32[2 * c + (r & 1)][i] * 8 + (((x >> 3) << 1) | (r >> 1)));
        }
    }
    {   /* every byte / nibble of a block exactly once */
        static u8 seen8[256], seen4[512];
        int bad = 0;
        for (y = 0; y < 16; y++)
            for (x = 0; x < 16; x++)
                bad |= seen8[column8[y][x]]++;
        for (y = 0; y < 16; y++)
            for (x = 0; x < 32; x++)
                bad |= seen4[column4[y][x]]++;
        if (bad)
            dw2_log("gs: column tables are not one-to-one", 0);
    }
}

enum { PSMCT32 = 0x00, PSMCT24 = 0x01, PSMCT16 = 0x02, PSMCT16S = 0x0a, PSMT8 = 0x13, PSMT4 = 0x14,
       PSMT8H = 0x1b, PSMT4HL = 0x24, PSMT4HH = 0x2c, PSMZ32 = 0x30, PSMZ24 = 0x31, PSMZ16 = 0x32, PSMZ16S = 0x3a };

/* port/src/texstore.c: the textures and palettes as uploaded (native plan Step 5; DW2_TEXSTORE=check) */
int tst_checking(void);
void tst_put(u32 dpsm, u32 dbp, u32 dbw, u32 x, u32 y, u32 v);
void tst_check(int kind, u32 psm, u32 bp, u32 bw, u32 x, u32 y, u32 want);

/* word address of a 32-bit format pixel; bp in 256-byte blocks, bw in 64-pixel units */
static u32 addr32(u32 bp, u32 bw, u32 x, u32 y, int z)
{
    u32 page = (x >> 6) + (y >> 5) * (bw ? bw : 1);
    u32 blk = z ? block32z[(y >> 3) & 3][(x >> 3) & 7] : block32[(y >> 3) & 3][(x >> 3) & 7];
    return ((bp + page * 32 + blk) * 64 + column32[y & 7][x & 7]) & 0xfffff;
}

/* halfword address of a 16-bit format pixel */
static u32 addr16(u32 bp, u32 bw, u32 x, u32 y, const u8 (*bt)[4])
{
    u32 page = (x >> 6) + (y >> 6) * (bw ? bw : 1);
    u32 blk = bt[(y >> 3) & 7][(x >> 4) & 3];
    return ((bp + page * 32 + blk) * 128 + column16[y & 7][x & 15]) & 0x1fffff;
}

/* byte address of a PSMT8 pixel (page 128x64, block 16x16); bw in 64-pixel units */
static u32 addr8(u32 bp, u32 bw, u32 x, u32 y)
{
    u32 pw = bw >> 1;
    u32 page = (x >> 7) + (y >> 6) * (pw ? pw : 1);
    u32 blk = block32[(y >> 4) & 3][(x >> 4) & 7];
    return ((bp + page * 32 + blk) * 256 + column8[y & 15][x & 15]) & 0x3fffff;
}

/* nibble address of a PSMT4 pixel (page 128x128, block 32x16) */
static u32 addr4(u32 bp, u32 bw, u32 x, u32 y)
{
    u32 pw = bw >> 1;
    u32 page = (x >> 7) + (y >> 7) * (pw ? pw : 1);
    u32 blk = block16[(y >> 4) & 7][(x >> 5) & 3];
    return ((bp + page * 32 + blk) * 512 + column4[y & 15][x & 31]) & 0x7fffff;
}

static const u8 (*block16_for(int psm))[4]
{
    return psm == PSMCT16S ? block16s : psm == PSMZ16 ? block16z : psm == PSMZ16S ? block16sz : block16;
}

/* read a pixel as stored (32-bit: the word; 24: low 24 bits; 16: halfword; 8/4: index) */
/* DW2_TEXPROV=1 (native plan Step 5, a measurement): per 256-byte block of GS memory, who wrote it last (1 a host
   upload, 2 a target's picture read back, 3 a local copy; 0 never), and per texture decode and palette load the
   writers of what it read (prov_acc), logged as counts by kind: what a store of the uploads alone would cover */
static u8 *vprov;
static u32 prov_writer, prov_acc;
static void prov_init(void)
{
    static int on = -1;
    if (on < 0) {
        on = getenv("DW2_TEXPROV") != 0;
        if (on)
            vprov = dw2_big_alloc(16384);
    }
}
/* a texture decode (kind 0) or palette load (1) read memory whose writers are `mask` (bit k: writer k) */
static void prov_note(int kind, u32 base, u32 mask)
{
    static u32 counts[2][16], odd_base[2][16], odd_n[2][16], total;
    int i;
    counts[kind][mask & 15]++;
    if (mask & ~2u) {                        /* not only uploads: remember where (the first 16 places) */
        for (i = 0; i < 16 && odd_n[kind][i] && odd_base[kind][i] != base; i++)
            ;
        if (i < 16) {
            odd_base[kind][i] = base;
            odd_n[kind][i]++;
        }
    }
    if (++total % 20000 == 1) {
        char line[240];
        int k = 0;
        for (i = 0; i < 2; i++) {
            int m;
            k += snprintf(line + k, sizeof line - (unsigned int)k, "%s:", i ? " palettes" : "textures");
            for (m = 0; m < 16; m++)
                if (counts[i][m])
                    k += snprintf(line + k, sizeof line - (unsigned int)k, " %x=%u", m, counts[i][m]);
        }
        dw2_log("texprov: by writers (1 never, 2 upload, 4 target, 8 copy): ", line);
        for (i = 0; i < 2; i++) {
            int m;
            k = 0;
            for (m = 0; m < 16 && odd_n[i][m]; m++)
                k += snprintf(line + k, sizeof line - (unsigned int)k, " %x(%u)", odd_base[i][m], odd_n[i][m]);
            if (k)
                dw2_log(i ? "texprov: palettes not only from uploads at:" : "texprov: textures not only from uploads at:", line);
        }
    }
}
static u32 prov_byte(int psm, u32 bp, u32 bw, u32 x, u32 y)
{
    switch (psm) {
    case PSMCT16: case PSMCT16S: case PSMZ16: case PSMZ16S: return addr16(bp, bw, x, y, block16_for(psm)) * 2;
    case PSMT8: return addr8(bp, bw, x, y);
    case PSMT4: return addr4(bp, bw, x, y) >> 1;
    default: return addr32(bp, bw, x, y, psm == PSMZ32 || psm == PSMZ24) * 4;
    }
}
static u32 vram_read_(int psm, u32 bp, u32 bw, u32 x, u32 y);
static u32 vram_read(int psm, u32 bp, u32 bw, u32 x, u32 y)
{
    if (vprov)
        prov_acc |= 1u << vprov[(prov_byte(psm, bp, bw, x, y) >> 8) & 16383];
    return vram_read_(psm, bp, bw, x, y);
}
static u32 vram_read_(int psm, u32 bp, u32 bw, u32 x, u32 y)
{
    u32 a;
    switch (psm) {
    case PSMCT32: case PSMZ32:
        return vram[addr32(bp, bw, x, y, psm == PSMZ32)];
    case PSMCT24: case PSMZ24:
        return vram[addr32(bp, bw, x, y, psm == PSMZ24)] & 0xffffff;
    case PSMCT16: case PSMCT16S: case PSMZ16: case PSMZ16S:
        return ((u16 *)vram)[addr16(bp, bw, x, y, block16_for(psm))];
    case PSMT8:
        return ((u8 *)vram)[addr8(bp, bw, x, y)];
    case PSMT8H:
        return vram[addr32(bp, bw, x, y, 0)] >> 24;
    case PSMT4:
        a = addr4(bp, bw, x, y);
        return (((u8 *)vram)[a >> 1] >> ((a & 1) * 4)) & 15;
    case PSMT4HL:
        return (vram[addr32(bp, bw, x, y, 0)] >> 24) & 15;
    case PSMT4HH:
        return vram[addr32(bp, bw, x, y, 0)] >> 28;
    }
    return 0;
}

static void vram_write(int psm, u32 bp, u32 bw, u32 x, u32 y, u32 v)
{
    u32 a, *w;
    if (vprov)
        vprov[(prov_byte(psm, bp, bw, x, y) >> 8) & 16383] = (u8)prov_writer;
    switch (psm) {
    case PSMCT32: case PSMZ32:
        vram[addr32(bp, bw, x, y, psm == PSMZ32)] = v;
        return;
    case PSMCT24: case PSMZ24:
        w = &vram[addr32(bp, bw, x, y, psm == PSMZ24)];
        *w = (*w & 0xff000000u) | (v & 0xffffff);
        return;
    case PSMCT16: case PSMCT16S: case PSMZ16: case PSMZ16S:
        ((u16 *)vram)[addr16(bp, bw, x, y, block16_for(psm))] = (u16)v;
        return;
    case PSMT8:
        ((u8 *)vram)[addr8(bp, bw, x, y)] = (u8)v;
        return;
    case PSMT8H:
        w = &vram[addr32(bp, bw, x, y, 0)];
        *w = (*w & 0x00ffffffu) | (v << 24);
        return;
    case PSMT4:
        a = addr4(bp, bw, x, y);
        ((u8 *)vram)[a >> 1] = (u8)((((u8 *)vram)[a >> 1] & (0xf0 >> ((a & 1) * 4))) | ((v & 15) << ((a & 1) * 4)));
        return;
    case PSMT4HL:
        w = &vram[addr32(bp, bw, x, y, 0)];
        *w = (*w & 0xf0ffffffu) | ((v & 15) << 24);
        return;
    case PSMT4HH:
        w = &vram[addr32(bp, bw, x, y, 0)];
        *w = (*w & 0x0fffffffu) | ((v & 15) << 28);
        return;
    }
}

static int psm_bits(int psm)
{
    switch (psm) {
    case PSMCT32: case PSMZ32: return 32;
    case PSMCT24: case PSMZ24: return 24;
    case PSMCT16: case PSMCT16S: case PSMZ16: case PSMZ16S: return 16;
    case PSMT8: case PSMT8H: return 8;
    default: return 4;
    }
}

/* 16-bit colour to 32-bit (TEXA expansion), and back */
static u32 c16to32(u32 c, int aem, u32 ta0, u32 ta1)
{
    u32 r = (c & 31) << 3, g = ((c >> 5) & 31) << 3, b = ((c >> 10) & 31) << 3, a;
    if (aem && !(c & 0x7fff))
        a = 0;
    else
        a = (c & 0x8000) ? ta1 : ta0;
    return r | g << 8 | b << 16 | a << 24;
}

static u32 c32to16(u32 c)
{
    return ((c >> 3) & 31) | (((c >> 11) & 31) << 5) | (((c >> 19) & 31) << 10) | ((c >> 31) << 15);
}

/* ---------------------------------------------------------------- GS registers */

typedef struct ctx {
    u64 tex0, tex1, clamp, xyoffset, scissor, alpha, test, fba, frame, zbuf;
} ctx;

static struct {
    ctx c[2];
    u64 prim, prmode, prmodecont, rgbaq, st, uv, fog, texclut, texa, fogcol, dthe, colclamp, pabe;
    u64 bitbltbuf, trxpos, trxreg, trxdir;
    float q;                          /* PACKED ST's Q, given to the next RGBAQ */
    /* vertex queue */
    struct vtx { s32 x, y; u32 z; u32 rgba; float s, t, q; u32 u, v; u32 f; } v[3];
    int nv, strip_count;
    /* host-to-local transfer in progress */
    int xfer, xx, xy;
    u32 clut[512];                    /* CLUT buffer: 32-bit entries, or raw 16-bit ones (clut16) */
    int clut16;
    u64 last_cbp;
} gs;

unsigned int dw2_gs_path;              /* who feeds the GIF now: 1 XGKICK, 2 VIF1 DIRECT, 3 DMA (debug) */
unsigned int dw2_gs_path_info;         /* XGKICK: the VU1 program's start address */
static u32 tc_gen = 1;                 /* GS memory generation: every transfer (see tc_prepare) */
static u32 clut_gen = 1;               /* CLUT table generation: every load that changed an entry */
unsigned int dw2_gs_stats[8];         /* primitives, transfers, unknown regs, VU1 calls (vu.c), ... */

static u32 bits(u64 v, int lo, int n) { return (u32)((v >> lo) & ((1ull << n) - 1)); }

static ctx *cur_ctx(void)
{
    u64 p = (gs.prmodecont & 1) ? gs.prim : gs.prmode;
    return &gs.c[bits(p, 9, 1)];
}

static u64 prim_attr(void) { return (gs.prmodecont & 1) ? gs.prim : gs.prmode; }

/* ---------------------------------------------------------------- CLUT */

static void load_clut(u64 tex0)
{
    u32 cbp = bits(tex0, 37, 14), cpsm = bits(tex0, 51, 4), csm = bits(tex0, 55, 1), csa = bits(tex0, 56, 5);
    u32 cld = bits(tex0, 61, 3), psm = bits(tex0, 20, 6), i, n;
    int four = psm == PSMT4 || psm == PSMT4HL || psm == PSMT4HH;
    if (!(psm == PSMT8 || psm == PSMT8H || four))
        return;
    switch (cld) {
    case 0: return;
    case 1: break;
    case 2: case 4: gs.last_cbp = cbp; break;
    case 3: case 5: gs.last_cbp = cbp; break;
    }
    if ((cld == 4 || cld == 5) && gs.last_cbp == cbp && 0)
        return;
    n = four ? 16 : 256;
    {   /* The same load as the last one with no transfer in between leaves the table as it is. Models set TEX0
           with a CLUT load for every material, mostly the one already loaded. */
        static u64 memo_key;
        static u32 memo_gen;
        u64 k = (u64)cbp | ((u64)cpsm << 14) | ((u64)csm << 18) | ((u64)csa << 19) | ((u64)four << 24) |
                ((u64)(gs.texclut & 0x3fffffu) << 25) | (1ull << 63);
        if (k == memo_key && memo_gen == tc_gen)
            return;
        memo_key = k;
        memo_gen = tc_gen;
    }
    /* No gs_sync: the raster threads sample decoded textures (tc_prepare), not this table, and waiting for them
       at every material of every model costs more than the drawing. */
    prov_acc = 0;
    for (i = 0; i < n; i++) {
        u32 x, y, c, slot;
        if (csm) {               /* CSM2: a line at TEXCLUT's offset, width CBW */
            x = bits(gs.texclut, 6, 6) * 16 + i;
            y = bits(gs.texclut, 12, 10);
            c = vram_read(cpsm ? PSMCT16 : PSMCT32, cbp, bits(gs.texclut, 0, 6), x, y);
            if (tst_checking())
                tst_check(1, cpsm ? PSMCT16 : PSMCT32, cbp, bits(gs.texclut, 0, 6), x, y, c);
        } else if (four) {       /* CSM1, 8x2 */
            x = i & 7;
            y = i >> 3;
            c = vram_read(cpsm == 0 ? PSMCT32 : cpsm, cbp, 1, x, y);
            if (tst_checking())
                tst_check(1, cpsm == 0 ? PSMCT32 : cpsm, cbp, 1, x, y, c);
        } else {                 /* CSM1, 16x16 with index bits 3 and 4 swapped */
            u32 j = (i & 0xe7) | ((i & 8) << 1) | ((i & 16) >> 1);
            x = j & 15;
            y = j >> 4;
            c = vram_read(cpsm == 0 ? PSMCT32 : cpsm, cbp, 1, x, y);
            if (tst_checking())
                tst_check(1, cpsm == 0 ? PSMCT32 : cpsm, cbp, 1, x, y, c);
        }
        if (gs.clut16 != (cpsm != 0))
            clut_gen++;
        gs.clut16 = cpsm != 0;         /* 16-bit entries stay raw: TEXA applies when a texel is read */
        slot = four ? (csa * 16 + i) & 511 : (i + (cpsm ? 0 : 0)) & 511;
        if (four && !cpsm)
            slot = ((csa & 15) * 16 + i) & 255;
        if (gs.clut[slot] != c) {
            gs.clut[slot] = c;
            clut_gen++;
        }
    }
    if (vprov)
        prov_note(1, cbp, prov_acc);         /* (DW2_TEXPROV) */
}

/* ---------------------------------------------------------------- texturing */

/* ---- decoded texture cache. A texture used for drawing is decoded once to RGBA and sampled from there. An
   entry is one texture with one palette: TEX0's base, width and format, TEXA, and a hash of the CLUT entries the
   format reads, so the characters of a scene (each material with its own CLUT, loaded in turn) stay decoded from
   frame to frame. Every host-to-local or local-to-local transfer bumps a generation, which empties the cache; a
   texture inside a buffer drawn to recently (feedback and render-to-texture effects) is read from GS memory
   directly. */
typedef struct tcent { u64 tex0; u64 texa; u64 chash; u32 gen; int w, h; u32 cap; u32 *pix; } tcent;
#define TC_N 128
static tcent tcache[TC_N];
static unsigned int tc_stats[4];            /* decodes, decoded texels, cache emptyings by transfers, hits (frame log) */
static tcent *tc_last;                      /* the entry of the previous primitive: the usual hit */
static int tc_next;

/* the CLUT entries a texture of this TEX0 reads, as a hash (0 for direct colour) */
static u64 clut_hash(u64 t0)
{
    static u64 h8, h4[16];
    static u32 g8, g4[16];
    u32 psm = bits(t0, 20, 6), i;
    u64 h = 0xcbf29ce484222325ull;
    if (psm == PSMT8 || psm == PSMT8H) {
        if (g8 != clut_gen) {
            for (i = 0; i < 256; i++)
                h = (h ^ gs.clut[i]) * 0x100000001b3ull;
            h8 = (h ^ (u64)gs.clut16) * 0x100000001b3ull;
            g8 = clut_gen;
        }
        return h8 | 1;
    }
    if (psm == PSMT4 || psm == PSMT4HL || psm == PSMT4HH) {
        u32 csa = bits(t0, 56, 5) & 15;
        if (g4[csa] != clut_gen) {
            for (i = 0; i < 16; i++)
                h = (h ^ gs.clut[csa * 16 + i]) * 0x100000001b3ull;
            h4[csa] = (h ^ (u64)gs.clut16 ^ 0x44) * 0x100000001b3ull;
            g4[csa] = clut_gen;
        }
        return h4[csa] | 1;
    }
    return 0;
}
static u32 tex_fetch_raw(u64 tex0, int x, int y);
unsigned int dw2_px[6];               /* (the frame log's pixel counts: the software renderer's, gone) */
static int nofog, noz, notex;          /* DW2_NOFOG, DW2_NOZ, DW2_NOTEX: without fog, depth test, textures (debug) */
static void gs_sync(void) {}          /* (there are no raster threads to wait for) */

/* Areas of GS memory drawn to or copied into recently, in blocks [lo, hi): a texture inside one is read live (it
   changes while cached copies would not). An area is the buffer width times the rows written, rounded to pages,
   and it counts for two frames after it was last written: the title's crystals copy into a work area that in a
   battle holds ordinary textures, and when such areas never expired, 1.4 million battle primitives a second were
   drawn on the GS thread after draining the raster threads. */
static struct { u32 lo, hi, frame; } tc_area[8];
unsigned int dw2_vblanks(void);
#define tc_frame (dw2_vblanks() / 2)           /* frames: two fields each */
static void tc_note_area(u32 lo, u32 hi)
{
    int i, old = 0;
    for (i = 0; i < 8; i++) {
        if (tc_area[i].lo == lo && tc_area[i].hi) {
            if (tc_frame - tc_area[i].frame > 2 || hi > tc_area[i].hi)
                tc_gen++;                    /* drawn again after it expired: cached copies of it are old */
            if (hi > tc_area[i].hi) tc_area[i].hi = hi;
            tc_area[i].frame = tc_frame;
            return;
        }
        if (tc_area[i].frame < tc_area[old].frame || !tc_area[i].hi)
            old = i;
        if (!tc_area[old].hi) break;
    }
    tc_area[old].lo = lo;
    tc_area[old].hi = hi;
    tc_area[old].frame = tc_frame;
    tc_gen++;                                /* a new area: copies of textures in it may be cached */
}

/* the blocks a buffer of `bw` 64-pixel units, format psm, covers in its first `rows` rows */
static u32 area_blocks(u32 bw, int psm, u32 rows)
{
    u32 ph = (psm == PSMCT32 || psm == PSMCT24 || psm == PSMZ32 || psm == PSMZ24) ? 32u :
             (psm == PSMT4 || psm == PSMT4HL || psm == PSMT4HH) ? 128u : 64u;
    if (psm == PSMT8 || psm == PSMT4) bw = (bw + 1) / 2;   /* their pages are 128 pixels wide */
    return (bw ? bw : 1) * ((rows + ph - 1) / ph) * 32u;
}

/* per frame buffer (FBP): drawn with the half-line Y offset (sceGsSetHalfOffset), i.e. it holds the odd lines of
   an interlaced picture (frame_out's deinterlacing) */
static u8 fb_half[512];

static u32 tex_fetch_raw(u64 tex0, int x, int y)
{
    u32 tbp = bits(tex0, 0, 14), tbw = bits(tex0, 14, 6), psm = bits(tex0, 20, 6), v;
    v = vram_read(psm, tbp, tbw, (u32)x, (u32)y);
    if (tst_checking())
        tst_check(0, psm, tbp, tbw, (u32)x, (u32)y, v);   /* (DW2_TEXSTORE=check, port/src/texstore.c) */
    switch (psm) {
    case PSMCT32: return v;
    case PSMCT24: return v | ((bits(gs.texa, 15, 1) && !(v & 0xffffff)) ? 0 : bits(gs.texa, 0, 8) << 24);
    case PSMCT16: case PSMCT16S: return c16to32(v, bits(gs.texa, 15, 1), bits(gs.texa, 0, 8), bits(gs.texa, 32, 8));
    case PSMT8: case PSMT8H: v = gs.clut[v & 255]; break;
    default: v = gs.clut[(bits(tex0, 56, 5) & 15) * 16 + (v & 15)]; break;
    }
    return gs.clut16 ? c16to32(v, bits(gs.texa, 15, 1), bits(gs.texa, 0, 8), bits(gs.texa, 32, 8)) : v;
}

/* a vertex arrives; kick draws when the primitive is complete */
/* DW2_GSLOG=N: the first 16000 primitives after vertical blank N go to gslog.txt in DW2_FRAMES (or the current
   directory): prim attr ctx | x y z of the kicking vertex | rgba | tex0 | frame | zbuf | test | alpha (hex) */
static int gslog_fd = -1, gslog_left = 16000;
static volatile int gslog_armed;
void dw2_gs_log_arm(void)
{
    char path[300];
    const char *dir = getenv("DW2_FRAMES"), *p2;
    int k = 0;
    for (p2 = dir ? dir : "."; *p2 && k < 280; ) path[k++] = *p2++;
    for (p2 = "/gslog.txt"; *p2; ) path[k++] = *p2++;
    path[k] = 0;
    gslog_fd = open(path, 0x241, 0644);          /* open() is safe in the vertical-blank signal handler */
    gslog_armed = 1;
}

static void gslog(int type, u64 attr, ctx *c, const struct vtx *v)
{
    static const char hx[] = "0123456789abcdef";
    char line[200];
    u32 vals[17] = { (u32)type, (u32)attr, (u32)(c - gs.c), (u32)v->x, (u32)v->y, v->z, v->rgba,
                     (u32)c->tex0, (u32)(c->tex0 >> 32), (u32)c->frame, (u32)c->zbuf, (u32)c->test, (u32)c->alpha, v->u, v->v, (u32)c->tex1, (u32)(c->tex1 >> 32) };
    int k = 0, i, d;
    {   /* DW2_GSLOG_NOT=HEX: leave out the primitives drawn to that FRAME value (to see past a scene's bulk) */
        static u32 skip, have = 2;
        if (have == 2) {
            const char *e = getenv("DW2_GSLOG_NOT");
            have = e != 0;
            for (; e && *e; e++)
                skip = skip * 16 + (u32)(*e <= '9' ? *e - '0' : (*e | 32) - 'a' + 10);
        }
        if (have && (u32)c->frame == skip)
            return;
    }
    for (i = 0; i < 17; i++) {
        for (d = 28; d >= 0; d -= 4) line[k++] = hx[(vals[i] >> d) & 15];
        line[k++] = i == 16 ? '\n' : ' ';
    }
    write(gslog_fd, line, (unsigned int)k);
    if (--gslog_left <= 0) {
        close(gslog_fd);
        gslog_fd = 0;
    }
}


/* DW2_GSCENSUS=1: which GS features the game uses. Every distinct combination of primitive type and attributes,
   blend equation, tests, draw and depth buffer and texture kind is counted, and so is every distinct transfer; the
   table goes to gscensus.txt in the current directory every 600 vertical blanks (written over). */
static int census_on = -1;
static u32 census_src;                  /* where the data being drawn came from (dw2_gs_source; native plan, step 0) */
static u32 rc_obj, rc_obj_size, rc_in;    /* the renderer's last object, and whether a command is being played (a check) */
#define CENS_MAX 16384
static struct cen { u32 k[10]; u32 n, first; } *cens;
static int ncens;
static int *cens_slot;
static void census_add(const u32 *k)
{
    u32 h = 2166136261u;
    int i, s;
    if (!cens) {
        cens = dw2_big_alloc(CENS_MAX * sizeof *cens);
        cens_slot = dw2_big_alloc(CENS_MAX * 2 * sizeof *cens_slot);
        for (i = 0; i < CENS_MAX * 2; i++)
            cens_slot[i] = -1;
    }
    for (i = 0; i < 10; i++)
        h = (h ^ k[i]) * 16777619u;
    for (s = (int)(h & (CENS_MAX * 2 - 1));; s = (s + 1) & (CENS_MAX * 2 - 1)) {
        i = cens_slot[s];
        if (i < 0)
            break;
        if (!__builtin_memcmp(cens[i].k, k, sizeof cens[i].k)) {
            cens[i].n++;
            return;
        }
    }
    if (ncens < CENS_MAX) {
        cens_slot[s] = ncens;
        __builtin_memcpy(cens[ncens].k, k, sizeof cens[ncens].k);
        cens[ncens].n = 1;
        cens[ncens++].first = dw2_vblanks();
    }
}

static void census_prim(int type, u64 attr, ctx *c)
{
    u32 k[10];
    k[0] = 1;
    k[1] = (u32)type | (u32)(attr & 0x7f8);
    k[2] = (u32)(c->alpha & 0xff) | (bits(c->alpha, 4, 2) == 2 ? bits(c->alpha, 32, 8) << 8 : 0);
    k[3] = (u32)c->test & 0x7f00f;                                   /* without AREF */
    k[4] = bits(c->frame, 0, 9) | bits(c->frame, 16, 6) << 9 | bits(c->frame, 24, 6) << 16;
    k[5] = bits(c->frame, 32, 32);
    k[6] = bits(c->zbuf, 0, 9) | bits(c->zbuf, 24, 4) << 16 | bits(c->zbuf, 32, 1) << 24;
    k[7] = bits(attr, 4, 1) ? bits(c->tex0, 20, 6) | bits(c->tex0, 34, 3) << 8 | bits(c->tex1, 5, 4) << 12 |
                               bits(c->clamp, 0, 4) << 16 : 0xffffffffu;
    k[8] = (u32)(gs.dthe & 1) | (u32)(gs.colclamp & 1) << 1 | (u32)(gs.pabe & 1) << 2 | (u32)(c->fba & 1) << 3 |
           (u32)((bits(c->xyoffset, 32, 16) & 15) >= 8) << 4;
    k[9] = census_src;
    census_add(k);
}

static void census_xfer(void)
{
    u32 k[10] = { 2 };
    u32 dir = bits(gs.trxdir, 0, 2), i;
    u32 sbp = bits(gs.bitbltbuf, 0, 14), dbp = bits(gs.bitbltbuf, 32, 14);
    k[1] = dir;
    k[2] = bits(gs.bitbltbuf, 24, 6) | bits(gs.bitbltbuf, 56, 6) << 8;
    for (i = 0; i < 8; i++) {                    /* does it read or write a recent draw buffer? which */
        if (!tc_area[i].hi || tc_frame - tc_area[i].frame > 2)
            continue;
        if (dir == 2 && sbp >= tc_area[i].lo && sbp < tc_area[i].hi) k[3] = tc_area[i].lo + 1;
        if (dbp >= tc_area[i].lo && dbp < tc_area[i].hi) k[4] = tc_area[i].lo + 1;
    }
    if (k[3] || k[4]) {
        k[5] = dir == 2 ? sbp : 0;
        k[6] = dbp;
        k[7] = 0;
    }
    k[9] = census_src;
    census_add(k);
}

static void census_dump(void)
{
    static char *buf;
    int fd, i, o = 0;
    if (!cens)
        return;
    if (!buf)
        buf = dw2_big_alloc(CENS_MAX * 180);
    for (i = 0; i < ncens; i++) {
        const u32 *k = cens[i].k;
        if (k[0] == 1)
            o += snprintf(buf + o, 160, "prim t%u attr %03x alpha %04x test %05x fb %x w%u psm %02x msk %08x z %x psm %x zmsk %u tex %08x misc %02x sc %08x n %u first %u\n",
                          k[1] & 7, k[1] & 0x7f8, k[2], k[3], (k[4] & 511) * 32, (k[4] >> 9) & 63, k[4] >> 16, k[5],
                          (k[6] & 511) * 32, (k[6] >> 16) & 15, k[6] >> 24, k[7], k[8], k[9], cens[i].n, cens[i].first);
        else
            o += snprintf(buf + o, 180, "xfer dir %u psm %04x srcbuf %x dstbuf %x sbp %x dbp %x wh %08x sc %08x n %u first %u\n", k[1],
                          k[2], k[3], k[4], k[5], k[6], k[7], k[9], cens[i].n, cens[i].first);
    }
    fd = open("gscensus.txt", 0x241, 0644);
    if (fd >= 0) {
        write(fd, buf, (unsigned int)o);
        close(fd);
    }
}


#define SOURCE_MARK 0x44573247u
#define TICK_MARK 0x4457324bu
static volatile unsigned int dw2_gs_clock;     /* the tick the drawing is of (dw2_gs_tick) */
static void frame_switch(u32 was, u32 now);
static void frame_out(int done_fbp, int to_file);
static void note_shown(void);
static long long presented_at;
static int is_shown(u32 fbp);
static u64 disp_reg(void);
extern volatile int dw2_gs_present_hold;
#include "region.h"
#include "dw2_regions.h"
#include "gs_gpu.h"

static void vertex(s32 x, s32 y, u32 z, u32 f, int kick)
{
    u64 attr = prim_attr();
    int type = bits(gs.prim, 0, 3);
    if (!gpu_on)
        return;                             /* (no GPU renderer: nothing draws; gs_start says so) */
    if (census_on > 0 && kick)
        census_prim(type, attr, cur_ctx());  /* (counts drawing kicks: a list's every vertex, a strip's) */
    gpu_vertex(x, y, z, f, kick);
}

/* ---------------------------------------------------------------- transfers */

static void xfer_start(void)
{
    prov_init();
    gs_sync();
    tc_gen++;
    tc_stats[2]++;
    if (gpu)
        gpu_xfer();
    u32 dir = bits(gs.trxdir, 0, 2);
    gs.xx = 0;
    gs.xy = 0;
    gs.xfer = dir == 0 && !g_xfer_drop;
    if (dir == 0 || dir == 2)
        tex_survey_upload(bits(gs.bitbltbuf, 32, 14), bits(gs.bitbltbuf, 48, 6), bits(gs.bitbltbuf, 56, 6), bits(gs.trxpos, 32, 11),
                          bits(gs.trxpos, 48, 11), bits(gs.trxreg, 0, 12), bits(gs.trxreg, 32, 12));
    g_xfer_drop = 0;
    dw2_gs_stats[1]++;
    if (census_on > 0)
        census_xfer();
    if (gslog_fd > 0) {                /* the GS log also lists transfers: "xfer" dir bitbltbuf trxpos trxreg */
        char line[96];
        int k = snprintf(line, sizeof line, "xfer %u %016llx %016llx %016llx\n", dir, gs.bitbltbuf, gs.trxpos,
                         gs.trxreg);
        write(gslog_fd, line, (unsigned int)k);
    }
    if (dir == 2) {                    /* local to local */
        u32 sbp = bits(gs.bitbltbuf, 0, 14), sbw = bits(gs.bitbltbuf, 16, 6), spsm = bits(gs.bitbltbuf, 24, 6);
        u32 dbp = bits(gs.bitbltbuf, 32, 14), dbw = bits(gs.bitbltbuf, 48, 6), dpsm = bits(gs.bitbltbuf, 56, 6);
        /* textures copied into from the frame (the title's crystal faces copy their screen rectangle before each
           face is drawn) are sampled live, as render targets are: decoding the whole texture again after every
           copy cost 18 x 1024 x 256 texels a frame there */
        u32 sx = bits(gs.trxpos, 0, 11), sy = bits(gs.trxpos, 16, 11), dx = bits(gs.trxpos, 32, 11), dy = bits(gs.trxpos, 48, 11);
        u32 w = bits(gs.trxreg, 0, 12), h = bits(gs.trxreg, 32, 12), x, y;
        tc_note_area(dbp, dbp + area_blocks(dbw, (int)dpsm, dy + h));
        prov_writer = 3;                   /* (DW2_TEXPROV: a local copy) */
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++)
                vram_write(dpsm, dbp, dbw, (dx + x) & 2047, (dy + y) & 2047, vram_read(spsm, sbp, sbw, (sx + x) & 2047, (sy + y) & 2047));
    }
}

/* host-to-local data (IMAGE mode or HWREG), as 64-bit units */
static void xfer_data(const u32 *w, unsigned int nwords)
{
    gs_sync();
    prov_writer = 1;                   /* (DW2_TEXPROV: a host upload) */
    tc_gen++;
    u32 dbp = bits(gs.bitbltbuf, 32, 14), dbw = bits(gs.bitbltbuf, 48, 6), dpsm = bits(gs.bitbltbuf, 56, 6);
    u32 dx = bits(gs.trxpos, 32, 11), dy = bits(gs.trxpos, 48, 11);
    u32 rw = bits(gs.trxreg, 0, 12), rh = bits(gs.trxreg, 32, 12);
    int bpp = psm_bits((int)dpsm);
    unsigned int i;
    if (!gs.xfer || !rw)
        return;
    if (bpp == 24) {                   /* 24-bit: packed 3 bytes per pixel */
        const u8 *b = (const u8 *)w;
        for (i = 0; i + 3 <= nwords * 4 && gs.xy < (int)rh; i += 3) {
            vram_write((int)dpsm, dbp, dbw, (dx + gs.xx) & 2047, (dy + gs.xy) & 2047, b[i] | b[i + 1] << 8 | b[i + 2] << 16);
            if (tst_checking())
                tst_put(dpsm, dbp, dbw, (dx + gs.xx) & 2047, (dy + gs.xy) & 2047, b[i] | b[i + 1] << 8 | b[i + 2] << 16);
            if (++gs.xx >= (int)rw) { gs.xx = 0; gs.xy++; }
        }
    } else {
        int per = 32 / bpp;
        for (i = 0; i < nwords && gs.xy < (int)rh; i++) {
            int k;
            for (k = 0; k < per && gs.xy < (int)rh; k++) {
                u32 v = bpp == 32 ? w[i] : (w[i] >> (k * bpp)) & ((1u << bpp) - 1);
                vram_write((int)dpsm, dbp, dbw, (dx + gs.xx) & 2047, (dy + gs.xy) & 2047, v);
                if (tst_checking())
                    tst_put(dpsm, dbp, dbw, (dx + gs.xx) & 2047, (dy + gs.xy) & 2047, v);
                if (++gs.xx >= (int)rw) { gs.xx = 0; gs.xy++; }
            }
        }
    }
    if (gs.xy >= (int)rh)
        gs.xfer = 0;
}

/* ---------------------------------------------------------------- register writes */

static void reg_write(int r, u64 v)
{
    if (gslog_fd > 0 && (r == 0x4c || r == 0x4d)) {   /* the GS log: draw buffer changes, "reg" number value */
        char line[64];
        int k = snprintf(line, sizeof line, "reg %02x %016llx path %u\n", r, v, dw2_gs_path);
        write(gslog_fd, line, (unsigned int)k);
    }
    if (r >= 0x4c && r <= 0x4f) {          /* FRAME, ZBUF in a format the GS does not have: whose data it was */
        u32 psm = (u32)(v >> 24) & (r <= 0x4d ? 0x3fu : 0xfu);
        int ok = r <= 0x4d ? (psm <= 2 || psm == 0xa || (psm >= 0x30 && psm <= 0x32) || psm == 0x3a) : (psm <= 2 || psm == 0xa);
        static u32 told;
        if (!ok && told++ < 12) {
            char line[160];
            snprintf(line, sizeof line, "register %02x = %016llx; %s, the renderer's last object %08x (%u bytes), path %u, "
                     "data %08x", r, v, rc_in ? "a renderer command" : "a packet", rc_obj, rc_obj_size, dw2_gs_path,
                     census_src);
            dw2_log("gs: an impossible buffer format: ", line);
        }
    }
    if (r > 5 && r != 0x0a && r != 0x0c && r != 0x0d)
        g_dirty = 1;                       /* the GPU renderer's drawing state is built again at the next vertex */
    switch (r) {
    case 0x00: gs.prim = v; gs.nv = 0; g_dirty = g_newprim = 1; break;
    case 0x01: gs.rgbaq = v; gs.q = *(float *)&(u32){ bits(v, 32, 32) }; break;
    case 0x02: gs.st = v; break;
    case 0x03: gs.uv = v; break;
    case 0x04: vertex((s32)bits(v, 0, 16), (s32)bits(v, 16, 16), bits(v, 32, 24), bits(v, 56, 8), 1); break;
    case 0x05: vertex((s32)bits(v, 0, 16), (s32)bits(v, 16, 16), bits(v, 32, 32), 0, 1); break;
    case 0x0c: vertex((s32)bits(v, 0, 16), (s32)bits(v, 16, 16), bits(v, 32, 24), bits(v, 56, 8), 0); break;
    case 0x0d: vertex((s32)bits(v, 0, 16), (s32)bits(v, 16, 16), bits(v, 32, 32), 0, 0); break;
    case 0x06: case 0x07: gs.c[r - 6].tex0 = v; load_clut(v); break;
    case 0x08: case 0x09: gs.c[r - 8].clamp = v; break;
    case 0x0a: gs.fog = v; break;
    case 0x14: case 0x15: gs.c[r - 0x14].tex1 = v; break;
    case 0x16: case 0x17: {   /* TEX2: TEX0's PSM and CLUT fields only */
        ctx *c = &gs.c[r - 0x16];
        u64 keep = c->tex0 & ~((0x3full << 20) | (0x7ffffffull << 37));
        c->tex0 = keep | (v & ((0x3full << 20) | (0x7ffffffull << 37)));
        load_clut(c->tex0);
        break;
    }
    case 0x18: case 0x19:
        if ((v & 0xffff0000ffff0000ull) && dw2_gs_stats[6]++ < 4) {   /* fields only in bits 0-15 and 32-47 */
            static const char hx[] = "0123456789abcdef";
            char line[64];
            u32 vals[3] = { dw2_gs_path, dw2_gs_path_info, (u32)v };
            int k = 0, i, d;
            for (i = 0; i < 3; i++) {
                for (d = 28; d >= 0; d -= 4) line[k++] = hx[(vals[i] >> d) & 15];
                line[k++] = ' ';
            }
            line[k] = 0;
            dw2_log("gs: bad XYOFFSET write, path info value: ", line);
        }
        gs.c[r - 0x18].xyoffset = v;
        break;
    case 0x1a: gs.prmodecont = v; break;
    case 0x1b: gs.prmode = v; break;
    case 0x1c: gs.texclut = v; break;
    case 0x3b: gs.texa = v; break;
    case 0x3d: gs.fogcol = v; break;
    case 0x40: case 0x41: gs.c[r - 0x40].scissor = v; break;
    case 0x42: case 0x43: gs.c[r - 0x42].alpha = v; break;
    case 0x45: gs.dthe = v; break;
    case 0x46: gs.colclamp = v; break;
    case 0x47: case 0x48: gs.c[r - 0x47].test = v; break;
    case 0x49: gs.pabe = v; break;
    case 0x4a: case 0x4b: gs.c[r - 0x4a].fba = v; break;
    case 0x4c: case 0x4d: {
        u32 was = bits(gs.c[r - 0x4c].frame, 0, 9), now = bits(v, 0, 9);
        gs.c[r - 0x4c].frame = v;
        if (was != now)
            frame_switch(was, now);
        break;
    }
    case 0x4e: case 0x4f: gs.c[r - 0x4e].zbuf = v; break;
    case 0x50: gs.bitbltbuf = v; break;
    case 0x51: gs.trxpos = v; break;
    case 0x52: gs.trxreg = v; break;
    case 0x53: gs.trxdir = v; xfer_start(); break;
    case 0x54: { u32 w[2] = { (u32)v, (u32)(v >> 32) }; xfer_data(w, 2); break; }
    case 0x22: case 0x34: case 0x35: case 0x36: case 0x37: case 0x3f: case 0x44:
    case 0x60: case 0x61: case 0x62:
        if (r == 0x61)
            DW2_REG64(DW2_GS_CSR) |= 2;  /* FINISH event */
        if (r == 0x60)
            DW2_REG64(DW2_GS_CSR) |= 1;  /* SIGNAL event */
        break;
    default:
        dw2_gs_stats[2]++;
        break;
    }
}

/* ---------------------------------------------------------------- the renderer's draws (port/src/render.c)

   While the packet path draws part of every frame, a draw of the renderer (port/include/dw2_render.h) comes
   through the queue, in order with the packets, and is played here as the drawing state and vertices it stands
   for: the same state and the same vertices as the packet it replaces, so the picture is the same pixel for
   pixel, and what it leaves set is what the packet left. This goes with the GS model (native plan, Step 6). */
#include "dw2_render.h"
#define RENDER_MARK 0x44573249u
enum { RC_DRAW = 1, RC_OBJECT = 2, RC_WORD = 3, RC_PIXELS = 4, RC_REF = 5 };
u64 dw2_render_texture_word(int handle);   /* render.c */

static void render_material(const r_material *m)
{
    int k;
    if (m->set & R_SET_PRIM)
        reg_write(0, (u64)(m->prim & 7) | (u64)(m->gouraud & 1) << 3 | (u64)(m->textured & 1) << 4 |
                     (u64)(m->fog & 1) << 5 | (u64)(m->blend_on & 1) << 6 | (u64)(m->antialias & 1) << 7 |
                     (u64)(m->texels & 1) << 8 | (u64)(m->context & 1) << 9);
    k = m->setup & 1;
    if (m->set & R_SET_TEXTURE)
        reg_write(6 + k, (dw2_render_texture_word(m->texture) & ~(7ull << 34)) | (u64)(m->texture_alpha & 1) << 34 |
                         (u64)(m->texfunc & 3) << 35);
    if (m->set & R_SET_REREAD)
        reg_write(0x3f, 0);
    if (m->set & R_SET_PALETTE)
        reg_write(0x16 + k, dw2_render_texture_word(m->palette));
    if (m->set & R_SET_SAMPLER)
        reg_write(0x14 + k, m->sampler);
    if (m->set & R_SET_WRAP)
        reg_write(8 + k, (u64)(m->wrap_u & 3) | (u64)(m->wrap_v & 3) << 2 | (u64)(m->region[0] & 0x3ff) << 4 |
                         (u64)(m->region[1] & 0x3ff) << 14 | (u64)(m->region[2] & 0x3ff) << 24 |
                         (u64)(m->region[3] & 0x3ff) << 34);
    if (m->set & R_SET_BLEND)
        reg_write(0x42 + k, (u64)(m->blend_a & 3) | (u64)(m->blend_b & 3) << 2 | (u64)(m->blend_c & 3) << 4 |
                            (u64)(m->blend_d & 3) << 6 | (u64)m->blend_fixed << 32);
    if (m->set & R_SET_TESTS)
        reg_write(0x47 + k, (u64)(m->atest_on & 1) | (u64)(m->atest & 7) << 1 | (u64)m->atest_ref << 4 |
                            (u64)(m->atest_fail & 3) << 12 | (u64)(m->dtest_on & 1) << 14 |
                            (u64)(m->dtest_one & 1) << 15 | (u64)(m->ztest_on & 1) << 16 | (u64)(m->ztest & 3) << 17);
    if (m->set & R_SET_ALPHA_BIT)
        reg_write(0x4a + k, m->alpha_bit & 1);
}

static void render_cmd_(const u32 *p, u32 nqw);
static void render_cmd(const u32 *p, u32 nqw)
{
    rc_in = 1;
    render_cmd_(p, nqw);
    rc_in = 0;
}
static void render_cmd_(const u32 *p, u32 nqw)
{
    census_src = 1;                          /* (DW2_GSCENSUS: the renderer's, not a packet) */
    if (p[0] == RC_PIXELS) {
        u32 i;
        for (i = 0; i < p[1] && 1 + i < nqw; i++)
            xfer_data(p + 4 + i * 4, 4);
        return;
    }
    if (p[0] == RC_WORD) {
        reg_write((int)p[1], p[2] | (u64)p[3] << 32);
        return;
    }
    if (p[0] == RC_OBJECT) {
        rc_obj = p[1];
        rc_obj_size = p[2];
        if (gpu_on)
            g_source(p[1], p[2]);
        return;
    }
    if (p[0] == RC_DRAW) {
        const r_material *m = (const r_material *)(p + 4);
        u32 mq = (sizeof(r_material) + 15) / 16, n = p[1], i;
        const r_vertex *v = (const r_vertex *)(p + 4 + mq * 4);
        if (1 + mq + n * 2 > nqw)
            return;
        census_src = 1;                      /* (DW2_GSCENSUS: the renderer's, not a packet) */
        render_material(m);
        gs.q = 1.0f;
        for (i = 0; i < n; i++, v++) {
            u32 q;
            __builtin_memcpy(&q, &v->q, 4);
            if (bits(prim_attr(), 8, 1)) {
                gs.uv = ((u64)(s32)(v->u * 16.0f) & 0x3fff) | ((u64)(s32)(v->v * 16.0f) & 0x3fff) << 16;
            } else {
                u32 su, sv;
                __builtin_memcpy(&su, &v->u, 4);
                __builtin_memcpy(&sv, &v->v, 4);
                gs.st = su | (u64)sv << 32;
                gs.q = v->q;
            }
            __builtin_memcpy(&q, &gs.q, 4);
            gs.rgbaq = v->rgba | (u64)q << 32;
            vertex((s32)(v->x * 16.0f) & 0xffff, (s32)(v->y * 16.0f) & 0xffff, v->z, v->fog, !v->skip);
        }
    }
}

static struct { u32 left, at, cap; u32 *buf; } rc;

/* ---------------------------------------------------------------- GIF */

static struct { int active, mode, nreg, reg, left; u64 regs, tag_prim; int pre; } gif;

/* the GIF unit for one path: consumes quadwords, keeping its tag state between deliveries */
static const u32 *census_qsrc;          /* DW2_GSCENSUS: the source of each quadword being consumed (gs_thread) */
static void gif_qwords(const u32 *q, unsigned int n)
{
    unsigned int i;
    for (i = 0; i < n; i++, q += 4) {
        if (census_qsrc)
            census_src = census_qsrc[i];
        u64 lo = q[0] | (u64)q[1] << 32, hi = q[2] | (u64)q[3] << 32;
        if (rc.left) {                                              /* a renderer's draw (render_cmd) */
            __builtin_memcpy(rc.buf + rc.at * 4, q, 16);
            rc.at++;
            if (!--rc.left)
                render_cmd(rc.buf, rc.at);
            continue;
        }
        if (!gif.active && q[0] == 0 && q[2] == RENDER_MARK) {
            if (q[1] > rc.cap) {
                rc.cap = q[1] < (1u << 16) ? 1u << 16 : q[1];
                rc.buf = dw2_big_alloc(rc.cap * 16);
            }
            rc.left = q[1];
            rc.at = 0;
            continue;
        }
        if (!gif.active && q[0] == 0 && q[2] == SOURCE_MARK) {      /* dw2_gs_source: not GIF data */
            if (gpu_on)
                g_source(q[3], q[1]);
            continue;
        }
        if (!gif.active && q[0] == 0 && q[2] == TICK_MARK) {        /* dw2_gs_tick */
            dw2_gs_clock = q[3];
            continue;
        }
        if (!gif.active && q[0] == 0 && q[2] == GRAY_MARK) {        /* gray_take */
            g_gray(0, 0, q[3]);
            continue;
        }
        if (!gif.active) {
            gif.left = (int)(lo & 0x7fff);
            gif.pre = (int)((lo >> 46) & 1);
            gif.mode = (int)((lo >> 58) & 3);
            gif.nreg = (int)((lo >> 60) & 15);
            if (!gif.nreg) gif.nreg = 16;
            gif.regs = hi;
            gif.reg = 0;
            if (gif.pre && gif.mode == 0)
                reg_write(0, (lo >> 47) & 0x7ff);
            gs.q = 1.0f;
            gif.active = gif.left > 0;
            continue;
        }
        if (gif.mode == 0) {           /* PACKED: one register per quadword */
            int r = (int)((gif.regs >> (gif.reg * 4)) & 15);
            switch (r) {
            case 0x0: reg_write(0, lo & 0x7ff); break;
            case 0x1: gs.rgbaq = (lo & 0xff) | ((lo >> 32) & 0xff) << 8 | (hi & 0xff) << 16 | ((hi >> 32) & 0xff) << 24 |
                                 (u64)*(u32 *)&gs.q << 32; break;
            case 0x2: gs.st = lo; gs.q = *(float *)&(u32){ (u32)hi }; break;
            case 0x3: gs.uv = (lo & 0x3fff) | ((lo >> 32) & 0x3fff) << 16; break;
            case 0x4: vertex((s32)(lo & 0xffff), (s32)((lo >> 32) & 0xffff), (u32)((hi >> 4) & 0xffffff), (u32)((hi >> 36) & 0xff), !((hi >> 47) & 1)); break;
            case 0x5: vertex((s32)(lo & 0xffff), (s32)((lo >> 32) & 0xffff), (u32)hi, 0, !((hi >> 47) & 1)); break;
            case 0xa: gs.fog = (hi >> 36) & 0xff; break;
            case 0xc: vertex((s32)(lo & 0xffff), (s32)((lo >> 32) & 0xffff), (u32)((hi >> 4) & 0xffffff), (u32)((hi >> 36) & 0xff), 0); break;
            case 0xd: vertex((s32)(lo & 0xffff), (s32)((lo >> 32) & 0xffff), (u32)hi, 0, 0); break;
            case 0xe: reg_write((int)(hi & 0xff), lo); break;
            case 0xf: break;
            default: reg_write(r, lo); break;
            }
            if (++gif.reg >= gif.nreg) {
                gif.reg = 0;
                if (--gif.left <= 0)
                    gif.active = 0;
            }
        } else if (gif.mode == 1) {    /* REGLIST: two 64-bit registers per quadword */
            u64 d[2] = { lo, hi };
            int k;
            for (k = 0; k < 2 && gif.active; k++) {
                int r = (int)((gif.regs >> (gif.reg * 4)) & 15);
                if (r != 0xe && r != 0xf)
                    reg_write(r == 0xa ? 0x0a : r, d[k]);
                if (++gif.reg >= gif.nreg) {
                    gif.reg = 0;
                    if (--gif.left <= 0) {
                        gif.active = 0;
                        /* an odd register count pads the last quadword */
                    }
                }
            }
        } else {                       /* IMAGE */
            xfer_data(q, 4);
            if (--gif.left <= 0)
                gif.active = 0;
        }
    }
}

/* ---------------------------------------------------------------- the GS thread

   The EE sees a transfer end when its data has gone to the GS, not when the GS has drawn it. Every path puts
   its GIF data in a queue, and a GS thread draws from it in order (and writes the frame dumps), so DMA
   transfers and VU1 programs never wait for the rasterizer. dw2_gs_drain waits until the queue is empty. */

typedef unsigned long dw2_pthread_t;
int pthread_create(dw2_pthread_t *t, const void *attr, void *(*fn)(void *), void *arg);
int pthread_sigmask(int how, const void *set, void *old);
void dw2_gs_poll(void);
void dw2_fpu_mode(void);

/* DW2_VSPRESENT=1 (an experiment, off): the host's window gets one picture per vertical blank, the buffer the
   display registers name once the game has turned them, taken when the GS thread has drawn everything sent before
   the blank. That is the hardware's rule, and it is wrong here for now: the game's vertical-blank handler turns
   the display every blank whether the frame is finished or not, and where the port's frame is late (it never is
   on the PS2) this showed buffers without their last models and the HUD. The default shows a buffer when the
   drawing leaves it (frame_switch): always complete, at the pace of the game's work. */
static volatile int vs_req, vs_on;
static volatile u32 vs_pos;                  /* the queue's head at the blank */
static volatile long long vs_time;
static volatile u64 vs_disp;                 /* the display buffer register at the blank */
static u64 disp_reg(void)
{
    u64 pmode = DW2_REG64(0x12000000u);
    return DW2_REG64(0x12000000u + ((pmode & 2) ? 0x90 : 0x70));
}
static void vs_ask(void);
static long long presented_at;
static void note_shown(void);
static void frame_out(int done_fbp, int to_file);

#define QUEUE_QW (1u << 20)                 /* 16 MB of quadwords */
static u32 *queue;
static volatile u32 q_head, q_tail;
static volatile long long gs_busy_from;    /* when the GS thread began the chunk it is drawing, or 0 (dw2_gs_queue_state) */
static u32 *qsrc;                               /* DW2_GSCENSUS: beside each quadword, the address it came from */
extern unsigned int dw2_census_src;             /* (dmac.c) */          /* written by producers / by the GS thread, in quadwords */

/* DW2_TIMELINE=N: from vertical blank N, 400 lines: each blank (display buffer, queue) and each turn of the drawing
   to another buffer, with its time after the blank */
static long long tl_tick;
static int tl_on(void)
{
    static int from = -2, left = 400;
    if (from == -2) {
        const char *e = getenv("DW2_TIMELINE");
        from = e ? atoi(e) : -1;
    }
    if (from < 0 || (int)dw2_vblanks() < from || left <= 0)
        return 0;
    left--;
    return 1;
}

static void vs_ask(void)                     /* at a vertical blank (the game thread, in the tick's handler) */
{
    static int on = -1;
    if (on < 0)
        on = getenv("DW2_VSPRESENT") != 0;
    tl_tick = dw2_now_us();
    if (tl_on()) {
        char tl[100];
        snprintf(tl, sizeof tl, "tick vb %u disp %x head %u tail %u", dw2_vblanks(), (u32)bits(disp_reg(), 0, 9) * 32,
                 queue ? q_head : 0, queue ? q_tail : 0);
        dw2_log("timeline: ", tl);
        if (!(dw2_vblanks() & 31)) {
            char rl[200];
            snprintf(rl, sizeof rl, "pmode %llx smode2 %llx dispfb1 %llx display1 %llx dispfb2 %llx display2 %llx bgcolor %llx",
                     DW2_REG64(0x12000000u), DW2_REG64(0x12000020u), DW2_REG64(0x12000070u), DW2_REG64(0x12000080u),
                     DW2_REG64(0x12000090u), DW2_REG64(0x120000a0u), DW2_REG64(0x120000e0u));
            dw2_log("timeline: ", rl);
        }
    }
    if (!on || !dw2_host || !dw2_host->present || !queue)
        return;
    vs_pos = q_head;
    vs_disp = disp_reg();
    vs_time = dw2_now_us();
    __sync_synchronize();
    vs_req = 1;
    vs_on = 1;
}

static void vs_check(void)                   /* the GS thread, between pieces of the queue and when idle */
{
    static u64 last_fb;
    static unsigned int last_prims, last_xfers;
    u32 h, t, head;
    long long now;
    u64 fb;
    if (!vs_req)
        return;
    h = vs_pos; t = q_tail; head = q_head;
    if (((t - h) & (QUEUE_QW - 1)) > ((head - h) & (QUEUE_QW - 1)))
        return;                              /* drawing sent before the blank is still queued */
    now = dw2_now_us();
    fb = disp_reg();
    if (fb == vs_disp && now - vs_time < 4000)
        return;                              /* the game has not turned the display yet */
    vs_req = 0;
    presented_at = now;
    if (fb == last_fb && dw2_gs_stats[0] == last_prims && dw2_gs_stats[1] == last_xfers)
        return;                              /* the same buffer and nothing drawn since: the same picture */
    last_fb = fb;
    last_prims = dw2_gs_stats[0];
    last_xfers = dw2_gs_stats[1];
    note_shown();
    frame_out(-1, 0);
}

static volatile int view_req;               /* dw2_gs_store_image asks, the GS thread answers */
static void *gs_thread(void *arg)
{
    struct dw2_ts nap = { 0, 50000 };
    unsigned int all[32];
    int i;
    (void)arg;
    for (i = 0; i < 32; i++)
        all[i] = 0xffffffffu;
    all[0] &= ~(1u << (27 - 1));            /* SIGPROF: the profiler and the watchdog */
    pthread_sigmask(0, all, 0);
    dw2_fpu_mode();                         /* the EE's float rounding for this thread */
    for (;;) {
        static unsigned int spins;
        u32 h = q_head, t = q_tail;
        if (h != t) {
            u32 n = h > t ? h - t : QUEUE_QW - t;
            if (n > 4096) n = 4096;
            spins = 0;
            {
                long long t0 = dw2_now_us();
                gs_busy_from = t0;
                census_qsrc = qsrc ? qsrc + t : 0;
                gif_qwords(queue + t * 4, n);
                census_qsrc = 0;
                gs_busy_from = 0;
                dw2_times[2] += (unsigned int)(dw2_now_us() - t0);
            }
            __sync_synchronize();
            q_tail = (t + n) & (QUEUE_QW - 1);
            vs_check();
            if (gpu_on)
                gpu_pending(0);
            dw2_gs_poll();                  /* frame dumps also while busy */
            continue;
        }
        vs_check();
        if (gpu_on)
            gpu_pending(0);
        if (view_req) {                     /* the game reads GS memory (dw2_gs_store_image): what the GPU drew, first */
            if (gpu_on)
                gpu_cpu_view();
            gs_sync();
            __sync_synchronize();
            view_req = 0;
        }
        if (++spins < SPINS / 4) {          /* (a turn here also looks at the display and at what is to be shown) */
            __asm__ volatile("pause");
            continue;
        }
        dw2_gs_poll();
        if (census_on > 0) {
            static unsigned int dumped;
            if (dw2_vblanks() / 600 != dumped) {
                dumped = dw2_vblanks() / 600;
                census_dump();
            }
        }
        if (gslog_armed && gslog_fd < 0) {
            char path[300];
            const char *dir = getenv("DW2_FRAMES"), *p2;
            int k = 0;
            for (p2 = dir ? dir : "."; *p2 && k < 280; ) path[k++] = *p2++;
            for (p2 = "/gslog.txt"; *p2; ) path[k++] = *p2++;
            path[k] = 0;
            gslog_fd = open(path, 0x241, 0644);
        }
        nap_grown(&nap, spins - SPINS / 4);
    }
    return 0;
}

static void gs_start(void)
{
    static volatile int started;
    dw2_pthread_t th;
    /* (first the test: this is called for every packet, and the five settings below were read from the environment
       again each time, 700 ns a packet, half of the VIF's time in the opening) */
    if (started || __sync_lock_test_and_set(&started, 1))
        return;
    census_on = getenv("DW2_GSCENSUS") != 0;
    nofog = getenv("DW2_NOFOG") != 0;
    noz = getenv("DW2_NOZ") != 0;
    notex = getenv("DW2_NOTEX") != 0;
    make_columns();
    gpu_start();
    queue = dw2_big_alloc(QUEUE_QW * 16);
    if (census_on)
        qsrc = dw2_big_alloc(QUEUE_QW * 4);
    pthread_create(&th, 0, gs_thread, 0);
}

/* (dmac.c, a channel that does not end: where the GS thread is) */
void dw2_gs_queue_state(unsigned int *v)
{
    long long b = gs_busy_from;
    v[0] = (q_head - q_tail) & (QUEUE_QW - 1);
    v[1] = b ? (unsigned int)((dw2_now_us() - b) / 1000) : 0;
}

static void enqueue(const u32 *qw, unsigned int count)
{
    struct dw2_ts nap = { 0, 50000 };
    while (count) {
        u32 h = q_head, t = q_tail, room = (t - h - 1) & (QUEUE_QW - 1), n, i;
        if (!room) {
            long long t0 = dw2_now_us();
            nanosleep(&nap, 0);
            dw2_times[5] += (unsigned int)(dw2_now_us() - t0);
            continue;
        }
        n = count < room ? count : room;
        if (n > QUEUE_QW - h) n = QUEUE_QW - h;
        __builtin_memcpy(queue + h * 4, qw, n * 16);
        if (qsrc)
            for (i = 0; i < n; i++)
                qsrc[h + i] = dw2_census_src;
        __sync_synchronize();
        q_head = (h + n) & (QUEUE_QW - 1);
        qw += n * 4;
        count -= n;
    }
}

/* dmac.c: the VIF1 data that follows comes from this address (a ref tag: a model's, a stage piece's or a unit's own
   block), or from the chain's own packets (0). It goes into the queue between GIF packets, in order with what VU1
   then draws from that data; the GPU renderer names what it draws by it (gs_gpu.h, g_match). */
void dw2_gs_source(unsigned int address, unsigned int qwc)
{
    u32 q[4] = { 0, qwc, SOURCE_MARK, address };
    if (!gpu)
        return;
    enqueue(q, 1);
}

/* The opening's picture that turns grey (gs_gpu.h, g_gray): the game has fetched the buffer at block `base`
   (dw2_gs_store_image); the host keeps its picture too. In the queue, so in order with the drawing. */
void dw2_gs_drain(void);
static void gray_take(u32 base)
{
    u32 q[4] = { 0, 0, GRAY_MARK, base };
    if (!gpu || !queue)
        return;
    enqueue(q, 1);
    dw2_gs_drain();
}

/* dmac.c: a transfer the game sent at lockstep tick `tick` starts now; what it draws is of that tick (DW2_TICKSHOTS) */
void dw2_gs_tick(unsigned int tick)
{
    u32 q[4] = { 0, 0, TICK_MARK, tick };
    if (!queue)
        return;
    enqueue(q, 1);
}

void dw2_gs_drain(void)
{
    struct dw2_ts nap = { 0, 50000 };
    unsigned int spins = 0;
    extern volatile int dw2_dma_waiting;     /* (platform.c: lockstep holds the blank meanwhile, as for a transfer) */
    int was = dw2_dma_waiting;
    dw2_dma_waiting = 1;
    while (queue && q_head != q_tail)
        relax(&spins, &nap);
    dw2_dma_waiting = was;
}

/* port/src/render.c: a renderer's command (RENDER_MARK and its quadwords), in order with the packets */
void dw2_render_enqueue(const void *qw, unsigned int count)
{
    gs_start();
    enqueue((const u32 *)qw, count);
}

void dw2_gif_data(const void *qw, unsigned int count)
{
    gs_start();
    enqueue((const u32 *)qw, count);
}

/* GS memory to the game (sceGsExecStoreImage, port/src/gslib.c): the pixels of a rectangle, in the layout a
   local-to-host transfer delivers them (4 bytes a pixel for PSMCT32, 3 for PSMCT24, 2 for the 16-bit formats),
   once everything queued has been drawn. The opening's last picture is fetched so, to turn it grey. From GS
   memory: the GS thread first brings back what the GPU renderer drew (view_req; the GPU is that thread's). */
void dw2_gs_store_image(unsigned int sbp, unsigned int sbw, unsigned int spsm, unsigned int x0, unsigned int y0,
                        unsigned int w, unsigned int h, unsigned char *dst)
{
    unsigned int x, y, bytes = spsm == PSMCT24 ? 3 : (spsm == PSMCT16 || spsm == 10) ? 2 : 4;
    gs_start();
    dw2_gs_drain();
    if (!vram)
        return;
    {
        struct dw2_ts nap = { 0, 50000 };
        unsigned int spins = 0, waits = 0;
        view_req = 1;
        while (view_req && waits++ < 40000000u)
            relax(&spins, &nap);
    }
    if (dw2_opening_runs && x0 == 0 && y0 == 0 && w == 640 && spsm == PSMCT32)
        gray_take(sbp);                     /* (CGrayOut::GrayGetScene: a whole frame buffer) */
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            u32 v = vram_read((int)spsm, sbp, sbw, (x0 + x) & 2047, (y0 + y) & 2047);
            unsigned int k;
            for (k = 0; k < bytes; k++)
                *dst++ = (unsigned char)(v >> (8 * k));
        }
}

/* PATH1: XGKICK from VU1 memory. The packet is taken from mem at qword address addr (wrapping at size bytes):
   GIF tags and their data up to the end of the tag with EOP set, measured from the tags themselves. */
/* port/src/native_model.c: a finished GS packet (GIF tags and their data) in place of a kick of the vector unit;
   `name` and `size` stand for it where the GPU renderer pairs what two ticks drew (dw2_gs_source) */
int dw2_native_on(const char *family);
int dw2_native_draw(const u32 *qw, u32 n, u32 name, u32 size);
void dw2_gs_native(const u32 *qw, unsigned int n, unsigned int name, unsigned int size)
{
    if (!n)
        return;
    gs_start();
    {   /* DW2_NATIVE=render: as the renderer's draws (port/src/render.c) */
        static int on = -1;
        if (on < 0)
            on = dw2_native_on("render");
        if (on) {
            static unsigned int done, left;
            if (dw2_native_draw(qw, n, name, size)) {
                if (++done % 200000 == 1) {
                    char line[80];
                    snprintf(line, sizeof line, "%u packets as draws, %u left as packets", done, left);
                    dw2_log("renderer: ", line);
                }
                return;
            }
            if (left++ < 8) {
                char line[120];
                extern int dw2_render_unknown;
                snprintf(line, sizeof line, "a packet left as it is: %08x %08x %08x %08x (name %08x, word %02x)", qw[0], qw[1], qw[2], qw[3], name, dw2_render_unknown);
                dw2_log("renderer: ", line);
            }
        }
    }
    dw2_gs_source(name, size / 16);
    dw2_census_src = name;
    enqueue(qw, n);
}

void dw2_gs_xgkick(const unsigned char *mem, unsigned int addr, unsigned int size)
{
    int guard = 0;
    static int klog = -2, kleft = 60;        /* DW2_KICKLOG=N: the first 60 packets kicked after vertical blank N */
    unsigned int dw2_vblanks(void);
    if (klog == -2) {
        const char *e = getenv("DW2_KICKLOG");
        klog = e ? atoi(e) : -1;
    }
    gs_start();
    if (dw2_gs_path_info == 0x10 || dw2_gs_path_info == 0) {
        extern int dw2_native_checking;
        void dw2_native_check(const unsigned char *mem, unsigned int addr, unsigned int size);
        if (dw2_native_checking)
            dw2_native_check(mem, addr, size);
    }
    {
        extern int dw2_stage_checking;
        void dw2_stage_check(const unsigned char *mem, unsigned int addr, unsigned int size);
        if (dw2_stage_checking > 0)
            dw2_stage_check(mem, addr, size);
    }
    while (guard++ < 1024) {
        const u32 *tag = (const u32 *)(mem + ((addr * 16) & (size - 1)));
        u32 nloop = tag[0] & 0x7fff, eop = (tag[0] >> 15) & 1, flg = (tag[1] >> 26) & 3, nreg = tag[1] >> 28, n, k;
        if (!nreg) nreg = 16;
        n = flg == 0 ? nloop * nreg : flg == 1 ? (nloop * nreg + 1) / 2 : nloop;
        if (klog >= 0 && kleft > 0 && dw2_vblanks() > (unsigned int)klog) {
            char line[200];
            const u32 *d = (const u32 *)(mem + (((addr + 1) * 16) & (size - 1)));
            static u32 seen[60][3];
            int j;
            for (j = 0; j < 60 - kleft; j++)          /* each kind of packet once: program, tag words 1 and 2 */
                if (seen[j][0] == dw2_gs_path_info && seen[j][1] == tag[1] && seen[j][2] == tag[2])
                    break;
            if (j < 60 - kleft)
                goto logged;
            seen[60 - kleft][0] = dw2_gs_path_info; seen[60 - kleft][1] = tag[1]; seen[60 - kleft][2] = tag[2];
            kleft--;
            snprintf(line, sizeof line, "program %08x at %03x: tag %08x %08x %08x %08x (%u qwords) data %08x %08x %08x %08x | %08x %08x %08x %08x",
                     dw2_gs_path_info, addr & 0x3ff, tag[0], tag[1], tag[2], tag[3], n, d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7]);
            dw2_log("kick: ", line);
        }
logged:
        {   /* the tag and its data: in one piece unless the packet wraps at the end of VU memory */
            u32 at = (addr * 16) & (size - 1);
            if (at + (n + 1) * 16 <= size)
                enqueue((const u32 *)(mem + at), n + 1);
            else
                for (k = 0; k <= n; k++)
                    enqueue((const u32 *)(mem + (((addr + k) * 16) & (size - 1))), 1);
        }
        addr += n + 1;
        if (eop)
            break;
    }
}

/* ---------------------------------------------------------------- frame output */

static u32 crc_table[256];

static u32 crc32(u32 crc, const u8 *p, unsigned int n)
{
    unsigned int i;
    if (!crc_table[1]) {
        u32 k, c;
        int j;
        for (k = 0; k < 256; k++) {
            for (c = k, j = 0; j < 8; j++)
                c = (c & 1) ? 0xedb88320u ^ (c >> 1) : c >> 1;
            crc_table[k] = c;
        }
    }
    crc = ~crc;
    for (i = 0; i < n; i++)
        crc = crc_table[(crc ^ p[i]) & 255] ^ (crc >> 8);
    return ~crc;
}

static void put32(u8 *p, u32 v) { p[0] = (u8)(v >> 24); p[1] = (u8)(v >> 16); p[2] = (u8)(v >> 8); p[3] = (u8)v; }

static void chunk(int fd, const char *type, const u8 *data, u32 n)
{
    u8 h[8], c[4];
    u32 crc;
    put32(h, n);
    h[4] = (u8)type[0]; h[5] = (u8)type[1]; h[6] = (u8)type[2]; h[7] = (u8)type[3];
    write(fd, h, 8);
    if (n) write(fd, data, n);
    crc = crc32(0, h + 4, 4);
    crc = crc32(crc, data, n);
    put32(c, crc);
    write(fd, c, 4);
}

/* an RGB PNG with stored (uncompressed) deflate blocks */
static void write_png(const char *path, const u8 *rgb, int w, int h)
{
    static u8 *raw, *z;
    u8 ihdr[13];
    int fd = open(path, 0x41 | 0x200, 0644);     /* O_WRONLY | O_CREAT | O_TRUNC */
    u32 n = 0, zn = 0, pos, a = 1, b = 0, i;
    int y;
    if (fd < 0)
        return;
    if (!raw) {
        raw = dw2_big_alloc((640 * 3 + 1) * 1024 + 65536);
        z = dw2_big_alloc((640 * 3 + 1) * 1024 + 131072);
    }
    for (y = 0; y < h; y++) {
        raw[n++] = 0;
        for (i = 0; i < (u32)w * 3; i++)
            raw[n++] = rgb[y * w * 3 + i];
    }
    z[zn++] = 0x78; z[zn++] = 0x01;
    for (pos = 0; pos < n;) {
        u32 len = n - pos > 65535 ? 65535 : n - pos;
        z[zn++] = (u8)(pos + len >= n);
        z[zn++] = (u8)len; z[zn++] = (u8)(len >> 8);
        z[zn++] = (u8)~len; z[zn++] = (u8)(~len >> 8);
        for (i = 0; i < len; i++)
            z[zn++] = raw[pos + i];
        pos += len;
    }
    for (i = 0; i < n; i++) { a = (a + raw[i]) % 65521; b = (b + a) % 65521; }
    put32(z + zn, b << 16 | a); zn += 4;
    write(fd, "\x89PNG\r\n\x1a\n", 8);
    put32(ihdr, (u32)w); put32(ihdr + 4, (u32)h);
    ihdr[8] = 8; ihdr[9] = 2; ihdr[10] = 0; ihdr[11] = 0; ihdr[12] = 0;
    chunk(fd, "IHDR", ihdr, 13);
    chunk(fd, "IDAT", z, zn);
    chunk(fd, "IEND", 0, 0);
    close(fd);
}

static volatile int frame_request;
static int frame_number;


/* the vertical blank (platform.c) asks for a frame; the DMAC thread writes it between transfers */
void dw2_gs_vsync(void)
{
    static int every = -1, ticks;
    if (every < 0) {
        const char *e = getenv("DW2_FRAME_EVERY");
        every = getenv("DW2_FRAMES") ? (e ? atoi(e) : 30) : 0;
    }
    if (every > 0 && ++ticks % every == 0)
        frame_request = 1;
    vs_ask();
}

/* A frame is complete when the game turns its drawing to the other display buffer, in the order of the GIF
   stream. The display registers are written straight to the hardware, ahead of the drawing still queued here, so
   a capture taken when they change can show a buffer that is only cleared. frame_switch notes the buffer the
   drawing just left; a requested capture is taken from it there. A scene that never switches buffers is captured
   from the display registers after a short wait. */
static u32 shown[4];                        /* frame buffer bases the display has pointed at, + 1 */
static long long request_since;
static void frame_out(int done_fbp, int to_file);

static void note_shown(void)
{
    u64 pmode = DW2_REG64(0x12000000u);
    u32 f = bits(DW2_REG64(0x12000000u + ((pmode & 2) ? 0x90 : 0x70)), 0, 9) + 1;
    static int next;
    int i;
    for (i = 0; i < 4; i++)
        if (shown[i] == f)
            return;
    shown[next] = f;
    next = (next + 1) & 3;
}

static int is_shown(u32 fbp)
{
    int i;
    for (i = 0; i < 4; i++)
        if (shown[i] == fbp + 1)
            return 1;
    return 0;
}

static long long presented_at;              /* when the host last got a frame */
volatile int dw2_gs_present_hold;           /* a movie owns the window (movie.c): the GS shows nothing */

static void frame_switch(u32 was, u32 now)
{
    int to_host = dw2_host && dw2_host->present && !dw2_gs_present_hold;
    if (tl_on()) {
        char tl[100];
        snprintf(tl, sizeof tl, "turn %x -> %x at +%d us, disp %x, head %u tail %u", was * 32, now * 32,
                 (int)(dw2_now_us() - tl_tick), (u32)bits(disp_reg(), 0, 9) * 32, q_head, q_tail);
        dw2_log("timeline: ", tl);
    }
    if (!frame_request && !to_host)
        return;
    note_shown();
    if (!is_shown(was) || !is_shown(now))
        return;                             /* an off-screen buffer (a render target) */
    if (to_host && !vs_on) {
        /* both contexts' FRAME turn at a frame's start: the second leaves the same buffer again */
        static u32 last_was = ~0u;
        if (was != last_was) {
            last_was = was;
            frame_out((int)was, 0);
        }
        presented_at = dw2_now_us();
    }
    if (frame_request) {
        frame_request = 0;
        request_since = 0;
        frame_out((int)was, 1);
    }
}

void dw2_gs_poll(void)
{
    if (dw2_host && dw2_host->present && !dw2_gs_present_hold) {    /* a scene that draws into the buffer it shows */
        long long now = dw2_now_us();
        if (now - presented_at > 100000) {
            note_shown();
            frame_out(-1, 0);
            presented_at = now;
        }
    }
    if (!frame_request)
        return;
    note_shown();
    if (!request_since) {
        request_since = dw2_now_us();
        return;
    }
    if (dw2_now_us() - request_since < 150000)
        return;
    frame_request = 0;
    request_since = 0;
    frame_out(-1, 1);
}

/* the display as RGB, to a PNG (to_file) or to the host's window: the buffer done_fbp (in 2048-pixel units), or
   the one the display registers name */
static int plog_parity, plog_same;
static void frame_out(int done_fbp, int to_file)
{
    static u8 *rgb;
    u64 pmode, fb, disp;
    int circuit, w, h, x, y, magh, field, rows;
    u32 fbp, fbw, psm, dbx, dby;
    char path[512];
    const char *dir;
    gs_sync();
    if (gpu) {
        if (!to_file)
            gpu_mode();
        if (gpu_on) {
            if (to_file)
                gpu_cpu_view();
            else if (gpu_frame(done_fbp))
                return;
        }
    }
    if (!vram)
        make_columns();
    if (!rgb)
        rgb = dw2_big_alloc(640 * 1024 * 3);
    pmode = DW2_REG64(0x12000000u);
    circuit = (pmode & 2) ? 2 : 1;
    fb = DW2_REG64(0x12000000u + (circuit == 2 ? 0x90 : 0x70));
    disp = DW2_REG64(0x12000000u + (circuit == 2 ? 0xa0 : 0x80));
    fbp = (done_fbp >= 0 ? (u32)done_fbp : bits(fb, 0, 9)) * 32; fbw = bits(fb, 9, 6); psm = bits(fb, 15, 5);
    dbx = bits(fb, 32, 11); dby = bits(fb, 43, 11);
    magh = bits(disp, 23, 4) + 1;
    w = (int)(bits(disp, 32, 12) + 1) / magh;
    h = (int)(bits(disp, 44, 11) + 1) / ((int)bits(disp, 27, 2) + 1);
    /* interlaced field mode (SMODE2 INT and FFMD): the buffer holds one field; show each line twice */
    field = (DW2_REG64(0x12000020u) & 3) == 3;
    if (field)
        h /= 2;
    if (w > 640) w = 640;
    if (h > 512) h = 512;
    if (w <= 0 || h <= 0) { w = 640; h = 448; }
    rows = field ? h * 2 : h;
    {   /* The display's GS memory address of each pixel, kept while the layout stays (every frame converted the
           swizzled address of 287,000 pixels: a tenth of the GS thread's time in a battle); 16-bit pixels through a
           table. */
        static u32 *ats[2], keys[2][8], use;     /* two layouts: the two display buffers alternate */
        static u8 (*lut16)[4];
        u32 k[8] = { psm, fbp, fbw, dbx, dby, (u32)w, (u32)rows, (u32)field }, *at, *key;
        int is16 = psm == PSMCT16 || psm == PSMCT16S, i, n = w * rows, slot;
        if (!ats[0]) {
            ats[0] = dw2_big_alloc(640 * 1024 * 4);
            ats[1] = dw2_big_alloc(640 * 1024 * 4);
            lut16 = dw2_big_alloc(65536 * 4);
            for (i = 0; i < 65536; i++) {
                u32 c = c16to32((u32)i, 0, 0, 0);
                lut16[i][0] = (u8)c; lut16[i][1] = (u8)(c >> 8); lut16[i][2] = (u8)(c >> 16);
            }
        }
        slot = !__builtin_memcmp(k, keys[0], sizeof k) ? 0 : !__builtin_memcmp(k, keys[1], sizeof k) ? 1 : -1;
        if (slot < 0) {
            slot = (int)(use++ & 1);
            __builtin_memcpy(keys[slot], k, sizeof k);
            at = ats[slot];
            for (y = 0; y < rows; y++)
                for (x = 0; x < w; x++) {
                    u32 ax = dbx + (u32)x, ay = dby + (u32)(field ? y / 2 : y);
                    at[y * w + x] = is16 ? addr16(fbp, fbw, ax, ay, block16_for((int)psm))
                                         : addr32(fbp, fbw, ax, ay, 0);
                }
        }
        at = ats[slot];
        (void)key;
        if (is16) {
            const u16 *v16 = (const u16 *)vram;
            for (i = 0; i < n; i++) {
                const u8 *c = lut16[v16[at[i]]];
                rgb[i * 3] = c[0]; rgb[i * 3 + 1] = c[1]; rgb[i * 3 + 2] = c[2];
            }
        } else {
            for (i = 0; i < n; i++) {
                u32 c = vram[at[i]];
                rgb[i * 3] = (u8)c; rgb[i * 3 + 1] = (u8)(c >> 8); rgb[i * 3 + 2] = (u8)(c >> 16);
            }
        }
    }
    if (field && !to_file && dw2_gs_soft_only) {
        /* The attract opening: every field is another moment (60 a second), so two woven fields show two moments
           in alternate lines, a comb on everything that moves. Each field is shown alone instead: its 224 lines
           where they belong (the odd field one line lower), the lines between them the mean of their neighbours. */
        static u8 *one;
        int parity = fb_half[(fbp >> 5) & 511], fh = h > 256 ? 256 : h, row = w * 3, r, x2;
        if (!one)
            one = dw2_big_alloc(640 * 256 * 3);
        for (r = 0; r < fh; r++)
            __builtin_memcpy(one + r * row, rgb + (r * 2) * row, (unsigned int)row);
        for (r = 0; r < fh * 2; r++) {
            int k = (r - parity) >> 1, exact = !((r - parity) & 1);
            int k0 = k < 0 ? 0 : k >= fh ? fh - 1 : k, k1 = exact ? k0 : (k + 1 >= fh ? fh - 1 : k + 1 < 0 ? 0 : k + 1);
            const u8 *a = one + k0 * row, *b = one + k1 * row;
            u8 *o = rgb + r * row;
            if (exact)
                __builtin_memcpy(o, a, (unsigned int)row);
            else
                for (x2 = 0; x2 < row; x2++)
                    o[x2] = (u8)((a[x2] + b[x2] + 1) >> 1);
        }
    } else if (field && !to_file && !getenv("DW2_BOB")) {
        /* Interlaced field mode: the game draws 640 x 224 per field, the odd field half a line lower (the buffer
           drawn with the half-line Y offset, fb_half). On the PS2 a TV interleaves two fields into 448 lines;
           showing each field with doubled lines halves the vertical detail and makes a still picture jump half a
           line every field. The two newest fields are woven into one picture here (see below). A field the game
           shows twice gives the same picture twice. DW2_BOB=1 shows doubled lines instead. */
        static u8 *fld[2][2], *cur, *last_out;      /* per parity: the latest and the one before; the last output */
        static int have[2][2], prev_w, prev_h, out_ok;
        static int flip = -1, traced;
        int parity, fh = h, yy, row = w * 3;
        if (flip < 0) flip = getenv("DW2_FIELDFLIP") != 0;
        parity = fb_half[(fbp >> 5) & 511] ^ flip;
        plog_parity = parity;
        {   /* a parity that has had no field for a while is not woven in: the game draws both fields alike
               (the Modifications' NO INTERLACING), and the last odd one would stand in every second line */
            static int age[2];
            age[parity] = 0;
            if (age[!parity] < 1000)
                age[!parity]++;
            if (age[!parity] > 8)
                have[!parity][0] = have[!parity][1] = 0;
        }
        if (traced < 12 && getenv("DW2_TRACE")) {
            char tl[64];
            snprintf(tl, sizeof tl, "fbp %x parity %d", fbp, parity);
            dw2_log("field: ", tl);
            traced++;
        }
        if (!cur) {
            int i2;
            for (i2 = 0; i2 < 4; i2++)
                fld[i2 >> 1][i2 & 1] = dw2_big_alloc(640 * 256 * 3);
            cur = dw2_big_alloc(640 * 256 * 3);
            last_out = dw2_big_alloc(640 * 512 * 3);
        }
        if (fh > 256) fh = 256;
        if (prev_w != w || prev_h != fh) {
            have[0][0] = have[0][1] = have[1][0] = have[1][1] = out_ok = 0;
            prev_w = w;
            prev_h = fh;
        }
        for (yy = 0; yy < fh; yy++)
            __builtin_memcpy(cur + yy * row, rgb + (yy * 2) * row, (unsigned int)row);
        if (out_ok && have[parity][0] && !__builtin_memcmp(cur, fld[parity][0], (unsigned int)(fh * row))) {
            __builtin_memcpy(rgb, last_out, (unsigned int)(fh * 2 * row));     /* the same field again */
            plog_same = 1;
        } else {
            plog_same = 0;
            u8 *t = fld[parity][1];
            fld[parity][1] = fld[parity][0];
            fld[parity][0] = cur;
            cur = t;
            have[parity][1] = have[parity][0];
            have[parity][0] = 1;
            {
                /* Weave: each field's lines where a TV shows them. The game's text and 2D art are drawn for 448
                   lines, each field sampling every other row, so only both fields together show them whole. Where
                   the two fields are of different moments (motion) a plain weave shows a comb; those pixels get a
                   vertical (1 2 1) filter over the weave, which mixes the two moments as a TV's phosphor and the
                   eye do. DW2_DEINTERLACE picks where: "adaptive" (the default) filters what changed since the
                   previous field of either parity, and two pixels and a field line around it, so a still picture
                   is the exact weave, sharp and the same in every field; "blend" filters everything; "weave"
                   nothing. */
                const u8 *now = fld[parity][0], *old = fld[parity][1], *other = fld[!parity][0], *other_old = fld[!parity][1];
                int temporal = have[parity][1] && have[!parity][1], weave = have[!parity][0];
                int rows2 = fh * 2, n3 = row / 3, k, x;
                static int mode = -1;        /* 0 blend, 1 adaptive, 2 weave */
                static u8 *mot, *dil, *rowany;
                u8 *wv = last_out;           /* the weave (last_out is rewritten with the result below) */
                if (mode < 0) {
                    const char *e = getenv("DW2_DEINTERLACE");
                    mode = !e ? 1 : e[0] == 'b' ? 0 : e[0] == 'w' ? 2 : 1;
                }
                if (!mot) {
                    mot = dw2_big_alloc(640 * 258);
                    dil = dw2_big_alloc(640 * 258);
                    rowany = dw2_big_alloc(4096);
                }
                for (yy = 0; yy < rows2; yy++) {
                    const u8 *src = ((yy & 1) == parity || !weave) ? now + (yy >> 1) * row : other + (yy >> 1) * row;
                    __builtin_memcpy(wv + yy * row, src, (unsigned int)row);
                }
                if (mode == 1 && weave) {
                    /* what moved: either field against its predecessor, per field line */
                    for (k = 0; k < fh; k++) {
                        const u8 *a = now + k * row, *ao = old + k * row, *q = other + k * row, *qo = other_old + k * row;
                        u8 *m = mot + k * 640;
                        if (!temporal) {
                            __builtin_memset(m, 1, (unsigned int)n3);
                            continue;
                        }
                        if (!__builtin_memcmp(a, ao, (unsigned int)row) && !__builtin_memcmp(q, qo, (unsigned int)row)) {
                            __builtin_memset(m, 0, (unsigned int)n3);
                            continue;
                        }
                        for (x = 0; x < n3; x++) {
                            int i3 = x * 3;
                            int d1 = __builtin_abs(a[i3] - ao[i3]) + __builtin_abs(a[i3 + 1] - ao[i3 + 1]) +
                                     __builtin_abs(a[i3 + 2] - ao[i3 + 2]);
                            int d2 = __builtin_abs(q[i3] - qo[i3]) + __builtin_abs(q[i3 + 1] - qo[i3 + 1]) +
                                     __builtin_abs(q[i3 + 2] - qo[i3 + 2]);
                            m[x] = (u8)(d1 > 24 || d2 > 24);
                        }
                    }
                    for (k = 0; k < fh; k++) {
                        const u8 *m0 = mot + (k ? k - 1 : 0) * 640, *m1 = mot + k * 640;
                        const u8 *m2 = mot + (k + 1 < fh ? k + 1 : k) * 640;
                        u8 *dd = dil + k * 640;
                        int any = 0;
                        for (x = 0; x < n3; x++) {
                            int x0 = x >= 2 ? x - 2 : 0, x1 = x + 2 < n3 ? x + 2 : n3 - 1, j, on = 0;
                            for (j = x0; j <= x1; j++)
                                on |= m0[j] | m1[j] | m2[j];
                            dd[x] = (u8)on;
                            any |= on;
                        }
                        rowany[k] = (u8)any;
                    }
                }
                for (yy = 0; yy < rows2; yy++) {
                    const u8 *c1 = wv + yy * row, *u1 = wv + (yy ? yy - 1 : 0) * row;
                    const u8 *d1 = wv + (yy + 1 < rows2 ? yy + 1 : yy) * row;
                    u8 *o = rgb + yy * row;
                    int xx;
                    if (mode == 2 || !weave || (mode == 1 && !rowany[yy >> 1])) {
                        __builtin_memcpy(o, c1, (unsigned int)row);
                    } else if (mode == 0) {
                        for (xx = 0; xx < row; xx++)
                            o[xx] = (u8)((u1[xx] + 2 * c1[xx] + d1[xx] + 2) >> 2);
                    } else {
                        const u8 *dd = dil + (yy >> 1) * 640;
                        for (x = 0; x < n3; x++) {
                            int i3 = x * 3;
                            if (dd[x]) {
                                o[i3] = (u8)((u1[i3] + 2 * c1[i3] + d1[i3] + 2) >> 2);
                                o[i3 + 1] = (u8)((u1[i3 + 1] + 2 * c1[i3 + 1] + d1[i3 + 1] + 2) >> 2);
                                o[i3 + 2] = (u8)((u1[i3 + 2] + 2 * c1[i3 + 2] + d1[i3 + 2] + 2) >> 2);
                            } else {
                                o[i3] = c1[i3]; o[i3 + 1] = c1[i3 + 1]; o[i3 + 2] = c1[i3 + 2];
                            }
                        }
                    }
                }
            }
            __builtin_memcpy(last_out, rgb, (unsigned int)(fh * 2 * row));
            out_ok = 1;
        }
    }
    if (!to_file) {
        static int plog = -1;                /* DW2_PRESENTLOG=1: a line per frame shown (time, buffer, field, change) */
        if (plog < 0) plog = getenv("DW2_PRESENTLOG") != 0;
        if (plog) {
            static long long last;
            static u8 *prev;
            long long now = dw2_now_us();
            unsigned int d = 0;
            int i, n = w * rows * 3;
            char tl[120];
            if (!prev) prev = dw2_big_alloc(640 * 1024 * 3);
            for (i = 0; i < n; i += 61)
                d += (unsigned int)__builtin_abs(rgb[i] - prev[i]);
            __builtin_memcpy(prev, rgb, (unsigned int)n);
            snprintf(tl, sizeof tl, "vb %u dt %u fbp %x field %d parity %d same %d change %u", dw2_vblanks(),
                     (unsigned int)(now - last), fbp, field, plog_parity, plog_same, d);
            dw2_log("present: ", tl);
            last = now;
        }
        {   /* DW2_PRESENTDUMP=N[,COUNT]: from vertical blank N, the next COUNT (16) pictures as they are shown,
               to presentNN.png in the current directory */
            static int from = -2, left, num;
            if (from == -2) {
                const char *e = getenv("DW2_PRESENTDUMP");
                from = e ? atoi(e) : -1;
                left = 16;
                while (e && *e && *e != ',') e++;
                if (e && *e == ',') left = atoi(e + 1);
            }
            if (from >= 0 && (int)dw2_vblanks() >= from && left > 0) {
                char pp[40];
                snprintf(pp, sizeof pp, "present%02d.png", num++);
                write_png(pp, rgb, w, rows);
                left--;
            }
        }
        {   /* 30 pictures a second: every second one (each still made from both fields) */
            static unsigned int n;
            if (gpu && gpu->option(DW2_OPT_FPS) == 30 && (++n & 1))
                return;
        }
        dw2_host->present(rgb, w, rows);
        return;
    }
    dir = getenv("DW2_FRAMES");
    {
        int k = 0, n = frame_number++, d;
        const char *p = dir;
        while (*p && k < 480) path[k++] = *p++;
        path[k++] = '/';
        for (p = "frame"; *p;) path[k++] = *p++;
        for (d = 10000; d; d /= 10) path[k++] = (char)('0' + (n / d) % 10);
        for (p = ".png"; *p;) path[k++] = *p++;
        path[k] = 0;
    }
    write_png(path, rgb, w, rows);
    {   /* DW2_VRAMDUMP=TBP,TBW,PSM,W,H (hex): that area of GS memory as well, as texturing reads it (vram.png) */
        const char *e = getenv("DW2_VRAMDUMP");
        if (e) {
            u32 f[5] = { 0, 0, 0, 0, 0 };
            int n = 0, k;
            for (; *e && n < 5; e++) {
                int c = *e;
                if (c == ',') { n++; continue; }
                f[n] = f[n] * 16 + (u32)(c <= '9' ? c - '0' : (c | 32) - 'a' + 10);
            }
            if (n == 1) {                  /* two fields: a whole TEX0 (low word, high word), with its CLUT */
                u64 t = (u64)f[0] | (u64)f[1] << 32;
                load_clut(t | 1ull << 61);
                {
                    static int said;
                    if (said++ % 8 == 0) {
                        char tl[240];
                        int q, o = 0;
                        o += snprintf(tl + o, sizeof tl - (unsigned)o, "texa %08x%08x clut16 %d:", (u32)(gs.texa >> 32),
                                      (u32)gs.texa, gs.clut16);
                        for (q = 0; q < 16; q++)
                            o += snprintf(tl + o, sizeof tl - (unsigned)o, " %04x", gs.clut[bits(t, 56, 5) * 16 + q]);
                        dw2_log("vramdump: ", tl);
                    }
                }
                f[3] = 1u << bits(t, 26, 4);
                f[4] = 1u << bits(t, 30, 4);
                f[1] = bits(t, 14, 6); f[2] = bits(t, 20, 6); f[0] = bits(t, 0, 14);
                f[0] |= (u32)(bits(t, 56, 5) << 16);
            }
            if (f[3] > 1024) f[3] = 1024;
            if (f[4] > 640) f[4] = 640;
            {
                u64 t0 = (u64)(f[0] & 0x3fff) | (u64)f[1] << 14 | (u64)f[2] << 20 | 10ull << 26 | 10ull << 30 |
                         (u64)(f[0] >> 16) << 56;
                for (y = 0; y < (int)f[4]; y++)
                    for (x = 0; x < (int)f[3]; x++) {
                        u32 c = tex_fetch_raw(t0, x, y);
                        rgb[(y * (int)f[3] + x) * 3] = (u8)c;
                        rgb[(y * (int)f[3] + x) * 3 + 1] = (u8)(c >> 8);
                        rgb[(y * (int)f[3] + x) * 3 + 2] = (u8)(c >> 16);
                    }
            }
            for (k = 0; path[k]; k++)
                ;
            while (k > 0 && path[k - 1] != '/')
                k--;
            path[k] = 0;
            {
                const char *s = "vram.png";
                int j = 0;
                while (s[j]) { path[k + j] = s[j]; j++; }
                path[k + j] = 0;
            }
            write_png(path, rgb, (int)f[3], (int)f[4]);
        }
    }
    {   /* one line per frame: display registers and what was drawn since the last frame */
        static unsigned int last[8];
        char line[160];
        int k = 0, i;
        unsigned int vals[8] = { (u32)pmode, (u32)fb, fbp, dw2_gs_stats[0] - last[0], dw2_gs_stats[1] - last[1],
                                 dw2_gs_stats[3] - last[3], dw2_gs_stats[2] - last[2], (u32)bits(gs.c[0].frame, 0, 9) };
        static const char hx[] = "0123456789abcdef";
        for (i = 0; i < 8; i++) {
            int d;
            line[k++] = ' ';
            for (d = 28; d >= 0; d -= 4)
                line[k++] = hx[(vals[i] >> d) & 15];
        }
        line[k] = 0;
        for (i = 0; i < 8; i++)
            last[i] = dw2_gs_stats[i];
        dw2_log("frame: pmode dispfb fbp prims xfers vu1calls badregs frame1fbp", line);
        {
            static unsigned int lastt[8];
            char tl[160];
            unsigned int v[8];
            for (i = 0; i < 8; i++) {
                v[i] = dw2_times[i] - lastt[i];
                lastt[i] = dw2_times[i];
            }
            snprintf(tl, sizeof tl, " %u %u %u %u %u %u %u %u", v[0] / 1000, v[1] / 1000, v[2] / 1000, v[3] / 1000,
                     v[4] / 1000, v[5] / 1000, v[6] / 1000, v[7]);
            dw2_log("times: vif1 gif gs sync ring queue handlers(ms) ticks", tl);
            {
                static unsigned int lastc[4];
                char cl[96];
                snprintf(cl, sizeof cl, "%u %u %u live %u", tc_stats[0] - lastc[0], tc_stats[1] - lastc[1], tc_stats[2] - lastc[2], tc_stats[3] - lastc[3]);
                __builtin_memcpy(lastc, tc_stats, sizeof lastc);
                dw2_log("texcache: decodes texels emptyings, live-read primitives ", cl);
            }
        }
        {
            static unsigned int lastpx[5];
            int d;
            k = 0;
            for (i = 0; i < 5; i++) {
                unsigned int v = dw2_px[i] - lastpx[i];
                lastpx[i] = dw2_px[i];
                line[k++] = ' ';
                for (d = 28; d >= 0; d -= 4) line[k++] = hx[(v >> d) & 15];
            }
            line[k] = 0;
            {   /* and the depth buffer of context 2 at the screen centre, as stored */
                ctx *c2 = &gs.c[1];
                u32 zbp = bits(c2->zbuf, 0, 9) * 32, zpsm = 0x30 | bits(c2->zbuf, 24, 4), fbw = bits(c2->frame, 16, 6);
                u32 zv = vram_read((int)zpsm, zbp, fbw, 320, 112);
                line[k++] = ' ';
                for (d = 28; d >= 0; d -= 4) line[k++] = hx[(zv >> d) & 15];
                line[k] = 0;
            }
            dw2_log("pixels: scissor alpha depth dalpha written zcentre", line);
        }
    }
}
