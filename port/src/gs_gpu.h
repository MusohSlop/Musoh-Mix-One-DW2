/* port/src/gs_gpu.h: the GS drawing on the host's GPU renderer (a part of gs.c, PC build only).

   When the host offers a renderer (dw2_host->gpu, port/host_windows/vk.c) and the user's settings pick it, the
   primitives are not rasterised here: each becomes triangles for the host, with the GS's drawing state. The host
   draws into render targets that stand for the game's frame and depth buffers at the internal resolution the user
   chose, which this file never needs to know: everything here is in the GS's own pixels.

   GS memory stays the reference for everything else. Textures are decoded from it as the software renderer
   decodes them and handed over as pixels. A buffer the GPU has drawn to is newer than its GS memory ("dirty"); when
   something reads that memory (a copy out of the frame, a texture that lies in it, a frame dump, the software
   renderer taking over) the target is read back first, at the GS's resolution. A buffer whose GS memory was written
   (an image loaded into the frame) is newer than the target ("stale") and is sent to the host before the next
   draw. Which blocks of GS memory belong to a target's pixels is kept exactly (own): the game stores textures in
   the rows of its frame buffers' last pages that the 224-line picture does not use.

   Interlace: the game draws 640 x 224 fields, every second one half a line lower. Here a buffer used that way is a
   target of twice the rows (ymul 2) drawn without the half-line offset, so each tick gives a whole 448-line
   picture (the same picture a TV's two fields add up to when nothing moves), and nothing is deinterlaced.

   Frame rate: the game's 60 ticks a second do not change. At 30 every second picture is shown. At 120 a picture
   between two ticks is drawn as well: the tick's primitives again, each vertex halfway between where the previous
   tick had it and where this one has it (g_match pairs the runs of primitives of two ticks by what they draw and
   where), and the tick's own picture follows half a tick later. */

#define GT_N 8                             /* render targets: the game uses three (two frames, one depth) */
#define ID_IC 8                            /* the in-between picture's colour and depth targets */
#define ID_IZ 9
#define GTC_N 256
#define GB_MAX 30000                       /* vertices in a draw */
#define RAW_MAX 300000                     /* vertices kept per tick */
#define RUN_MAX 30000

typedef struct gtgt {
    int used, psm, depth, w, h;
    u32 bp, bw, age;
    int dirty;                             /* the GPU's picture is newer than GS memory */
    int stale, sx0, sy0, sx1, sy1;         /* GS memory is newer in this rectangle (x1, y1 exclusive) */
    int live;                              /* drawn to since GS memory was last written: the GPU's picture is shown */
    u32 gen;                               /* counts what changes its picture on the host (draws, uploads) */
} gtgt;

typedef struct gtex {
    u64 key, texa, chash;
    int valid, handle, w, h, psm;
    u32 tbp, tbw, lo, hi;                  /* its blocks, rounded outward (lo..hi) */
    u32 tmask, own_gen, used_tick;         /* the targets its texels lie in */
    int part, px0, py0, px1, py1;          /* texels written since it was decoded */
    int fromfb;                            /* a piece of the screen was copied into it */
    u64 content;                           /* the bytes it was decoded from, hashed (tex_content); 0: changed since */
    int tsrc;                              /* 1 + the target it is a picture of (gtex_target), with that target's */
    u32 tgen;                              /* gen when it was copied */
} gtex;

typedef struct gstate {                    /* everything two primitives must share to be one draw */
    int target, ztarget, texture;
    u32 flags, blend, depth, wmask, fogcol;
    int sc[4], aref, clamp[4], tw, th;
    int fail;                              /* the alpha test's fail action when it still writes something (1-3) */
    int skip, iip, fst;
    int thalf;                             /* a screen copy sampled in a field drawn half a line lower (gpu_vertex) */
    int wide;                              /* in a wide picture: drawn over its whole width (g_emit) */
    int hud;                               /* a piece of the HUD of the left (-1) or right (1) side (g_source) */
    s32 ofx, ofy;
    float zscale;
    u32 zmax;
    u64 texkey;
} gstate;

typedef struct graw { dw2_gpu_vertex v; u32 kick; } graw;
typedef struct grun { gstate st; int type, first, n, match, ref; u32 sig, look, key; float cx, cy, ext; } grun;
typedef struct gref { u32 addr, size, key; } gref;      /* a block of data the tick drew from (dw2_gs_source) */
#define REF_MAX 8192

static const dw2_gpu_api *gpu;
static int gpu_on;                         /* the GPU renderer draws */
static int g_ymul = 1;
static gtgt gt[GT_N];
static u32 g_age;
static u8 *g_own;                          /* per block of GS memory: the targets whose pixels it holds (bits) */
static u32 g_own_gen = 1;
static u32 *g_px;                          /* 1024 x 1024 pixels on their way to or from the host */
static gtex gtc[GTC_N];
#define G_FREE_N 16384
static int *g_free, g_nfree;                    /* texture handles to give back when the tick's pictures are done */
static u32 g_tick = 1;
static gstate g_st, gb_st;
static dw2_gpu_vertex *gb_v;
static int gb_n;
static int g_dirty = 1, g_newprim = 1, g_nv;
static graw gq[3];
static grun *g_runs[2], *g_run;
static graw *g_raws[2], *g_lerp;
static int g_nrun[2], g_nraw[2], g_side, g_over[2], g_gpu_frame[2];
static gref *g_refs[2];
static int g_nref[2], g_ref = -1;
/* the pictures still to show for the tick that ended: its in-between ones after the first, then its own */
#define PEND_MAX 8
static struct { int id, x, y, w, h; long long due; } g_pend[PEND_MAX];
static int g_npend, g_pend_at;
extern volatile int dw2_opening_runs;      /* the attract opening runs (dw2_pc_opening, below) */
static int g_wide;                         /* wide pictures: columns the host's targets have on each side (DW2_OPT_WIDE) */
static int g_hud;                          /* the side the block being drawn from belongs to: -1 left, 1 right */
static int g_bg = 1;                       /* (wide) the tick has drawn nothing but its background so far (g_emit) */
static int g_bg_drawn;                     /* ... and pieces of one (the black beside it is drawn) */
static int g_bars_black;                   /* ... and nothing has been drawn into that black since */
static int disp_rows(void);
static unsigned int g_stats[8];            /* draws, readbacks, uploads, decodes, partial decodes, in-between pictures,
                                              pairings dropped, textures found by their content */

static void g_flush(void)
{
    dw2_gpu_draw d;
    if (!gb_n)
        return;
    __builtin_memset(&d, 0, sizeof d);
    d.target = gb_st.target; d.ztarget = gb_st.ztarget; d.texture = gb_st.texture;
    d.flags = gb_st.flags | (gb_st.wide ? DW2_GPU_WIDE : 0); d.blend = gb_st.blend; d.depth = gb_st.depth; d.wmask = gb_st.wmask;
    __builtin_memcpy(d.sc, gb_st.sc, sizeof d.sc);
    d.aref = gb_st.aref; d.fogcol = gb_st.fogcol;
    __builtin_memcpy(d.clamp, gb_st.clamp, sizeof d.clamp);
    d.tw = gb_st.tw; d.th = gb_st.th;
    d.v = gb_v; d.nv = gb_n;
    gpu->draw(&d);
    g_stats[0]++;
    if (gb_st.fail) {                      /* the pixels that fail the alpha test, with the fail action's masks */
        d.flags |= DW2_GPU_FAILED;
        if (gb_st.fail == 1) d.depth &= ~8u;
        else if (gb_st.fail == 2) d.wmask = 0;
        else { d.wmask &= 7; d.depth &= ~8u; }
        gpu->draw(&d);
    }
    gb_n = 0;
}

/* ---------------------------------------------------------------- which blocks belong to which target */

static void fmt_cell(int psm, int *cw, int *ch)
{
    switch (psm) {
    case PSMT8: *cw = 16; *ch = 16; break;
    case PSMT4: *cw = 32; *ch = 16; break;
    case PSMCT16: case PSMCT16S: case PSMZ16: case PSMZ16S: *cw = 16; *ch = 8; break;
    default: *cw = 8; *ch = 8; break;
    }
}

static u32 blk_at(int psm, u32 bp, u32 bw, u32 x, u32 y)
{
    switch (psm) {
    case PSMT8: return addr8(bp, bw, x, y) >> 8;
    case PSMT4: return addr4(bp, bw, x, y) >> 9;
    case PSMCT16: case PSMCT16S: case PSMZ16: case PSMZ16S: return addr16(bp, bw, x, y, block16_for(psm)) >> 7;
    default: return addr32(bp, bw, x, y, psm == PSMZ32 || psm == PSMZ24) >> 6;
    }
}

static void own_rebuild(void)
{
    int i, x, y, cw, ch;
    __builtin_memset(g_own, 0, 16384);
    for (i = 0; i < GT_N; i++) {
        if (!gt[i].used)
            continue;
        fmt_cell(gt[i].psm, &cw, &ch);
        for (y = 0; y < gt[i].h; y += ch)
            for (x = 0; x < gt[i].w; x += cw)
                g_own[blk_at(gt[i].psm, gt[i].bp, gt[i].bw, (u32)x, (u32)y) & 16383] |= (u8)(1 << i);
    }
    g_own_gen++;
}

/* the targets that have pixels in the blocks of this rectangle of a buffer */
static u32 own_mask(int psm, u32 bp, u32 bw, int x, int y, int w, int h)
{
    int cw, ch, cx, cy;
    u32 m = 0;
    fmt_cell(psm, &cw, &ch);
    for (cy = y / ch * ch; cy < y + h; cy += ch)
        for (cx = x / cw * cw; cx < x + w; cx += cw)
            m |= g_own[blk_at(psm, bp, bw, (u32)cx & 2047, (u32)cy & 2047) & 16383];
    return m;
}

static u32 dirty_mask(void)
{
    u32 m = 0;
    int i;
    for (i = 0; i < GT_N; i++)
        if (gt[i].used && !gt[i].depth && gt[i].dirty)
            m |= 1u << i;
    return m;
}

/* ---------------------------------------------------------------- targets and GS memory */

static int is16(int psm) { return psm == PSMCT16 || psm == PSMCT16S; }

/* the GPU's picture of a target's rectangle into GS memory */
static void gt_download(int i, int x, int y, int w, int h)
{
    gtgt *t = &gt[i];
    int j, k;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > t->w) w = t->w - x;
    if (y + h > t->h) h = t->h - y;
    if (w <= 0 || h <= 0 || t->depth)
        return;
    g_flush();
    gpu->read(i, x, y, w, h, g_px);
    g_stats[1]++;
    prov_init();
    prov_writer = 2;                        /* (DW2_TEXPROV: a target's picture read back) */
    for (j = 0; j < h; j++)
        for (k = 0; k < w; k++) {
            u32 p = g_px[j * w + k], v;
            if (is16(t->psm))
                v = ((p >> 3) & 31) | (((p >> 11) & 31) << 5) | (((p >> 19) & 31) << 10) | ((p >> 24) >= 128 ? 0x8000u : 0);
            else
                v = (p & 0xffffff) | ((((p >> 24) * 128 + 127) / 255) << 24);
            vram_write(t->psm, t->bp, t->bw, (u32)(x + k), (u32)(y + j), v);
        }
    {   /* (Step 5: those blocks hold a picture now, not a loader's texels: port/src/texstore.c) */
        void tn_picture(u32 bp, u32 bw, u32 psm, u32 x0, u32 y0, u32 w, u32 h);
        tn_picture(t->bp, t->bw, (u32)t->psm, (u32)x, (u32)y, (u32)w, (u32)h);
    }
    if (x == 0 && y == 0 && w == t->w && h == t->h)
        t->dirty = 0;
    for (j = 0; j < GTC_N; j++)             /* textures decoded from this memory are old now */
        if (gtc[j].valid && (gtc[j].tmask & (1u << i)))
            gtc[j].valid = 0;
    tc_gen++;
}

/* GS memory (the stale rectangle) into the target */
static void gt_upload(int i)
{
    gtgt *t = &gt[i];
    int x = t->sx0, y = t->sy0, w = t->sx1 - t->sx0, h = t->sy1 - t->sy0, j, k;
    t->stale = 0;
    if (w <= 0 || h <= 0 || t->depth)
        return;
    g_flush();
    for (j = 0; j < h; j++)
        for (k = 0; k < w; k++) {
            u32 v = vram_read(t->psm, t->bp, t->bw, (u32)(x + k), (u32)(y + j)), a;
            if (is16(t->psm)) {
                a = (v & 0x8000) ? 255 : 0;
                v = c16to32(v, 0, 0, 0);
            } else if (t->psm == PSMCT24) {
                a = 255;
            } else {
                a = v >> 24;
                a = a >= 128 ? 255 : a * 255 / 128;
            }
            g_px[j * w + k] = (v & 0xffffff) | a << 24;
        }
    gpu->write(i, x, y, w, h, g_px);
    if (x <= 0 && x + w >= t->w)
        g_bars_black = 1;                   /* (a picture loaded for the whole screen: the host blackens beside it) */
    t->gen++;
    g_stats[2]++;
}

static void gt_stale(int i, int x0, int y0, int x1, int y1)
{
    gtgt *t = &gt[i];
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > t->w) x1 = t->w;
    if (y1 > t->h) y1 = t->h;
    if (x1 <= x0 || y1 <= y0)
        return;
    if (!t->stale) {
        t->sx0 = x0; t->sy0 = y0; t->sx1 = x1; t->sy1 = y1;
    } else {
        if (x0 < t->sx0) t->sx0 = x0;
        if (y0 < t->sy0) t->sy0 = y0;
        if (x1 > t->sx1) t->sx1 = x1;
        if (y1 > t->sy1) t->sy1 = y1;
    }
    t->stale = 1;
}

static int gt_get(u32 bp, u32 bw, int psm, int depth, int need_h)
{
    int i, slot = -1;
    gtgt *t;
    if (need_h < 8) need_h = 8;
    if (need_h > 1024) need_h = 1024;
    need_h = (need_h + 7) & ~7;
    if (bw > 16) bw = 16;
    for (i = 0; i < GT_N; i++)
        if (gt[i].used && gt[i].bp == bp && gt[i].bw == bw && gt[i].depth == depth && gt[i].psm == psm) {
            t = &gt[i];
            t->age = ++g_age;
            if (need_h > t->h) {
                g_flush();
                t->h = need_h;
                t->gen++;
                gpu->target(i, t->w, t->h, g_ymul, depth);
                own_rebuild();
            }
            return i;
        }
    g_flush();
    {   /* A buffer in another format over the same memory is another use of it: the targets it crosses go back
           to GS memory first and are given up. (The attract opening's 32-bit buffers lie over the game's 16-bit
           ones, and the other way round when it ends: both stayed as targets, and the display showed whichever
           was found first, the opening's last white picture over the demo.) */
        int cw, ch, x, y, w = (int)(bw ? bw : 1) * 64;
        u32 owners = 0;
        fmt_cell(psm, &cw, &ch);
        for (y = 0; y < need_h; y += ch)
            for (x = 0; x < w; x += cw)
                owners |= g_own[blk_at(psm, bp, bw, (u32)x, (u32)y) & 16383];
        for (i = 0; i < GT_N; i++)
            if ((owners >> i & 1) && gt[i].used) {
                if (!gt[i].depth && gt[i].dirty)
                    gt_download(i, 0, 0, gt[i].w, gt[i].h);
                gt[i].used = 0;
            }
        if (owners)
            own_rebuild();
    }
    for (i = 0; i < GT_N; i++)
        if (!gt[i].used) {
            slot = i;
            break;
        }
    if (slot < 0) {                         /* none free: the one unused for longest goes back to GS memory */
        slot = 0;
        for (i = 1; i < GT_N; i++)
            if (gt[i].age < gt[slot].age)
                slot = i;
        if (gt[slot].dirty)
            gt_download(slot, 0, 0, gt[slot].w, gt[slot].h);
    }
    t = &gt[slot];
    __builtin_memset(t, 0, sizeof *t);
    t->used = 1; t->bp = bp; t->bw = bw; t->psm = psm; t->depth = depth;
    t->w = (int)(bw ? bw : 1) * 64;
    t->h = need_h;
    t->age = ++g_age;
    {
        static u32 gens;
        t->gen = gens += 0x100000u;         /* (never a number a texture of the slot's last target remembers) */
    }
    gpu->target(slot, t->w, t->h, g_ymul, depth);
    own_rebuild();
    if (!depth)
        gt_stale(slot, 0, 0, t->w, t->h);   /* what GS memory holds there is the picture so far */
    {
        char tl[100];
        snprintf(tl, sizeof tl, "%d: %s at block %x, %d x %d, format %x", slot, depth ? "depth" : "colour", bp, t->w, t->h, psm);
        dw2_log("gs gpu: target ", tl);
    }
    return slot;
}

