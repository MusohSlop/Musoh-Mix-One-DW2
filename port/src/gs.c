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

/* ---------------------------------------------------------------- the game's buffer arithmetic

   The game names its buffers and textures by where they lie in the GS's 4 MB (a base in 256-byte blocks, a width in
   64 pixels, a format): the block a pixel of such a buffer lies in, as the GS counts blocks (pages of 32 blocks, the
   blocks of a page in the format's order), says which targets a load or a texture crosses (gs_gpu.h, own_mask). That
   arithmetic is the game's addressing, kept; there is no memory behind it. */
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

enum { PSMCT32 = 0x00, PSMCT24 = 0x01, PSMCT16 = 0x02, PSMCT16S = 0x0a, PSMT8 = 0x13, PSMT4 = 0x14,
       PSMT8H = 0x1b, PSMT4HL = 0x24, PSMT4HH = 0x2c, PSMZ32 = 0x30, PSMZ24 = 0x31, PSMZ16 = 0x32, PSMZ16S = 0x3a };

static const u8 (*block16_for(int psm))[4]
{
    return psm == PSMCT16S ? block16s : psm == PSMZ16 ? block16z : psm == PSMZ16S ? block16sz : block16;
}

/* the block (0 .. 16383) pixel (x, y) of a buffer at block bp, `bw` 64-pixel units wide, of format psm lies in */
static u32 blk_of(int psm, u32 bp, u32 bw, u32 x, u32 y)
{
    u32 page, blk, pw = bw >> 1;
    switch (psm) {
    case PSMT8:                                  /* pages of 128 x 64, blocks of 16 x 16 */
        page = (x >> 7) + (y >> 6) * (pw ? pw : 1);
        blk = block32[(y >> 4) & 3][(x >> 4) & 7];
        break;
    case PSMT4:                                  /* pages of 128 x 128, blocks of 32 x 16 */
        page = (x >> 7) + (y >> 7) * (pw ? pw : 1);
        blk = block16[(y >> 4) & 7][(x >> 5) & 3];
        break;
    case PSMCT16: case PSMCT16S: case PSMZ16: case PSMZ16S:   /* pages of 64 x 64, blocks of 16 x 8 */
        page = (x >> 6) + (y >> 6) * (bw ? bw : 1);
        blk = block16_for(psm)[(y >> 3) & 7][(x >> 4) & 3];
        break;
    default:                                     /* 32 and 24 bits (and 8H, 4HL, 4HH): pages of 64 x 32, blocks of 8 x 8 */
        page = (x >> 6) + (y >> 5) * (bw ? bw : 1);
        blk = psm == PSMZ32 || psm == PSMZ24 ? block32z[(y >> 3) & 3][(x >> 3) & 7] : block32[(y >> 3) & 3][(x >> 3) & 7];
        break;
    }
    return (bp + page * 32 + blk) & 0x3fff;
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

/* 16-bit colour to 32-bit (TEXA expansion) */
static u32 c16to32(u32 c, int aem, u32 ta0, u32 ta1)
{
    u32 r = (c & 31) << 3, g = ((c >> 5) & 31) << 3, b = ((c >> 10) & 31) << 3, a;
    if (aem && !(c & 0x7fff))
        a = 0;
    else
        a = (c & 0x8000) ? ta1 : ta0;
    return r | g << 8 | b << 16 | a << 24;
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
} rs;

unsigned int dw2_draw_stats[8];         /* primitives, transfers, unknown words, -, -, -, -, GIF data not read (render.c) */

static u32 bits(u64 v, int lo, int n) { return (u32)((v >> lo) & ((1ull << n) - 1)); }

static const rprim *cur_prim(void) { return rs.with_prim ? &rs.prim : &rs.prmode; }
static rsetup *cur_setup(void) { return &rs.c[cur_prim()->ctxt]; }
static u64 texa_key(void) { return (u64)rs.ta0 | (u64)rs.aem << 15 | (u64)rs.ta1 << 32; }
/* the texture's descriptor with how its texel is used (textures are kept apart by these too) */
static u64 tex_word(const rsetup *c) { return c->tex | (u64)c->tcc << 34 | (u64)c->tfx << 35; }

/* ---------------------------------------------------------------- texturing */

static int nofog, noz, notex;          /* DW2_NOFOG, DW2_NOZ, DW2_NOTEX: without fog, depth test, textures (debug) */
static void gs_sync(void) {}          /* (there are no raster threads to wait for) */
unsigned int dw2_vblanks(void);

/* the blocks a buffer of `bw` 64-pixel units, format psm, covers in its first `rows` rows */
static u32 area_blocks(u32 bw, int psm, u32 rows)
{
    u32 ph = (psm == PSMCT32 || psm == PSMCT24 || psm == PSMZ32 || psm == PSMZ24) ? 32u :
             (psm == PSMT4 || psm == PSMT4HL || psm == PSMT4HH) ? 128u : 64u;
    if (psm == PSMT8 || psm == PSMT4) bw = (bw + 1) / 2;   /* their pages are 128 pixels wide */
    return (bw ? bw : 1) * ((rows + ph - 1) / ph) * 32u;
}


#define RENDER_MARK 0x44573249u
enum { RC_DRAW = 1, RC_OBJECT = 2, RC_PIXELS = 4, RC_REF = 5, RC_STATE = 6, RC_SOURCE = 7, RC_TICK = 8, RC_GRAY = 9 };
static volatile unsigned int dw2_draw_clock;     /* the tick the drawing is of (dw2_draw_tick) */
static void frame_switch(u32 was, u32 now);
static void frame_out(int done_fbp, int to_file);
static void note_shown(void);
static long long presented_at;
static int is_shown(u32 fbp);
#include "dw2_render.h"
/* the screen the display shows (screen 1 while it is on, else screen 0), and whether each field is a whole picture
   (port/src/display.c) */
static const r_screen *shown_screen(void) { return &r_display_state.screen[r_display_state.on[1] ? 1 : 0]; }
static int shown_field(void) { return r_display_state.interlace && r_display_state.field_frames; }
/* the buffer shown and where in it, as one number (to see that it changed) */
static u64 disp_key(void)
{
    const r_screen *s = shown_screen();
    return (u64)s->base | (u64)s->width << 9 | (u64)s->format << 15 | (u64)s->x << 32 | (u64)s->y << 43;
}
extern volatile int dw2_draw_present_hold;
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
    g_load_end();                      /* (a load whose pixels did not all come: what came) */
    if (gpu)
        gpu_xfer();
    rs.xx = 0;
    rs.xy = 0;
    rs.xfer = dir == 0 && !g_xfer_drop && g_load.on;
    g_xfer_drop = 0;
    dw2_draw_stats[1]++;
}

