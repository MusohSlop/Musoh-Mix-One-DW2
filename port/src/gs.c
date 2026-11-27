/* port/src/gs.c: a software Graphics Synthesizer and the VIF1 front end (PC build only).

   The DMA controller (dmac.c) hands this file the GIF channel's data (PATH3) and the VIF1 channel's data. VIF1
   DIRECT/DIRECTHL payloads are GIF data too (PATH2); the other VIF codes are decoded, UNPACK/MPG land in VU1
   memory, and MSCAL/MSCNT calls are counted (the VU1 programs are the next step, BUILD_PLAN 6.2 item 2).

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

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef int s32;

char *getenv(const char *name);
int atoi(const char *s);
int open(const char *path, int flags, ...);
long write(int fd, const void *buf, unsigned int n);
int close(int fd);
void dw2_log(const char *a, const char *b);
float floorf(float);

/* ---------------------------------------------------------------- local memory and its swizzles */

static u32 vram[1024 * 1024];          /* 4 MB as words */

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

unsigned int dw2_gs_stats[8];         /* primitives, transfers, unknown regs, VIF MSCAL, VIF unpack qw, ... */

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
    for (i = 0; i < n; i++) {
        u32 x, y, c, slot;
        if (csm) {               /* CSM2: a line at TEXCLUT's offset, width CBW */
            x = bits(gs.texclut, 6, 6) * 16 + i;
            y = bits(gs.texclut, 12, 10);
            c = vram_read(cpsm ? PSMCT16 : PSMCT32, cbp, bits(gs.texclut, 0, 6), x, y);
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
        gs.clut16 = cpsm != 0;         /* 16-bit entries stay raw: TEXA applies when a texel is read */
        slot = four ? (csa * 16 + i) & 511 : (i + (cpsm ? 0 : 0)) & 511;
        if (four && !cpsm)
            slot = ((csa & 15) * 16 + i) & 255;
        gs.clut[slot] = c;
    }
}

/* ---------------------------------------------------------------- texturing */

static u32 tex_fetch(u64 tex0, int x, int y)
{
    u32 tbp = bits(tex0, 0, 14), tbw = bits(tex0, 14, 6), psm = bits(tex0, 20, 6), v;
    v = vram_read(psm, tbp, tbw, (u32)x, (u32)y);
    switch (psm) {
    case PSMCT32: return v;
    case PSMCT24: return v | ((bits(gs.texa, 15, 1) && !(v & 0xffffff)) ? 0 : bits(gs.texa, 0, 8) << 24);
    case PSMCT16: case PSMCT16S: return c16to32(v, bits(gs.texa, 15, 1), bits(gs.texa, 0, 8), bits(gs.texa, 32, 8));
    case PSMT8: case PSMT8H: v = gs.clut[v & 255]; break;
    default: v = gs.clut[(bits(tex0, 56, 5) & 15) * 16 + (v & 15)]; break;
    }
    return gs.clut16 ? c16to32(v, bits(gs.texa, 15, 1), bits(gs.texa, 0, 8), bits(gs.texa, 32, 8)) : v;
}

static int wrap(int c, int size, int mode, int minv, int maxv)
{
    switch (mode) {
    case 0: return c & (size - 1);                                  /* REPEAT */
    case 1: return c < 0 ? 0 : c >= size ? size - 1 : c;            /* CLAMP */
    case 2: return c < minv ? minv : c > maxv ? maxv : c;           /* REGION_CLAMP */
    default: return (c & minv) | maxv;                              /* REGION_REPEAT */
    }
}

