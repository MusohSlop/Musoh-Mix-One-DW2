/* port/src/gs.c: the renderer's commands played into the GPU translator, and what is left of the GS model's memory
   (PC build only).

   The render thread (render.c) hands this file the renderer's commands through its queue (dw2_render_enqueue):
   draws (a material and vertices), the drawing state by name (r_state), transfers' pixels. They set the named
   drawing state below, which the GPU translator (gs_gpu.h) draws from; no GIF tag or GS register is read or kept
   (Step 6). What remains of the model (native plan Step 6, item 7): its 4 MB memory with the GS's swizzles, which
   the transfers still fill and the target pictures (the crystals' copies, CEffect2D's textures, the grey-out's
   StoreImage) and the display set-up (PMODE, DISPFB at 0x12000000) still read.

   With DW2_FRAMES=DIR the displayed frame is written to DIR/frameNNNNN.png every DW2_FRAME_EVERY vertical blanks
   (default 30). */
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
static u32 vram_read(int psm, u32 bp, u32 bw, u32 x, u32 y)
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

/* ---------------------------------------------------------------- the drawing state

   By name, as the renderer's commands set it (port/include/dw2_render.h: a material's fields, r_state's groups;
   render_material and render_state below): no register of the drawing chip is kept or written here. */
typedef struct rsetup {                /* one of the game's two drawing set-ups */
    u64 tex;                           /* the texture's descriptor, as the game computes it (its TEX0 arithmetic) */
    u32 tcc, tfx;                      /* the texel's alpha used; modulate, decal, highlight, highlight 2 */
    u32 linear;                        /* magnified with filtering (the sampler's bit 5) */
    u32 wms, wmt, minu, maxu, minv, maxv;
    s32 ofx, ofy;                      /* the origin, sixteenths of a pixel */
    u32 sc[4];                         /* scissor x0 x1 y0 y1, inclusive */
    u32 blend, fix;                    /* A B C D, two bits each; FIX */
    u32 ate, atst, aref, afail, date, datm, zte, ztst;
    u32 fba;
    u32 fbp, fbw, fpsm, fbmsk;         /* the target: base (2048 pixels), width (64), format, mask */
    u32 zbp, zpsm, zmsk;               /* the depth buffer: base, format (0x30 + 0-3), not written */
} rsetup;
typedef struct rprim { u32 type, iip, tme, fge, abe, aa1, fst, ctxt; } rprim;

static struct {
    rsetup c[2];
    rprim prim, prmode;                /* a draw's primitive; the attributes used when !with_prim */
    int with_prim;                     /* the attributes come with the primitive (else from prmode) */
    u32 ta0, ta1, aem, fogcol, dthe, colclamp, pabe;
    u32 cbw, cou, cov;                 /* where a CSM2 palette lies: its line */
    struct { u32 sbp, sbw, spsm, dbp, dbw, dpsm, sx, sy, dx, dy, w, h, tag, dir; } x;   /* a transfer */
    u32 rgba, u, v;                    /* the vertex's colour, texel coordinates (sixteenths) */
    float s, t, q;                     /* its texture coordinates */
    int xfer, xx, xy;                  /* a transfer to GS memory in progress */
    u32 clut[512];                     /* the GS model's palette buffer: 32-bit entries, or raw 16-bit ones (clut16) */
    int clut16;
} rs;

static u32 tc_gen = 1;                 /* GS memory generation: every transfer */
static u32 clut_gen = 1;               /* palette buffer generation: every load that changed an entry */
unsigned int dw2_gs_stats[8];         /* primitives, transfers, unknown words, -, -, -, -, GIF data not read (render.c) */

static u32 bits(u64 v, int lo, int n) { return (u32)((v >> lo) & ((1ull << n) - 1)); }

static const rprim *cur_prim(void) { return rs.with_prim ? &rs.prim : &rs.prmode; }
static rsetup *cur_setup(void) { return &rs.c[cur_prim()->ctxt]; }
static u64 texa_key(void) { return (u64)rs.ta0 | (u64)rs.aem << 15 | (u64)rs.ta1 << 32; }
/* the texture's descriptor with how its texel is used (textures are kept apart by these too) */
static u64 tex_word(const rsetup *c) { return c->tex | (u64)c->tcc << 34 | (u64)c->tfx << 35; }

/* ---------------------------------------------------------------- CLUT */