/* ---------------------------------------------------------------- textures */

static void g_free_later(int handle)
{
    if (handle < 0)
        return;
    if (!g_free)
        g_free = dw2_big_alloc(G_FREE_N * sizeof *g_free);   /* (outside the game's heap) */
    if (g_nfree < G_FREE_N)
        g_free[g_nfree++] = handle;
    else {                                  /* (a handle not given back is the host's for good) */
        static int told;
        if (!told++)
            dw2_log("gs gpu: ", "more textures given up in one tick than can be given back; some are lost");
    }
}

/* Textures by content. The attract opening has more textures than fit in GS memory at once and streams them
   through two places in it: every frame it loads forty-odd textures over each other and draws with each in turn,
   the same forty every frame. By TEX0 alone each of them was a texture written anew, decoded again and sent to the
   host again, 20 ms a frame. So a decoded texture is also known by the bytes it was decoded from: when an entry's
   texels are replaced, its host texture is put aside here under the hash of the old bytes, and when the bytes in
   GS memory are ones seen before, the texture made from them then is taken back, nothing decoded or sent. */
#define GCC_N 512
typedef struct gcont { u64 key, texa, chash, content; int handle, w, h; u32 tick; } gcont;
static gcont gcc[GCC_N];

/* the bytes of blocks [lo, hi) of GS memory as a hash (never 0) */
static u64 tex_content(u32 lo, u32 hi)
{
    const u32 *q, *e;
    u32 a = 0x9e3779b1u, b = 0x85ebca6bu, c = 0xc2b2ae35u, d = 0x27d4eb2fu;
    if (hi > 16384u)
        hi = 16384u;
    if (lo >= hi)
        return 1;
    q = (const u32 *)((const u8 *)vram + lo * 256u);       /* (a block is 256 bytes; vram is in words) */
    e = (const u32 *)((const u8 *)vram + hi * 256u);
    for (; q < e; q += 4) {
        a = (a ^ q[0]) * 0x9e3779b1u; a = (a << 13) | (a >> 19);
        b = (b ^ q[1]) * 0x85ebca6bu; b = (b << 15) | (b >> 17);
        c = (c ^ q[2]) * 0xc2b2ae35u; c = (c << 11) | (c >> 21);
        d = (d ^ q[3]) * 0x27d4eb2fu; d = (d << 17) | (d >> 15);
    }
    a ^= c * 0x165667b1u;
    b ^= d * 0x9e3779b1u;
    a ^= a >> 15; a *= 0x2c1b3c6du; a ^= a >> 12;
    b ^= b >> 16; b *= 0x297a2d39u; b ^= b >> 15;
    return ((u64)a << 32 | b) | 1;
}

static u32 gcc_slot(u64 key, u64 content)
{
    return (u32)((key ^ (key >> 31) ^ content ^ (content >> 33)) * 0x9e3779b1u) >> 16;
}

/* an entry gives up its host texture: kept under the bytes it was made from (when it still shows exactly those) */
static void gcc_stash(gtex *e)
{
    u32 set;
    int i;
    gcont *k = 0;
    if (e->handle < 0 || !e->content)
        return;
    set = gcc_slot(e->key, e->content);
    for (i = 0; i < 8; i++) {
        gcont *t = &gcc[(set + (u32)i) & (GCC_N - 1)];
        if (t->handle < 0) {
            k = t;
            break;
        }
        if (!k || t->tick < k->tick)
            k = t;
    }
    if (k->handle >= 0)
        g_free_later(k->handle);
    k->key = e->key; k->texa = e->texa; k->chash = e->chash; k->content = e->content;
    k->handle = e->handle; k->w = e->w; k->h = e->h; k->tick = g_tick;
    e->handle = -1;
    e->content = 0;
}

/* the host texture made from these bytes before, or -1 */
static int gcc_take(u64 key, u64 texa, u64 chash, int w, int h, u64 content)
{
    u32 set = gcc_slot(key, content);
    int i;
    for (i = 0; i < 8; i++) {
        gcont *t = &gcc[(set + (u32)i) & (GCC_N - 1)];
        if (t->handle >= 0 && t->content == content && t->key == key && t->texa == texa && t->chash == chash && t->w == w &&
            t->h == h) {
            int handle = t->handle;
            t->handle = -1;
            return handle;
        }
    }
    return -1;
}

/* A buffer the game draws to, used as a texture: the opening saves its picture into a third buffer and draws that
   back over the next one (CEffect2D: the defocus, the after-images, the fades), two or three times a frame. Read
   back from the host, decoded and sent again that was a third of a frame's time, and the picture came back at
   the PS2's resolution. The host copies it instead, target to texture, at the internal resolution
   (texture_copy, as for the title's crystals); again only when the target was drawn to since. */
static int gtex_target(u32 tbp, u32 tbw, int psm)
{
    int i;
    if (dw2_host->version < 5 || !gpu->texture_copy || (psm != PSMCT32 && psm != PSMCT24))
        return -1;
    for (i = 0; i < GT_N; i++)
        if (gt[i].used && !gt[i].depth && gt[i].bp == tbp && gt[i].bw == tbw && gt[i].psm == PSMCT32 && (gt[i].dirty || gt[i].live))
            return i;
    return -1;
}

/* the decoded texture of TEX0 on the host (0: too large; drawn untextured) */
/* DW2_TEXSURVEY=1 (native plan, Step 5): does each texture the game draws with start where one of its uploads
   went, in the upload's format and width? Counted once a texture, to the log every 600 blanks */
static struct { u32 dbp, dbw, dpsm, dx, dy, w, h; } up_tab[4096];
static u32 up_n, sv_on = 2, sv_count[6];
static u64 sv_seen[8192];
static void tex_survey_upload(u32 dbp, u32 dbw, u32 dpsm, u32 dx, u32 dy, u32 w, u32 h)
{
    u32 k = up_n++ & 4095;
    if (sv_on && dbp >= 0x1000 && dbp < 0x1500) {
        static int told;
        if (told++ < 16) {
            char line[120];
            snprintf(line, sizeof line, "upload: base %x width %u format %x at %u,%u size %ux%u", dbp, dbw, dpsm, dx, dy, w, h);
            dw2_log("texture survey: ", line);
        }
    }
    up_tab[k].dbp = dbp; up_tab[k].dbw = dbw; up_tab[k].dpsm = dpsm;
    up_tab[k].dx = dx; up_tab[k].dy = dy; up_tab[k].w = w; up_tab[k].h = h;
}
static void tex_survey(u64 t0, int target)
{
    u32 tbp = bits(t0, 0, 14), tbw = bits(t0, 14, 6), psm = bits(t0, 20, 6), cbp = bits(t0, 37, 14), i, n, kind = 2, ck = 0;
    u64 key = t0 & 0x1fffffffffffffull, hh = (key * 0x9e3779b97f4a7c15ull) >> 51;
    if (sv_on == 2)
        sv_on = getenv("DW2_TEXSURVEY") != 0;
    if (!sv_on)
        return;
    for (i = 0; i < 64; i++, hh = (hh + 1) & 8191) {
        if (sv_seen[hh] == key + 1)
            return;
        if (!sv_seen[hh])
            break;
    }
    sv_seen[hh] = key + 1;
    if (target) {
        sv_count[3]++;
        return;
    }
    n = up_n < 4096 ? up_n : 4096;
    for (i = 0; i < n; i++) {
        if (up_tab[i].dbp == tbp && up_tab[i].dpsm == psm && up_tab[i].dbw == tbw) { kind = 0; break; }
        if (up_tab[i].dbp == tbp) kind = 1;
    }
    if (kind == 2) {                          /* (inside one: base, format and width of the nearest below) */
        u32 best = 0xffffffffu, bi = 0;
        for (i = 0; i < n; i++)
            if (up_tab[i].dbp < tbp && tbp - up_tab[i].dbp < best) { best = tbp - up_tab[i].dbp; bi = i; }
        if (best != 0xffffffffu && sv_count[2] < 12) {
            char line[160];
            snprintf(line, sizeof line, "  nearest upload below: base %x width %u format %x at %u,%u size %ux%u", up_tab[bi].dbp, up_tab[bi].dbw, up_tab[bi].dpsm, up_tab[bi].dx, up_tab[bi].dy, up_tab[bi].w, up_tab[bi].h);
            dw2_log("texture survey: ", line);
        }
    }
    if (psm == 0x13 || psm == 0x14) {
        ck = 2;
        for (i = 0; i < n; i++)
            if (up_tab[i].dbp == cbp) { ck = up_tab[i].dx || up_tab[i].dy ? 1 : 0; break; }
        sv_count[4 + (ck != 0)]++;
    }
    sv_count[kind]++;
    if ((kind || ck == 2) && sv_count[kind] < 12) {
        char line[160];
        snprintf(line, sizeof line, "%s: tex0 %016llx (base %x width %u format %x, palette %x%s)",
                 kind == 0 ? "as uploaded" : kind == 1 ? "base uploaded otherwise" : "no upload at its base", t0, tbp, tbw, psm, cbp,
                 ck == 2 ? ", no upload at the palette" : "");
        dw2_log("texture survey: ", line);
    }
    if ((sv_count[0] + sv_count[1] + sv_count[2] + sv_count[3]) % 25 == 0) {
        char line[160];
        snprintf(line, sizeof line, "textures: %u as uploaded, %u base uploaded otherwise, %u without, %u screen copies; palettes %u found, %u not at an upload's base",
                 sv_count[0], sv_count[1], sv_count[2], sv_count[3], sv_count[4], sv_count[5]);
        dw2_log("texture survey: ", line);
    }
}

/* ---- Step 5: textures from the loaders' table (port/src/texstore.c, docs/pc_port/native/textures.md), not from GS
   memory. A texture's texels and its palette come from what the game's loaders handed over for the blocks its
   TEX0 names; the GS model's memory is read only for a texture the table cannot answer: one that lies in a
   render target's pixels (a target's picture: the crystals' copies, CEffect2D, the grey-out) or in blocks
   something else than a loader wrote (tn_why). DW2_TEXNATIVE=0 takes every texture from the GS model as before;
   =check decodes every texture both ways and logs the texels and palette entries that differ. */
int tn_mode(void);
void tn_xfer(u32 dir, u32 dbp, u32 dbw, u32 dpsm, u32 dx, u32 dy, u32 w, u32 h, u32 tag);
int tn_texels(u32 psm, u32 tbp, u32 tbw, u32 x0, u32 y0, u32 w, u32 h, u32 *out, unsigned char *sub);
int tn_palette(u64 t0, u32 *clut, int *is16);
u64 tn_content(u32 lo, u32 hi);
void tn_report(char *line, unsigned int size);
const unsigned int *r_pixels_get(unsigned long long t0, int *w, int *h);   /* render.c */
static u32 tn_clut[512];                   /* the palette of the texture being decoded (as gs.clut holds one) */
static int tn_16, tn_pal;                  /* its entries are 16-bit; it came from the table */
static u32 tn_stats[8];                    /* decodes from the table; from the GS model: a target's picture; from the
                                              table with texels under another format's load; from the GS model: a
                                              palette or format the table does not hold; texels checked, differing;
                                              palettes checked, differing */

/* why the texture of t0 is not the table's, once per TEX0 (DW2_TEXNATIVE: the log; the list in textures.md) */
static void tn_why(u64 t0, const char *why)
{
    static u64 seen[64];
    static int nseen;
    int i;
    u64 k = t0 & 0x1fffffffffffffull;
    for (i = 0; i < nseen; i++)
        if (seen[i] == k)
            return;
    if (nseen < 64) {
        char line[160];
        seen[nseen++] = k;
        snprintf(line, sizeof line, "%s: tex0 %016llx (base %x width %u format %x, palette %x)", why, t0,
                 bits(t0, 0, 14), bits(t0, 14, 6), bits(t0, 20, 6), bits(t0, 37, 14));
        dw2_log("textures: ", line);
    }
}

/* raw texel to colour, as tex_fetch_raw does it, with the table's palette */
static u32 tn_colour(u64 t0, u32 psm, u32 v)
{
    switch (psm) {
    case PSMCT32: return v;
    case PSMCT24: return v | ((bits(gs.texa, 15, 1) && !(v & 0xffffff)) ? 0 : bits(gs.texa, 0, 8) << 24);
    case PSMCT16: case PSMCT16S: return c16to32(v, bits(gs.texa, 15, 1), bits(gs.texa, 0, 8), bits(gs.texa, 32, 8));
    case PSMT8: case PSMT8H: v = tn_clut[v & 255]; break;
    default: v = tn_clut[(bits(t0, 56, 5) & 15) * 16 + (v & 15)]; break;
    }
    return tn_16 ? c16to32(v, bits(gs.texa, 15, 1), bits(gs.texa, 0, 8), bits(gs.texa, 32, 8)) : v;
}

/* the palette of t0 from the table, as a hash for the texture cache (clut_hash's meaning); 0: not paletted; with
   tn_pal 0 when the table cannot answer (then clut_hash, the GS model's) */
static u64 tn_clut_hash(u64 t0)
{
    /* (a palette is looked up for every drawing state with a paletted texture, many thousand times a tick: kept
       until the table changes, by CBP, CPSM, CSM, CSA and the texture's format) */
    static struct tpc { u64 key, h; u32 gen; int pal, is16; u32 e[256]; } *tpc;
    u32 tn_written(void);
    u32 psm = bits(t0, 20, 6), i, n, at, gen = tn_written();
    u64 h = 0xcbf29ce484222325ull, key = ((t0 >> 37) & 0xffffff) | (u64)(psm == PSMT8) << 24 | 1ull << 40;
    struct tpc *c;
    tn_pal = 0;
    if (psm != PSMT8 && psm != PSMT4)
        return psm == PSMT8H || psm == PSMT4HL || psm == PSMT4HH ? clut_hash(t0) : 0;
    n = psm == PSMT8 ? 256 : 16;
    at = psm == PSMT8 ? 0 : (bits(t0, 56, 5) & 15) * 16;
    if (!tpc)
        tpc = dw2_big_alloc(256 * sizeof *tpc);
    c = &tpc[(u32)((key * 0x9e3779b97f4a7c15ull) >> 56)];
    if (c->key == key && c->gen == gen) {
        tn_pal = c->pal;
        if (tn_pal <= 0)
            return clut_hash(t0);
        __builtin_memcpy(tn_clut + at, c->e, n * 4);
        tn_16 = c->is16;
        h = c->h;
    } else {
        c->key = key;
        c->gen = gen;
        c->pal = tn_pal = tn_palette(t0, tn_clut, &tn_16);
        if (tn_pal <= 0)
            return clut_hash(t0);
        for (i = 0; i < n; i++)
            h = (h ^ tn_clut[at + i]) * 0x100000001b3ull;
        h = (h ^ (u64)tn_16 ^ (psm == PSMT8 ? 0 : 0x44)) * 0x100000001b3ull;
        __builtin_memcpy(c->e, tn_clut + at, n * 4);
        c->is16 = tn_16;
        c->h = h;
    }
    tn_pal = 1;
    if (tn_mode() == 2) {                      /* the GS model's palette buffer, as the draw will read it */
        int bad = tn_16 != gs.clut16;
        for (i = 0; i < n; i++)
            bad |= tn_clut[at + i] != gs.clut[at + i];
        tn_stats[6]++;
        if (bad) {
            tn_stats[7]++;
            tn_why(t0, "check: the palette differs from the GS model's");
        }
    }
    return h | 1;
}

/* the texels (x0, y0, w, h) of t0 as colours into out[]: from the table when `native` (its palette in tn_clut),
   else from GS memory */
