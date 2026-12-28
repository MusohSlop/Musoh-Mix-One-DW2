/* port/src/texstore.c: the game's textures and palettes, by the names its draws give them (PC build only; native
   plan Step 5, docs/pc_port/native/textures.md).

   The game's loaders (005_texture's LoadPixel*, LoadTim2Img*, LoadClut0*, LoadTim2Clt, the font's KanjiLoadUV and
   PutKanji, the opening's CTexture::WriteFrameBuffer) hand their texels here under the PC guard
   (dw2_texture_load), as the TIM, TIM2, font or CTexture data holds them: rows of 4-bit or 8-bit indices or of
   16-, 24- or 32-bit colours. Every draw names its texture by the TEX0 word the game computes (its slot tables,
   the TEX0 words of its model, stage and effect files, the HUD's `(gulClutData[80 + n] >> 6) << 37`): the block
   its slot begins at (TBP0, CBP), the width (TBW) and the format (PSM, CPSM). That arithmetic stays, and this
   table answers it: per format, the texels of every block the loaders filled, so a texture the game names at a
   block inside a slot (the model pages, the sprite sheets' pieces, a palette at 80 + n) finds its texels by the
   block order the game counted with, exactly. Nothing is read across formats: a block filled in one format and
   read in another, or written by anything but a loader (a copy of the picture, a frame buffer), is reported to
   the caller, which takes such a texture from the GS model (the target pictures: the crystals, CEffect2D, the
   grey-out).

   Order: a loader runs on the game thread when it builds a frame or sets a screen up; the draws that name what it
   loads are played later, on the GS thread, in the order of the frame's stream, between draws that may still name
   what the same slot held before (the opening streams forty textures through two places a frame, the font page is
   rewritten while text is on screen). So a load is kept until the stream reaches the transfer the game sends
   with it (render_gpu.c's gpu_xfer calls tn_xfer) and only then written into the table. A loader that waits for its
   transfer (all but the opening's display lists) is matched first. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;
void *dw2_big_alloc(unsigned int size);
void dw2_log(const char *a, const char *b);
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);
char *getenv(const char *name);

/* ---------------------------------------------------------------- formats and blocks */

static const u8 block32[4][8] = { { 0, 1, 4, 5, 16, 17, 20, 21 }, { 2, 3, 6, 7, 18, 19, 22, 23 },
                                  { 8, 9, 12, 13, 24, 25, 28, 29 }, { 10, 11, 14, 15, 26, 27, 30, 31 } };
static const u8 block16[8][4] = { { 0, 2, 8, 10 }, { 1, 3, 9, 11 }, { 4, 6, 12, 14 }, { 5, 7, 13, 15 },
                                  { 16, 18, 24, 26 }, { 17, 19, 25, 27 }, { 20, 22, 28, 30 }, { 21, 23, 29, 31 } };

/* the formats the loaders use: 32-, 24-, 16-bit colour, 8- and 4-bit indices */
enum { P32, P24, P16, P8, P4, NPLANE };
static int plane_of(u32 psm)
{
    switch (psm) {
    case 0x00: return P32;
    case 0x01: return P24;
    case 0x02: return P16;
    case 0x13: return P8;
    case 0x14: return P4;
    }
    return -1;
}
static const u8 blk_w[NPLANE] = { 8, 8, 16, 16, 32 }, blk_h[NPLANE] = { 8, 8, 8, 16, 16 };
static const u8 pg_w[NPLANE] = { 64, 64, 64, 128, 128 }, pg_h[NPLANE] = { 32, 32, 64, 64, 128 };
static const u8 bpp[NPLANE] = { 32, 24, 16, 8, 4 };

/* the block (from 0, counted as the GS counts from TBP) holding texel (x, y) of a buffer `bw` 64-pixel units wide,
   and the texel's place in it */