static u32 tex_sample(ctx *c, float u, float v)
{
    u64 t0 = c->tex0;
    int tw = 1 << bits(t0, 26, 4), th = 1 << bits(t0, 30, 4);
    int wms = bits(c->clamp, 0, 2), wmt = bits(c->clamp, 2, 2);
    int minu = bits(c->clamp, 4, 10), maxu = bits(c->clamp, 14, 10), minv = bits(c->clamp, 24, 10), maxv = bits(c->clamp, 34, 10);
    int linear = bits(c->tex1, 5, 1);
    if (!linear) {
        int x = wrap((int)floorf(u), tw, wms, minu, maxu), y = wrap((int)floorf(v), th, wmt, minv, maxv);
        return tex_fetch(t0, x, y);
    } else {
        float fu = u - 0.5f, fv = v - 0.5f;
        int x0 = (int)floorf(fu), y0 = (int)floorf(fv);
        u32 a = (u32)((fu - x0) * 256), b = (u32)((fv - y0) * 256), out = 0, k;
        u32 p00 = tex_fetch(t0, wrap(x0, tw, wms, minu, maxu), wrap(y0, th, wmt, minv, maxv));
        u32 p10 = tex_fetch(t0, wrap(x0 + 1, tw, wms, minu, maxu), wrap(y0, th, wmt, minv, maxv));
        u32 p01 = tex_fetch(t0, wrap(x0, tw, wms, minu, maxu), wrap(y0 + 1, th, wmt, minv, maxv));
        u32 p11 = tex_fetch(t0, wrap(x0 + 1, tw, wms, minu, maxu), wrap(y0 + 1, th, wmt, minv, maxv));
        for (k = 0; k < 32; k += 8) {
            u32 c00 = (p00 >> k) & 255, c10 = (p10 >> k) & 255, c01 = (p01 >> k) & 255, c11 = (p11 >> k) & 255;
            u32 top = c00 * (256 - a) + c10 * a, bot = c01 * (256 - a) + c11 * a;
            out |= (((top * (256 - b) + bot * b) >> 16) & 255) << k;
        }
        return out;
    }
}

/* ---------------------------------------------------------------- pixel pipeline */

static int clampc(int v, int wrapmode) { return wrapmode ? (v & 255) : (v < 0 ? 0 : v > 255 ? 255 : v); }