static void tn_fetch(u64 t0, int native, int x0, int y0, int w, int h, u32 *out)
{
    u32 psm = bits(t0, 20, 6), n = (u32)(w * h), i;
    int x, y;
    const unsigned int *pp;
    int pw, ph;
    if ((pp = r_pixels_get(t0, &pw, &ph)) != 0) {  /* a texture made from pixels (r_texture_create) */
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++)
                out[y * w + x] = x0 + x < pw && y0 + y < ph ? pp[(y0 + y) * pw + x0 + x] : 0;
        tn_stats[0]++;
        return;
    }
    if (native) {
        static unsigned char *sub;
        int ns;
        if (!sub)
            sub = dw2_big_alloc(1024 * 1024);
        ns = tn_texels(psm, bits(t0, 0, 14), bits(t0, 14, 6), (u32)x0, (u32)y0, (u32)w, (u32)h, out, sub);
        if (ns >= 0) {
            for (i = 0; i < n; i++)
                out[i] = tn_colour(t0, psm, out[i]);
            if (ns) {
                tn_stats[2]++;
                tn_why(t0, "from the table, texels under another format's load read as 0 (not the texture's)");
            }
            if (tn_mode() == 2) {
                u32 bad = 0, first = 0;
                for (y = 0; y < h; y++)
                    for (x = 0; x < w; x++) {
                        u32 want = tex_fetch_raw(t0, x0 + x, y0 + y);
                        if (!sub[y * w + x] && want != out[y * w + x] && !bad++)
                            first = (u32)(y * w + x);
                    }
                tn_stats[4] += n - (u32)ns;
                tn_stats[5] += bad;
                if (bad) {
                    static int told;
                    if (told++ < 40) {
                        char line[200];
                        snprintf(line, sizeof line, "check: tex0 %016llx: %u of %u texels differ, first (%d, %d): the model %08x, the table %08x",
                                 t0, bad, n, x0 + (int)(first % (u32)w), y0 + (int)(first / (u32)w), tex_fetch_raw(t0, x0 + (int)(first % (u32)w), y0 + (int)(first / (u32)w)), out[first]);
                        dw2_log("textures: ", line);
                    }
                }
            }
            tn_stats[0]++;
            return;
        }
        if (ns == -2) {
            tn_stats[1]++;
            tn_why(t0, "from the GS model: a picture was copied into its blocks (a target's picture)");
        } else {
            tn_stats[3]++;
            tn_why(t0, "from the GS model: a format the table does not keep");
        }
    }
    prov_acc = 0;
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++)
            out[y * w + x] = tex_fetch_raw(t0, x0 + x, y0 + y);
    if (vprov)
        prov_note(0, bits(t0, 0, 14), prov_acc);    /* (DW2_TEXPROV) */
}

static gtex *gtex_get(ctx *c)
{
    u64 t0 = c->tex0, key, ch, content;
    int found, ti, nat, pw_, ph_;
    u32 tbp = bits(t0, 0, 14), tbw = bits(t0, 14, 6), set, m;
    int psm = (int)bits(t0, 20, 6), w = 1 << bits(t0, 26, 4), h = 1 << bits(t0, 30, 4), i, x, y;
    gtex *e = 0, *victim = 0;
    if (w > 1024 || h > 1024)
        return 0;
    key = t0 & ~(7ull << 61);
    nat = tn_mode() != 0;
    ch = nat ? tn_clut_hash(t0) : clut_hash(t0);
    if (nat && (psm == PSMT8 || psm == PSMT4 || psm == PSMT8H || psm == PSMT4HL || psm == PSMT4HH) && tn_pal <= 0) {
        nat = 0;                            /* (its palette is the GS model's: so are its texels) */
        if (tn_pal == -2) {
            tn_stats[1]++;
            tn_why(t0, "from the GS model: its palette lies where a picture was copied (a target's picture)");
        } else {
            tn_stats[3]++;
            tn_why(t0, "from the GS model: a palette the table does not hold");
        }
    }
    if (ch)
        key &= ~(0x7fffffull << 37);
    set = (u32)((key ^ (key >> 29) ^ ch ^ (ch >> 31)) * 0x9e3779b1u) >> 24;
    for (i = 0; i < 4; i++) {
        gtex *k = &gtc[(set + (u32)i) & (GTC_N - 1)];
        if (k->handle >= 0 && k->key == key && k->texa == gs.texa && k->chash == ch && k->w == w) {
            e = k;
            break;
        }
    }
    ti = gtex_target(tbp, tbw, psm);
    tex_survey(t0, ti >= 0);
    if (ti >= 0) {
        gtgt *t = &gt[ti];
        int cw = w < t->w ? w : t->w, chh = h < t->h ? h : t->h;
        if (!e) {
            static u32 turn2;
            for (i = 0; i < 4 && !victim; i++)
                if (gtc[(set + (u32)i) & (GTC_N - 1)].handle < 0)
                    victim = &gtc[(set + (u32)i) & (GTC_N - 1)];
            if (!victim)
                victim = &gtc[(set + (turn2++ & 3)) & (GTC_N - 1)];
            e = victim;
            gcc_stash(e);
            if (e->handle >= 0) {
                g_free_later(e->handle);
                e->handle = -1;
            }
            e->tsrc = 0;
        }
        if (t->stale)
            gt_upload(ti);
        if (e->handle < 0 || e->tsrc != ti + 1 || e->w != w || e->h != h) {
            if (e->handle >= 0)
                g_free_later(e->handle);
            __builtin_memset(g_px, 0, (unsigned int)(w * h) * 4u);
            g_flush();
            e->handle = gpu->texture(-1, w, h, g_px);
            e->tsrc = ti + 1;
            e->tgen = t->gen - 1;
        }
        if (e->tgen != t->gen) {
            g_flush();
            if (e->used_tick == g_tick)
                g_over[g_side] = 1;         /* (drawn with already this tick, with the picture as it was then) */
            gpu->texture_copy(e->handle, 0, 0, cw, chh, ti, 0, 0,
                              (u32)(psm == PSMCT32 ? 0 : 1) | bits(gs.texa, 0, 8) << 8 | bits(gs.texa, 32, 8) << 16 |
                              bits(gs.texa, 15, 1) << 24);
            e->tgen = t->gen;
            g_stats[4]++;
        }
        e->key = key; e->texa = gs.texa; e->chash = ch;
        e->valid = 1; e->part = 0; e->fromfb = 1; e->content = 0;
        e->w = w; e->h = h; e->psm = psm; e->tbp = tbp; e->tbw = tbw;
        e->lo = tbp; e->hi = tbp + area_blocks(tbw, psm, (u32)h);
        e->tmask = 0; e->own_gen = g_own_gen - 1;
        return e;
    }
    if (e && e->tsrc) {                     /* it was a target's picture and the target is gone or not drawn to */
        e->tsrc = 0;
        e->valid = 0;
    }
    if (e && e->valid) {
        if (e->own_gen != g_own_gen) {
            e->tmask = own_mask(psm, tbp, tbw, 0, 0, w, h);
            e->own_gen = g_own_gen;
        }
        m = e->tmask & dirty_mask();
        if (!m) {
            if (e->part) {                  /* only the texels written since: the title's crystals copy a piece
                                               of the screen into a 256-line texture before each face */
                int pw, ph;
                if (e->px0 < 0) e->px0 = 0;
                if (e->py0 < 0) e->py0 = 0;
                if (e->px1 > w) e->px1 = w;
                if (e->py1 > h) e->py1 = h;
                pw = e->px1 - e->px0; ph = e->py1 - e->py0;
                if (pw == w && ph == h && !e->fromfb && !e->tmask)
                    goto renew;             /* all of it was written (a texture streamed in): by its content, below */
                e->part = 0;
                if (pw > 0 && ph > 0) {
                    tn_fetch(t0, nat, e->px0, e->py0, pw, ph, g_px);
                    g_flush();
                    if (e->used_tick == g_tick)
                        g_over[g_side] = 1;     /* drawn with already this tick, with other pixels: the tick's
                                                   primitives cannot be drawn again for an in-between picture */
                    gpu->texture_part(e->handle, e->px0, e->py0, pw, ph, g_px);
                    g_stats[4]++;
                    e->content = 0;
                }
            }
            return e;
        }
        for (i = 0; i < GT_N; i++)          /* it lies in a buffer the GPU drew to: that picture first */
            if (m & (1u << i))
                gt_download(i, 0, 0, gt[i].w, gt[i].h);
    }
renew:
    m = own_mask(psm, tbp, tbw, 0, 0, w, h);
    for (i = 0; i < GT_N; i++)
        if ((m & dirty_mask()) & (1u << i))
            gt_download(i, 0, 0, gt[i].w, gt[i].h);
    /* (a texture lying in a buffer the game draws to is not known by content: its bytes are not the whole story) */
    content = m ? 0 : r_pixels_get(t0, &pw_, &ph_) ? (t0 * 0x9e3779b97f4a7c15ull) | 1 : nat ? tn_content(tbp, tbp + area_blocks(tbw, psm, (u32)h)) ^ 2 : tex_content(tbp, tbp + area_blocks(tbw, psm, (u32)h));
    if (e && content && e->handle >= 0 && e->content == content && e->w == w && e->h == h) {
        e->valid = 1; e->part = 0;          /* the same bytes written again */
        e->tmask = m; e->own_gen = g_own_gen;
        g_stats[7]++;
        return e;
    }
    if (!e) {
        static u32 turn;
        for (i = 0; i < 4 && !victim; i++)
            if (gtc[(set + (u32)i) & (GTC_N - 1)].handle < 0)
                victim = &gtc[(set + (u32)i) & (GTC_N - 1)];
        if (!victim)
            victim = &gtc[(set + (turn++ & 3)) & (GTC_N - 1)];
        e = victim;
        gcc_stash(e);
        if (e->handle >= 0 && (e->w != w || e->h != h || e->used_tick == g_tick)) {
            g_free_later(e->handle);
            e->handle = -1;
        }
    } else {
        gcc_stash(e);
        if (e->handle >= 0 && e->used_tick == g_tick) {    /* earlier draws of this tick keep the pixels they were drawn with */
            g_free_later(e->handle);
            e->handle = -1;
        }
    }
    found = content ? gcc_take(key, gs.texa, ch, w, h, content) : -1;
    if (found >= 0) {
        if (e->handle >= 0)
            g_free_later(e->handle);
        e->handle = found;
        g_stats[7]++;
    } else {
        tn_fetch(t0, nat, 0, 0, w, h, g_px);
        g_flush();
        e->handle = gpu->texture(e->handle, w, h, g_px);
        g_stats[3]++;
    }
    e->content = content;
    e->key = key; e->texa = gs.texa; e->chash = ch;
    e->valid = 1; e->part = 0; e->fromfb = 0; e->tsrc = 0;
    e->w = w; e->h = h; e->psm = psm; e->tbp = tbp; e->tbw = tbw;
    e->lo = tbp; e->hi = tbp + area_blocks(tbw, psm, (u32)h);
    e->tmask = m; e->own_gen = g_own_gen;
    e->used_tick = 0;
    return e;
}

static int g_gray_tex = -1, g_gray_w, g_gray_bw, g_gray_steps;      /* the picture that turns grey (g_gray, further down) */
static int g_xfer_drop;                    /* gpu_xfer: the transfer that starts is not to reach GS memory */
static volatile int g_gray_have;
static void g_gray(u32 op, u32 level, u32 base);

/* a transfer starts (xfer_start): what it reads must be in GS memory, and what it writes is new there */
static void gpu_xfer(void)
{
    u32 dir = bits(gs.trxdir, 0, 2);
    u32 sbp = bits(gs.bitbltbuf, 0, 14), sbw = bits(gs.bitbltbuf, 16, 6), dbp = bits(gs.bitbltbuf, 32, 14), dbw = bits(gs.bitbltbuf, 48, 6);
    int spsm = (int)bits(gs.bitbltbuf, 24, 6), dpsm = (int)bits(gs.bitbltbuf, 56, 6);
    int sx = (int)bits(gs.trxpos, 0, 11), sy = (int)bits(gs.trxpos, 16, 11), dx = (int)bits(gs.trxpos, 32, 11), dy = (int)bits(gs.trxpos, 48, 11);
    int w = (int)bits(gs.trxreg, 0, 12), h = (int)bits(gs.trxreg, 32, 12), i;
    u32 m, lo, hi;
    int screen = 0, src = -1;
    if (dir != 0 && dir != 2)
        return;
    tn_xfer(dir, dbp, dbw, (u32)dpsm, (u32)dx, (u32)dy, (u32)w, (u32)h, bits(gs.trxreg, 12, 20));   /* (Step 5: a loader's texels into the table) */
    if (gpu_on && dir == 0 && g_gray_have && dw2_opening_runs && dx == 0 && w == g_gray_w && dpsm == PSMCT32 && dbw == (u32)g_gray_bw) {
        /* CGrayOut::GrayOut loads the picture, two colour steps greyer each time, in two pieces: the first is the
           step. The renderer draws its own copy as much greyer and shows it; the buffer is the one on show. */
        if (dy == 0) {
            g_gray(1, (u32)(++g_gray_steps * 2), dbp);
            note_shown();
            frame_out(-1, 0);
            presented_at = dw2_now_us();
        }
        g_xfer_drop = 1;                    /* (the pixels themselves are not needed: 128,000 writes saved) */
        return;
    }
    if (dir == 2)
        screen = own_mask(spsm, sbp, sbw, sx, sy, w, h) != 0;
    if (gpu_on && dir == 2) {
        m = own_mask(spsm, sbp, sbw, sx, sy, w, h) & dirty_mask();
        for (i = 0; i < GT_N; i++)
            if (m & (1u << i)) {
                if (gt[i].bp == sbp && gt[i].bw == sbw && psm_bits(gt[i].psm) == psm_bits(spsm))
                    gt_download(i, sx, sy, w, h);
                else
                    gt_download(i, 0, 0, gt[i].w, gt[i].h);
            }
        /* A piece of the screen copied into a texture (the title's crystals show the picture behind them through
           each face): GS memory gets it as always, and a texture the host already has gets it from the target
           itself, at the internal resolution. */
        if (dw2_host->version >= 5 && gpu->texture_copy && spsm == dpsm && !own_mask(dpsm, dbp, dbw, dx, dy, w, h))
            for (i = 0; i < GT_N; i++)
                if (gt[i].used && !gt[i].depth && gt[i].bp == sbp && gt[i].bw == sbw && gt[i].psm == spsm && sx + w <= gt[i].w &&
                    sy + h <= gt[i].h && !gt[i].stale)
                    src = i;
    }
    if (gpu_on) {
        m = own_mask(dpsm, dbp, dbw, dx, dy, w, h);
        for (i = 0; i < GT_N; i++)
            if ((m & (1u << i)) && !gt[i].depth) {
                if (gt[i].dirty)
                    gt_download(i, 0, 0, gt[i].w, gt[i].h);
                if (gt[i].bp == dbp && gt[i].bw == dbw && psm_bits(gt[i].psm) == psm_bits(dpsm))
                    gt_stale(i, dx, dy, dx + w, dy + h);
                else
                    gt_stale(i, 0, 0, gt[i].w, gt[i].h);
                gt[i].live = 0;
            }
    }
    lo = dbp;
    hi = dbp + area_blocks(dbw, dpsm, (u32)(dy + h));
    for (i = 0; i < GTC_N; i++) {
        gtex *e = &gtc[i];
        if (!e->valid || e->lo >= hi || e->hi <= lo)
            continue;
        if (src >= 0 && e->tbp == dbp && e->tbw == dbw && e->psm == dpsm && e->handle >= 0 && !e->part && dx + w <= e->w &&
            dy + h <= e->h) {
            g_flush();
            if (e->used_tick == g_tick)
                g_over[g_side] = 1;         /* (as for texels written, gtex_get) */
            gpu->texture_copy(e->handle, dx, dy, w, h, src, sx, sy,
                              (u32)(dpsm == PSMCT32 ? 0 : dpsm == PSMCT24 ? 1 : 2) | bits(gs.texa, 0, 8) << 8 |
                              bits(gs.texa, 32, 8) << 16 | bits(gs.texa, 15, 1) << 24);
            g_stats[4]++;
            e->fromfb = 1;
            e->content = 0;
        } else if (e->tbp == dbp && e->tbw == dbw && psm_bits(e->psm) == psm_bits(dpsm)) {
            if (!e->part) {
                e->px0 = dx; e->py0 = dy; e->px1 = dx + w; e->py1 = dy + h;
            } else {
                if (dx < e->px0) e->px0 = dx;
                if (dy < e->py0) e->py0 = dy;
                if (dx + w > e->px1) e->px1 = dx + w;
                if (dy + h > e->py1) e->py1 = dy + h;
            }
            e->part = 1;
            e->fromfb = screen;
        } else {
            e->valid = 0;
        }
    }
}

/* ---------------------------------------------------------------- state */

static int disp_rows(void)
{
    u64 pmode = DW2_REG64(0x12000000u), disp = DW2_REG64(0x12000000u + ((pmode & 2) ? 0xa0 : 0x80));
    int h = (int)(bits(disp, 44, 11) + 1) / ((int)bits(disp, 27, 2) + 1);
    if ((DW2_REG64(0x12000020u) & 3) == 3)
        h /= 2;
    return h <= 0 || h > 512 ? 256 : h;
}