/* the pixels of a load (32-bit words), for a load into a target's place (g_load): textures are the table's, from
   their loaders (port/src/texstore.c) */
static void xfer_data(const u32 *w, unsigned int nwords)
{
    u32 rw = rs.x.w, rh = rs.x.h;
    int bpp = psm_bits((int)rs.x.dpsm);
    unsigned int i;
    if (!rs.xfer || !rw)
        return;
    if (bpp == 24) {                   /* 24-bit: packed 3 bytes per pixel */
        const u8 *b = (const u8 *)w;
        for (i = 0; i + 3 <= nwords * 4 && rs.xy < (int)rh; i += 3) {
            g_load_pixel(rs.xy * (int)rw + rs.xx, b[i] | b[i + 1] << 8 | b[i + 2] << 16);
            if (++rs.xx >= (int)rw) { rs.xx = 0; rs.xy++; }
        }
    } else {
        int per = 32 / bpp;
        for (i = 0; i < nwords && rs.xy < (int)rh; i++) {
            int k;
            for (k = 0; k < per && rs.xy < (int)rh; k++) {
                g_load_pixel(rs.xy * (int)rw + rs.xx, bpp == 32 ? w[i] : (w[i] >> (k * bpp)) & ((1u << bpp) - 1));
                if (++rs.xx >= (int)rw) { rs.xx = 0; rs.xy++; }
            }
        }
    }
    if (rs.xy >= (int)rh) {
        rs.xfer = 0;
        g_load_end();
    }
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
        touched();
    }
    if (m->set & R_SET_REREAD)
        touched();
    if (m->set & R_SET_PALETTE) {             /* another palette and texel format for the texture */
        const u64 keep = (0x3full << 20) | (0x7ffffffull << 37);
        c->tex = (c->tex & ~keep) | (dw2_render_texture_word(m->palette) & keep);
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
    case R_ST_FINISH: break;                 /* the FINISH and SIGNAL events: nothing waits for them */
    case R_ST_SIGNAL: break;
    case R_ST_NOTHING: break;
    default:
        if (dw2_draw_stats[2]++ < 8) {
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
    case RC_SOURCE:                          /* what the draws are of (dw2_draw_source) */
        if (gpu_on)
            g_source(p[1], p[2]);
        return;
    case RC_TICK:                            /* dw2_draw_tick */
        dw2_draw_clock = p[1];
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
        if (dw2_draw_stats[3]++ < 4)
            dw2_log("gs: a quadword in the queue that is no command, passed over", 0);
    }
}