/* draw one pixel of colour rgba (R in bits 0-7) and depth z at (x, y) in window coordinates */
static void pixel(ctx *c, u64 attr, int x, int y, u32 z, u32 rgba, u32 fogf)
{
    u32 fbp = bits(c->frame, 0, 9) * 32, fbw = bits(c->frame, 16, 6), fpsm = bits(c->frame, 24, 6);
    u32 fbmsk = bits(c->frame, 32, 32), zbp = bits(c->zbuf, 0, 9) * 32, zpsm = 0x30 | bits(c->zbuf, 24, 4);
    u32 zmsk = bits(c->zbuf, 32, 1), test = (u32)c->test, dst = 0, out;
    int fbwrite = 1, zwrite = !zmsk, a = rgba >> 24;
    if (x < (int)bits(c->scissor, 0, 11) || x > (int)bits(c->scissor, 16, 11) ||
        y < (int)bits(c->scissor, 32, 11) || y > (int)bits(c->scissor, 48, 11))
        return;
    /* alpha test */
    if (test & 1) {
        int aref = bits(test, 4, 8), pass;
        switch (bits(test, 1, 3)) {
        case 0: pass = 0; break;
        case 1: pass = 1; break;
        case 2: pass = a < aref; break;
        case 3: pass = a <= aref; break;
        case 4: pass = a == aref; break;
        case 5: pass = a >= aref; break;
        case 6: pass = a > aref; break;
        default: pass = a != aref; break;
        }
        if (!pass) {
            switch (bits(test, 12, 2)) {
            case 0: return;                              /* KEEP */
            case 1: zwrite = 0; break;                   /* FB_ONLY */
            case 2: fbwrite = 0; break;                  /* ZB_ONLY */
            case 3: zwrite = 0; fbmsk |= 0xff000000u; break;   /* RGB_ONLY */
            }
        }
    }
    /* depth test */
    if (bits(test, 16, 1)) {
        u32 zold = vram_read(zpsm, zbp, fbw, (u32)x, (u32)y), zc = z;
        if (zpsm == PSMZ24) zc = z > 0xffffff ? 0xffffff : z;
        else if (zpsm == PSMZ16 || zpsm == PSMZ16S) zc = z > 0xffff ? 0xffff : z;
        switch (bits(test, 17, 2)) {
        case 0: return;
        case 1: break;
        case 2: if (zc < zold) return; break;
        default: if (zc <= zold) return; break;
        }
        z = zc;
    } else {
        zwrite = 0;              /* ZTE=0: no depth buffer access */
    }
    if (fbwrite) {
        if (fpsm == PSMCT16 || fpsm == PSMCT16S)
            dst = c16to32(vram_read(fpsm, fbp, fbw, (u32)x, (u32)y), 0, 0, 0x80);
        else
            dst = vram_read(fpsm == PSMCT24 ? PSMCT32 : fpsm, fbp, fbw, (u32)x, (u32)y);
        /* destination alpha test */
        if (bits(test, 14, 1)) {
            u32 da = (fpsm == PSMCT16 || fpsm == PSMCT16S) ? (dst >> 31) : (dst >> 31);
            if (da != bits(test, 15, 1))
                return;
        }
        out = rgba;
        if (bits(attr, 5, 1)) {   /* fog: F blends the colour with FOGCOL */
            u32 k, r = 0;
            for (k = 0; k < 24; k += 8) {
                int cs = (out >> k) & 255, fc = (int)((gs.fogcol >> k) & 255);
                r |= (u32)((cs * (int)fogf + fc * (255 - (int)fogf)) >> 8) << k;
            }
            out = (out & 0xff000000u) | r;
        }
        if (bits(attr, 6, 1) && !(bits(gs.pabe, 0, 1) && !(a & 0x80))) {
            u64 al = c->alpha;
            int sel[3] = { (int)bits(al, 0, 2), (int)bits(al, 2, 2), (int)bits(al, 6, 2) }, cs = (int)bits(al, 4, 2);
            int asrc = a, adst = (fpsm == PSMCT24) ? 0x80 : (int)(dst >> 24), fix = (int)bits(al, 32, 8);
            int coef = cs == 0 ? asrc : cs == 1 ? adst : fix;
            u32 k, r = 0;
            for (k = 0; k < 24; k += 8) {
                int v3[3], i;
                for (i = 0; i < 3; i++)
                    v3[i] = sel[i] == 0 ? (int)((out >> k) & 255) : sel[i] == 1 ? (int)((dst >> k) & 255) : 0;
                r |= (u32)clampc(((v3[0] - v3[1]) * coef >> 7) + v3[2], !bits(gs.colclamp, 0, 1)) << k;
            }
            out = (out & 0xff000000u) | r;
        } else if (!bits(gs.colclamp, 0, 1)) {
            /* COLCLAMP=0 wraps, but the colours here are already 8-bit */
        }
        if (bits(c->fba, 0, 1))
            out |= 0x80000000u;
        out = (out & ~fbmsk) | (dst & fbmsk);
        if (fpsm == PSMCT16 || fpsm == PSMCT16S)
            vram_write(fpsm, fbp, fbw, (u32)x, (u32)y, c32to16(out));
        else
            vram_write(fpsm, fbp, fbw, (u32)x, (u32)y, out);
    }
    if (zwrite)
        vram_write(zpsm, zbp, fbw, (u32)x, (u32)y, z);
}

/* TFX: combine the texel with the vertex colour */
static u32 tfx(ctx *c, u32 tex, u32 col)
{
    int fx = bits(c->tex0, 35, 2), tcc = bits(c->tex0, 34, 1);
    u32 k, r = 0;
    int at = (int)(tex >> 24), af = (int)(col >> 24), a;
    for (k = 0; k < 24; k += 8) {
        int t = (int)((tex >> k) & 255), f = (int)((col >> k) & 255), v;
        switch (fx) {
        case 0: v = (t * f) >> 7; break;                 /* MODULATE */
        case 1: v = t; break;                            /* DECAL */
        case 2: v = ((t * f) >> 7) + af; break;          /* HIGHLIGHT */
        default: v = ((t * f) >> 7) + af; break;         /* HIGHLIGHT2 */
        }
        r |= (u32)(v > 255 ? 255 : v) << k;
    }
    switch (fx) {
    case 0: a = tcc ? (at * af) >> 7 : af; break;
    case 1: a = tcc ? at : af; break;
    case 2: a = tcc ? at + af : af; break;
    default: a = tcc ? at : af; break;
    }
    return r | (u32)(a > 255 ? 255 : a) << 24;
}