static void load_clut(u64 tex0)
{
    u32 cbp = bits(tex0, 37, 14), cpsm = bits(tex0, 51, 4), csm = bits(tex0, 55, 1), csa = bits(tex0, 56, 5);
    u32 cld = bits(tex0, 61, 3), psm = bits(tex0, 20, 6), i, n;
    int four = psm == PSMT4 || psm == PSMT4HL || psm == PSMT4HH;
    if (!(psm == PSMT8 || psm == PSMT8H || four) || cld == 0)
        return;
    n = four ? 16 : 256;
    {   /* The same load as the last one with no transfer in between leaves the table as it is. Models set TEX0
           with a CLUT load for every material, mostly the one already loaded. */
        static u64 memo_key;
        static u32 memo_gen;
        u64 k = (u64)cbp | ((u64)cpsm << 14) | ((u64)csm << 18) | ((u64)csa << 19) | ((u64)four << 24) |
                ((u64)(rs.cbw | rs.cou << 6 | rs.cov << 12) << 25) | (1ull << 63);
        if (k == memo_key && memo_gen == tc_gen)
            return;
        memo_key = k;
        memo_gen = tc_gen;
    }
    for (i = 0; i < n; i++) {
        u32 x, y, c, slot;
        if (csm) {               /* CSM2: a line at TEXCLUT's offset, width CBW */
            x = rs.cou * 16 + i;
            y = rs.cov;
            c = vram_read(cpsm ? PSMCT16 : PSMCT32, cbp, rs.cbw, x, y);
        } else if (four) {       /* CSM1, 8x2 */
            x = i & 7;
            y = i >> 3;
            c = vram_read(cpsm == 0 ? PSMCT32 : cpsm, cbp, 1, x, y);
        } else {                 /* CSM1, 16x16 with index bits 3 and 4 swapped */
            u32 j = (i & 0xe7) | ((i & 8) << 1) | ((i & 16) >> 1);
            x = j & 15;
            y = j >> 4;
            c = vram_read(cpsm == 0 ? PSMCT32 : cpsm, cbp, 1, x, y);
        }
        if (rs.clut16 != (cpsm != 0))
            clut_gen++;
        rs.clut16 = cpsm != 0;         /* 16-bit entries stay raw: TEXA applies when a texel is read */
        slot = four ? (csa * 16 + i) & 511 : i & 511;
        if (four && !cpsm)
            slot = ((csa & 15) * 16 + i) & 255;
        if (rs.clut[slot] != c) {
            rs.clut[slot] = c;
            clut_gen++;
        }
    }
}

/* ---------------------------------------------------------------- texturing */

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
                h = (h ^ rs.clut[i]) * 0x100000001b3ull;
            h8 = (h ^ (u64)rs.clut16) * 0x100000001b3ull;
            g8 = clut_gen;
        }
        return h8 | 1;
    }
    if (psm == PSMT4 || psm == PSMT4HL || psm == PSMT4HH) {
        u32 csa = bits(t0, 56, 5) & 15;
        if (g4[csa] != clut_gen) {
            for (i = 0; i < 16; i++)
                h = (h ^ rs.clut[csa * 16 + i]) * 0x100000001b3ull;
            h4[csa] = (h ^ (u64)rs.clut16 ^ 0x44) * 0x100000001b3ull;
            g4[csa] = clut_gen;
        }
        return h4[csa] | 1;
    }
    return 0;
}
static u32 tex_fetch_raw(u64 tex0, int x, int y);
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
    switch (psm) {
    case PSMCT32: return v;
    case PSMCT24: return v | ((rs.aem && !(v & 0xffffff)) ? 0 : rs.ta0 << 24);
    case PSMCT16: case PSMCT16S: return c16to32(v, rs.aem, rs.ta0, rs.ta1);
    case PSMT8: case PSMT8H: v = rs.clut[v & 255]; break;
    default: v = rs.clut[(bits(tex0, 56, 5) & 15) * 16 + (v & 15)]; break;
    }
    return rs.clut16 ? c16to32(v, rs.aem, rs.ta0, rs.ta1) : v;
}

#define RENDER_MARK 0x44573249u
enum { RC_DRAW = 1, RC_OBJECT = 2, RC_PIXELS = 4, RC_REF = 5, RC_STATE = 6, RC_SOURCE = 7, RC_TICK = 8, RC_GRAY = 9 };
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
    if (!gpu_on)
        return;                             /* (no GPU renderer: nothing draws; gs_start says so) */
    gpu_vertex(x, y, z, f, kick);
}