static u32 block_of(int p, u32 bw, u32 x, u32 y, u32 *in)
{
    u32 ppr = (p == P8 || p == P4) ? bw >> 1 : bw, page, b;
    if (!ppr)
        ppr = 1;
    page = x / pg_w[p] + (y / pg_h[p]) * ppr;
    b = (p == P16 || p == P4) ? block16[(y / blk_h[p]) & 7][(x / blk_w[p]) & 3]
                              : block32[(y / blk_h[p]) & 3][(x / blk_w[p]) & 7];
    *in = (y % blk_h[p]) * blk_w[p] + x % blk_w[p];
    return page * 32 + b;
}

/* ---------------------------------------------------------------- the table */

#define NBLK 16384u                            /* (a block is 256 bytes of the GS's 4 MB: TBP0 and CBP count them) */
#define FOREIGN 0xff                           /* a block written by something else than a loader, or in two formats */
static void *plane[NPLANE];                    /* per format, the texels of each block (u32, u32, u16, u8, u8 each) */
static u8 *owner;                              /* per block: 0 never written, 1 + the format of its texels, FOREIGN */
static u8 *filling;                             /* per block not owned: the format whose loads are filling it */
static u8 *pic;                                /* per block: something else than a loader wrote it since loads last
                                                  filled it (a copy of the picture: the crystals) */
static u16 *cnt;                               /* ... and how many of its texels they wrote (mask: which) */
static u64 *mask;
static u64 *bid;                               /* per block: what wrote it last (the content of a texture: tn_content) */
static u32 written;                            /* loads written into the table (a generation) */

static void tn_init(void)
{
    if (!owner) {
        bid = dw2_big_alloc(NBLK * 8);
        owner = dw2_big_alloc(NBLK);
        filling = dw2_big_alloc(NBLK);
        pic = dw2_big_alloc(NBLK);
        cnt = dw2_big_alloc(NBLK * 2);
        mask = dw2_big_alloc(NBLK * 64);
    }
}

static void *plane_get(int p)
{
    if (!plane[p])
        plane[p] = dw2_big_alloc(NBLK * blk_w[p] * blk_h[p] * (p <= P24 ? 4u : p == P16 ? 2u : 1u));
    return plane[p];
}

static u32 tx_get(int p, u32 blk, u32 in)
{
    u32 n = (u32)blk_w[p] * blk_h[p], i = blk * n + in;
    const void *a = plane[p];
    if (!a)
        return 0;
    switch (p) {
    case P32: case P24: return ((const u32 *)a)[i];
    case P16: return ((const u16 *)a)[i];
    default: return ((const u8 *)a)[i];
    }
}

static u32 stats[8];                           /* loads written, by the waiting ones; transfers no load announced;
                                                  loads never reached; blocks made foreign */

/* a block changes hands: `p`'s from now on (FOREIGN: nobody's); its texels written in that format since are counted */
static void hand(u32 blk, int p)
{
    if (owner[blk] != FOREIGN && owner[blk] && (p == FOREIGN || owner[blk] != (u8)(1 + p)))
        stats[3]++;
    owner[blk] = FOREIGN;
    filling[blk] = p == FOREIGN ? FOREIGN : (u8)(1 + p);
    cnt[blk] = 0;
    __builtin_memset(mask + blk * 8, 0, 64);
}