static void g_state_build(ctx *c, u64 attr)
{
    int fromfb = 0;
    gstate n;
    u32 fbp = bits(c->frame, 0, 9) * 32, fbw = bits(c->frame, 16, 6), fbmsk = bits(c->frame, 32, 32), test = (u32)c->test;
    int fpsm = (int)bits(c->frame, 24, 6), need_h = (int)bits(c->scissor, 48, 11) + 1, ti, cap;
    int ate = (int)(test & 1), atst = (int)bits(test, 1, 3), afail = (int)bits(test, 12, 2);
    gtgt *t;
    __builtin_memset(&n, 0, sizeof n);
    /* a buffer's picture ends where the display's does: the rows after it in the last pages hold textures */
    cap = is_shown(fbp / 32) || fbp / 32 == bits(disp_reg(), 0, 9) ? disp_rows() : 512;
    if (need_h > cap) need_h = cap;
    ti = gt_get(fbp, fbw, fpsm == PSMCT24 ? PSMCT32 : fpsm, 0, need_h);     /* (24-bit: the same words, alpha kept) */
    t = &gt[ti];
    if (t->stale)
        gt_upload(ti);
    n.target = ti;
    n.ztarget = -1;
    n.texture = -1;
    n.wmask = 15;
    if (is16(fpsm)) {
        if ((fbmsk & 0xf8) == 0xf8) n.wmask &= ~1u;
        if ((fbmsk & 0xf800) == 0xf800) n.wmask &= ~2u;
        if ((fbmsk & 0xf80000) == 0xf80000) n.wmask &= ~4u;
        if (fbmsk & 0x80000000u) n.wmask &= ~8u;
        n.flags |= DW2_GPU_A16;
    } else {
        if ((fbmsk & 0xff) == 0xff) n.wmask &= ~1u;
        if ((fbmsk & 0xff00) == 0xff00) n.wmask &= ~2u;
        if ((fbmsk & 0xff0000) == 0xff0000) n.wmask &= ~4u;
        if ((fbmsk & 0xff000000u) == 0xff000000u || fpsm == PSMCT24) n.wmask &= ~8u;
    }
    if (bits(test, 16, 1) && !noz) {
        int zpsm = 0x30 | (int)bits(c->zbuf, 24, 4), ztst = (int)bits(test, 17, 2);
        if (ztst == 0)
            n.skip = 1;
        /* PSMZ32 and PSMZ24 are one buffer: 24-bit depth is the low three bytes of the same words. The opening
           clears its depth as PSMZ32 and draws as PSMZ24; as two targets the scene tested against a depth buffer
           nothing had cleared. Both use the 24-bit scale (a 32-bit value beyond it is the largest). */
        if (zpsm == PSMZ24)
            zpsm = PSMZ32;
        n.ztarget = gt_get(bits(c->zbuf, 0, 9) * 32, fbw, zpsm, 1, t->h);
        n.depth = (u32)ztst | 4 | (bits(c->zbuf, 32, 1) ? 0 : 8);
        n.zmax = zpsm == PSMZ32 ? 0xffffffu : 0xffffu;
        n.zscale = zpsm == PSMZ32 ? 1.0f / 16777216.0f : 1.0f / 65536.0f;
    } else {
        n.zscale = 1.0f / 4294967296.0f;
        n.zmax = 0xffffffffu;
    }
    if (ate && atst != 1) {
        if (atst == 0) {                    /* never passes: the fail action for every pixel */
            if (afail == 0) n.skip = 1;
            else if (afail == 1) n.depth &= ~8u;
            else if (afail == 2) n.wmask = 0;
            else { n.wmask &= 7; n.depth &= ~8u; }
        } else {
            n.flags |= DW2_GPU_ATE | (u32)atst << DW2_GPU_ATST_SHIFT;
            n.aref = (int)bits(test, 4, 8);
            n.fail = afail;
        }
    }
    if (bits(attr, 6, 1))
        n.blend = (u32)(c->alpha & 0xff) | bits(c->alpha, 32, 8) << 8 | 1u << 16;
    if (bits(attr, 5, 1) && !nofog) {
        n.flags |= DW2_GPU_FGE;
        n.fogcol = (u32)gs.fogcol & 0xffffff;
    }
    if (bits(c->fba, 0, 1))
        n.flags |= DW2_GPU_FBA;
    n.iip = (int)bits(attr, 3, 1);
    n.fst = (int)bits(attr, 8, 1);
    n.tw = 1 << bits(c->tex0, 26, 4);
    n.th = 1 << bits(c->tex0, 30, 4);
    if (bits(attr, 4, 1) && !notex) {
        gtex *e = gtex_get(c);
        if (e) {
            e->used_tick = g_tick;
            n.texture = e->handle;
            fromfb = e->fromfb;
            n.texkey = e->key ^ (e->chash * 0x9e3779b97f4a7c15ull);
            n.flags |= DW2_GPU_TME | (n.fst ? DW2_GPU_FST : 0) | bits(c->tex0, 35, 2) << DW2_GPU_TFX_SHIFT |
                       (bits(c->tex0, 34, 1) ? DW2_GPU_TCC : 0) |
                       /* a copy of the screen is at the GS's resolution: at a higher one its pixels are smoothed */
                       (bits(c->tex1, 5, 1) || (e->fromfb && gpu->option(DW2_OPT_SCALE) > 1) ? DW2_GPU_LINEAR : 0) |
                       bits(c->clamp, 0, 2) << DW2_GPU_WMS_SHIFT | bits(c->clamp, 2, 2) << DW2_GPU_WMT_SHIFT;
            n.clamp[0] = (int)bits(c->clamp, 4, 10); n.clamp[1] = (int)bits(c->clamp, 14, 10);
            n.clamp[2] = (int)bits(c->clamp, 24, 10); n.clamp[3] = (int)bits(c->clamp, 34, 10);
        }
    }
    n.sc[0] = (int)bits(c->scissor, 0, 11); n.sc[2] = (int)bits(c->scissor, 16, 11);
    n.sc[1] = (int)bits(c->scissor, 32, 11); n.sc[3] = (int)bits(c->scissor, 48, 11);
    n.ofx = (s32)bits(c->xyoffset, 0, 16);
    n.ofy = (s32)bits(c->xyoffset, 32, 16);
    fb_half[(fbp >> 5) & 511] = (n.ofy & 15) >= 8;
    n.thalf = 0;
    n.hud = g_hud;
    if (g_ymul == 2 && (n.ofy & 15) >= 8) {
        n.ofy -= 8;                         /* the field's half line: every picture is whole here */
        n.thalf = fromfb;
    }
    g_st = n;
}

/* ---------------------------------------------------------------- primitives */

static int g_ic_src;                       /* the target the in-between picture's (ID_IC) is the copy of */
#define GT_W(id) ((id) < GT_N ? gt[id].w : gt[g_ic_src].w)
#define GT_H(id) ((id) < GT_N ? gt[id].h : gt[g_ic_src].h)

/* (wide) black in the columns beside a background picture, before its first piece */
static void g_bg_bars(const gstate *st, float z)
{
    gstate bs = *st;
    dw2_gpu_vertex *b;
    float w = (float)GT_W(bs.target), h = (float)GT_H(bs.target);
    int k;
    bs.texture = -1; bs.texkey = 0; bs.flags = 0; bs.fail = 0; bs.blend = 0; bs.wide = 1;
    bs.sc[0] = 0; bs.sc[1] = 0; bs.sc[2] = (int)w - 1; bs.sc[3] = (int)h - 1;
    if (gb_n && (gb_n + 12 > GB_MAX || __builtin_memcmp(&gb_st, &bs, sizeof bs)))
        g_flush();
    if (!gb_n)
        gb_st = bs;
    b = gb_v + gb_n;
    for (k = 0; k < 12; k++) {
        static const u8 cx[6] = { 0, 1, 0, 1, 1, 0 }, cy[6] = { 0, 0, 1, 0, 1, 1 };
        int right = k >= 6, c = k % 6;
        b[k].x = right ? (cx[c] ? w + (float)g_wide : w) : (cx[c] ? 0.0f : -(float)g_wide);
        b[k].y = cy[c] ? h : 0.0f;
        b[k].z = z;
        b[k].rgba = 0x80000000u;
        b[k].s = b[k].t = 0.0f; b[k].q = 1.0f; b[k].f = 0.0f;
    }
    gb_n += 12;
    g_bars_black = 1;
}

static void g_emit(const gstate *st, int type, const graw *q)
{
    dw2_gpu_vertex *o;
    gstate ws;
    int stretch = 0;
    float shift = 0.0f;
    if (g_wide && st->target >= 0 && dw2_opening_runs) {
        /* The attract opening is a 4:3 picture as a whole: its camera is not widened, its skies are 640 wide and
           its blur and fade passes copy the 640. Everything stays in the middle, with black beside it. */
        if (!g_bg_drawn)
            g_bg_bars(st, q[0].v.z);
        g_bg_drawn = 1;
        ws = *st;
        ws.wide = 0;
        st = &ws;
    } else if (g_wide && st->target >= 0) {
        /* A wide picture has columns left and right of the game's 640. Everything keeps its place and its
           shape. The scene simply goes on there (the game's view is as wide: SetView): what is tested against
           the depth buffer behind the nearest depth, and what is not flat. A flat piece drawn over everything
           (the HUD, text, the menus) stays inside the 640, as on the PS2, where the screen's edge hides what
           waits beside it. One without a texture that spans the whole 640 (a clear, a fade, the bars of an
           event) is meant for the whole screen and is drawn over the whole width.

           A background picture is 4:3 and stays as it is in the middle, with black in the columns beside it.
           A background is what a tick starts with: the large opaque flat pictures before anything else. (What
           is drawn after it over the whole width, a menu's colour gradients, covers the black.) */
        int n = type == 6 ? 2 : 3, k, flat = 1, full, scene;
        float w = (float)GT_W(st->target), lo = q[0].v.x, hi = q[0].v.x, y0 = q[0].v.y, y1 = q[0].v.y;
        for (k = 1; k < n; k++) {
            if (q[k].v.x < lo) lo = q[k].v.x;
            if (q[k].v.x > hi) hi = q[k].v.x;
            if (q[k].v.y < y0) y0 = q[k].v.y;
            if (q[k].v.y > y1) y1 = q[k].v.y;
            if (q[k].v.z != q[0].v.z) flat = 0;
        }
        full = flat && lo <= 0.5f && hi >= w - 0.5f;
        scene = !flat || ((st->depth & 4) && (st->depth & 3) >= 2 && q[0].v.z < 0.9999f);
        stretch = full && !(st->flags & DW2_GPU_TME);
        /* A fade over a background picture (the title coming out of white after the opening): the black beside
           the picture is no part of what fades. Blended over the whole width it turned the bars grey. */
        if (stretch && g_bars_black && (st->blend >> 16 & 1))
            stretch = 0;
        if (g_bg && flat && !scene && (st->flags & DW2_GPU_TME) && !(st->blend >> 16 & 1) && hi - lo >= 100.0f &&
            (y1 - y0) * (float)g_ymul >= 100.0f) {
            if (!g_bg_drawn)
                g_bg_bars(st, q[0].v.z);
            g_bg_drawn = 1;
        } else if (!stretch) {
            g_bg = 0;                       /* something else: the background is done */
        }
        ws = *st;
        ws.wide = stretch || scene;
        if (ws.wide)
            g_bars_black = 0;
        if (st->hud && flat && !stretch && (st->hud > 8 || !scene)) {
            /* to its corner of the wide picture; a marked block whatever its depth test, and 18 stays in place */
            int side = st->hud > 8 ? st->hud - 16 : st->hud;
            shift = side == 2 ? 0.0f : (float)(side * g_wide);
            ws.wide = 1;
        }
        st = &ws;
    }
    if (gb_n && (gb_n + 6 > GB_MAX || __builtin_memcmp(&gb_st, st, sizeof *st)))
        g_flush();
    if (!gb_n)
        gb_st = *st;
    o = gb_v + gb_n;
    if (type == 6) {                        /* a sprite: colour, depth and fog of the second vertex */
        const dw2_gpu_vertex *a = &q[0].v, *b = &q[1].v;
        float ua = a->s / a->q, va = a->t / a->q, ub = b->s / b->q, vb = b->t / b->q;
        int k;
        {   /* DW2_SPRITELOG=N: after vertical blank N, each textured sprite once (by its texture coordinates):
               corners, texture coordinates, texture size, the draw's flags */
            static int from = -2, left = 400;
            static float seen[400][4];
            if (from == -2) {
                const char *e = getenv("DW2_SPRITELOG");
                from = e ? atoi(e) : -1;
            }
            if (from >= 0 && left > 0 && (st->flags & DW2_GPU_TME) && dw2_vblanks() > (unsigned int)from) {
                for (k = 0; k < 400 - left; k++)
                    if (seen[k][0] == ua && seen[k][1] == va && seen[k][2] == ub && seen[k][3] == vb)
                        break;
                if (k == 400 - left) {
                    char line[200];
                    seen[k][0] = ua; seen[k][1] = va; seen[k][2] = ub; seen[k][3] = vb;
                    left--;
                    snprintf(line, sizeof line, "x %.3f..%.3f y %.3f..%.3f u %.3f..%.3f v %.3f..%.3f of %d x %d flags %x%s", a->x, b->x, a->y, b->y,
                             ua, ub, va, vb, st->tw, st->th, st->flags, ub < ua || vb < va ? " (backwards)" : "");
                    dw2_log("sprite: ", line);
                }
            }
        }
        for (k = 0; k < 6; k++) {
            static const u8 cx[6] = { 0, 1, 0, 1, 1, 0 }, cy[6] = { 0, 0, 1, 0, 1, 1 };
            o[k].x = cx[k] ? b->x : a->x;
            o[k].y = cy[k] ? b->y : a->y;
            o[k].z = b->z;
            o[k].rgba = b->rgba;
            o[k].s = cx[k] ? ub : ua;
            o[k].t = cy[k] ? vb : va;
            o[k].q = 1.0f;
            o[k].f = b->f;
        }
        gb_n += 6;
    } else {
        o[0] = q[0].v; o[1] = q[1].v; o[2] = q[2].v;
        if (!st->iip)
            o[0].rgba = o[1].rgba = o[2].rgba;
        gb_n += 3;
    }
    if (shift != 0.0f) {
        int n = type == 6 ? 6 : 3, k;
        for (k = 0; k < n; k++)
            o[k].x += shift;
    }
    if (stretch) {
        int n = type == 6 ? 6 : 3, k;
        float w = (float)GT_W(st->target);
        for (k = 0; k < n; k++)
            o[k].x = o[k].x * (w + 2.0f * (float)g_wide) / w - (float)g_wide;
    }
    dw2_gs_stats[0]++;
}

/* one more vertex of a primitive of `type` in the queue q (the GS's vertex queue): draw what it completes */
static void g_step(const gstate *st, int type, graw *q, int *nv, const graw *v)
{
    static const int count[8] = { 1, 2, 2, 3, 3, 3, 2, 1 };
    if (*nv >= 3) *nv = 2;
    q[(*nv)++] = *v;
    if (*nv < count[type])
        return;
    if (v->kick && !st->skip && type >= 3 && type <= 6)
        g_emit(st, type, q);
    switch (type) {
    case 4: q[0] = q[1]; q[1] = q[2]; *nv = 2; break;
    case 5: q[1] = q[2]; *nv = 2; break;
    case 2: q[0] = q[1]; *nv = 1; break;
    default: *nv = 0; break;
    }
}

static void g_run_push(const graw *v)
{
    if (!g_run || g_nraw[g_side] >= RAW_MAX) {
        g_over[g_side] = 1;
        return;
    }
    g_raws[g_side][g_nraw[g_side]++] = *v;
    g_run->n++;
}

/* what VU1 draws from here on is drawn from the data at this address (0: from the frame's own packets) */
/* The battle HUD in a wide picture. Its groups are drawn from packets of their own (the game's globals below,
   which VIF1 takes by reference, so g_source sees their addresses): each belongs to a corner of the screen and
   moves out with it, by the columns the picture has more on that side. Sizes: the US image's. */
extern char GdPlPkt[] __attribute__((weak)), GdEnPkt[] __attribute__((weak)), GdMrPkt[] __attribute__((weak)),
            KCntPkt[] __attribute__((weak)), map_buff[] __attribute__((weak)), map_u_buff[] __attribute__((weak)),
            map_u_buff4[] __attribute__((weak)), group_buff[] __attribute__((weak)), pgroup_buff[] __attribute__((weak)),
            focus_buff[] __attribute__((weak)), unit_buff[] __attribute__((weak)), player_buff[] __attribute__((weak)),
            player_buff_child[] __attribute__((weak)), compass[] __attribute__((weak));