/* ---------------------------------------------------------------- transfers */

static void xfer_start(void)
{
    u32 dir = rs.x.dir;
    tc_gen++;
    if (gpu)
        gpu_xfer();
    rs.xx = 0;
    rs.xy = 0;
    rs.xfer = dir == 0 && !g_xfer_drop;
    if (dir == 0 || dir == 2)
        tex_survey_upload(rs.x.dbp, rs.x.dbw, rs.x.dpsm, rs.x.dx, rs.x.dy, rs.x.w, rs.x.h);
    g_xfer_drop = 0;
    dw2_gs_stats[1]++;
    if (dir == 2) {                    /* local to local */
        /* textures copied into from the frame (the title's crystal faces copy their screen rectangle before each
           face is drawn) are sampled live, as render targets are: decoding the whole texture again after every
           copy cost 18 x 1024 x 256 texels a frame there */
        u32 x, y;
        tc_note_area(rs.x.dbp, rs.x.dbp + area_blocks(rs.x.dbw, (int)rs.x.dpsm, rs.x.dy + rs.x.h));
        for (y = 0; y < rs.x.h; y++)
            for (x = 0; x < rs.x.w; x++)
                vram_write((int)rs.x.dpsm, rs.x.dbp, rs.x.dbw, (rs.x.dx + x) & 2047, (rs.x.dy + y) & 2047,
                           vram_read((int)rs.x.spsm, rs.x.sbp, rs.x.sbw, (rs.x.sx + x) & 2047, (rs.x.sy + y) & 2047));
    }
}

/* the pixels of a transfer to GS memory, as 32-bit words */
static void xfer_data(const u32 *w, unsigned int nwords)
{
    u32 dbp = rs.x.dbp, dbw = rs.x.dbw, dpsm = rs.x.dpsm, dx = rs.x.dx, dy = rs.x.dy, rw = rs.x.w, rh = rs.x.h;
    int bpp = psm_bits((int)dpsm);
    unsigned int i;
    tc_gen++;
    if (!rs.xfer || !rw)
        return;
    if (bpp == 24) {                   /* 24-bit: packed 3 bytes per pixel */
        const u8 *b = (const u8 *)w;
        for (i = 0; i + 3 <= nwords * 4 && rs.xy < (int)rh; i += 3) {
            vram_write((int)dpsm, dbp, dbw, (dx + rs.xx) & 2047, (dy + rs.xy) & 2047, b[i] | b[i + 1] << 8 | b[i + 2] << 16);
            if (++rs.xx >= (int)rw) { rs.xx = 0; rs.xy++; }
        }
    } else {
        int per = 32 / bpp;
        for (i = 0; i < nwords && rs.xy < (int)rh; i++) {
            int k;
            for (k = 0; k < per && rs.xy < (int)rh; k++) {
                u32 v = bpp == 32 ? w[i] : (w[i] >> (k * bpp)) & ((1u << bpp) - 1);
                vram_write((int)dpsm, dbp, dbw, (dx + rs.xx) & 2047, (dy + rs.xy) & 2047, v);
                if (++rs.xx >= (int)rw) { rs.xx = 0; rs.xy++; }
            }
        }
    }
    if (rs.xy >= (int)rh)
        rs.xfer = 0;
}

/* ---------------------------------------------------------------- the renderer's commands (port/src/render.c)

   The render thread hands this file the renderer's commands through the GS thread's queue (a RENDER_MARK
   quadword: 0, the quadwords that follow, the mark, 0; then the command): a material and its vertices, the drawing
   state by name, a transfer's pixels, what the draws are of. Each sets the named state above, and the GPU
   translator (gs_gpu.h) draws from it. */
#include "dw2_render.h"
u64 dw2_render_texture_word(int handle);   /* render.c */

/* the state changed: the translator builds its drawing state again at the next vertex */
static void touched(void) { g_dirty = 1; }

static void set_prim(u32 type, const r_material *m)
{
    rs.prim.type = type & 7;
    rs.prim.iip = m->gouraud & 1; rs.prim.tme = m->textured & 1; rs.prim.fge = m->fog & 1; rs.prim.abe = m->blend_on & 1;
    rs.prim.aa1 = m->antialias & 1; rs.prim.fst = m->texels & 1; rs.prim.ctxt = m->context & 1;
    g_dirty = g_newprim = 1;
}