/* ---------------------------------------------------------------- primitives */

typedef struct pv { float x, y, z, r, g, b, a, s, t, q, f; } pv;

static void to_pv(const struct vtx *v, ctx *c, int fst, pv *o)
{
    o->x = (float)(v->x - (s32)bits(c->xyoffset, 0, 16)) / 16.0f;
    o->y = (float)(v->y - (s32)bits(c->xyoffset, 32, 16)) / 16.0f;
    o->z = (float)v->z;
    o->r = (float)(v->rgba & 255);
    o->g = (float)((v->rgba >> 8) & 255);
    o->b = (float)((v->rgba >> 16) & 255);
    o->a = (float)(v->rgba >> 24);
    o->f = (float)v->f;
    if (fst) {
        o->s = (float)v->u / 16.0f;
        o->t = (float)v->v / 16.0f;
        o->q = 1.0f;
    } else {
        float tw = (float)(1 << bits(c->tex0, 26, 4)), th = (float)(1 << bits(c->tex0, 30, 4));
        o->q = v->q != 0.0f ? v->q : 1.0f;
        o->s = v->s * tw;          /* s*tw/q gives texels; kept as s*tw and q for perspective */
        o->t = v->t * th;
    }
}

static u32 shade(ctx *c, u64 attr, float r, float g, float b, float a, float s, float t, float q)
{
    u32 col = (u32)clampc((int)r, 0) | (u32)clampc((int)g, 0) << 8 | (u32)clampc((int)b, 0) << 16 | (u32)clampc((int)a, 0) << 24;
    if (bits(attr, 4, 1)) {
        float u = s / q, v = t / q;
        col = tfx(c, tex_sample(c, u, v), col);
    }
    return col;
}

static void draw_sprite(ctx *c, u64 attr, const struct vtx *a, const struct vtx *b)
{
    pv p0, p1;
    int fst = bits(attr, 8, 1), x, y, x0, x1, y0, y1;
    float du, dv;
    to_pv(a, c, fst, &p0);
    to_pv(b, c, fst, &p1);
    if (p1.x < p0.x) { pv t = p0; p0 = p1; p1 = t; }
    if (p1.y < p0.y) { float t; t = p0.y; p0.y = p1.y; p1.y = t; t = p0.t; p0.t = p1.t; p1.t = t; }
    x0 = (int)(p0.x + 0.9375f); x1 = (int)(p1.x + 0.9375f);       /* pixel centres at integer + 0 */
    y0 = (int)(p0.y + 0.9375f); y1 = (int)(p1.y + 0.9375f);
    du = p1.x > p0.x ? (p1.s / p1.q - p0.s / p0.q) / (p1.x - p0.x) : 0;
    dv = p1.y > p0.y ? (p1.t / p1.q - p0.t / p0.q) / (p1.y - p0.y) : 0;
    for (y = y0; y < y1; y++) {
        float v = p0.t / p0.q + (y - p0.y) * dv;
        for (x = x0; x < x1; x++) {
            float u = p0.s / p0.q + (x - p0.x) * du;
            u32 col = shade(c, attr, p1.r, p1.g, p1.b, p1.a, u, v, 1.0f);
            pixel(c, attr, x, y, (u32)p1.z, col, (u32)p1.f);
        }
    }
    dw2_gs_stats[0]++;
}