/* Blocks the game's PC code marks for a wide picture (dw2_gpu_wide_mark), as the HUD's groups above are known by
   their addresses: side -1 or 1 moves the block out with that edge of the picture; 2 leaves it where it is but
   does not cut it at the game's 640 (text that runs across the whole picture). A mark holds for the tick it is
   made in and the four after it, so what is drawn every tick is marked every tick. (Four: the game builds its
   packets in two buffers in turn, so a block is marked every other tick, and it is drawn two ticks after.) */
#define MARK_MAX 1600
#define MARK_TICKS 4
static struct { u32 addr, size, tick; int side; } g_marks[MARK_MAX];
static int g_nmark;

void dw2_gpu_wide_mark(const void *at, unsigned int size, int side)
{
    u32 addr = (u32)at;
    int i, spare = -1;
    for (i = 0; i < g_nmark; i++) {
        if (g_marks[i].addr == addr)
            break;
        if (spare < 0 && g_marks[i].tick + MARK_TICKS < g_tick)
            spare = i;
    }
    if (i == g_nmark) {
        if (spare >= 0)
            i = spare;
        else if (g_nmark < MARK_MAX)
            g_nmark++;
        else
            return;
    }
    g_marks[i].addr = addr; g_marks[i].size = size; g_marks[i].side = side; g_marks[i].tick = g_tick;
}

static int g_hud_side(u32 addr)
{
    static const struct { char *at; u32 size; int side; } hud[] = {
        { GdPlPkt, 14784, -1 },            /* the player's gauge and name: bottom left */
        { GdEnPkt, 22496, -1 },            /* the enemy officer's: top left */
        { GdMrPkt, 1344, 1 },              /* morale: top right */
        { KCntPkt, 9600, 1 },              /* the K.O. count: bottom right */
        { map_buff, 57408, 1 }, { map_u_buff, 6208, 1 }, { map_u_buff4, 7232, 1 }, { group_buff, 106080, 1 },
        { pgroup_buff, 400, 1 }, { focus_buff, 9984, 1 }, { unit_buff, 67392, 1 }, { player_buff, 400, 1 },
        { player_buff_child, 1664, 1 }, { compass, 288, 1 },      /* the map: right */
    };
    unsigned int i;
    for (i = 0; i < sizeof hud / sizeof hud[0]; i++)
        if (hud[i].at && addr - (u32)hud[i].at < hud[i].size)
            return hud[i].side;
    for (i = 0; i < (unsigned int)g_nmark; i++)
        if (addr - g_marks[i].addr < g_marks[i].size && g_marks[i].tick + MARK_TICKS >= g_tick)
            return 16 + g_marks[i].side;       /* (a marked block: 15, 17 or 18) */
    return 0;
}

static void g_source(u32 addr, u32 qwc)
{
    int side = addr ? g_hud_side(addr) : 0;
    if (side != g_hud) {
        g_hud = side;
        g_dirty = 1;
    }
    if (!addr || g_nref[g_side] >= REF_MAX) {
        g_ref = -1;
        return;
    }
    g_ref = g_nref[g_side]++;
    g_refs[g_side][g_ref].addr = addr;
    g_refs[g_side][g_ref].size = qwc * 16;
    g_refs[g_side][g_ref].key = 0;
}

static void gpu_vertex(s32 x, s32 y, u32 z, u32 f, int kick)
{
    u64 attr = prim_attr();
    int type = (int)bits(gs.prim, 0, 3), i;
    graw v;
    if (g_dirty || g_newprim) {
        if (g_dirty)
            g_state_build(cur_ctx(), attr);
        g_dirty = 0;
        if (g_newprim)
            g_nv = 0;
        g_newprim = 0;
        if (g_nrun[g_side] < RUN_MAX) {
            g_run = &g_runs[g_side][g_nrun[g_side]++];
            g_run->st = g_st;
            g_run->type = type;
            g_run->first = g_nraw[g_side];
            g_run->n = 0;
            g_run->match = -1;
            g_run->ref = g_ref;
            for (i = 0; i < g_nv; i++) {    /* the state changed inside a primitive: its vertices so far lead in */
                graw lead = gq[i];
                lead.kick = 0;
                g_run_push(&lead);
            }
        } else {
            g_run = 0;
            g_over[g_side] = 1;
        }
        if (g_st.target >= 0) {
            gt[g_st.target].dirty = 1;
            gt[g_st.target].live = 1;
            gt[g_st.target].gen++;
        }
    }
    v.v.x = (float)(x - g_st.ofx) / 16.0f;
    v.v.y = (float)(y - g_st.ofy) / 16.0f;
    v.v.z = (float)(z > g_st.zmax ? g_st.zmax : z) * g_st.zscale;
    v.v.rgba = (u32)gs.rgbaq;
    if (g_st.fst) {
        v.v.s = (float)bits(gs.uv, 0, 14) / 16.0f;
        v.v.t = (float)bits(gs.uv, 16, 14) / 16.0f;
        v.v.q = 1.0f;
    } else {
        v.v.s = *(float *)&(u32){ bits(gs.st, 0, 32) } * (float)g_st.tw;
        v.v.t = *(float *)&(u32){ bits(gs.st, 32, 32) } * (float)g_st.th;
        v.v.q = gs.q != 0.0f ? gs.q : 1.0f;
    }
    if (g_st.thalf)
        v.v.t += 0.5f * v.v.q;              /* The texture is a piece of this screen, and the game's V is a line of
                                               the field as the PS2 draws it, half a line lower in every second
                                               one. Here the pictures do not move, so neither may the V. */
    v.v.f = (float)f;
    v.kick = (u32)kick;
    g_run_push(&v);
    g_step(&g_st, type, gq, &g_nv, &v);
}

/* ---------------------------------------------------------------- the picture between two ticks */

static u32 g_sig(const grun *r)
{
    const gstate *s = &r->st;
    u32 v[24] = { s->flags, s->blend, s->depth, s->wmask, s->fogcol, (u32)s->sc[0], (u32)s->sc[1], (u32)s->sc[2], (u32)s->sc[3],
                  (u32)s->aref, (u32)s->clamp[0], (u32)s->clamp[1], (u32)s->clamp[2], (u32)s->clamp[3], (u32)s->tw, (u32)s->th,
                  (u32)s->fail, (u32)s->iip, (u32)s->fst, (u32)s->texkey, (u32)(s->texkey >> 32), (u32)r->type, (u32)r->n,
                  (u32)(s->texture >= 0) };
    u32 h = 0x811c9dc5u;
    int i;
    for (i = 0; i < 24; i++)
        h = (h ^ v[i]) * 0x01000193u;
    return h ? h : 1;
}

static void g_placed(const grun *r, const graw *v, u8 *ok);

/* where a run is on the screen and how large: from the vertices the tick really placed (g_placed) */
static void g_centre(grun *r, const graw *raw)
{
    static u8 *ok;
    float sx = 0, sy = 0, x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
    int i, k = 0, pass;
    if (!ok)
        ok = dw2_big_alloc(RAW_MAX);
    g_placed(r, raw + r->first, ok);
    for (pass = 0; pass < 2 && !k; pass++)          /* none placed: every vertex with a sensible position */
        for (i = 0; i < r->n; i++) {
            const dw2_gpu_vertex *v = &raw[r->first + i].v;
            if ((ok[i] || pass) && v->x > -1024.0f && v->x < 2048.0f && v->y > -1024.0f && v->y < 2048.0f) {
                sx += v->x; sy += v->y;
                if (v->x < x0) x0 = v->x;
                if (v->x > x1) x1 = v->x;
                if (v->y < y0) y0 = v->y;
                if (v->y > y1) y1 = v->y;
                k++;
            }
        }
    r->cx = k ? sx / (float)k : 0;
    r->cy = k ? sy / (float)k : 0;
    r->ext = k ? (x1 - x0 > y1 - y0 ? x1 - x0 : y1 - y0) : 0;
    {   /* what it looks like whatever the camera does: its vertices' colours and texture coordinates */
        u32 h = 0x811c9dc5u;
        for (i = 0; i < r->n; i++) {
            const dw2_gpu_vertex *v = &raw[r->first + i].v;
            h = (h ^ v->rgba) * 0x01000193u;
            if (r->st.fst)
                h = ((h ^ (u32)(int)(v->s * 16.0f)) * 0x01000193u ^ (u32)(int)(v->t * 16.0f)) * 0x01000193u;
        }
        r->look = h;
    }
}

/* Pair this tick's runs with the previous tick's, so each vertex can be drawn halfway between its two places.

   What a run is, is known from where its data came from. The game's VIF1 list draws nearly everything from blocks
   it refers to by address (dw2_gs_source): each piece of the stage from its own block, the same in every tick; each
   unit's parts from a block of that unit's own, which the game keeps twice and uses in turn (this tick the one, the
   next tick its twin, usually right beside it), followed by the model's blocks, which units of one kind share. So:
   * a block's name is its address, or for a block with a twin the lower address of the two (twins are learned:
     the block beside it of the same size that the tick before drew from, or the block at the same place in a list
     that is otherwise the same as the tick before's);
   * a shared block counts together with the unit's block before it;
   * a run is the n-th run of its kind drawn from its block, and its partner is the run with the same name in the
     tick before. No partner, no guess: the run is drawn where this tick has it.

   Only what is not drawn from a block (the 2D layer: HUD, map, text; some effects) is paired by kind and place, and
   narrowly: the next run in the order or the nearest of its kind, within a few pixels. */
static float g_dist2(const grun *a, const grun *b)
{
    float dx = a->cx - b->cx, dy = a->cy - b->cy;
    return dx * dx + dy * dy;
}

#define TW_N 16384
static struct { u32 a, b; } *g_twin;       /* twins: a block and the other copy of it */

static u32 tw_get(u32 a)
{
    u32 h = (a * 0x9e3779b1u) >> 18, n;
    for (n = 0; n < 32 && g_twin[h].a; n++, h = (h + 1) & (TW_N - 1))
        if (g_twin[h].a == a)
            return g_twin[h].b;
    return 0;
}

static void tw_set(u32 a, u32 b)
{
    u32 h = (a * 0x9e3779b1u) >> 18, n;
    for (n = 0; n < 32 && g_twin[h].a && g_twin[h].a != a; n++)
        h = (h + 1) & (TW_N - 1);
    if (n < 32) {
        g_twin[h].a = a;
        g_twin[h].b = b;
    }
}

static u32 mix32(u32 h, u32 v) { h = (h ^ v) * 0x9e3779b1u; return h ^ (h >> 15); }

/* the names of a tick's blocks; `other` is the adjacent tick's list (for which addresses both use) */
static void g_ref_names(gref *r, int n, const gref *other, int no)
{
    static u32 *set, *cnt;
    u32 unit = 0;
    int i, k;
    if (!set) {
        set = dw2_big_alloc(32768 * sizeof(u32));
        cnt = dw2_big_alloc(32768 * 2 * sizeof(u32));
    }
    __builtin_memset(set, 0, 32768 * sizeof(u32));
    __builtin_memset(cnt, 0, 32768 * 2 * sizeof(u32));
    for (i = 0; i < no; i++) {
        u32 h = (other[i].addr * 0x9e3779b1u) >> 17;
        for (k = 0; k < 64 && set[h] && set[h] != other[i].addr; k++)
            h = (h + 1) & 32767;
        set[h] = other[i].addr;
    }
    for (i = 0; i < n; i++) {                /* how often the tick draws from each address */
        u32 h = (r[i].addr * 0x9e3779b1u) >> 17;
        for (k = 0; k < 64 && cnt[h * 2] && cnt[h * 2] != r[i].addr; k++)
            h = (h + 1) & 32767;
        cnt[h * 2] = r[i].addr;
        cnt[h * 2 + 1]++;
    }
    for (i = 0; i < n; i++) {
        u32 a = r[i].addr, h = (a * 0x9e3779b1u) >> 17, both = 0, t, name, uses = 1;
        for (k = 0; k < 64 && set[h]; k++, h = (h + 1) & 32767)
            if (set[h] == a) {
                both = 1;
                break;
            }
        h = (a * 0x9e3779b1u) >> 17;
        for (k = 0; k < 64 && cnt[h * 2]; k++, h = (h + 1) & 32767)
            if (cnt[h * 2] == a) {
                uses = cnt[h * 2 + 1];
                break;
            }
        t = both ? 0 : tw_get(a);
        if (t) {                             /* a unit's own block */
            name = a < t ? a : t;
            unit = name;
            r[i].key = mix32(0x1234567u, name);
        } else if (both) {
            /* the same block in both ticks: a piece of the stage (drawn once: its address names it), or a
               model's, shared by the units of its kind (the unit's block before it tells them apart) */
            name = a;
            r[i].key = mix32(mix32(0x1234567u, name), uses > 1 ? unit : 0);
        } else {                             /* new, twin not known yet: a block of its own, no partner */
            name = a;
            unit = a;
            r[i].key = mix32(0x7654321u, name);
        }
        if (!r[i].key)
            r[i].key = 1;
    }
}

/* learn twins from two adjacent ticks' lists */
static void g_ref_twins(const gref *c, int nc, const gref *p, int np)
{
    static u32 *set;
    int i, j, k, pass;
    if (!set)
        set = dw2_big_alloc(32768 * 2 * sizeof(u32));
    for (pass = 0; pass < 2; pass++) {       /* each list's addresses: set[0..] the previous tick's, then this one's */
        const gref *l = pass ? c : p;
        int n = pass ? nc : np;
        u32 *sp = set + pass * 32768;
        __builtin_memset(sp, 0, 32768 * sizeof(u32));
        for (i = 0; i < n; i++) {
            u32 h = (l[i].addr * 0x9e3779b1u) >> 17;
            for (k = 0; k < 64 && sp[h] && sp[h] != l[i].addr; k++)
                h = (h + 1) & 32767;
            sp[h] = l[i].addr;
        }
    }
#define IN(pass, a) ({ u32 h_ = ((a) * 0x9e3779b1u) >> 17; int f_ = 0, k_; \
        for (k_ = 0; k_ < 64 && set[(pass) * 32768 + h_]; k_++, h_ = (h_ + 1) & 32767) \
            if (set[(pass) * 32768 + h_] == (a)) { f_ = 1; break; } f_; })
    /* the block beside it, the same size, that the other tick drew from and this one did not */
    for (i = 0; i < nc; i++) {
        u32 a = c[i].addr, sz = c[i].size;
        if (IN(0, a) || tw_get(a))
            continue;
        if (IN(0, a - sz) && !IN(1, a - sz)) { tw_set(a, a - sz); tw_set(a - sz, a); }
        else if (IN(0, a + sz) && !IN(1, a + sz)) { tw_set(a, a + sz); tw_set(a + sz, a); }
    }
    /* the block at the same place in the list, between blocks that are the same in both lists */
    for (i = 0, j = 0; i < nc && j < np; ) {
        u32 a = c[i].addr, b = p[j].addr;
        if (a == b || tw_get(a) == b) {
            i++; j++;
            continue;
        }
        if (c[i].size == p[j].size && !IN(0, a) && !IN(1, b) && !tw_get(a) && !tw_get(b) && i && j && i + 1 < nc && j + 1 < np &&
            (c[i - 1].addr == p[j - 1].addr || tw_get(c[i - 1].addr) == p[j - 1].addr) &&
            (c[i + 1].addr == p[j + 1].addr || tw_get(c[i + 1].addr) == p[j + 1].addr)) {
            tw_set(a, b);
            tw_set(b, a);
            i++; j++;
            continue;
        }
        /* the lists differ here (something came into view or left it): on to where they agree again */
        {
            int d, found = 0;
            for (d = 1; d <= 24 && !found; d++) {
                if (j + d < np && (p[j + d].addr == a || tw_get(a) == p[j + d].addr)) { j += d; found = 1; }
                else if (i + d < nc && (c[i + d].addr == b || tw_get(c[i + d].addr) == b)) { i += d; found = 1; }
            }
            if (!found) { i++; j++; }
        }
    }
#undef IN
}