/* ---------------------------------------------------------------- the GS thread

   The EE sees a transfer end when its data has gone to the GS, not when the GS has drawn it. Every path puts
   its GIF data in a queue, and a GS thread draws from it in order (and writes the frame dumps), so DMA
   transfers and VU1 programs never wait for the rasterizer. dw2_draw_drain waits until the queue is empty. */

typedef unsigned long dw2_pthread_t;
int pthread_create(dw2_pthread_t *t, const void *attr, void *(*fn)(void *), void *arg);
int pthread_sigmask(int how, const void *set, void *old);
void dw2_draw_poll(void);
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
static volatile u64 vs_disp;                 /* the buffer shown at the blank (disp_key) */
static void vs_ask(void);
static long long presented_at;
static void note_shown(void);
static void frame_out(int done_fbp, int to_file);

#define QUEUE_QW (1u << 20)                 /* 16 MB of quadwords */
static u32 *queue;
static volatile u32 q_head, q_tail;
static volatile long long gs_busy_from;    /* when the GS thread began the chunk it is drawing, or 0 (dw2_draw_queue_state) */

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
        snprintf(tl, sizeof tl, "tick vb %u disp %x head %u tail %u", dw2_vblanks(), shown_screen()->base * 32,
                 queue ? q_head : 0, queue ? q_tail : 0);
        dw2_log("timeline: ", tl);
        if (!(dw2_vblanks() & 31)) {
            const r_display *d = &r_display_state;
            char rl[200];
            snprintf(rl, sizeof rl, "screens on %u %u, interlace %u frames %u; screen 1 buffer %x width %u at %u,%u, %u x %u "
                     "magnified %u", d->on[0], d->on[1], d->interlace, d->field_frames, d->screen[1].base * 32,
                     d->screen[1].width, d->screen[1].x, d->screen[1].y, d->screen[1].w + 1, d->screen[1].h + 1,
                     d->screen[1].magh + 1);
            dw2_log("timeline: ", rl);
        }
    }
    if (!on || !dw2_host || !dw2_host->present || !queue)
        return;
    vs_pos = q_head;
    vs_disp = disp_key();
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
    fb = disp_key();
    if (fb == vs_disp && now - vs_time < 4000)
        return;                              /* the game has not turned the display yet */
    vs_req = 0;
    presented_at = now;
    if (fb == last_fb && dw2_draw_stats[0] == last_prims && dw2_draw_stats[1] == last_xfers)
        return;                              /* the same buffer and nothing drawn since: the same picture */
    last_fb = fb;
    last_prims = dw2_draw_stats[0];
    last_xfers = dw2_draw_stats[1];
    note_shown();
    frame_out(-1, 0);
}

static volatile int view_req;               /* dw2_draw_store_image asks, the GS thread answers */
static struct { u32 bp, bw, psm; int x, y, w, h; u8 *dst; } view;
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
            dw2_draw_poll();                  /* frame dumps also while busy */
            continue;
        }
        vs_check();
        if (gpu_on)
            gpu_pending(0);
        if (view_req) {                     /* the game reads a buffer (dw2_draw_store_image): the GPU is this thread's */
            if (gpu_on)
                g_store(view.bp, view.bw, view.psm, view.x, view.y, view.w, view.h, view.dst);
            __sync_synchronize();
            view_req = 0;
        }
        if (++spins < SPINS / 4) {          /* (a turn here also looks at the display and at what is to be shown) */
            __asm__ volatile("pause");
            continue;
        }
        dw2_draw_poll();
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
    gpu_start();
    queue = dw2_big_alloc(QUEUE_QW * 16);
    pthread_create(&th, 0, gs_thread, 0);
}

/* (render.c, a send that is not played: where the GS thread is) */
void dw2_draw_queue_state(unsigned int *v)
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
void dw2_draw_source(unsigned int address, unsigned int qwc)
{
    u32 q[8] = { 0, 1, RENDER_MARK, 0, RC_SOURCE, address, qwc, 0 };
    if (!gpu)
        return;
    enqueue(q, 2);
}

/* The opening's picture that turns grey (gs_gpu.h, g_gray): the game has fetched the buffer at block `base`
   (dw2_draw_store_image); the host keeps its picture too. In the queue, so in order with the drawing. */
void dw2_draw_drain(void);
static void gray_take(u32 base)
{
    u32 q[8] = { 0, 1, RENDER_MARK, 0, RC_GRAY, base, 0, 0 };
    if (!gpu || !queue)
        return;
    enqueue(q, 2);
    dw2_draw_drain();
}