static void draw_triangle(ctx *c, u64 attr, const struct vtx *va, const struct vtx *vb, const struct vtx *vc)
{
    pv p[3];
    int fst = bits(attr, 8, 1), iip = bits(attr, 3, 1), i, x, y, minx, maxx, miny, maxy;
    float area;
    to_pv(va, c, fst, &p[0]);
    to_pv(vb, c, fst, &p[1]);
    to_pv(vc, c, fst, &p[2]);
    area = (p[1].x - p[0].x) * (p[2].y - p[0].y) - (p[2].x - p[0].x) * (p[1].y - p[0].y);
    if (area == 0.0f)
        return;
    minx = (int)floorf(p[0].x); maxx = minx; miny = (int)floorf(p[0].y); maxy = miny;
    for (i = 1; i < 3; i++) {
        int fx = (int)floorf(p[i].x), fy = (int)floorf(p[i].y);
        if (fx < minx) minx = fx;
        if (fx > maxx) maxx = fx;
        if (fy < miny) miny = fy;
        if (fy > maxy) maxy = fy;
    }
    if (minx < 0) minx = 0;
    if (miny < 0) miny = 0;
    if (maxx > 2047) maxx = 2047;
    if (maxy > 2047) maxy = 2047;
    for (y = miny; y <= maxy + 1; y++)
        for (x = minx; x <= maxx + 1; x++) {
            float px = (float)x, py = (float)y;
            float w0 = ((p[1].x - px) * (p[2].y - py) - (p[2].x - px) * (p[1].y - py)) / area;
            float w1 = ((p[2].x - px) * (p[0].y - py) - (p[0].x - px) * (p[2].y - py)) / area;
            float w2 = 1.0f - w0 - w1;
            u32 col;
            float z, q;
            if (w0 < 0 || w1 < 0 || w2 < 0) {
                /* top-left rule: include edges with exactly zero weight only on the left/top */
                if (w0 < -1e-6f || w1 < -1e-6f || w2 < -1e-6f)
                    continue;
            }
            if (w0 == 0 || w1 == 0 || w2 == 0) {
                if (w0 == 0 && w1 == 0) continue;
            }
            z = w0 * p[0].z + w1 * p[1].z + w2 * p[2].z;
            q = w0 * p[0].q + w1 * p[1].q + w2 * p[2].q;
            if (iip)
                col = shade(c, attr, w0 * p[0].r + w1 * p[1].r + w2 * p[2].r, w0 * p[0].g + w1 * p[1].g + w2 * p[2].g,
                            w0 * p[0].b + w1 * p[1].b + w2 * p[2].b, w0 * p[0].a + w1 * p[1].a + w2 * p[2].a,
                            w0 * p[0].s + w1 * p[1].s + w2 * p[2].s, w0 * p[0].t + w1 * p[1].t + w2 * p[2].t, q);
            else
                col = shade(c, attr, p[2].r, p[2].g, p[2].b, p[2].a, w0 * p[0].s + w1 * p[1].s + w2 * p[2].s,
                            w0 * p[0].t + w1 * p[1].t + w2 * p[2].t, q);
            pixel(c, attr, x, y, z < 0 ? 0 : z > 4294967040.0f ? 0xffffffffu : (u32)z, col,
                  (u32)(w0 * p[0].f + w1 * p[1].f + w2 * p[2].f));
        }
    dw2_gs_stats[0]++;
}

static void draw_line(ctx *c, u64 attr, const struct vtx *va, const struct vtx *vb)
{
    pv a, b;
    int fst = bits(attr, 8, 1), n, i;
    float dx, dy;
    to_pv(va, c, fst, &a);
    to_pv(vb, c, fst, &b);
    dx = b.x - a.x; dy = b.y - a.y;
    n = (int)(dx < 0 ? -dx : dx);
    if ((int)(dy < 0 ? -dy : dy) > n) n = (int)(dy < 0 ? -dy : dy);
    if (n == 0) n = 1;
    for (i = 0; i <= n; i++) {
        float t = (float)i / n;
        u32 col = shade(c, attr, a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t,
                        a.a + (b.a - a.a) * t, a.s + (b.s - a.s) * t, a.t + (b.t - a.t) * t, a.q + (b.q - a.q) * t);
        pixel(c, attr, (int)(a.x + dx * t), (int)(a.y + dy * t), (u32)(a.z + (b.z - a.z) * t), col, (u32)a.f);
    }
    dw2_gs_stats[0]++;
}