static void render_material(const r_material *m)
{
    rsetup *c = &rs.c[m->setup & 1];
    if (m->set & R_SET_PRIM)
        set_prim(m->prim, m);
    if (m->set & R_SET_TEXTURE) {
        c->tex = dw2_render_texture_word(m->texture) & ~(7ull << 34);
        c->tcc = m->texture_alpha & 1;
        c->tfx = m->texfunc & 3;
        load_clut(tex_word(c));
        touched();
    }
    if (m->set & R_SET_REREAD)
        touched();
    if (m->set & R_SET_PALETTE) {             /* another palette and texel format for the texture */
        const u64 keep = (0x3full << 20) | (0x7ffffffull << 37);
        c->tex = (c->tex & ~keep) | (dw2_render_texture_word(m->palette) & keep);
        load_clut(tex_word(c));
        touched();
    }
    if (m->set & R_SET_SAMPLER) {
        c->linear = (u32)(m->sampler >> 5) & 1;
        touched();
    }
    if (m->set & R_SET_WRAP) {
        c->wms = m->wrap_u & 3; c->wmt = m->wrap_v & 3;
        c->minu = m->region[0] & 0x3ff; c->maxu = m->region[1] & 0x3ff;
        c->minv = m->region[2] & 0x3ff; c->maxv = m->region[3] & 0x3ff;
        touched();
    }
    if (m->set & R_SET_BLEND) {
        c->blend = (u32)(m->blend_a & 3) | (u32)(m->blend_b & 3) << 2 | (u32)(m->blend_c & 3) << 4 |
                   (u32)(m->blend_d & 3) << 6;
        c->fix = m->blend_fixed;
        touched();
    }
    if (m->set & R_SET_TESTS) {
        c->ate = m->atest_on & 1; c->atst = m->atest & 7; c->aref = m->atest_ref; c->afail = m->atest_fail & 3;
        c->date = m->dtest_on & 1; c->datm = m->dtest_one & 1; c->zte = m->ztest_on & 1; c->ztst = m->ztest & 3;
        touched();
    }
    if (m->set & R_SET_ALPHA_BIT) {
        c->fba = m->alpha_bit & 1;
        touched();
    }
}

static void render_state(const r_state *s)
{
    rsetup *c = &rs.c[s->setup & 1];
    switch (s->set) {
    case R_ST_COLOUR: rs.rgba = s->rgba; __builtin_memcpy(&rs.q, &s->q, 4); return;
    case R_ST_TEXCOORD: __builtin_memcpy(&rs.s, &s->s, 4); __builtin_memcpy(&rs.t, &s->t, 4); return;
    case R_ST_TEXELS: rs.u = s->u; rs.v = s->v; return;
    case R_ST_VERTEX: vertex((s32)s->x, (s32)s->y, s->z, s->f, (int)s->kick); return;
    case R_ST_FOG: return;
    case R_ST_TARGET: {
        u32 was = c->fbp;
        c->fbp = s->target_base; c->fbw = s->target_width; c->fpsm = s->target_format; c->fbmsk = s->target_mask;
        touched();
        if (was != c->fbp)
            frame_switch(was, c->fbp);
        return;
    }
    case R_ST_DEPTH: c->zbp = s->depth_base; c->zpsm = 0x30 | s->depth_format; c->zmsk = s->depth_nowrite; break;
    case R_ST_SCISSOR: __builtin_memcpy(c->sc, s->scissor, sizeof c->sc); break;
    case R_ST_ORIGIN: c->ofx = s->origin_x; c->ofy = s->origin_y; break;
    case R_ST_TEXALPHA: rs.ta0 = s->ta0; rs.ta1 = s->ta1; rs.aem = s->aem; break;
    case R_ST_FOGCOL: rs.fogcol = s->fogcol; break;
    case R_ST_DITHER: rs.dthe = s->dither; break;
    case R_ST_COLCLAMP: rs.colclamp = s->colclamp; break;
    case R_ST_PABE: rs.pabe = s->pabe; break;
    case R_ST_PRMODECONT: rs.with_prim = !s->prim_from_mode; break;
    case R_ST_PRMODE:
        rs.prmode.iip = s->gouraud; rs.prmode.tme = s->textured; rs.prmode.fge = s->fog; rs.prmode.abe = s->blend_on;
        rs.prmode.aa1 = s->antialias; rs.prmode.fst = s->texels; rs.prmode.ctxt = s->context;
        break;
    case R_ST_CLUTLINE: rs.cbw = s->clut_width; rs.cou = s->clut_u; rs.cov = s->clut_v; break;
    case R_ST_XFER_BUF:
        rs.x.sbp = s->from_base; rs.x.sbw = s->from_width; rs.x.spsm = s->from_format;
        rs.x.dbp = s->to_base; rs.x.dbw = s->to_width; rs.x.dpsm = s->to_format;
        break;
    case R_ST_XFER_POS: rs.x.sx = s->from_x; rs.x.sy = s->from_y; rs.x.dx = s->to_x; rs.x.dy = s->to_y; break;
    case R_ST_XFER_SIZE: rs.x.w = s->w; rs.x.h = s->h; rs.x.tag = s->tag; break;
    case R_ST_XFER_START: touched(); rs.x.dir = s->dir; xfer_start(); return;
    case R_ST_FINISH: DW2_REG64(DW2_GS_CSR) |= 2; break;     /* the FINISH event */
    case R_ST_SIGNAL: DW2_REG64(DW2_GS_CSR) |= 1; break;     /* the SIGNAL event */
    case R_ST_NOTHING: break;
    default:
        if (dw2_gs_stats[2]++ < 8) {
            char line[40];
            snprintf(line, sizeof line, "%02x", s->reg);
            dw2_log("gs: a state word the renderer does not know: ", line);
        }
        break;
    }
    touched();
}