/* write a load into the table: base bp, width bw, format, rectangle; `id` names what was written */
static void tn_write(u32 bp, u32 bw, int p, u32 x0, u32 y0, u32 w, u32 h, const u8 *src, u64 id)
{
    u32 in, blk;
    tn_init();
    plane_get(p);
    /* (a block this load fills holds exactly what the load and its place say: blocks named alike are alike, so the
       opening's textures streamed through one place again and again are known again: tn_content) */
    id = (((id * 0x9e3779b97f4a7c15ull) ^ bp ^ (u64)bw << 14 ^ (u64)x0 << 20 ^ (u64)y0 << 31) * 0x9e3779b97f4a7c15ull ^
          (u64)w << 7 ^ (u64)h << 42) | 1;
    {   /* The same load at the same place again (the opening sends every texture of a scene again each step, a
           hundred a step) leaves the table as it is: when every block it touches is one it fills, of its format,
           last filled by this very load. (Writing them again cost the GS thread enough that the opening, which
           keeps its pace by leaving out pictures, left out others.) */
        u32 ax, ay, same = 1;
        for (ay = y0; same && ay < y0 + h; ay = (ay / blk_h[p] + 1) * blk_h[p])
            for (ax = x0; same && ax < x0 + w; ax = (ax / blk_w[p] + 1) * blk_w[p]) {
                u32 bx = ax - ax % blk_w[p], by = ay - ay % blk_h[p];
                blk = (bp + block_of(p, bw, ax & 2047, ay & 2047, &in)) & (NBLK - 1);
                same = bx >= x0 && bx + blk_w[p] <= x0 + w && by >= y0 && by + blk_h[p] <= y0 + h &&
                       owner[blk] == (u8)(1 + p) && bid[blk] == id;
            }
        if (same) {
            stats[5]++;
            return;
        }
    }
    {   /* block by block (a tile of the load's rectangle in each), the texels copied row by row */
        u32 bwd = blk_w[p], bht = blk_h[p], nb = bwd * bht, tx, ty;
        for (ty = y0 - y0 % bht; ty < y0 + h; ty += bht)
            for (tx = x0 - x0 % bwd; tx < x0 + w; tx += bwd) {
                u32 ya = ty > y0 ? ty : y0, yb = ty + bht < y0 + h ? ty + bht : y0 + h;
                u32 xa = tx > x0 ? tx : x0, xb = tx + bwd < x0 + w ? tx + bwd : x0 + w, xx, yy;
                int full = xa == tx && xb == tx + bwd && ya == ty && yb == ty + bht;
                blk = (bp + block_of(p, bw, tx & 2047, ty & 2047, &in)) & (NBLK - 1);
                /* A block never written reads 0 elsewhere, as GS memory never written does: it is this format's at
                   once. One that held another format's texels (or something else's) keeps those bytes where no
                   load of this format has written since: it is this format's once all its texels are (palettes
                   come in 8 x 2 tiles, a 16 x 16 one fills two blocks with sixteen loads). */
                if (!owner[blk])
                    owner[blk] = (u8)(1 + p);
                else if (owner[blk] != (u8)(1 + p) && filling[blk] != (u8)(1 + p))
                    hand(blk, p);
                bid[blk] = full ? id : (bid[blk] * 0x9e3779b97f4a7c15ull) ^ id;
                if (owner[blk] != (u8)(1 + p)) {
                    for (yy = ya; yy < yb; yy++)
                        for (xx = xa; xx < xb; xx++) {
                            in = (yy - ty) * bwd + (xx - tx);
                            if (!(mask[blk * 8 + in / 64] >> (in % 64) & 1)) {
                                mask[blk * 8 + in / 64] |= 1ull << (in % 64);
                                cnt[blk]++;
                            }
                        }
                    if (cnt[blk] == nb) {
                        owner[blk] = (u8)(1 + p);
                        filling[blk] = 0;
                        pic[blk] = 0;
                    }
                }
                for (yy = ya; yy < yb; yy++) {
                    u32 k0 = (yy - y0) * w + (xa - x0), d0 = blk * nb + (yy - ty) * bwd + (xa - tx), m = xb - xa, i;
                    switch (p) {
                    case P32:
                        for (i = 0; i < m; i++)
                            ((u32 *)plane[p])[d0 + i] = src[(k0 + i) * 4] | src[(k0 + i) * 4 + 1] << 8 |
                                                        src[(k0 + i) * 4 + 2] << 16 | (u32)src[(k0 + i) * 4 + 3] << 24;
                        break;
                    case P24:
                        for (i = 0; i < m; i++)
                            ((u32 *)plane[p])[d0 + i] = src[(k0 + i) * 3] | src[(k0 + i) * 3 + 1] << 8 |
                                                        src[(k0 + i) * 3 + 2] << 16;
                        break;
                    case P16:
                        for (i = 0; i < m; i++)
                            ((u16 *)plane[p])[d0 + i] = (u16)(src[(k0 + i) * 2] | src[(k0 + i) * 2 + 1] << 8);
                        break;
                    case P8:
                        __builtin_memcpy((u8 *)plane[p] + d0, src + k0, m);
                        break;
                    default:
                        for (i = 0; i < m; i++)
                            ((u8 *)plane[p])[d0 + i] = (src[(k0 + i) >> 1] >> (((k0 + i) & 1) * 4)) & 15;
                        break;
                    }
                }
            }
    }
    written++;
}