/* a vertex arrives; kick draws when the primitive is complete */
static void vertex(s32 x, s32 y, u32 z, u32 f, int kick)
{
    u64 attr = prim_attr();
    int type = bits(gs.prim, 0, 3), need;
    struct vtx *v;
    ctx *c = cur_ctx();
    static const int count[8] = { 1, 2, 2, 3, 3, 3, 2, 1 };
    need = count[type];
    if (gs.nv >= 3) gs.nv = 2;
    v = &gs.v[gs.nv];
    v->x = x; v->y = y; v->z = z; v->f = f;
    v->rgba = (u32)gs.rgbaq;
    v->q = gs.q;
    v->s = *(float *)&(u32){ bits(gs.st, 0, 32) };
    v->t = *(float *)&(u32){ bits(gs.st, 32, 32) };
    v->u = bits(gs.uv, 0, 14);
    v->v = bits(gs.uv, 16, 14);
    gs.nv++;
    if (gs.nv < need)
        return;
    switch (type) {
    case 0:
        if (kick) {
            pv p;
            to_pv(&gs.v[0], c, bits(attr, 8, 1), &p);
            pixel(c, attr, (int)p.x, (int)p.y, gs.v[0].z, shade(c, attr, p.r, p.g, p.b, p.a, p.s, p.t, p.q), gs.v[0].f);
        }
        gs.nv = 0;
        break;
    case 1:
        if (kick) draw_line(c, attr, &gs.v[0], &gs.v[1]);
        gs.nv = 0;
        break;
    case 2:
        if (kick) draw_line(c, attr, &gs.v[0], &gs.v[1]);
        gs.v[0] = gs.v[1];
        gs.nv = 1;
        break;
    case 3:
        if (kick) draw_triangle(c, attr, &gs.v[0], &gs.v[1], &gs.v[2]);
        gs.nv = 0;
        break;
    case 4:
        if (kick) draw_triangle(c, attr, &gs.v[0], &gs.v[1], &gs.v[2]);
        gs.v[0] = gs.v[1];
        gs.v[1] = gs.v[2];
        gs.nv = 2;
        break;
    case 5:
        if (kick) draw_triangle(c, attr, &gs.v[0], &gs.v[1], &gs.v[2]);
        gs.v[1] = gs.v[2];
        gs.nv = 2;
        break;
    case 6:
        if (kick) draw_sprite(c, attr, &gs.v[0], &gs.v[1]);
        gs.nv = 0;
        break;
    default:
        gs.nv = 0;
        break;
    }
}

/* ---------------------------------------------------------------- transfers */

static void xfer_start(void)
{
    u32 dir = bits(gs.trxdir, 0, 2);
    gs.xx = 0;
    gs.xy = 0;
    gs.xfer = dir == 0;
    dw2_gs_stats[1]++;
    if (dir == 2) {                    /* local to local */
        u32 sbp = bits(gs.bitbltbuf, 0, 14), sbw = bits(gs.bitbltbuf, 16, 6), spsm = bits(gs.bitbltbuf, 24, 6);
        u32 dbp = bits(gs.bitbltbuf, 32, 14), dbw = bits(gs.bitbltbuf, 48, 6), dpsm = bits(gs.bitbltbuf, 56, 6);
        u32 sx = bits(gs.trxpos, 0, 11), sy = bits(gs.trxpos, 16, 11), dx = bits(gs.trxpos, 32, 11), dy = bits(gs.trxpos, 48, 11);
        u32 w = bits(gs.trxreg, 0, 12), h = bits(gs.trxreg, 32, 12), x, y;
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++)
                vram_write(dpsm, dbp, dbw, (dx + x) & 2047, (dy + y) & 2047, vram_read(spsm, sbp, sbw, (sx + x) & 2047, (sy + y) & 2047));
    }
}