static void g_match(int ti)
{
    static int *head, *next;
    static u8 *taken;
    int cur = g_side, prev = g_side ^ 1, i, j, k, last = -1, nc = g_nrun[cur], np = g_nrun[prev], pass;
    grun *CU = g_runs[cur], *PV = g_runs[prev];
    if (!head) {
        head = dw2_big_alloc(65536 * sizeof(int));
        next = dw2_big_alloc(RUN_MAX * sizeof(int));
        taken = dw2_big_alloc(RUN_MAX);
        g_twin = dw2_big_alloc(TW_N * sizeof *g_twin);
    }
    g_ref_twins(g_refs[cur], g_nref[cur], g_refs[prev], g_nref[prev]);
    g_ref_names(g_refs[cur], g_nref[cur], g_refs[prev], g_nref[prev]);
    g_ref_names(g_refs[prev], g_nref[prev], g_refs[cur], g_nref[cur]);
    /* every run's kind, place and name */
    for (pass = 0; pass < 2; pass++) {
        grun *R = pass ? CU : PV;
        const gref *refs = g_refs[pass ? cur : prev];
        int n = pass ? nc : np, start = 0;
        for (i = 0; i < n; i++) {
            grun *r = &R[i];
            r->key = 0;
            r->sig = (!pass || (r->st.target == ti && r->n > 0)) && r->type != 5 ? g_sig(r) : 0;   /* fans: g_replay */
            if (!r->sig)
                continue;
            g_centre(r, g_raws[pass ? cur : prev]);
            if (r->ref >= 0) {               /* the n-th run of its kind from its block */
                u32 ord = 0;
                if (i && R[i - 1].ref != r->ref)
                    start = i;
                for (j = start; j < i; j++)
                    if (R[j].ref == r->ref && R[j].sig == r->sig && R[j].n == r->n)
                        ord++;
                r->key = mix32(mix32(mix32(refs[r->ref].key, r->sig), (u32)r->n), ord);
                if (!r->key)
                    r->key = 1;
            } else {
                start = i + 1;
            }
        }
    }
    __builtin_memset(head, 0xff, 65536 * sizeof(int));
    __builtin_memset(taken, 0, RUN_MAX);
    for (i = np - 1; i >= 0; i--) {
        u32 h = PV[i].key ? PV[i].key : PV[i].sig;
        if (!PV[i].sig)
            continue;
        next[i] = head[h & 65535];
        head[h & 65535] = i;
    }
    for (i = 0; i < nc; i++) {
        grun *r = &CU[i];
        int pick = -1;
        r->match = -1;
        if (!r->sig)
            continue;
        if (r->key) {                        /* by name */
            for (j = head[r->key & 65535]; j >= 0; j = next[j])
                if (!taken[j] && PV[j].key == r->key && PV[j].sig == r->sig && PV[j].n == r->n) {
                    pick = j;
                    break;
                }
        } else {                             /* the 2D layer: by kind and place, narrowly */
            float best = 12.0f * 12.0f;
            int f = last + 1;
            if (last >= 0 && f < np && !taken[f] && !PV[f].key && PV[f].sig == r->sig && PV[f].n == r->n &&
                PV[f].look == r->look && g_dist2(r, &PV[f]) < 32.0f * 32.0f) {
                pick = f;
            } else {
                for (j = head[r->sig & 65535]; j >= 0; j = next[j]) {
                    float d;
                    if (taken[j] || PV[j].key || PV[j].sig != r->sig || PV[j].n != r->n || PV[j].look != r->look)
                        continue;
                    d = g_dist2(r, &PV[j]);
                    if (d < best) {
                        best = d;
                        pick = j;
                    }
                }
            }
            if (pick >= 0)
                last = pick;
        }
        if (pick >= 0) {
            r->match = pick;
            taken[pick] = 1;
        }
    }
    (void)k;
}

static u32 mix8(u32 a, u32 b)
{
    return (((a & 0xff00ff) + (b & 0xff00ff)) >> 1 & 0xff00ff) | ((((a >> 8) & 0xff00ff) + ((b >> 8) & 0xff00ff)) >> 1 & 0xff00ff) << 8;
}

/* The tick's primitives for target ti again, into the in-between targets, halfway from the previous tick.

   A paired run moves vertex by vertex, when the pairing holds up: its vertices must have moved together (a run
   paired with another thing of the same kind has vertices that moved every which way, and stays where this tick
   has it). A vertex counts only where a tick really placed it (g_placed).

   The stage's clipper needs more care. A ground triangle that crosses the edge of the GS's coordinate range near
   the camera is marked "do not draw" in its cell's strip, and the piece inside the range comes as a polygon of
   its own (a triangle fan) just before the cell. Near the camera a tick moves the ground far, so a fan left where
   this tick has it opens a wedge of sky beside ground that moved back half a tick. So:
   * a fan is paired with the previous tick's fan cut from the same triangle. They are found through the corners
     the fan shares with the cell (the same coordinates to the bit): where such a corner was in the previous tick
     there must be the same corner of a fan of the same size there;
   * in the tick the clipper starts on a triangle there is no earlier fan: the triangle is drawn whole once more,
     from where the previous tick had it, as a filler: behind everything (its corner outside the range is a guess),
     so it shows only where a crack would;
   * a fan still without a partner (the cut has another shape now: one more edge of the range crossed) moves with
     what is drawn next to it with the same texture: each vertex takes the half step of the nearest moved vertex.
     Its points on the range's edge are then only roughly right, and a crack can open beside it; the previous
     tick's fan that found no partner either is drawn as well, moved on the same way and also as a filler behind
     everything, and covers the crack from the other side. */
#define MV_CELL 16
#define MV_W 128                           /* cells: window x and y from -512 to 1536 */
#define FH_N 16384
#define CH_N 131072
#define FILL_MAX 4096
#define FILL_Z (1.0f / 4096.0f)             /* a filler's depth: behind everything the tick draws */
static int *mv_head, *mv_next, *mv_run, *mv_prev;
static struct fh { int x, y, run, k; } *fh, *ch;      /* fan corners of the previous tick; its moved cell vertices */
static u8 *fused;
static graw *fillv;
static int *fillrun;

static int mv_cell(float x, float y)
{
    int cx = (int)((x + 512.0f) * (1.0f / MV_CELL)), cy = (int)((y + 512.0f) * (1.0f / MV_CELL));
    if (cx < 0 || cy < 0 || cx >= MV_W || cy >= MV_W)
        return -1;
    return cy * MV_W + cx;
}

static int sane(const dw2_gpu_vertex *v)
{
    return v->x > -1024.0f && v->x < 2048.0f && v->y > -1024.0f && v->y < 2048.0f;
}

static int fix4(float v) { return (int)(v * 16.0f + (v < 0 ? -0.5f : 0.5f)); }
static u32 fh_slot(int x, int y) { return ((u32)x * 0x9e3779b1u ^ (u32)y * 0x85ebca6bu) >> 18; }

/* Which vertices of a run a tick really placed: those of a triangle (or sprite) it drew. The programs mark a
   triangle that lies outside the view "do not draw" and leave its vertices wherever the arithmetic put them, behind
   the camera included; such a position says nothing about where the vertex was. */
static void g_placed(const grun *r, const graw *v, u8 *ok)
{
    int n = r->n, k;
    __builtin_memset(ok, 0, (unsigned int)n);
    switch (r->type) {
    case 3: for (k = 2; k < n; k += 3) if (v[k].kick) ok[k] = ok[k - 1] = ok[k - 2] = 1; break;
    case 4: for (k = 2; k < n; k++) if (v[k].kick) ok[k] = ok[k - 1] = ok[k - 2] = 1; break;
    case 5: for (k = 2; k < n; k++) if (v[k].kick) ok[k] = ok[k - 1] = ok[0] = 1; break;
    case 6: for (k = 1; k < n; k += 2) if (v[k].kick) ok[k] = ok[k - 1] = 1; break;
    default: __builtin_memset(ok, 1, (unsigned int)n); break;
    }
}

/* How far from the previous tick (0) to this one (1) the in-between picture being drawn is: a half with one
   such picture a tick (120 pictures a second), a third and two thirds with two, and so on; and the target it is
   drawn to (each in-between picture of a tick has its own, since they are shown one after the other while the
   next tick is already being drawn). */
static float g_frac = 0.5f;
static int g_ic_id = ID_IC;
static const int g_ic_ids[3] = { ID_IC, 10, 11 };

static u32 mix8f(u32 a, u32 b, float t)
{
    u32 o = 0;
    int k;
    for (k = 0; k < 32; k += 8) {
        float x = (float)((a >> k) & 255), y = (float)((b >> k) & 255);
        o |= (u32)(int)(x + (y - x) * t + 0.5f) << k;
    }
    return o;
}

/* vertex b's place on the way from a (g_frac of it) */
static void g_half(graw *o, const graw *a, const graw *b)
{
    float ua = a->v.s / a->v.q, va = a->v.t / a->v.q, ub = b->v.s / b->v.q, vb = b->v.t / b->v.q, du = ub - ua, dv = vb - va;
    float t = g_frac;
    o->v.x = a->v.x + (b->v.x - a->v.x) * t;
    o->v.y = a->v.y + (b->v.y - a->v.y) * t;
    o->v.z = a->v.z + (b->v.z - a->v.z) * t;
    o->v.rgba = t == 0.5f ? mix8(a->v.rgba, b->v.rgba) : mix8f(a->v.rgba, b->v.rgba, t);
    o->v.f = a->v.f + (b->v.f - a->v.f) * t;
    /* texture coordinates glide; a jump (another cell of a sheet, a digit) does not */
    if (du < 3.0f && du > -3.0f && dv < 3.0f && dv > -3.0f) {
        o->v.s = a->v.s + (b->v.s - a->v.s) * t;
        o->v.t = a->v.t + (b->v.t - a->v.t) * t;
        o->v.q = a->v.q + (b->v.q - a->v.q) * t;
    }
}

static void g_replay(int ti)
{
    static u8 *pa, *pb;
    static int tint = -1;                   /* DW2_BETWEENTINT=1 (debug): runs without a partner red, with a dropped
                                               pairing blue */
    int cur = g_side, prev = g_side ^ 1, i, k, nv, nc = g_nrun[cur], extras = 0, nfill = 0;
    graw q[3];
    gtgt *t = &gt[ti];
    const graw *B = g_raws[cur], *A = g_raws[prev];
    if (!mv_head) {
        mv_head = dw2_big_alloc(MV_W * MV_W * sizeof(int));
        mv_next = dw2_big_alloc(RAW_MAX * sizeof(int));
        mv_run = dw2_big_alloc(RAW_MAX * sizeof(int));
        mv_prev = dw2_big_alloc(RAW_MAX * sizeof(int));
        fh = dw2_big_alloc(FH_N * sizeof *fh);
        ch = dw2_big_alloc(CH_N * sizeof *ch);
        fused = dw2_big_alloc(RUN_MAX);
        fillv = dw2_big_alloc(FILL_MAX * 3 * sizeof *fillv);
        fillrun = dw2_big_alloc(FILL_MAX * sizeof(int));
        pa = dw2_big_alloc(RAW_MAX);
        pb = dw2_big_alloc(RAW_MAX);
    }
    if (tint < 0)
        tint = getenv("DW2_BETWEENTINT") != 0;
    g_bg = 1;                               /* (the same pieces are the background again) */
    g_bg_drawn = 0;
    g_bars_black = 0;
    g_ic_src = ti;
    __builtin_memset(mv_head, 0xff, MV_W * MV_W * sizeof(int));
    __builtin_memset(ch, 0xff, CH_N * sizeof *ch);
    __builtin_memset(fused, 0, RUN_MAX);
    gpu->target(g_ic_id, t->w, t->h, g_ymul, 0);
    gpu->target(ID_IZ, t->w, t->h, g_ymul, 1);
    /* the paired runs: their vertices halfway, and where each moved vertex is, for the others */
    for (i = 0; i < nc; i++) {
        grun *r = &g_runs[cur][i];
        const graw *b = B + r->first, *a;
        graw *o = g_lerp + r->first;
        float gx = 0, gy = 0, dev = 0, x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f, ext;
        int cnt = 0;
        if (r->st.target != ti || r->n <= 0)
            continue;
        __builtin_memcpy(o, b, (unsigned int)r->n * sizeof *o);
        if (r->match < 0)
            continue;
        a = A + g_runs[prev][r->match].first;
        g_placed(&g_runs[prev][r->match], a, pa);
        g_placed(r, b, pb);
        for (k = 0; k < r->n; k++)
            if (pa[k] && pb[k] && sane(&a[k].v) && sane(&b[k].v)) {     /* placed by both ticks */
                gx += b[k].v.x - a[k].v.x; gy += b[k].v.y - a[k].v.y;
                if (b[k].v.x < x0) x0 = b[k].v.x;
                if (b[k].v.x > x1) x1 = b[k].v.x;
                if (b[k].v.y < y0) y0 = b[k].v.y;
                if (b[k].v.y > y1) y1 = b[k].v.y;
                cnt++;
            }
        if (!cnt) {
            r->match = -1;
            continue;
        }
        gx /= (float)cnt; gy /= (float)cnt;
        for (k = 0; k < r->n; k++)
            if (pa[k] && pb[k] && sane(&a[k].v) && sane(&b[k].v)) {
                float ex = b[k].v.x - a[k].v.x - gx, ey = b[k].v.y - a[k].v.y - gy;
                if (ex < 0) ex = -ex;
                if (ey < 0) ey = -ey;
                if (ex > dev) dev = ex;
                if (ey > dev) dev = ey;
            }
        ext = x1 - x0 > y1 - y0 ? x1 - x0 : y1 - y0;
        if (dev > 6.0f + 0.3f * ext) {      /* not one thing moving: no partner after all */
            r->match = -2;
            g_stats[6]++;
            continue;
        }
        for (k = 0; k < r->n; k++) {
            int both = pa[k] && pb[k] && sane(&a[k].v) && sane(&b[k].v), c;
            if (!both) {
                float ex = b[k].v.x - a[k].v.x - gx, ey = b[k].v.y - a[k].v.y - gy;
                int near = sane(&a[k].v) && sane(&b[k].v) && ex < 12.0f && ex > -12.0f && ey < 12.0f && ey > -12.0f;
                if (pa[k] && !pb[k] && sane(&a[k].v) && !near) {
                    /* only the tick before drew with it (now it is outside the range): on from where it was */
                    u32 kick = o[k].kick;
                    o[k] = a[k];
                    o[k].kick = kick;
                    o[k].v.x += gx * g_frac;
                    o[k].v.y += gy * g_frac;
                    continue;
                }
                if (!near)
                    continue;               /* placed by this tick alone, or by neither: as this tick has it */
            }
            g_half(&o[k], &a[k], &b[k]);
            c = mv_cell(b[k].v.x, b[k].v.y);
            if (c >= 0 && both) {
                mv_next[r->first + k] = mv_head[c];
                mv_head[c] = r->first + k;
                mv_run[r->first + k] = i;
                mv_prev[r->first + k] = (int)(a - A) + k;
                {   /* and by where the previous tick had it */
                    int x = fix4(a[k].v.x), y = fix4(a[k].v.y), tries;
                    u32 h = (((u32)x * 0x9e3779b1u) ^ ((u32)y * 0x85ebca6bu)) >> 15;
                    for (tries = 0; tries < 8 && ch[h].run >= 0; tries++)
                        h = (h + 1) & (CH_N - 1);
                    if (ch[h].run < 0) {
                        ch[h].x = x; ch[h].y = y; ch[h].run = i; ch[h].k = r->first + k;
                    }
                }
            }
        }
        if (r->type == 3 || r->type == 4)   /* a triangle only the tick before drew (the clipper has it now) */
            for (k = 2; k < r->n; k += r->type == 3 ? 3 : 1)
                if (a[k].kick && !b[k].kick && pa[k] && pa[k - 1] && pa[k - 2] && nfill < FILL_MAX) {
                    fillrun[nfill] = i;
                    fillv[nfill * 3] = o[k - 2]; fillv[nfill * 3 + 1] = o[k - 1]; fillv[nfill * 3 + 2] = o[k];
                    nfill++;
                }
    }
    /* the previous tick's fans, by their corners */
    __builtin_memset(fh, 0xff, FH_N * sizeof *fh);
    for (i = 0; i < g_nrun[prev]; i++) {
        const grun *r = &g_runs[prev][i];
        if (r->type != 5 || r->n > 16)
            continue;
        for (k = 0; k < r->n; k++) {
            int x = fix4(A[r->first + k].v.x), y = fix4(A[r->first + k].v.y), tries;
            u32 h = fh_slot(x, y);
            for (tries = 0; tries < 16 && fh[h].run >= 0; tries++)
                h = (h + 1) & (FH_N - 1);
            if (fh[h].run < 0) {
                fh[h].x = x; fh[h].y = y; fh[h].run = i; fh[h].k = k;
            }
        }
    }
    /* this tick's fans: their partners */
    for (i = 0; i < nc; i++) {
        grun *r = &g_runs[cur][i];
        const graw *b = B + r->first;
        graw *o = g_lerp + r->first;
        if (r->st.target != ti || r->n <= 0)
            continue;
        if (r->match < 0 && r->type == 5 && r->n <= 16) {
            int partner = -1, clash = 0;
            for (k = 0; k < r->n && !clash; k++) {
                int c = mv_cell(b[k].v.x, b[k].v.y), j, x, y, tries;
                u32 h;
                if (c < 0)
                    continue;
                {
                    int looked = 0;
                    for (j = mv_head[c]; j >= 0 && looked < 4096; j = mv_next[j], looked++)
                        if (B[j].v.x == b[k].v.x && B[j].v.y == b[k].v.y && g_runs[cur][mv_run[j]].st.texkey == r->st.texkey)
                            break;
                    if (looked >= 4096)
                        j = -1;
                }
                if (j < 0)
                    continue;               /* not a corner of the cell: a point on the range's edge */
                x = fix4(A[mv_prev[j]].v.x); y = fix4(A[mv_prev[j]].v.y);
                h = fh_slot(x, y);
                for (tries = 0; tries < 16 && fh[h].run >= 0; tries++, h = (h + 1) & (FH_N - 1))
                    if (fh[h].x == x && fh[h].y == y && fh[h].k == k && g_runs[prev][fh[h].run].n == r->n &&
                        g_runs[prev][fh[h].run].st.texkey == r->st.texkey) {
                        if (partner >= 0 && partner != fh[h].run)
                            clash = 1;
                        partner = fh[h].run;
                        break;
                    }
            }
            if (partner >= 0 && !clash) {
                const graw *a = A + g_runs[prev][partner].first;
                for (k = 0; k < r->n; k++)
                    if (sane(&a[k].v) && sane(&b[k].v))
                        g_half(&o[k], &a[k], &b[k]);
                r->match = -3;
                fused[partner] = 1;
            }
        }
    }
    /* the others, then everything in the tick's order */
    for (i = 0; i < nc; i++) {
        grun *r = &g_runs[cur][i];
        const graw *b = B + r->first;
        graw *o = g_lerp + r->first;
        gstate st;
        if (r->st.target != ti || r->n <= 0)
            continue;
        if (tint && r->match < 0 && r->st.texture >= 0)     /* red: no partner (a fan), purple: no partner (other),
                                                               blue: pairing dropped, yellow: a paired fan */
            for (k = 0; k < r->n; k++)
                o[k].v.rgba = (o[k].v.rgba & 0xff000000u) | (r->match == -2 ? 0xff2020u : r->match == -3 ? 0x20ffffu :
                                                             r->type == 5 ? 0x2020ffu : 0xff20ffu);
        if (r->match < 0 && r->match != -3 && r->st.texture >= 0)
            for (k = 0; k < r->n; k++) {
                float best = 24.0f * 24.0f;
                int c = mv_cell(b[k].v.x, b[k].v.y), pick = -1, cx, cy, j;
                if (c < 0)
                    continue;
                for (cy = -1; cy <= 1; cy++)
                    for (cx = -1; cx <= 1; cx++) {
                        int cc = c + cy * MV_W + cx;
                        if (cc < 0 || cc >= MV_W * MV_W)
                            continue;
                        int looked = 0;
                        /* (far ground packs thousands of vertices into a cell: the first few will do) */
                        for (j = mv_head[cc]; j >= 0 && looked < 24; j = mv_next[j], looked++) {
                            float dx = B[j].v.x - b[k].v.x, dy = B[j].v.y - b[k].v.y, d = dx * dx + dy * dy;
                            if (d < best && g_runs[cur][mv_run[j]].st.texkey == r->st.texkey) {
                                best = d;
                                pick = j;
                            }
                        }
                    }
                if (pick >= 0) {
                    o[k].v.x += g_lerp[pick].v.x - B[pick].v.x;
                    o[k].v.y += g_lerp[pick].v.y - B[pick].v.y;
                }
            }
        st = r->st;
        st.target = g_ic_id;
        if (st.ztarget >= 0)
            st.ztarget = ID_IZ;
        nv = 0;
        for (k = 0; k < r->n; k++)
            g_step(&st, r->type, q, &nv, &o[k]);
        if (!extras) {                      /* after the tick's first run (it clears the buffer): the previous
                                               tick's fans that found no partner */
            int j;
            extras = 1;
            for (j = 0; j < g_nrun[prev]; j++) {
                const grun *pr = &g_runs[prev][j];
                const graw *a = A + pr->first;
                graw f[16];
                float mx = 0, my = 0;
                int tex = -1, got = 0, slot[16];
                if (pr->type != 5 || pr->n > 16 || pr->n < 3 || fused[j] || pr->st.skip)
                    continue;
                for (k = 0; k < pr->n; k++) {
                    int x = fix4(a[k].v.x), y = fix4(a[k].v.y), tries;
                    u32 h = (((u32)x * 0x9e3779b1u) ^ ((u32)y * 0x85ebca6bu)) >> 15;
                    slot[k] = -1;
                    for (tries = 0; tries < 8 && ch[h].run >= 0; tries++, h = (h + 1) & (CH_N - 1))
                        if (ch[h].x == x && ch[h].y == y && g_runs[cur][ch[h].run].st.texkey == pr->st.texkey) {
                            slot[k] = ch[h].k;
                            break;
                        }
                    if (slot[k] >= 0 && !got) {
                        got = 1;
                        tex = g_runs[cur][mv_run[slot[k]]].st.texture;
                        mx = g_lerp[slot[k]].v.x - a[k].v.x;
                        my = g_lerp[slot[k]].v.y - a[k].v.y;
                    }
                }
                if (!got)
                    continue;               /* no corner in a cell that is drawn now: nothing to hold on to */
                for (k = 0; k < pr->n; k++) {
                    f[k] = a[k];
                    if (slot[k] >= 0) {
                        f[k].v.x = g_lerp[slot[k]].v.x; f[k].v.y = g_lerp[slot[k]].v.y; f[k].v.z = g_lerp[slot[k]].v.z;
                    } else {
                        f[k].v.x += mx; f[k].v.y += my;
                    }
                    f[k].v.z *= FILL_Z;
                    if (tint)
                        f[k].v.rgba = (f[k].v.rgba & 0xff000000u) | 0x20ff20u;
                }
                st = pr->st;
                st.target = g_ic_id;
                if (st.ztarget >= 0)
                    st.ztarget = ID_IZ;
                st.texture = tex;
                nv = 0;
                for (k = 0; k < pr->n; k++)
                    g_step(&st, 5, q, &nv, &f[k]);
            }
            for (j = 0; j < nfill; j++) {
                st = g_runs[cur][fillrun[j]].st;
                st.target = g_ic_id;
                if (st.ztarget >= 0)
                    st.ztarget = ID_IZ;
                nv = 0;
                for (k = 0; k < 3; k++) {
                    graw v = fillv[j * 3 + k];
                    v.v.z *= FILL_Z;
                    v.kick = k == 2;
                    if (tint)
                        v.v.rgba = (v.v.rgba & 0xff000000u) | 0x20ff20u;
                    g_step(&st, 3, q, &nv, &v);
                }
            }
        }
    }
    g_flush();
    g_stats[5]++;
}