/* a transfer no loader announced (a copy of the picture, a frame buffer's lines, a grey picture) or one into a
   format the table does not keep: its blocks are the GS model's until loads fill them again */
static void tn_taint(u32 bp, u32 bw, u32 psm, u32 x0, u32 y0, u32 w, u32 h)
{
    int p = plane_of(psm);
    u32 ax, ay, in, blk;
    tn_init();
    if (p < 0)
        p = P32;                                /* (the other formats lie in blocks as 32-bit ones do: close enough
                                                   to name the blocks) */
    for (ay = y0; ay < y0 + h; ay = (ay / blk_h[p] + 1) * blk_h[p])   /* (each block it touches once) */
        for (ax = x0; ax < x0 + w; ax = (ax / blk_w[p] + 1) * blk_w[p]) {
            blk = (bp + block_of(p, bw, ax & 2047, ay & 2047, &in)) & (NBLK - 1);
            if (owner[blk] != FOREIGN || filling[blk] != FOREIGN)
                hand(blk, FOREIGN);
            pic[blk] = 1;
            bid[blk] = (bid[blk] * 0x9e3779b97f4a7c15ull) ^ (0x5bd1e995ull + written);
        }
    written++;
}

int tn_mode(void);

/* ---------------------------------------------------------------- loads on their way

   A loader that waits for its transfer (sceGsExecLoadImage, then WaitLoadImage or sceGsSyncPath) is matched by the
   transfer's place, format, position and size: it is the next such transfer the stream reaches. Its texels are
   copied (the loader frees them after). */
#define PEND 8192
#define PDATA (16u << 20)
typedef struct pend { u32 bp, bw, psm, x, y, w, h, off; u64 id; volatile u32 state; } pend;
static pend *pq;                               /* a ring: [phead, ptail) */
static volatile u32 phead, ptail;
static u8 *pdata;
static u32 pdata_at;
static volatile int plock;

static u64 hash_bytes(const u8 *s, u32 n, u64 seed)
{
    u64 h = 0xcbf29ce484222325ull ^ seed;
    u32 i = 0;
    for (; i + 8 <= n; i += 8) {
        u64 v;
        __builtin_memcpy(&v, s + i, 8);
        h = (h ^ v) * 0x100000001b3ull;
        h ^= h >> 29;
    }
    for (; i < n; i++)
        h = (h ^ s[i]) * 0x100000001b3ull;
    return h | 1;
}

/* (the table is always on: DW2_TEXNATIVE went with the GS model's memory, Step 6) */
int tn_mode(void) { return 1; }