static void render_cmd(const u32 *p, u32 nqw)
{
    switch (p[0]) {
    case RC_PIXELS: {
        u32 i;
        for (i = 0; i < p[1] && 1 + i < nqw; i++)
            xfer_data(p + 4 + i * 4, 4);
        return;
    }
    case RC_STATE:
        render_state((const r_state *)(p + 4));
        return;
    case RC_OBJECT:
    case RC_SOURCE:                          /* what the draws are of (dw2_gs_source) */
        if (gpu_on)
            g_source(p[1], p[2]);
        return;
    case RC_TICK:                            /* dw2_gs_tick */
        dw2_gs_clock = p[1];
        return;
    case RC_GRAY:                            /* gray_take */
        g_gray(0, 0, p[1]);
        return;
    case RC_DRAW: {
        const r_material *m = (const r_material *)(p + 4);
        u32 mq = (sizeof(r_material) + 15) / 16, n = p[1], i;
        const r_vertex *v = (const r_vertex *)(p + 4 + mq * 4);
        if (1 + mq + n * 2 > nqw)
            return;
        render_material(m);
        rs.q = 1.0f;
        for (i = 0; i < n; i++, v++) {
            if (cur_prim()->fst) {
                rs.u = (u32)(s32)(v->u * 16.0f) & 0x3fff;
                rs.v = (u32)(s32)(v->v * 16.0f) & 0x3fff;
            } else {
                rs.s = v->u;
                rs.t = v->v;
                rs.q = v->q;
            }
            rs.rgba = v->rgba;
            vertex((s32)(v->x * 16.0f) & 0xffff, (s32)(v->y * 16.0f) & 0xffff, v->z, v->fog, !v->skip);
        }
        return;
    }
    }
}

/* the queue's quadwords: the commands, each gathered whole first (it can lie across the queue's end) */
static struct { u32 left, at, cap; u32 *buf; } rc;
static void play(const u32 *q, unsigned int n)
{
    unsigned int i;
    for (i = 0; i < n; i++, q += 4) {
        if (rc.left) {
            __builtin_memcpy(rc.buf + rc.at * 4, q, 16);
            rc.at++;
            if (!--rc.left)
                render_cmd(rc.buf, rc.at);
            continue;
        }
        if (q[0] == 0 && q[2] == RENDER_MARK && q[1]) {
            if (q[1] > rc.cap) {
                rc.cap = q[1] < (1u << 16) ? 1u << 16 : q[1];
                rc.buf = dw2_big_alloc(rc.cap * 16);
            }
            rc.left = q[1];
            rc.at = 0;
            continue;
        }
        if (dw2_gs_stats[3]++ < 4)
            dw2_log("gs: a quadword in the queue that is no command, passed over", 0);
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
                play(queue + t * 4, n);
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
    nofog = getenv("DW2_NOFOG") != 0;
    noz = getenv("DW2_NOZ") != 0;
    notex = getenv("DW2_NOTEX") != 0;
    make_columns();
    gpu_start();
    queue = dw2_big_alloc(QUEUE_QW * 16);
    pthread_create(&th, 0, gs_thread, 0);
}

/* (render.c, a send that is not played: where the GS thread is) */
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
        __sync_synchronize();
        q_head = (h + n) & (QUEUE_QW - 1);
        qw += n * 4;
        count -= n;
    }
}