/* host-to-local data (IMAGE mode or HWREG), as 64-bit units */
static void xfer_data(const u32 *w, unsigned int nwords)
{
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
            if (++gs.xx >= (int)rw) { gs.xx = 0; gs.xy++; }
        }
    } else {
        int per = 32 / bpp;
        for (i = 0; i < nwords && gs.xy < (int)rh; i++) {
            int k;
            for (k = 0; k < per && gs.xy < (int)rh; k++) {
                u32 v = bpp == 32 ? w[i] : (w[i] >> (k * bpp)) & ((1u << bpp) - 1);
                vram_write((int)dpsm, dbp, dbw, (dx + gs.xx) & 2047, (dy + gs.xy) & 2047, v);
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
    switch (r) {
    case 0x00: gs.prim = v; gs.nv = 0; break;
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
    case 0x18: case 0x19: gs.c[r - 0x18].xyoffset = v; break;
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
    case 0x4c: case 0x4d: gs.c[r - 0x4c].frame = v; break;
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

/* ---------------------------------------------------------------- GIF */

static struct { int active, mode, nreg, reg, left; u64 regs, tag_prim; int pre; } gif;

/* the GIF unit for one path: consumes quadwords, keeping its tag state between deliveries */
static void gif_qwords(const u32 *q, unsigned int n)
{
    unsigned int i;
    for (i = 0; i < n; i++, q += 4) {
        u64 lo = q[0] | (u64)q[1] << 32, hi = q[2] | (u64)q[3] << 32;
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

void dw2_gif_data(const void *qw, unsigned int count)
{
    gif_qwords((const u32 *)qw, count);
}

/* ---------------------------------------------------------------- VIF1 */

static u8 vu1_mem[16384], vu1_micro[16384];
static struct { u32 cycle, mode, mask, row[4], col[4], base, offset, itop, top; int dbf; } vif1;
static struct { int cmd, left, num, addr, imm; u32 code; int nfill; u32 fill[4]; } vc;   /* the command being fed */

unsigned int dw2_vu1_calls[1024];     /* MSCAL/MSCNT/MSCALF per start address / 8 */

static void vif1_word(u32 w);

static int unpack_words(u32 code)
{
    int cmd = (code >> 24) & 0x7f, num = (code >> 16) & 0xff, vn = (cmd >> 2) & 3, vl = cmd & 3;
    int cl = vif1.cycle & 0xff, wl = (vif1.cycle >> 8) & 0xff, n, bits_per;
    if (!num) num = 256;
    if (wl <= cl || !wl)
        n = num;
    else
        n = cl * (num / wl) + (num % wl < cl ? num % wl : cl);
    bits_per = (vl == 3) ? 16 : (32 >> vl) * (vn + 1);
    return (n * bits_per + 31) / 32;
}

void dw2_vif1_data(const void *qw, unsigned int count, int tte)
{
    const u32 *w = (const u32 *)qw;
    unsigned int i, n = count * 4;
    if (tte) {                         /* a DMA tag's upper half: two VIF codes */
        vif1_word(w[2]);
        vif1_word(w[3]);
        return;
    }
    for (i = 0; i < n; i++) {
        if (vc.cmd == 0x50 || vc.cmd == 0x51) {    /* DIRECT: whole quadwords to the GIF */
            if (vc.nfill == 0 && (i & 3) == 0 && n - i >= 4 && vc.left >= 4) {
                unsigned int qn = (n - i) / 4, want = (unsigned int)vc.left / 4;
                if (qn > want) qn = want;
                gif_qwords(w + i, qn);
                vc.left -= (int)qn * 4;
                i += qn * 4 - 1;
                if (!vc.left) vc.cmd = -1;
                continue;
            }
        }
        vif1_word(w[i]);
    }
}

static void vif1_word(u32 w)
{
    if (vc.cmd >= 0 && vc.left > 0) {
        switch (vc.cmd) {
        case 0x50: case 0x51:
            vc.fill[vc.nfill++] = w;
            if (vc.nfill == 4) { gif_qwords(vc.fill, 1); vc.nfill = 0; }
            break;
        case 0x4a:
            if (vc.addr < 16384) { *(u32 *)&vu1_micro[vc.addr & ~3] = w; vc.addr += 4; }
            break;
        case 0x20: vif1.mask = w; break;
        case 0x30: vif1.row[4 - vc.left] = w; break;
        case 0x31: vif1.col[4 - vc.left] = w; break;
        default:   /* UNPACK: raw words into VU memory for now (decoding with the VU1 programs) */
            if (vc.addr < 16384) { *(u32 *)&vu1_mem[vc.addr & ~3] = w; vc.addr += 4; }
            dw2_gs_stats[4]++;
            break;
        }
        if (--vc.left == 0)
            vc.cmd = -1;
        return;
    }
    {
        int cmd = (w >> 24) & 0x7f, num = (w >> 16) & 0xff, imm = w & 0xffff;
        vc.cmd = -1;
        vc.code = w;
        switch (cmd) {
        case 0x00: break;
        case 0x01: vif1.cycle = (u32)imm; break;
        case 0x02: vif1.offset = imm & 0x3ff; vif1.dbf = 0; break;
        case 0x03: vif1.base = imm & 0x3ff; break;
        case 0x04: vif1.itop = imm & 0x3ff; break;
        case 0x05: vif1.mode = imm & 3; break;
        case 0x06: case 0x07: break;
        case 0x10: case 0x11: case 0x13: break;
        case 0x14: case 0x15: case 0x17:
            dw2_gs_stats[3]++;
            if (cmd != 0x17) dw2_vu1_calls[imm & 1023]++;
            vif1.top = vif1.base + (vif1.dbf ? vif1.offset : 0);
            vif1.dbf ^= 1;
            break;
        case 0x20: vc.cmd = cmd; vc.left = 1; break;
        case 0x30: case 0x31: vc.cmd = cmd; vc.left = 4; break;
        case 0x4a: vc.cmd = cmd; vc.left = (num ? num : 256) * 2; vc.addr = imm * 8; break;
        case 0x50: case 0x51: vc.cmd = cmd; vc.left = (imm ? imm : 65536) * 4; vc.nfill = 0; break;
        default:
            if (cmd >= 0x60) {
                vc.cmd = cmd;
                vc.left = unpack_words(w);
                vc.addr = ((imm & 0x3ff) + ((imm & 0x8000) ? (int)vif1.top : 0)) * 16;
                if (!vc.left) vc.cmd = -1;
            }
            break;
        }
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
    static u8 raw[(640 * 3 + 1) * 1024 + 65536], z[(640 * 3 + 1) * 1024 + 131072];
    u8 ihdr[13];
    int fd = open(path, 0x41 | 0x200, 0644);     /* O_WRONLY | O_CREAT | O_TRUNC */
    u32 n = 0, zn = 0, pos, a = 1, b = 0, i;
    int y;
    if (fd < 0)
        return;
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
        if (!column8[1][0])
            make_columns();
    }
    if (every > 0 && ++ticks % every == 0)
        frame_request = 1;
}

void dw2_gs_poll(void)
{
    static u8 rgb[640 * 1024 * 3];
    u64 pmode, fb, disp;
    int circuit, w, h, x, y, magh, field, rows;
    u32 fbp, fbw, psm, dbx, dby;
    char path[512];
    const char *dir;
    if (!column8[1][0])
        make_columns();
    if (!frame_request)
        return;
    frame_request = 0;
    pmode = DW2_REG64(0x12000000u);
    circuit = (pmode & 2) ? 2 : 1;
    fb = DW2_REG64(0x12000000u + (circuit == 2 ? 0x90 : 0x70));
    disp = DW2_REG64(0x12000000u + (circuit == 2 ? 0xa0 : 0x80));
    fbp = bits(fb, 0, 9) * 32; fbw = bits(fb, 9, 6); psm = bits(fb, 15, 5);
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
    for (y = 0; y < rows; y++)
        for (x = 0; x < w; x++) {
            u32 c = vram_read((int)psm, fbp, fbw, dbx + (u32)x, dby + (u32)(field ? y / 2 : y));
            if (psm == PSMCT16 || psm == PSMCT16S)
                c = c16to32(c, 0, 0, 0);
            rgb[(y * w + x) * 3] = (u8)c;
            rgb[(y * w + x) * 3 + 1] = (u8)(c >> 8);
            rgb[(y * w + x) * 3 + 2] = (u8)(c >> 16);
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
}