static void announce(int base, int width, int format, int x, int y, int w, int h, const void *texels)
{
    int p = plane_of((u32)format);
    u32 len, k;
    pend *e;
    if (!tn_mode() || w <= 0 || h <= 0 || p < 0)
        return;                                 /* (a format the table does not keep: tn_xfer gives its blocks up) */
    len = ((u32)w * (u32)h * bpp[p] + 7) / 8;
    if (len > PDATA / 4)
        return;
    while (__sync_lock_test_and_set(&plock, 1))
        ;
    if (!pq) {
        pq = dw2_big_alloc(PEND * sizeof *pq);
        pdata = dw2_big_alloc(PDATA);
    }
    if (ptail - phead >= PEND) {                /* (nothing reached the oldest: dropped) */
        phead++;
        stats[2]++;
    }
    k = ptail;
    e = &pq[k & (PEND - 1)];
    e->bp = (u32)base & 0x3fff; e->bw = (u32)width & 0x3f; e->psm = (u32)format; e->x = (u32)x & 2047;
    e->y = (u32)y & 2047; e->w = (u32)w & 0xfff; e->h = (u32)h & 0xfff;
    if (pdata_at + len > PDATA)
        pdata_at = 0;
    e->off = pdata_at;
    __builtin_memcpy(pdata + pdata_at, texels, len);
    pdata_at = (pdata_at + len + 15) & ~15u;
    e->id = hash_bytes(pdata + e->off, len, (u64)e->psm << 32 | e->bw);
    e->state = 1;
    __sync_synchronize();
    ptail = k + 1;
    __sync_lock_release(&plock);
}

/* (the loaders, under the PC guard: include/dw2_texload.h) */
void dw2_texture_load(int base, int width, int format, int x, int y, int w, int h, const void *texels)
{
    announce(base, width, format, x, y, w, h, texels);
}

/* A display list's load (the opening's CTexture::WriteFrameBuffer) is put in the list long before the stream plays
   it, and a list may be built and not sent, or a texture's transfer set-up written again before the stream reads
   it: matched by order its loads went astray. So such a load names its texels in its own transfer: the source's
   number in TRXREG's bits 12-31, which the GS does not use (dw2_texture_source gives the number; the stream reads
   the texels when it reaches the transfer, as the DMA read them). */
#define SRC_N 0x10000u
static const u8 **srcs;                        /* number -> the texels (1 on) */
static u32 *src_hash;                          /* (pointer -> number, open addressing) */
static u32 src_next = 1;
static volatile int slock;
unsigned int dw2_texture_source(const void *texels)
{
    u32 h, k, r = 0;
    if (!tn_mode())
        return 0;
    while (__sync_lock_test_and_set(&slock, 1))
        ;
    if (!srcs) {
        srcs = dw2_big_alloc(SRC_N * sizeof *srcs);
        src_hash = dw2_big_alloc(SRC_N * 2 * 4);
    }
    h = ((u32)(unsigned long)texels * 0x9e3779b1u) >> 15;
    for (k = 0; k < SRC_N * 2; k++, h = (h + 1) & (SRC_N * 2 - 1)) {
        u32 n = src_hash[h];
        if (n && srcs[n] == (const u8 *)texels) {
            r = n;
            break;
        }
        if (!n) {
            if (src_next < SRC_N) {
                r = src_next++;
                srcs[r] = (const u8 *)texels;
                src_hash[h] = r;
            }
            break;
        }
    }
    __sync_lock_release(&slock);
    return r;
}

/* the GS thread: a host-to-GS transfer (dir 0, `tag` its TRXREG bits 12-31) or a copy (dir 2) starts, in the
   stream's order */