/* an in-between picture needs the previous tick's primitives and a tick that starts by clearing the buffer */
static int g_can_between(int ti, int w, int h)
{
    int cur = g_side, prev = g_side ^ 1, i;
    if (!g_gpu_frame[prev] || g_over[cur] || g_over[prev] || !g_nrun[prev])
        return 0;
    for (i = 0; i < g_nrun[cur]; i++) {
        const grun *r = &g_runs[cur][i];
        const graw *v = g_raws[cur] + r->first;
        if (r->st.target != ti)
            continue;
        return r->type == 6 && r->n >= 2 && !(r->st.blend >> 16) && !(r->st.flags & DW2_GPU_ATE) && !r->st.skip &&
               v[0].v.x <= 0.0f && v[0].v.y <= 0.0f && v[1].v.x >= (float)w && v[1].v.y >= (float)h;
    }
    return 0;
}

/* ---------------------------------------------------------------- the picture that turns grey

   In the opening's eighth scene the picture stops and loses its colour: CGrayOut fetches the frame buffer
   (sceGsExecStoreImage), moves every pixel's red and blue two steps toward its green each frame, and loads the
   result back into the buffer on show. Through GS memory that is the PS2's 640 x 224 again, in a sequence drawn
   at the internal resolution. Here the host keeps the picture as it drew it (texture_copy) and draws it back
   through the same arithmetic in its shader (DW2_GPU_GRAY). No game code is involved: the fetch of a whole
   frame buffer while the opening runs is the start (gs.c dw2_gs_store_image, gray_take), and each load of the
   picture's upper part into a buffer after that is a step (gpu_xfer); the loads themselves reach GS memory only. */
#define GRAY_MARK 0x44573248u
static int g_gray_h;

static void g_gray(u32 op, u32 level, u32 base)
{
    int i, ti = -1;
    for (i = 0; i < GT_N; i++)
        if (gt[i].used && !gt[i].depth && gt[i].bp == base && gt[i].psm == PSMCT32)
            ti = i;
    g_flush();
    if (op == 0) {                          /* keep the picture of the buffer at `base` */
        g_gray_have = 0;
        if (!gpu_on)
            return;                         /* (the software GS draws: the game's own loading of the picture stands) */
        if (dw2_host->version < 10 || !gpu->texture_copy || ti < 0 || !(gt[ti].dirty || gt[ti].live)) {
            char tl[100];
            snprintf(tl, sizeof tl, "block %x: host version %u, target %d", base, dw2_host->version, ti);
            dw2_log("gs gpu: the picture to turn grey is not the renderer's: ", tl);
            return;
        }
        if (gt[ti].stale)
            gt_upload(ti);
        if (g_gray_tex < 0) {
            __builtin_memset(g_px, 0, 1024u * 256u * 4u);
            g_gray_tex = gpu->texture(-1, 1024, 256, g_px);
        }
        g_gray_w = gt[ti].w; g_gray_h = gt[ti].h; g_gray_bw = (int)gt[ti].bw;
        gpu->texture_copy(g_gray_tex, 0, 0, g_gray_w, g_gray_h, ti, 0, 0, 0);
        g_gray_have = 1;
        g_gray_steps = 0;
        return;
    }
    if (!g_gray_have || !gpu_on)
        return;
    {                                       /* draw it into the buffer at `base`, `level` steps greyer */
        gstate bs;
        dw2_gpu_vertex *b;
        int k;
        if (ti < 0)
            ti = gt_get(base, (u32)g_gray_bw, PSMCT32, 0, g_gray_h);
        if (gt[ti].stale)
            gt[ti].stale = 0;               /* (all of it is drawn over) */
        __builtin_memset(&bs, 0, sizeof bs);
        bs.target = ti; bs.ztarget = -1; bs.texture = g_gray_tex;
        bs.flags = DW2_GPU_TME | DW2_GPU_FST | 1u << DW2_GPU_TFX_SHIFT | DW2_GPU_TCC | DW2_GPU_GRAY |
                   1u << DW2_GPU_WMS_SHIFT | 1u << DW2_GPU_WMT_SHIFT;
        bs.aref = (int)(level > 255 ? 255 : level);
        bs.wmask = 15;
        bs.sc[0] = 0; bs.sc[1] = 0; bs.sc[2] = gt[ti].w - 1; bs.sc[3] = gt[ti].h - 1;
        bs.tw = 1024; bs.th = 256;
        bs.zscale = 1.0f; bs.zmax = 0xffffffffu;
        if (g_wide)
            g_bg_bars(&bs, 0.0f);
        g_flush();
        gb_st = bs;
        b = gb_v;
        for (k = 0; k < 6; k++) {
            static const u8 cx[6] = { 0, 1, 0, 1, 1, 0 }, cy[6] = { 0, 0, 1, 0, 1, 1 };
            b[k].x = cx[k] ? (float)g_gray_w : 0.0f;
            b[k].y = cy[k] ? (float)g_gray_h : 0.0f;
            b[k].z = 0.0f;
            b[k].rgba = 0x80808080u;
            b[k].s = b[k].x; b[k].t = b[k].y; b[k].q = 1.0f; b[k].f = 0.0f;
        }
        gb_n = 6;
        g_flush();
        gt[ti].dirty = gt[ti].live = 1;
        gt[ti].gen++;
        g_over[g_side] = 1;                 /* (nothing to put between this picture and the last) */
    }
}

/* ---------------------------------------------------------------- frames */

unsigned int dw2_gs_show_us[2];            /* how long the host took to show the last two pictures (DW2_OPENINGLOG) */

/* the pictures of the tick before that are due (now: no more waiting; of those left only the last is shown, the
   tick's own) */
static void gpu_pending(int now)
{
    while (g_pend_at < g_npend && (now || dw2_now_us() >= g_pend[g_pend_at].due)) {
        int k = g_pend_at++;
        if (!dw2_gs_present_hold && (!now || k == g_npend - 1))
            gpu->show(g_pend[k].id, g_pend[k].x, g_pend[k].y, g_pend[k].w, g_pend[k].h);
    }
}

static void pend_add(int id, int x, int y, int w, int h, long long due)
{
    if (g_npend < PEND_MAX) {
        g_pend[g_npend].id = id; g_pend[g_npend].x = x; g_pend[g_npend].y = y; g_pend[g_npend].w = w; g_pend[g_npend].h = h;
        g_pend[g_npend++].due = due;
    }
}

static volatile int g_opening_over;        /* dw2_pc_opening(0): its textures can go (the GS thread frees them) */
static void gpu_tick_end(int was_gpu)
{
    int i;
    if (g_opening_over && --g_opening_over == 0) {
        /* The opening has ended (three ticks ago: nothing drawn with them is on its way any more): the textures
           kept by content (up to 512 of them), the copies of its buffers at the internal resolution and the
           picture it turned grey are a few hundred megabytes on the host that the game after it has no use for. */
        for (i = 0; i < GCC_N; i++)
            if (gcc[i].handle >= 0) {
                g_free_later(gcc[i].handle);
                gcc[i].handle = -1;
            }
        for (i = 0; i < GTC_N; i++)
            if (gtc[i].handle >= 0 && gtc[i].tsrc) {
                g_free_later(gtc[i].handle);
                gtc[i].handle = -1;
                gtc[i].valid = 0;
                gtc[i].tsrc = 0;
            }
        if (g_gray_tex >= 0) {
            g_free_later(g_gray_tex);
            g_gray_tex = -1;
        }
        g_gray_have = 0;
        g_dirty = 1;
    }
    for (i = 0; i < g_nfree; i++)
        gpu->texture_free(g_free[i]);
    g_nfree = 0;
    g_gpu_frame[g_side] = was_gpu;
    g_side ^= 1;
    g_nrun[g_side] = g_nraw[g_side] = g_over[g_side] = g_nref[g_side] = 0;
    g_ref = -1;
    g_run = 0;
    g_tick++;
    g_dirty = 1;
}

/* the user's renderer setting: checked between frames */
/* The attract opening. RunOpening (PC guard) says when it runs: its own VU1 programs sit at the addresses of the
   battle's, so the native versions of those are off meanwhile (vu.c). It is drawn like everything else, by the
   renderer the settings name. DW2_OPENING_SOFT=1 has the software GS draw it whatever the setting, at the PS2's
   resolution in the same window (how it was first shown, before the GPU path knew buffers as textures). */