/* render.c: the VIF1 data that follows comes from this address (a ref tag: a model's, a stage piece's or a unit's own
   block), or from the chain's own packets (0). It goes into the queue between GIF packets, in order with what VU1
   then draws from that data; the GPU renderer names what it draws by it (gs_gpu.h, g_match). */
void dw2_gs_source(unsigned int address, unsigned int qwc)
{
    u32 q[8] = { 0, 1, RENDER_MARK, 0, RC_SOURCE, address, qwc, 0 };
    if (!gpu)
        return;
    enqueue(q, 2);
}

/* The opening's picture that turns grey (gs_gpu.h, g_gray): the game has fetched the buffer at block `base`
   (dw2_gs_store_image); the host keeps its picture too. In the queue, so in order with the drawing. */
void dw2_gs_drain(void);
static void gray_take(u32 base)
{
    u32 q[8] = { 0, 1, RENDER_MARK, 0, RC_GRAY, base, 0, 0 };
    if (!gpu || !queue)
        return;
    enqueue(q, 2);
    dw2_gs_drain();
}

/* render.c: a send the game made at lockstep tick `tick` starts now; what it draws is of that tick (DW2_TICKSHOTS) */
void dw2_gs_tick(unsigned int tick)
{
    u32 q[8] = { 0, 1, RENDER_MARK, 0, RC_TICK, tick, 0, 0 };
    if (!queue)
        return;
    enqueue(q, 2);
}

void dw2_gs_drain(void)
{
    struct dw2_ts nap = { 0, 50000 };
    unsigned int spins = 0;
    extern volatile int dw2_render_waiting;     /* (platform.c: lockstep holds the blank meanwhile, as for a transfer) */
    int was = dw2_render_waiting;
    dw2_render_waiting = 1;
    while (queue && q_head != q_tail)
        relax(&spins, &nap);
    dw2_render_waiting = was;
}

/* port/src/render.c: a renderer's command (RENDER_MARK and its quadwords), in order with the packets */
void dw2_render_enqueue(const void *qw, unsigned int count)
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

/* port/src/native_model.c, native_stage.c: what a native program computed, in the layout the vector unit left it
   for the drawing chip; `name` and `size` stand for it where the GPU renderer pairs what two ticks drew. Read into
   the renderer's draws (port/src/render.c, dw2_native_draw); what that reader does not know is not drawn. */
int dw2_native_draw(const u32 *qw, u32 n, u32 name, u32 size);
void dw2_gs_native(const u32 *qw, unsigned int n, unsigned int name, unsigned int size)
{
    static unsigned int done, left;
    if (!n)
        return;
    gs_start();
    if (dw2_native_draw(qw, n, name, size)) {
        if (++done % 200000 == 1) {
            char line[80];
            snprintf(line, sizeof line, "%u packets as draws, %u not drawn", done, left);
            dw2_log("renderer: ", line);
        }
        return;
    }
    if (left++ < 8) {
        char line[120];
        extern int dw2_render_unknown;
        snprintf(line, sizeof line, "a packet not drawn: %08x %08x %08x %08x (name %08x, word %02x)", qw[0], qw[1], qw[2], qw[3], name, dw2_render_unknown);
        dw2_log("renderer: ", line);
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
    {   /* one line per frame: display registers and what was drawn since the last frame */
        static unsigned int last[8];
        char line[160];
        int k = 0, i;
        unsigned int vals[8] = { (u32)pmode, (u32)fb, fbp, dw2_gs_stats[0] - last[0], dw2_gs_stats[1] - last[1],
                                 dw2_gs_stats[3] - last[3], dw2_gs_stats[2] - last[2], rs.c[0].fbp };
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
        dw2_log("frame: pmode dispfb fbp prims xfers noncommands unknownwords frame1fbp", line);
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
        }
    }
}