void tn_xfer(u32 dir, u32 dbp, u32 dbw, u32 dpsm, u32 dx, u32 dy, u32 w, u32 h, u32 tag)
{
    u32 k, found = 0xffffffffu;
    int p = plane_of(dpsm);
    if (!tn_mode() || !w || !h)
        return;
    tn_init();
    if (dir == 0 && tag && p >= 0 && srcs && tag < SRC_N && srcs[tag]) {
        const u8 *src = srcs[tag];
        u32 len = w * h * bpp[p] / 8;
        tn_write(dbp, dbw, p, dx, dy, w, h, src, hash_bytes(src, len, (u64)dpsm << 32 | dbw));
        stats[0]++;
        return;
    }
    if (dir == 0 && pq) {
        while (__sync_lock_test_and_set(&plock, 1))
            ;
        for (k = phead; k != ptail && k - phead < 1024; k++) {
            pend *e = &pq[k & (PEND - 1)];
            if (e->state == 1 && e->bp == dbp && e->bw == dbw && e->psm == dpsm && e->x == dx && e->y == dy &&
                e->w == w && e->h == h) {
                found = k;
                break;
            }
        }
        __sync_lock_release(&plock);
    }
    if (found != 0xffffffffu) {
        pend *e = &pq[found & (PEND - 1)];
        tn_write(dbp, dbw, p, dx, dy, w, h, pdata + e->off, e->id);
        stats[0]++;
        stats[1]++;
        while (__sync_lock_test_and_set(&plock, 1))
            ;
        e->state = 2;
        while (phead != ptail && pq[phead & (PEND - 1)].state == 2)
            phead++;
        __sync_lock_release(&plock);
    } else {
        if (dir == 0)
            stats[4]++;
        tn_taint(dbp, dbw, dpsm, dx, dy, w, h);
    }
}

/* (render_gpu.c) a picture's pixels a copy puts into texture memory (the crystals: a piece of the shown frame), as the
   copy stores them in its format: into the table as a load would write them */
void tn_store(u32 bp, u32 bw, u32 psm, u32 x0, u32 y0, u32 w, u32 h, const void *texels)
{
    int p = plane_of(psm);
    if (!tn_mode() || p < 0 || !w || !h)
        return;
    tn_write(bp, bw, p, x0, y0, w, h, (const u8 *)texels, hash_bytes((const u8 *)texels, w * h * bpp[p] / 8,
                                                                    (u64)psm << 32 | bw));
    stats[6]++;
}

/* texel `in` of block blk read in format p: 1 with *v when the table holds it (the block is p's, or never written:
   0, or being filled by p's loads and this texel written by them since: a palette's tile in a block that held
   another format), else 0 */
static int readable(int p, u32 blk, u32 in, u32 *v)
{
    if (owner[blk] == (u8)(1 + p) || (owner[blk] == FOREIGN && filling[blk] == (u8)(1 + p) &&
                                      (mask[blk * 8 + in / 64] >> (in % 64) & 1))) {
        *v = tx_get(p, blk, in);
        return 1;
    }
    *v = 0;
    return !owner[blk];
}

/* ---------------------------------------------------------------- reads (the GS thread)

   tn_texels: the raw texels (indices, or colours as stored) of a w x h texture at block tbp, width tbw, format psm,
   into out[]. A texel the table does not hold in this format (it lies in a block another format's load or
   something else wrote: the stage title keeps its font's palettes in the first rows of the font's own slot, a
   model page's rectangle reaches into its palettes) is not this texture's: it reads 0, its place is marked in sub[]
   (when given) and counted in the result. -1: a format the table does not keep. */
int tn_texels(u32 psm, u32 tbp, u32 tbw, u32 x0, u32 y0, u32 w, u32 h, u32 *out, unsigned char *sub)
{
    int p = plane_of(psm), n = 0;
    u32 x, y, in, blk;
    if (p < 0 || !owner)
        return -1;
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++, out++) {
            blk = (tbp + block_of(p, tbw, x0 + x, y0 + y, &in)) & (NBLK - 1);
            if (owner[blk] == (u8)(1 + p))
                *out = tx_get(p, blk, in);
            else if (!readable(p, blk, in, out)) {
                n++;
                if (sub)
                    sub[y * w + x] = 1;
                continue;
            }
            if (sub)
                sub[y * w + x] = 0;
        }
    return n;


}

/* Full indexed model pages. Resolve the address and ownership once per block,
   then look up the final colours directly in the caller's TEXA-adjusted palette.
   As in tn_texels, a missing index is zero (which may be an opaque colour). */