static unsigned int opening_steps[2];      /* steps of the opening without their picture, and with */
void dw2_pc_opening_step(int drawn)        /* RunOpening (PC guard) */
{
    /* DW2_OPENINGLOG=1: for each step that had to go without its picture, what the picture before it took (the
       time since the step before, VIF1's and the GS thread's share) */
    extern unsigned int dw2_times[8];
    static int on = -1;
    static long long last;
    extern unsigned int dw2_sync_last[6], dw2_vif1_chain[2], dw2_gs_show_us[2];
    static unsigned int lv, lg, pv, pg, pw, lines, hist[16], seen;
    opening_steps[drawn != 0]++;
    if (on < 0)
        on = getenv("DW2_OPENINGLOG") != 0;
    if (on) {
        long long now = dw2_now_us();
        if (!drawn && lines++ < 400) {
            char line[200];
            snprintf(line, sizeof line, "step %u: VIF1 began %u us before the wait and took %u, the wait %u (for the transfer %u), all %u; the last pictures took %u and %u us to show",
                     opening_steps[0] + opening_steps[1], dw2_sync_last[0], dw2_sync_last[1], dw2_sync_last[2], dw2_sync_last[5], dw2_sync_last[3],
                     dw2_gs_show_us[0], dw2_gs_show_us[1]);
            dw2_log("opening: caught up ", line);
        }

        if (dw2_vif1_chain[0] != seen) {    /* each VIF1 transfer once: how long they take, in 2 ms classes */
            seen = dw2_vif1_chain[0];
            hist[dw2_vif1_chain[1] / 2000 > 15 ? 15 : dw2_vif1_chain[1] / 2000]++;
            if ((opening_steps[0] + opening_steps[1]) % 600 == 0) {
                char line[160];
                snprintf(line, sizeof line, "%u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u", hist[0], hist[1], hist[2], hist[3], hist[4],
                         hist[5], hist[6], hist[7], hist[8], hist[9], hist[10], hist[11], hist[12], hist[13], hist[14], hist[15]);
                dw2_log("opening: VIF1 transfers by length, 2 ms a class: ", line);
                __builtin_memset(hist, 0, sizeof hist);
            }
        }
        pw = (unsigned int)(now - last); pv = dw2_times[0] - lv; pg = dw2_times[2] - lg;
        last = now; lv = dw2_times[0]; lg = dw2_times[2];
    }
}
volatile int dw2_gs_soft_only;
volatile int dw2_opening_runs;             /* (vu.c: the battle's native VU1 routines are off meanwhile) */
void dw2_pc_opening(int on)
{
    dw2_opening_runs = on;
    g_gray_have = 0;
    if (!on)
        g_opening_over = 3;
    {   /* a check that the opening returns with everything it allocated freed (ps2mem.c; it frees nothing) */
        unsigned int dw2_heap_span(int on, int report);
        dw2_heap_span(on, getenv("DW2_HEAPSPAN") != 0);
    }
    dw2_gs_soft_only = 0;                   /* (DW2_OPENING_SOFT went with the software GS) */
    dw2_log(on ? (dw2_gs_soft_only ? "the attract opening starts (DW2_OPENING_SOFT: the software GS draws it)" : "the attract opening starts")
               : "the attract opening has ended", 0);
    {   /* how it went: the opening is made for one step a vertical blank (its music lasts as long as its steps) */
        extern unsigned int dw2_sync_stats[4], dw2_times[8];
        static unsigned int s0[4], t0[8], vc0[2];
        static unsigned long long tsc0;
        static long long began;
        if (!on && began) {
            char line[200];
            unsigned int blanks = dw2_times[7] - t0[7];
            snprintf(line, sizeof line, "%u steps (%u of them without their picture) in %u vertical blanks, %u ms; waiting for the paths %u ms, between the waits %u and %u ms, VIF1 %u ms, GS %u ms",
                     opening_steps[0] + opening_steps[1], opening_steps[0], blanks, (unsigned int)((dw2_now_us() - began) / 1000), (dw2_sync_stats[1] - s0[1]) / 1000,
                     (dw2_sync_stats[2] - s0[2]) / 1000, (dw2_sync_stats[3] - s0[3]) / 1000, (dw2_times[0] - t0[0]) / 1000, (dw2_times[2] - t0[2]) / 1000);
            dw2_log("the opening ran ", line);
            {
                extern unsigned int dw2_vu_counts[4];
                extern unsigned long long dw2_vu_cycles[4];
                extern int dw2_vu_cycles_on;
                snprintf(line, sizeof line, "%u VU1 program starts, %u checks of the program memory after uploads", dw2_vu_counts[1] - vc0[1], dw2_vu_counts[0] - vc0[0]);
                dw2_log("the opening ran ", line);
                if (dw2_vu_cycles_on) {
                    double per_ms = (double)(__builtin_ia32_rdtsc() - tsc0) / ((double)(dw2_now_us() - began) / 1000.0);
                    snprintf(line, sizeof line, "VIF1 data %u ms, of that VU1 programs %u ms, of that XGKICK %u ms", (unsigned int)((double)dw2_vu_cycles[2] / per_ms),
                             (unsigned int)((double)dw2_vu_cycles[0] / per_ms), (unsigned int)((double)dw2_vu_cycles[1] / per_ms));
                    dw2_log("the opening ran ", line);
                }
            }
        }
        opening_steps[0] = opening_steps[1] = 0;
        {
            extern unsigned int dw2_vu_counts[4];
            extern unsigned long long dw2_vu_cycles[4];
            extern int dw2_vu_cycles_on;
            vc0[0] = dw2_vu_counts[0]; vc0[1] = dw2_vu_counts[1];
            dw2_vu_cycles_on = getenv("DW2_OPENINGLOG") != 0;
            dw2_vu_cycles[0] = dw2_vu_cycles[1] = dw2_vu_cycles[2] = 0;
            tsc0 = __builtin_ia32_rdtsc();
        }
        __builtin_memcpy(s0, dw2_sync_stats, sizeof s0);
        __builtin_memcpy(t0, dw2_times, sizeof t0);
        began = dw2_now_us();
    }
}

static void gpu_mode(void)
{
    int want, i;
    if (!gpu)
        return;
    want = 1;                               /* (the GPU renderer always: the software one is gone, native plan step 6) */
    if (want == gpu_on)
        return;
    if (!want) {                            /* the software GS goes on from GS memory */
        g_flush();
        gpu_pending(1);
        for (i = 0; i < GT_N; i++)
            if (gt[i].used && !gt[i].depth && gt[i].dirty)
                gt_download(i, 0, 0, gt[i].w, gt[i].h);
        gpu_on = 0;
        tc_gen++;
        dw2_log("gs: the software renderer draws", 0);
    } else {                                /* GS memory is the picture so far */
        gs_sync();
        for (i = 0; i < GT_N; i++)
            if (gt[i].used && !gt[i].depth) {
                gt[i].dirty = 0;
                gt[i].live = 0;
                gt_stale(i, 0, 0, gt[i].w, gt[i].h);
            }
        for (i = 0; i < GTC_N; i++)
            gtc[i].valid = 0;
        g_dirty = g_newprim = 1;
        gpu_on = 1;
        dw2_log("gs: the GPU renderer draws", 0);
    }
}

/* A frame is finished (done_fbp: the buffer the drawing left, or -1: whatever the display shows). Shows it from
   the GPU's target and returns 1; returns 0 when the picture is in GS memory (nothing was drawn over what the game
   loaded there), for the software path to show. */
/* DW2_FRAMESHOTS=N[,N...]: the picture of the game's N-th finished frame (counted from the start, frames the game
   itself completed), as the target holds it at the GS's resolution, to frame-N.ppm in DW2_SHOTDIR or the current
   folder. With DW2_LOCKSTEP and DW2_FIXED_SEED two runs give the same frames, so their pictures can be compared
   pixel for pixel (tools/pc_port/shot_compare.py; docs/pc_port/NATIVE_PLAN.md, Step 0). */
static void g_frameshot(int ti, int x, int y, int w, int h)
{
    static char list[512];                  /* (a copy: the host's getenv hands out a buffer it reuses) */
    static int read;
    static unsigned int done;
    const char *p;
    unsigned int want, n = ++done;
    if (!read) {
        const char *e = getenv("DW2_FRAMESHOTS");
        int k;
        for (k = 0; e && e[k] && k < (int)sizeof list - 1; k++)
            list[k] = e[k];
        read = 1;
    }
    {   /* DW2_TICKSHOTS=T,...: the first frame finished at or after each tick T of the lockstep clock (platform.c,
           dw2_script_clock), named by T: two runs whose frames are counted differently still show the same moments */
        static unsigned int ticks[256], nticks, next, tread;
        if (!tread) {
            const char *e = getenv("DW2_TICKSHOTS"), *q = e;
            while (q && *q && nticks < 256) {
                unsigned int v = 0;
                while (*q >= '0' && *q <= '9')
                    v = v * 10 + (unsigned int)(*q++ - '0');
                ticks[nticks++] = v;
                while (*q && (*q < '0' || *q > '9'))
                    q++;
            }
            tread = 1;
        }
        if (nticks) {
            unsigned int t = dw2_gs_clock;
            if (next >= nticks || t < ticks[next])
                return;
            n = ticks[next++];
            while (next < nticks && ticks[next] <= t)
                next++;
            p = "";
            goto save;
        }
    }
    if (!list[0])                           /* no frames asked for: nothing saved */
        return;
    for (p = list; *p;) {
        want = 0;
        while (*p >= '0' && *p <= '9')
            want = want * 10 + (unsigned int)(*p++ - '0');
        while (*p && (*p < '0' || *p > '9'))
            p++;
        if (want == n)
            break;
        if (!*p)
            return;
    }
save:
    if (!p || w <= 0 || h <= 0 || w * h > 1024 * 1024)
        return;
    {
        static unsigned char *rgb;
        char path[400], head[40];
        const char *dir = getenv("DW2_SHOTDIR");
        int fd, k, hl, rows = h;      /* (a field target's rows are two of the picture's each: read as one) */
        if (!rgb)
            rgb = dw2_big_alloc(1024 * 1024 * 3);
        gpu->flush();
        gpu->read(ti, x, y, w, rows, g_px);
        for (k = 0; k < w * rows; k++) {
            rgb[k * 3] = (u8)g_px[k];
            rgb[k * 3 + 1] = (u8)(g_px[k] >> 8);
            rgb[k * 3 + 2] = (u8)(g_px[k] >> 16);
        }
        snprintf(path, sizeof path, "%s/frame-%u.ppm", dir ? dir : ".", n);
        fd = open(path, 0x241, 0644);
        if (fd < 0)
            return;
        hl = snprintf(head, sizeof head, "P6\n%d %d\n255\n", w, rows);
        write(fd, head, (unsigned int)hl);
        write(fd, rgb, (unsigned int)(w * rows * 3));
        close(fd);
    }
}

static int gpu_frame(int done_fbp)
{
    u64 pmode = DW2_REG64(0x12000000u);
    int circuit = (pmode & 2) ? 2 : 1, field = (DW2_REG64(0x12000020u) & 3) == 3, w, h, magh, i, ti = -1, shown = 0, fps;
    u64 fb = DW2_REG64(0x12000000u + (circuit == 2 ? 0x90 : 0x70)), disp = DW2_REG64(0x12000000u + (circuit == 2 ? 0xa0 : 0x80));
    u32 fbp = (done_fbp >= 0 ? (u32)done_fbp : bits(fb, 0, 9)) * 32, fbw = bits(fb, 9, 6);
    int dbx = (int)bits(fb, 32, 11), dby = (int)bits(fb, 43, 11);
    static unsigned int frames;
    magh = (int)bits(disp, 23, 4) + 1;
    w = (int)(bits(disp, 32, 12) + 1) / magh;
    h = (int)(bits(disp, 44, 11) + 1) / ((int)bits(disp, 27, 2) + 1);
    if (field) h /= 2;
    if (w > 640) w = 640;
    if (h > 512) h = 512;
    if (w <= 0 || h <= 0) { w = 640; h = 448; }
    g_flush();
    if ((field ? 2 : 1) != g_ymul) {
        g_ymul = field ? 2 : 1;
        for (i = 0; i < GT_N; i++)
            if (gt[i].used)
                gpu->target(i, gt[i].w, gt[i].h, g_ymul, gt[i].depth);
        g_dirty = 1;
    }
    for (i = 0; i < GT_N; i++)
        if (gt[i].used && !gt[i].depth && gt[i].bp == fbp && gt[i].bw == fbw)
            ti = i;
    if (ti >= 0 && gt[ti].live) {
        gtgt *t = &gt[ti];
        if (t->stale)
            gt_upload(ti);
        if (dbx + w > t->w) w = t->w - dbx;
        if (dby + h > t->h) h = t->h - dby;
        fps = gpu->option(DW2_OPT_FPS);
        gpu_pending(1);
        frames++;
        if (done_fbp >= 0)
            g_frameshot(ti, dbx, dby, w, h);
        if (done_fbp >= 0 && fps >= 120 && g_can_between(ti, w, h)) {
            /* n pictures a tick (the setting counts 60 a tick): n - 1 between the tick before and this one, each
               a step further, and this tick's own; shown a tick's n-th apart, the first at once */
            int n = fps / 60, j;
            long long now, step = DW2_FIELD_US_OF(DW2_PAL);
            if (n > 4) n = 4;
            step /= n;
            g_match(ti);
            g_npend = g_pend_at = 0;
            now = dw2_now_us();
            for (j = 1; j < n; j++) {
                g_frac = (float)j / (float)n;
                g_ic_id = g_ic_ids[j - 1];
                g_replay(ti);
                if (j == 1)
                    gpu->show(g_ic_id, dbx, dby, w, h);
                else
                    pend_add(g_ic_id, dbx, dby, w, h, now + (j - 1) * step);
            }
            pend_add(ti, dbx, dby, w, h, now + (n - 1) * step);
        } else if (fps > 30 || (frames & 1) || done_fbp < 0) {
            long long t0 = dw2_now_us();
            gpu->show(ti, dbx, dby, w, h);
            dw2_gs_show_us[1] = dw2_gs_show_us[0];
            dw2_gs_show_us[0] = (unsigned int)(dw2_now_us() - t0);
        } else {
            gpu->flush();
        }
        shown = 1;
    } else {
        gpu_pending(1);
        if (ti >= 0 && gt[ti].dirty)
            gt_download(ti, 0, 0, gt[ti].w, gt[ti].h);
    }
    if (done_fbp >= 0)
        gpu_tick_end(shown);
    {   /* DW2_GPUSTATS=1: a line every 600 frames */
        static int on = -1;
        static unsigned int last[8], n;
        if (on < 0) on = getenv("DW2_GPUSTATS") != 0;
        if (on && ++n % 600 == 0) {
            char tl[160];
            snprintf(tl, sizeof tl, "draws %u readbacks %u uploads %u decodes %u partial %u by content %u between %u unpaired %u (per 600 frames), runs %d vertices %d",
                     g_stats[0] - last[0], g_stats[1] - last[1], g_stats[2] - last[2], g_stats[3] - last[3], g_stats[4] - last[4],
                     g_stats[7] - last[7], g_stats[5] - last[5], g_stats[6] - last[6], g_nrun[g_side ^ 1], g_nraw[g_side ^ 1]);
            __builtin_memcpy(last, g_stats, sizeof last);
            dw2_log("gs gpu: ", tl);
        }
    }
    {   /* the textures' sources (Step 5): a line every 1800 frames */
        static unsigned int n;
        if (tn_mode() && ++n % 1800 == 0) {
            char tl[400], t2[200];
            tn_report(t2, sizeof t2);
            snprintf(tl, sizeof tl, "decodes from the table %u (with texels under another format's load %u), from the GS model: target pictures %u, "
                     "palettes or formats not in the table %u; checked texels %u (%u differ), palettes %u (%u differ); %s",
                     tn_stats[0], tn_stats[2], tn_stats[1], tn_stats[3], tn_stats[4], tn_stats[5], tn_stats[6], tn_stats[7], t2);
            dw2_log("textures: ", tl);
        }
    }
    g_wide = gpu_on && dw2_host->version >= 5 ? gpu->option(DW2_OPT_WIDE) : 0;   /* (the host changes it when it shows) */
    g_bg = 1;
    g_bg_drawn = 0;
    g_bars_black = 0;
    return shown;
}

/* GS memory must hold the display's picture (a frame dump) */
static void gpu_cpu_view(void)
{
    int i;
    g_flush();
    for (i = 0; i < GT_N; i++)
        if (gt[i].used && !gt[i].depth && gt[i].dirty)
            gt_download(i, 0, 0, gt[i].w, gt[i].h);
}

static void gpu_start(void)
{
    int i;
    if (!dw2_host || dw2_host->version < 3 || !dw2_host->gpu)
        return;
    gpu = dw2_host->gpu;
    g_own = dw2_big_alloc(16384);
    g_px = dw2_big_alloc(1024 * 1024 * 4);
    gb_v = dw2_big_alloc(GB_MAX * sizeof *gb_v);
    g_lerp = dw2_big_alloc(RAW_MAX * sizeof *g_lerp);
    for (i = 0; i < 2; i++) {
        g_refs[i] = dw2_big_alloc(REF_MAX * sizeof(gref));
        g_runs[i] = dw2_big_alloc(RUN_MAX * sizeof(grun));
        g_raws[i] = dw2_big_alloc(RAW_MAX * sizeof(graw));
    }
    for (i = 0; i < GTC_N; i++)
        gtc[i].handle = -1;
    for (i = 0; i < GCC_N; i++)
        gcc[i].handle = -1;
    gpu_on = gpu->option(DW2_OPT_RENDERER) != 0;
    dw2_log(gpu_on ? "gs: the GPU renderer draws" : "gs: the software renderer draws (the GPU renderer is there)", 0);
}