/* render.c: a send the game made at lockstep tick `tick` starts now; what it draws is of that tick (DW2_TICKSHOTS) */
void dw2_draw_tick(unsigned int tick)
{
    u32 q[8] = { 0, 1, RENDER_MARK, 0, RC_TICK, tick, 0, 0 };
    if (!queue)
        return;
    enqueue(q, 2);
}

void dw2_draw_drain(void)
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

/* A buffer's rectangle to the game (sceGsExecStoreImage, port/src/gslib.c), in the layout a local-to-host transfer
   delivers it (gs_gpu.h, g_store), once everything queued has been drawn: the opening's last picture is fetched so,
   to turn it grey. The GS thread reads it (view_req: the GPU is that thread's). */
void dw2_draw_store_image(unsigned int sbp, unsigned int sbw, unsigned int spsm, unsigned int x0, unsigned int y0,
                        unsigned int w, unsigned int h, unsigned char *dst)
{
    gs_start();
    dw2_draw_drain();
    {
        struct dw2_ts nap = { 0, 50000 };
        unsigned int spins = 0, waits = 0;
        view.bp = sbp; view.bw = sbw; view.psm = spsm; view.x = (int)x0; view.y = (int)y0; view.w = (int)w; view.h = (int)h;
        view.dst = dst;
        __sync_synchronize();
        view_req = 1;
        while (view_req && waits++ < 40000000u)
            relax(&spins, &nap);
    }
    if (dw2_opening_runs && x0 == 0 && y0 == 0 && w == 640 && spsm == PSMCT32)
        gray_take(sbp);                     /* (CGrayOut::GrayGetScene: a whole frame buffer) */
}

/* port/src/native_model.c, native_stage.c: what a native program computed, in the layout the vector unit left it
   for the drawing chip; `name` and `size` stand for it where the GPU renderer pairs what two ticks drew. Read into
   the renderer's draws (port/src/render.c, dw2_native_draw); what that reader does not know is not drawn. */
int dw2_native_draw(const u32 *qw, u32 n, u32 name, u32 size);
void dw2_draw_native(const u32 *qw, unsigned int n, unsigned int name, unsigned int size)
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
void dw2_draw_vsync(void)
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
    u32 f = shown_screen()->base + 1;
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
volatile int dw2_draw_present_hold;           /* a movie owns the window (movie.c): the GS shows nothing */

static void frame_switch(u32 was, u32 now)
{
    int to_host = dw2_host && dw2_host->present && !dw2_draw_present_hold;
    if (tl_on()) {
        char tl[100];
        snprintf(tl, sizeof tl, "turn %x -> %x at +%d us, disp %x, head %u tail %u", was * 32, now * 32,
                 (int)(dw2_now_us() - tl_tick), shown_screen()->base * 32, q_head, q_tail);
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

void dw2_draw_poll(void)
{
    if (dw2_host && dw2_host->present && !dw2_draw_present_hold) {    /* a scene that draws into the buffer it shows */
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

/* the display to the host's window (gs_gpu.h, gpu_frame: the buffer done_fbp, in 2048-pixel units, or the one the
   display registers name), or to a PNG (to_file: DW2_FRAMES) */
static void frame_out(int done_fbp, int to_file)
{
    static u8 *rgb;
    int w, rows;
    char path[512];
    const char *dir;
    if (!gpu)
        return;
    if (!to_file) {
        gpu_mode();
        if (gpu_on)
            gpu_frame(done_fbp);
        return;
    }
    if (!gpu_on)
        return;
    if (!rgb)
        rgb = dw2_big_alloc(1024 * 1024 * 3);
    if (!g_frame_rgb(done_fbp, rgb, &w, &rows))
        return;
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
    {   /* one line per frame: the screens on, the buffer shown and what was drawn since the last frame */
        static unsigned int last[8];
        char line[160];
        int k = 0, i;
        u64 fb = disp_key();
        unsigned int vals[8] = { r_display_state.on[0] | r_display_state.on[1] << 1, (u32)fb,
                                 (u32)(done_fbp >= 0 ? (u32)done_fbp * 32 : shown_screen()->base * 32),
                                 dw2_draw_stats[0] - last[0], dw2_draw_stats[1] - last[1], dw2_draw_stats[3] - last[3],
                                 dw2_draw_stats[2] - last[2], rs.c[0].fbp };
        static const char hx[] = "0123456789abcdef";
        for (i = 0; i < 8; i++) {
            int d;
            line[k++] = ' ';
            for (d = 28; d >= 0; d -= 4)
                line[k++] = hx[(vals[i] >> d) & 15];
        }
        line[k] = 0;
        for (i = 0; i < 8; i++)
            last[i] = dw2_draw_stats[i];
        dw2_log("frame: screens shown fbp prims xfers noncommands unknownwords target0", line);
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