int tn_indexed(u32 psm, u32 tbp, u32 tbw, u32 w, u32 h, const u32 *palette, u32 *out)
{
    int p = plane_of(psm), missing = 0;
    u32 x, y, bw, bh;
    if ((p != P4 && p != P8) || !owner || !plane[p])
        return -1;
    bw = blk_w[p];
    bh = blk_h[p];
    if (w % bw || h % bh)
        return -1;
    for (y = 0; y < h; y += bh)
        for (x = 0; x < w; x += bw) {
            u32 in, i, j, blk = (tbp + block_of(p, tbw, x, y, &in)) & (NBLK - 1);
            u32 *dst = out + y * w + x;
            if (owner[blk] == 1 + p) {
                const u8 *src = (const u8 *)plane[p] + blk * (bw * bh);
                for (j = 0; j < bh; j++, src += bw)
                    for (i = 0; i < bw; i++)
                        dst[j * w + i] = palette[src[i]];
            } else if (owner[blk] == FOREIGN && filling[blk] == 1 + p) {
                for (j = 0; j < bh; j++)
                    for (i = 0; i < bw; i++) {
                        u32 v;
                        missing += !readable(p, blk, j * bw + i, &v);
                        dst[j * w + i] = palette[v];
                    }
            } else {
                if (owner[blk])
                    missing += bw * bh;
                for (j = 0; j < bh; j++)
                    for (i = 0; i < bw; i++)
                        dst[j * w + i] = palette[0];
            }
        }
    return missing;
}

/* tn_palette: the palette a draw of TEX0 t0 reads (CSM1: the GS's 8 x 2 or 16 x 16 layout at CBP) into clut[] as
   the GS's palette buffer holds it, with *is16 for 16-bit entries (kept raw: TEXA applies at the texel); 0 when
   the table cannot answer (CSM2, a format it does not keep, a block it does not own) */
int tn_palette(u64 t0, u32 *clut, int *is16)
{
    u32 cbp = (u32)(t0 >> 37) & 0x3fff, cpsm = (u32)(t0 >> 51) & 15, csm = (u32)(t0 >> 55) & 1, csa = (u32)(t0 >> 56) & 31;
    u32 psm = (u32)(t0 >> 20) & 63, i, n, in, blk;
    int four = psm == 0x14, p = cpsm == 0 ? P32 : cpsm == 2 ? P16 : -1;
    if (psm != 0x13 && !four)
        return 1;
    if (csm || p < 0 || !owner || (four && cpsm && csa >= 16))
        return 0;
    n = four ? 16 : 256;
    for (i = 0; i < n; i++) {
        u32 x, y, slot;
        if (four) {
            x = i & 7;
            y = i >> 3;
            slot = ((csa & 15) * 16 + i) & 255;
        } else {
            u32 j = (i & 0xe7) | ((i & 8) << 1) | ((i & 16) >> 1);
            x = j & 15;
            y = j >> 4;
            slot = i;
        }
        blk = (cbp + block_of(p, 1, x, y, &in)) & (NBLK - 1);
        if (!readable(p, blk, in, &clut[slot]))
            return 0;
    }
    *is16 = cpsm != 0;
    return 1;
}

/* what the blocks of [lo, hi) hold, as a hash (never 0): textures made from the same loads are the same */
u64 tn_content(u32 lo, u32 hi)
{
    u64 h = 0x84222325cbf29ce4ull;
    u32 b;
    if (!owner)
        return 1;
    if (hi > lo + NBLK)
        hi = lo + NBLK;
    for (b = lo; b < hi; b++)
        h = (h ^ bid[b & (NBLK - 1)] ^ (u64)owner[b & (NBLK - 1)] << 56) * 0x100000001b3ull;
    return h | 1;
}

u32 tn_written(void) { return written; }

void tn_report(char *line, unsigned int size)
{
    snprintf(line, size, "%u loads written (%u matched by place, the rest by their transfer), %u transfers without a load, %u loads dropped, "
             "%u blocks the GS model's, %u loads already in place, %u pictures copied in", stats[0], stats[1], stats[4], stats[2], stats[3], stats[5], stats[6]);
}

