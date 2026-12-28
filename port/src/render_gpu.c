/* port/src/render_gpu.c: the renderer's back end: its commands played on the host's GPU (PC build only; native plan
   Step 6. Until lane native-gpu this was port/src/gs.c with gs_gpu.h, named for the PS2's drawing chip they
   once modelled).

   The render thread (render.c) hands this file the renderer's commands through its queue (dw2_render_enqueue):
   draws (a material and vertices), the drawing state by name (r_state), transfers' pixels, what the draws are of.
   They set the named drawing state below, from which the translator further down makes the host's draws
   (dw2_gpu_api, port/include/dw2_host.h): targets, textures from the loaders' table (port/src/texstore.c), the
   pictures between two ticks, the frames shown (from the display's named state, port/src/display.c). The game's
   buffer arithmetic (blocks, pages, formats: where its buffers and textures lie) is kept where it decides which
   targets a load or a texture crosses; there is no memory behind it.

   With DW2_FRAMES=DIR the displayed frame is written to DIR/frameNNNNN.png every DW2_FRAME_EVERY vertical blanks
   (default 30). */
#include "dw2_host.h"
#include "region.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef int s32;

char *getenv(const char *name);
struct dw2_ts { long tv_sec, tv_nsec; };
int nanosleep(const struct dw2_ts *req, struct dw2_ts *rem);
long long dw2_now_us(void);
extern unsigned int dw2_times[8];
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);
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
long write(int fd, const void *buf, __SIZE_TYPE__ n);
int close(int fd);
void dw2_log(const char *a, const char *b);

/* ---------------------------------------------------------------- the game's buffer arithmetic

   The game names its buffers and textures by where they lie in the GS's 4 MB (a base in 256-byte blocks, a width in
   64 pixels, a format): the block a pixel of such a buffer lies in, as the GS counts blocks (pages of 32 blocks, the
   blocks of a page in the format's order), says which targets a load or a texture crosses (own_mask, below). That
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
enum { RC_DRAW = 1, RC_OBJECT = 2, RC_PIXELS = 4, RC_REF = 5, RC_STATE = 6, RC_TICK = 8, RC_GRAY = 9, RC_FEEDBACK = 10,
       RC_SKIN_UNIT = 11, RC_SKIN = 12, RC_SKIN_LIST = 13 };
static unsigned int g_fbk[3];                    /* the display's feedback, in order with the drawing (RC_FEEDBACK) */
static volatile unsigned int dw2_draw_clock;     /* the tick the drawing is of (dw2_draw_tick) */
static void frame_switch(u32 was, u32 now);
static void frame_out(int done_fbp, int to_file);
static void note_shown(void);
static long long presented_at;
static int is_shown(u32 fbp);
#include "dw2_render.h"
#include "dw2_word.h"
/* A block of data the draws are of is named by its address, whole (r_object): rname. Its hash takes both halves
   of a 64-bit address (RN_HASH; on i386 the address itself). */
typedef dw2_uptr rname;
#if __SIZEOF_POINTER__ == 8
#define RN_HASH(a) ((u32)(a) ^ (u32)((rname)(a) >> 32))
#else
#define RN_HASH(a) ((u32)(a))
#endif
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
#include "dw2_scene.h"
/* ---------------------------------------------------------------- the translator: draws on the host's GPU

   The primitives are not rasterised here: each becomes triangles for the host (dw2_host->gpu,
   port/host_windows/vk.c), with the drawing state by name. The host
   draws into render targets that stand for the game's frame and depth buffers at the internal resolution the user
   chose, which this file never needs to know: everything here is in the GS's own pixels.

   There is no GS memory (Step 6). Textures are decoded from the loaders' table (port/src/texstore.c) and handed
   over as pixels; a texture that is a target's picture is copied from the target on the host (texture_copy), and a
   piece of the picture a copy puts in texture memory (the crystals) goes into the table. An image or a clear loaded
   where a target's picture is goes into the target (g_load). Which blocks of the game's buffer arithmetic belong to
   a target's pixels is kept exactly (own): the game stores textures in the rows of its frame buffers' last pages
   that the 224-line picture does not use.

   Interlace: the game draws 640 x 224 fields, every second one half a line lower. Here a buffer used that way is a
   target of twice the rows (ymul 2) drawn without the half-line offset, so each tick gives a whole 448-line
   picture (the same picture a TV's two fields add up to when nothing moves), and nothing is deinterlaced.

   Frame rate: the game's 60 ticks a second do not change. At 30 every second picture is shown. At 120 a picture
   between two ticks is drawn as well: the tick's primitives again, each vertex halfway between where the previous
   tick had it and where this one has it (g_match pairs the runs of primitives of two ticks by what they draw and
   where), and the tick's own picture follows half a tick later. */

/* A draw's state as one word here (gstate.flags: what two runs must share, and what pairs a tick's runs with the
   tick before's, g_sig); the host gets it by name (g_flush, dw2_gpu_draw) */
enum { G_TME = 1, G_FST = 2, G_TFX_SHIFT = 2, G_TCC = 16, G_FGE = 32, G_LINEAR = 64, G_WMS_SHIFT = 7, G_WMT_SHIFT = 9,
       G_ATE = 2048, G_ATST_SHIFT = 12, G_FAILED = 1 << 15, G_FBA = 1 << 17, G_A16 = 1 << 18, G_WIDE = 1 << 28,
       G_GRAY = 1 << 29 };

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
    int dirty;                             /* drawn to since its picture was last handed out (a frame shown without
                                              draws, a StoreImage) */
    int live;                              /* drawn to since something was last loaded into it: the frame is shot */
    u32 gen;                               /* counts what changes its picture on the host (draws, loads) */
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

typedef struct graw { dw2_gpu_vertex v; u16 kick, stage; } graw;
typedef struct grun { gstate st; int type, first, n, match, ref; u32 sig, look, key; float cx, cy, ext; } grun;
typedef struct gref { dw2_uptr addr; u32 size, key; } gref;      /* a block of data the tick drew from (r_object) */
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
static int g_want_history = 1;
static int scene_capture; /* current tick's retained geometry, never paired with another tick */
#if __SIZEOF_POINTER__ == 8
static u32 scene_ticket, scene_phases;
#endif
static gref *g_refs[2];
static int g_nref[2], g_ref = -1;
/* the pictures still to show for the tick that ended: its in-between ones after the first, then its own */
#define PEND_MAX 9
static struct { int id, x, y, w, h; long long due; } g_pend[PEND_MAX];
static int g_npend, g_pend_at;
static int scene_queue;
static u32 scene_shows, scene_discarded;
/* Keep the time before a show separate from its cost and attribute the
   longest interval to the work in progress when the deadline was serviced.
   Ordinary play logs only one summary per 120 sampled fields. */
static struct {
    u32 phase, peak_phase, gap, late, show, last;
} scene_time;
extern volatile int dw2_opening_runs;      /* the attract opening runs (dw2_pc_opening, below) */
static int g_wide;                         /* wide pictures: columns the host's targets have on each side (DW2_OPT_WIDE) */
static int g_hud;                          /* the side the block being drawn from belongs to: -1 left, 1 right */
static int g_bg = 1;                       /* (wide) the tick has drawn nothing but its background so far (g_emit) */
static int g_bg_drawn;                     /* ... and pieces of one (the black beside it is drawn) */
static int g_bars_black;                   /* ... and nothing has been drawn into that black since */
static int disp_rows(void);
static unsigned int g_stats[8];            /* draws, readbacks, uploads, decodes, partial decodes, in-between pictures,
                                              pairings dropped, textures found by their content */

/* dw2.log's timing line (platform.c): the drawing thread's calls into the host's renderer, counted and timed */
static unsigned int g_host[4];             /* draws handed to the host, microseconds in them, in its showing, shows */
#define G_HOST(k, call) do { long long t0_ = dw2_now_us(); call; g_host[k] += (unsigned int)(dw2_now_us() - t0_); } while (0)
void dw2_gpu_timing(unsigned int out[8])
{
    out[0] = g_host[0]; out[1] = g_host[1]; out[2] = g_host[2]; out[3] = g_host[3];
    out[4] = dw2_draw_stats[0];            /* primitives */
    out[5] = g_stats[3] + g_stats[4];      /* textures decoded (whole, in part) */
    out[6] = g_stats[2];                   /* uploads */
    out[7] = g_stats[1];                   /* readbacks */
}

/* the host's draw for primitives with state st (no vertices yet) */
static void g_draw_of(const gstate *st, dw2_gpu_draw *dp)
{
    u32 f = st->flags;
    __builtin_memset(dp, 0, sizeof *dp);
    dp->target = st->target; dp->ztarget = st->ztarget; dp->texture = st->texture;
    /* the material by name */
    dp->textured = (f & G_TME) != 0; dp->texels = (f & G_FST) != 0; dp->texfunc = (unsigned char)(f >> G_TFX_SHIFT & 3);
    dp->texture_alpha = (f & G_TCC) != 0; dp->linear = (f & G_LINEAR) != 0;
    dp->wrap_u = (unsigned char)(f >> G_WMS_SHIFT & 3); dp->wrap_v = (unsigned char)(f >> G_WMT_SHIFT & 3);
    dp->atest_on = (f & G_ATE) != 0; dp->atest = (unsigned char)(f >> G_ATST_SHIFT & 7); dp->failed = (f & G_FAILED) != 0;
    dp->ztest_on = (st->depth & 4) != 0; dp->zwrite = (st->depth & 8) != 0; dp->ztest = (st->depth & 3) == 0 ? R_NEVER : (st->depth & 3) == 1 ? R_ALWAYS : (st->depth & 3) == 2 ? R_GEQUAL : R_GREATER;
    dp->blend_on = (st->blend >> 16) & 1;
    dp->blend_a = st->blend & 3; dp->blend_b = st->blend >> 2 & 3; dp->blend_c = st->blend >> 4 & 3;
    dp->blend_d = st->blend >> 6 & 3; dp->blend_fixed = (unsigned char)(st->blend >> 8);
    dp->fog = (f & G_FGE) != 0; dp->alpha_bit = (f & G_FBA) != 0; dp->one_bit_alpha = (f & G_A16) != 0;
    dp->wide = st->wide != 0; dp->gray = (f & G_GRAY) != 0;
    dp->wmask = st->wmask;
    __builtin_memcpy(dp->sc, st->sc, sizeof dp->sc);
    dp->aref = st->aref; dp->fogcol = st->fogcol;
    __builtin_memcpy(dp->clamp, st->clamp, sizeof dp->clamp);
    dp->tw = st->tw; dp->th = st->th;
}

/* the second draw of primitives whose alpha test still writes something where it fails: those pixels, with the
   fail action's masks; 0 if there is none */
static int g_draw_failed(const gstate *st, dw2_gpu_draw *d)
{
    if (!st->fail)
        return 0;
    d->failed = 1;
    if (st->fail == 1) d->zwrite = 0;
    else if (st->fail == 2) d->wmask = 0;
    else { d->wmask &= 7; d->zwrite = 0; }
    return 1;
}

static void g_flush(void)
{
    dw2_gpu_draw d;
    if (!gb_n)
        return;
    g_draw_of(&gb_st, &d);
    d.v = gb_v; d.nv = gb_n;
    g_host[0]++; G_HOST(1, gpu->draw(&d));
    g_stats[0]++;
    if (g_draw_failed(&gb_st, &d)) {
        g_host[0]++; G_HOST(1, gpu->draw(&d));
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

static u32 blk_at(int psm, u32 bp, u32 bw, u32 x, u32 y) { return blk_of(psm, bp, bw, x, y); }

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

/* ---------------------------------------------------------------- targets

   A target is the picture of a frame, depth or save buffer of the game's (by its base, width and format); the host
   holds it, at the internal resolution. There is no memory behind it: what the game loads into a buffer's place
   goes into the target itself (gt_load, below), as the GS's memory and the upload of it before the next draw put
   it there. */

static int is16(int psm) { return psm == PSMCT16 || psm == PSMCT16S; }

/* a stored pixel of the target's format as the host's target holds it (R in the low byte, alpha 255 = the GS's 0x80) */
static u32 gt_pixel(int psm, u32 v)
{
    u32 a;
    if (is16(psm)) {
        a = (v & 0x8000) ? 255 : 0;
        v = c16to32(v, 0, 0, 0);
    } else {
        a = v >> 24;
        a = a >= 128 ? 255 : a * 255 / 128;
    }
    return (v & 0xffffff) | a << 24;
}

/* the host's pixel as the buffer stores it and back: what a picture became when it went through the GS's memory
   (16 bits: 5:5:5:1; 32 bits: the alpha halved) */
static u32 gt_stored(int psm, u32 p)
{
    if (is16(psm))
        return ((p >> 3) & 31) | (((p >> 11) & 31) << 5) | (((p >> 19) & 31) << 10) | ((p >> 24) >= 128 ? 0x8000u : 0);
    return (p & 0xffffff) | ((((p >> 24) * 128 + 127) / 255) << 24);
}

/* pixels (as gt_pixel makes them) into the target's rectangle */
static void gt_write(int i, int x, int y, int w, int h, const u32 *px)
{
    gtgt *t = &gt[i];
    if (w <= 0 || h <= 0 || t->depth)
        return;
    g_flush();
    gpu->write(i, x, y, w, h, px);
    if (x <= 0 && x + w >= t->w)
        g_bars_black = 1;                   /* (a picture loaded for the whole screen: the host blackens beside it) */
    t->gen++;
    g_stats[2]++;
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
    {   /* A buffer in another format over the same memory is another use of it: the targets it crosses are given
           up (their pictures are gone, as the GS's memory then holds the new buffer's). (The attract opening's 32-bit buffers lie over the game's 16-bit
           ones, and the other way round when it ends: both stayed as targets, and the display showed whichever
           was found first, the opening's last white picture over the demo.) */
        int cw, ch, x, y, w = (int)(bw ? bw : 1) * 64;
        u32 owners = 0;
        fmt_cell(psm, &cw, &ch);
        for (y = 0; y < need_h; y += ch)
            for (x = 0; x < w; x += cw)
                owners |= g_own[blk_at(psm, bp, bw, (u32)x, (u32)y) & 16383];
        for (i = 0; i < GT_N; i++)
            if ((owners >> i & 1) && gt[i].used)
                gt[i].used = 0;
        if (owners)
            own_rebuild();
    }
    for (i = 0; i < GT_N; i++)
        if (!gt[i].used) {
            slot = i;
            break;
        }
    if (slot < 0) {                         /* none free: the one unused for longest is given up */
        slot = 0;
        for (i = 1; i < GT_N; i++)
            if (gt[i].age < gt[slot].age)
                slot = i;
        if (gt[slot].dirty)
            dw2_log("gs gpu: ", "more targets than there is room for: a picture is lost");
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
    if (!depth) {                           /* a new buffer's picture is black (the GS's memory never written) */
        __builtin_memset(g_px, 0, (unsigned int)(t->w * t->h) * 4u);
        gt_write(slot, 0, 0, t->w, t->h, g_px);
    }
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

/* how a copy of a target makes its alpha the texture's (the texture's bits a texel; the texture alpha now) */
static dw2_gpu_texalpha texalpha(int bits)
{
    dw2_gpu_texalpha a;
    a.bits = bits; a.alpha0 = (int)(rs.ta0 & 255); a.alpha1 = (int)(rs.ta1 & 255); a.black_clear = (int)(rs.aem & 1);
    return a;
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

/* ---- textures from the loaders' table (port/src/texstore.c, docs/pc_port/native/textures.md). A texture's texels
   and its palette come from what the game's loaders handed over for the blocks its descriptor names, and the
   pictures a copy put there (the crystals); a texture that is a target's picture is the target's copy
   (gtex_target). A texel or palette the table does not hold reads 0 (tn_why logs it). */
void tn_xfer(u32 dir, u32 dbp, u32 dbw, u32 dpsm, u32 dx, u32 dy, u32 w, u32 h, u32 tag);
int tn_texels(u32 psm, u32 tbp, u32 tbw, u32 x0, u32 y0, u32 w, u32 h, u32 *out, unsigned char *sub);
int tn_indexed(u32 psm, u32 tbp, u32 tbw, u32 w, u32 h, const u32 *palette, u32 *out);
int tn_palette(u64 t0, u32 *clut, int *is16);
u64 tn_content(u32 lo, u32 hi);
void tn_report(char *line, unsigned int size);
const unsigned int *r_pixels_get(unsigned long long t0, int *w, int *h);   /* render.c */
static u32 tn_clut[512];                   /* the palette of the texture being decoded */
static const u32 *tn_entries;              /* current palette, based at its first active entry */
static int tn_16;                          /* its entries are 16-bit */
static u32 tn_stats[8];                    /* decodes from the table; a picture the table does not hold; texels under
                                              another format's load; a palette or format the table does not hold */

/* why the texture of t0 is not the table's, once per descriptor (the log; the list in textures.md) */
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

/* raw texel to colour, with the table's palette and the texture alpha (R_ST_TEXALPHA) */
static u32 tn_colour(u64 t0, u32 psm, u32 v)
{
    switch (psm) {
    case PSMCT32: return v;
    case PSMCT24: return v | ((rs.aem && !(v & 0xffffff)) ? 0 : rs.ta0 << 24);
    case PSMCT16: case PSMCT16S: return c16to32(v, rs.aem, rs.ta0, rs.ta1);
    case PSMT8: case PSMT8H: v = tn_entries[v & 255]; break;
    default: v = tn_entries ? tn_entries[v & 15] : tn_clut[(bits(t0, 56, 5) & 15) * 16 + (v & 15)]; break;
    }
    return tn_16 ? c16to32(v, rs.aem, rs.ta0, rs.ta1) : v;
}

/* the palette of t0 from the table into tn_clut, as a hash for the texture cache; 0: not paletted */
static u64 tn_clut_hash(u64 t0)
{
    /* (a palette is looked up for every drawing state with a paletted texture, many thousand times a tick: kept
       until the table changes, by CBP, CPSM, CSM, CSA and the texture's format) */
    static struct tpc { u64 key, h; u32 gen; int pal, is16; u32 e[256]; } *tpc;
    u32 tn_written(void);
    u32 psm = bits(t0, 20, 6), i, n, at, gen = tn_written();
    u64 h = 0xcbf29ce484222325ull, key = ((t0 >> 37) & 0xffffff) | (u64)(psm == PSMT8) << 24 | 1ull << 40;
    struct tpc *c;
    tn_entries = 0;
    if (psm == PSMT8H || psm == PSMT4HL || psm == PSMT4HH) {
        tn_stats[3]++;
        tn_why(t0, "a palette format the table does not keep: its entries read 0");
        __builtin_memset(tn_clut, 0, sizeof tn_clut);
        tn_entries = tn_clut;
        tn_16 = 0;
        return 0x5a5a5a5a5a5a5a5bull;
    }
    if (psm != PSMT8 && psm != PSMT4)
        return 0;
    n = psm == PSMT8 ? 256 : 16;
    at = psm == PSMT8 ? 0 : (bits(t0, 56, 5) & 15) * 16;
    if (!tpc)
        tpc = dw2_big_alloc(256 * sizeof *tpc);
    c = &tpc[(u32)((key * 0x9e3779b97f4a7c15ull) >> 56)];
    if (c->key != key || c->gen != gen) {
        c->key = key;
        c->gen = gen;
        c->pal = tn_palette(t0, tn_clut, &tn_16);
        if (c->pal <= 0) {                   /* (a palette the table does not hold: its entries read 0) */
            tn_stats[3]++;
            tn_why(t0, "a palette the table does not hold: its entries read 0");
            __builtin_memset(tn_clut + at, 0, n * 4);
            tn_16 = 0;
        }
        for (i = 0; i < n; i++)
            h = (h ^ tn_clut[at + i]) * 0x100000001b3ull;
        h = (h ^ (u64)tn_16 ^ (psm == PSMT8 ? 0 : 0x44)) * 0x100000001b3ull;
        __builtin_memcpy(c->e, tn_clut + at, n * 4);
        c->is16 = tn_16;
        c->h = h;
    } else {
        tn_16 = c->is16;
        h = c->h;
    }
    /* gtex_get and its optional decode run on one thread. Until the next
       lookup the cached entries are live. No 1 KiB copy on a cache hit. */
    tn_entries = c->e;
    return h | 1;
}

/* the texels (x0, y0, w, h) of t0 as colours into out[], from the table (its palette in tn_clut) */
static void tn_fetch(u64 t0, int x0, int y0, int w, int h, u32 *out)
{
    u32 psm = bits(t0, 20, 6), n = (u32)(w * h), i;
    int x, y, ns, pw, ph;
    const unsigned int *pp;
    if ((pp = r_pixels_get(t0, &pw, &ph)) != 0) {  /* a texture made from pixels (r_texture_create) */
        for (y = 0; y < h; y++)
            for (x = 0; x < w; x++)
                out[y * w + x] = x0 + x < pw && y0 + y < ph ? pp[(y0 + y) * pw + x0 + x] : 0;
        tn_stats[0]++;
        return;
    }
    ns = -1;
    if (!x0 && !y0 && (psm == PSMT4 || psm == PSMT8) && n >= 256) {
        u32 palette[256], count = psm == PSMT4 ? 16 : 256;
        for (i = 0; i < count; i++)
            palette[i] = tn_colour(t0, psm, i);
        ns = tn_indexed(psm, bits(t0, 0, 14), bits(t0, 14, 6), (u32)w, (u32)h, palette, out);
    }
    if (ns < 0) {
        ns = tn_texels(psm, bits(t0, 0, 14), bits(t0, 14, 6), (u32)x0, (u32)y0, (u32)w, (u32)h, out, 0);
        if (ns >= 0)
            for (i = 0; i < n; i++)
                out[i] = tn_colour(t0, psm, out[i]);
    }
    if (ns < 0) {
        __builtin_memset(out, 0, n * 4);
        if (ns == -2) {
            tn_stats[1]++;
            tn_why(t0, "lies where something else than a load or a picture's copy wrote: its texels read 0");
        } else {
            tn_stats[3]++;
            tn_why(t0, "a format the table does not keep: its texels read 0");
        }
        return;
    }
    if (ns) {
        tn_stats[2]++;
        tn_why(t0, "from the table, texels under another format's load read as 0 (not the texture's)");
    }
    tn_stats[0]++;
}

static gtex *gtex_get(const rsetup *c)
{
    u64 t0 = tex_word(c), key, ch, content;
    int found, ti, pw_, ph_;
    u32 tbp = bits(t0, 0, 14), tbw = bits(t0, 14, 6), set, m;
    int psm = (int)bits(t0, 20, 6), w = 1 << bits(t0, 26, 4), h = 1 << bits(t0, 30, 4), i;
    gtex *e = 0, *victim = 0;
    if (w > 1024 || h > 1024)
        return 0;
    key = t0 & ~(7ull << 61);
    ch = tn_clut_hash(t0);
    if (ch)
        key &= ~(0x7fffffull << 37);
    set = (u32)((key ^ (key >> 29) ^ ch ^ (ch >> 31)) * 0x9e3779b1u) >> 24;
    for (i = 0; i < 4; i++) {
        gtex *k = &gtc[(set + (u32)i) & (GTC_N - 1)];
        if (k->handle >= 0 && k->key == key && k->texa == texa_key() && k->chash == ch && k->w == w) {
            e = k;
            break;
        }
    }
    ti = gtex_target(tbp, tbw, psm);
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
            {
                dw2_gpu_texalpha ta = texalpha(psm == PSMCT32 ? 32 : 24);
                gpu->texture_copy(e->handle, 0, 0, cw, chh, ti, 0, 0, &ta);
            }
            e->tgen = t->gen;
            g_stats[4]++;
        }
        e->key = key; e->texa = texa_key(); e->chash = ch;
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
                    tn_fetch(t0, e->px0, e->py0, pw, ph, g_px);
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
        /* (it lies in a buffer the GPU drew to: decoded again, below) */
    }
renew:
    m = own_mask(psm, tbp, tbw, 0, 0, w, h);
    /* (a texture lying in a buffer the game draws to is not known by content: its bytes are not the whole story) */
    content = m ? 0 : r_pixels_get(t0, &pw_, &ph_) ? (t0 * 0x9e3779b97f4a7c15ull) | 1 : tn_content(tbp, tbp + area_blocks(tbw, psm, (u32)h)) ^ 2;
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
    found = content ? gcc_take(key, texa_key(), ch, w, h, content) : -1;
    if (found >= 0) {
        if (e->handle >= 0)
            g_free_later(e->handle);
        e->handle = found;
        g_stats[7]++;
    } else {
        tn_fetch(t0, 0, 0, w, h, g_px);
        g_flush();
        e->handle = gpu->texture(e->handle, w, h, g_px);
        g_stats[3]++;
    }
    e->content = content;
    e->key = key; e->texa = texa_key(); e->chash = ch;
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

/* An image or a clear the game loads where a target's picture is (the opening's ClearScreen and ClearLine, the
   loading picture): its pixels go into the target, as the GS's memory had them and the upload of it before the next
   draw gave them to the target. A load in the target's own place and format writes its rectangle. One in another
   format (ClearScreen's 32-bit lines over the 16-bit frame buffers) changes the target where its blocks lie: when
   it loads zeros, the target's pixels in the blocks it fills whole are cleared and the others are as they come back
   from the GS's memory (gt_stored: what the download and upload made of them); a load of anything else in another
   format, or of part of a block, is not made (logged; none in the tests). */
static struct { int on, t, t24, x, y, w, h, psm, zero; u32 bp, bw, foreign; u32 *px; } g_load;
static void g_load_end(void)
{
    int i, j, k;
    if (!g_load.on)
        return;
    g_load.on = 0;
    if (g_load.t >= 0) {
        gtgt *t = &gt[g_load.t];
        int x0 = g_load.x, y0 = g_load.y, x1 = g_load.x + g_load.w, y1 = g_load.y + g_load.h;
        if (x1 > t->w) x1 = t->w;
        if (y1 > t->h) y1 = t->h;
        if (x1 > x0 && y1 > y0) {
            for (j = y0; j < y1; j++)
                for (k = x0; k < x1; k++)
                    g_px[(j - y0) * (x1 - x0) + (k - x0)] = gt_pixel(t->psm, g_load.px[(j - y0) * g_load.w + (k - x0)]);
            gt_write(g_load.t, x0, y0, x1 - x0, y1 - y0, g_px);
        }
    }
    if (g_load.t24 >= 0) {                 /* 24 bits into a 32-bit buffer: its colours, the alpha the memory kept */
        gtgt *t = &gt[g_load.t24];
        int x, y;
        g_flush();
        gpu->read(g_load.t24, 0, 0, t->w, t->h, g_px);
        for (y = 0; y < t->h; y++)
            for (x = 0; x < t->w; x++) {
                u32 v = gt_stored(t->psm, g_px[y * t->w + x]);
                if (x >= g_load.x && x < g_load.x + g_load.w && y >= g_load.y && y < g_load.y + g_load.h)
                    v = (v & 0xff000000u) | (g_load.px[(y - g_load.y) * g_load.w + (x - g_load.x)] & 0xffffff);
                g_px[y * t->w + x] = gt_pixel(t->psm, v);
            }
        gt_write(g_load.t24, 0, 0, t->w, t->h, g_px);
    }
    if (!g_load.foreign)
        return;
    {
        static u8 *set;                     /* the blocks the load fills whole */
        int cw, ch, x, y, whole = 1;
        if (!set)
            set = dw2_big_alloc(16384);
        __builtin_memset(set, 0, 16384);
        fmt_cell(g_load.psm, &cw, &ch);
        if (g_load.x % cw || g_load.y % ch || g_load.w % cw || g_load.h % ch)
            whole = 0;
        for (y = g_load.y; y < g_load.y + g_load.h; y += ch)
            for (x = g_load.x; x < g_load.x + g_load.w; x += cw)
                set[blk_at(g_load.psm, g_load.bp, g_load.bw, (u32)x & 2047, (u32)y & 2047) & 16383] = 1;
        for (i = 0; i < GT_N; i++) {
            gtgt *t = &gt[i];
            if (!(g_load.foreign >> i & 1) || !t->used)
                continue;
            if (!g_load.zero || !whole) {   /* the buffer's memory holds something else now: the target is given up */
                static int told;
                if (told++ < 8) {
                    char tl[140];
                    snprintf(tl, sizeof tl, "block %x format %x at %d,%d %d x %d over target %d (block %x format %x)%s",
                             g_load.bp, g_load.psm, g_load.x, g_load.y, g_load.w, g_load.h, i, t->bp, t->psm,
                             g_load.zero ? ", part of a block" : ", not zeros");
                    dw2_log("gs gpu: a load in another format over a target's picture: the target is given up: ", tl);
                }
                t->used = 0;
                own_rebuild();
                continue;
            }
            g_flush();
            gpu->read(i, 0, 0, t->w, t->h, g_px);
            fmt_cell(t->psm, &cw, &ch);
            for (y = 0; y < t->h; y++)
                for (x = 0; x < t->w; x++) {
                    u32 *p = &g_px[y * t->w + x];
                    *p = set[blk_at(t->psm, t->bp, t->bw, (u32)x, (u32)y) & 16383] ? gt_pixel(t->psm, 0)
                                                                                    : gt_pixel(t->psm, gt_stored(t->psm, *p));
                }
            gt_write(i, 0, 0, t->w, t->h, g_px);
        }
    }
}

static void g_load_begin(u32 m, u32 dbp, u32 dbw, int dpsm, int dx, int dy, int w, int h)
{
    int i;
    g_load_end();                           /* (one whose pixels did not all come) */
    g_load.t = g_load.t24 = -1;
    g_load.foreign = 0;
    for (i = 0; i < GT_N; i++)
        if ((m >> i & 1) && !gt[i].depth) {
            if (gt[i].bp == dbp && gt[i].bw == dbw && gt[i].psm == dpsm)
                g_load.t = i;
            else if (gt[i].bp == dbp && gt[i].bw == dbw && gt[i].psm == PSMCT32 && dpsm == PSMCT24)
                g_load.t24 = i;             /* (a 24-bit buffer is a 32-bit target: gt_get) */
            else
                g_load.foreign |= 1u << i;
            gt[i].live = 0;                 /* (not drawn to since: gpu_frame shows it, but takes no frame shot) */
        }
    if ((g_load.t < 0 && g_load.t24 < 0 && !g_load.foreign) || w <= 0 || h <= 0)
        return;
    if (w * h > 1024 * 1024) {
        dw2_log("gs gpu: ", "a load into a target larger than a million pixels, not made");
        return;
    }
    if (!g_load.px)
        g_load.px = dw2_big_alloc(1024 * 1024 * 4);
    __builtin_memset(g_load.px, 0, (unsigned int)(w * h) * 4u);
    g_load.on = 1; g_load.zero = 1;
    g_load.bp = dbp; g_load.bw = dbw; g_load.psm = dpsm;
    g_load.x = dx; g_load.y = dy; g_load.w = w; g_load.h = h;
}

/* (xfer_data) pixel k of the load, as the buffer stores it */
static void g_load_pixel(int k, u32 v)
{
    g_load.px[k] = v;
    if (v)
        g_load.zero = 0;
}

/* A piece of a target's picture copied into texture memory (the title's crystals: each face copies the shown
   frame's rectangle behind it before it is drawn). The target's pixels of the rectangle are read at the GS's
   resolution, stored as the copy stores them (the frame buffer's format: 5:5:5:1 for 16 bits, the alpha halved for
   32), and go into the texture table at the copy's place (port/src/texstore.c), as a load would put them there; the
   faces' texture is the table's. 0: a copy this does not make (none in the tests; logged). */
void tn_store(u32 bp, u32 bw, u32 psm, u32 x0, u32 y0, u32 w, u32 h, const void *texels);
static int g_picture_copy(u32 sbp, u32 sbw, int spsm, int sx, int sy, u32 dbp, u32 dbw, int dpsm, int dx, int dy,
                          int w, int h)
{
    int i, ti = -1, k;
    if (!gpu_on)
        return 0;
    for (i = 0; i < GT_N; i++)
        if (gt[i].used && !gt[i].depth && gt[i].bp == sbp && gt[i].bw == sbw && psm_bits(gt[i].psm) == psm_bits(spsm))
            ti = i;
    if (ti < 0 || spsm != dpsm || (spsm != PSMCT16 && spsm != PSMCT32) || w <= 0 || h <= 0 || sx < 0 || sy < 0 ||
        sx + w > gt[ti].w || sy + h > gt[ti].h) {
        static int told;
        if (told++ < 8) {
            char tl[120];
            snprintf(tl, sizeof tl, "from block %x (format %x, target %d) to %x (format %x), %d x %d", sbp, spsm, ti, dbp, dpsm, w, h);
            dw2_log("gs gpu: a copy the renderer does not make: ", tl);
        }
        return 0;
    }
    g_flush();
    gpu->read(ti, sx, sy, w, h, g_px);
    g_stats[1]++;
    for (k = 0; k < w * h; k++) {           /* (in place: a texel's 16 bits are written behind the pixels still read) */
        u32 p = g_px[k];
        if (spsm == PSMCT16)
            ((u16 *)g_px)[k] = (u16)(((p >> 3) & 31) | (((p >> 11) & 31) << 5) | (((p >> 19) & 31) << 10) |
                                     ((p >> 24) >= 128 ? 0x8000u : 0));
        else
            g_px[k] = (p & 0xffffff) | ((((p >> 24) * 128 + 127) / 255) << 24);
    }
    tn_store(dbp, dbw, (u32)dpsm, (u32)dx, (u32)dy, (u32)w, (u32)h, g_px);
    return 1;
}

/* a transfer starts (xfer_start): what it reads must be in GS memory, and what it writes is new there */
static void gpu_xfer(void)
{
    u32 dir = rs.x.dir;
    u32 sbp = rs.x.sbp, sbw = rs.x.sbw, dbp = rs.x.dbp, dbw = rs.x.dbw;
    int spsm = (int)rs.x.spsm, dpsm = (int)rs.x.dpsm;
    int sx = (int)rs.x.sx, sy = (int)rs.x.sy, dx = (int)rs.x.dx, dy = (int)rs.x.dy;
    int w = (int)rs.x.w, h = (int)rs.x.h, i;
    u32 lo, hi;
    int screen = 0, src = -1;
    if (dir != 0 && dir != 2)
        return;
    if (dir == 0)                           /* (Step 5: a loader's texels into the table) */
        tn_xfer(dir, dbp, dbw, (u32)dpsm, (u32)dx, (u32)dy, (u32)w, (u32)h, rs.x.tag);
    if (gpu_on && dir == 0 && g_gray_have && dw2_opening_runs && dx == 0 && w == g_gray_w && dpsm == PSMCT32 && dbw == (u32)g_gray_bw) {
        /* CGrayOut::GrayOut loads the picture, two colour steps greyer each time, in two pieces: the first is the
           step. The renderer draws its own copy as much greyer and shows it; the buffer is the one on show. */
        if (dy == 0) {
            g_gray(1, (u32)(++g_gray_steps & 255) | (u32)(DW2_PAL ? 3 : 2) << 8, dbp);   /* (GrayOut's GRAY_STEP) */
            note_shown();
            frame_out(-1, 0);
            presented_at = dw2_now_us();
        }
        g_xfer_drop = 1;                    /* (the pixels themselves are not needed: 128,000 writes saved) */
        return;
    }
    if (dir == 2) {
        screen = own_mask(spsm, sbp, sbw, sx, sy, w, h) != 0;
        if (!g_picture_copy(sbp, sbw, spsm, sx, sy, dbp, dbw, dpsm, dx, dy, w, h))
            tn_xfer(dir, dbp, dbw, (u32)dpsm, (u32)dx, (u32)dy, (u32)w, (u32)h, rs.x.tag);
    }
    if (gpu_on && dir == 2) {
        /* A piece of the screen copied into a texture (the title's crystals show the picture behind them through
           each face): GS memory gets it as always, and a texture the host already has gets it from the target
           itself, at the internal resolution. */
        if (dw2_host->version >= 5 && gpu->texture_copy && spsm == dpsm && !own_mask(dpsm, dbp, dbw, dx, dy, w, h))
            for (i = 0; i < GT_N; i++)
                if (gt[i].used && !gt[i].depth && gt[i].bp == sbp && gt[i].bw == sbw && gt[i].psm == spsm && sx + w <= gt[i].w &&
                    sy + h <= gt[i].h)
                    src = i;
    }
    if (gpu_on && dir == 0)                 /* an image or a clear loaded where a target's picture is */
        g_load_begin(own_mask(dpsm, dbp, dbw, dx, dy, w, h), dbp, dbw, dpsm, dx, dy, w, h);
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
            {
                dw2_gpu_texalpha ta = texalpha(dpsm == PSMCT32 ? 32 : dpsm == PSMCT24 ? 24 : 16);
                gpu->texture_copy(e->handle, dx, dy, w, h, src, sx, sy, &ta);
            }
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
    const r_screen *s = shown_screen();
    int h = (int)(s->h + 1) / ((int)s->magv + 1);
    if (shown_field())
        h /= 2;
    return h <= 0 || h > 512 ? 256 : h;
}

/* Only consecutive identical rows within one list can take this shortcut.
   Resampling a target after a draw must still see its new generation. */
volatile int dw2_skin_between;
volatile int dw2_skin_compute;             /* compact poses only for original pictures */
static int g_static_texture;
static const gtex *g_static_entry;
static void g_state_build(const rsetup *c, const rprim *attr)
{
    int fromfb = 0;
    gstate n;
    u32 fbp = c->fbp * 32, fbw = c->fbw, fbmsk = c->fbmsk;
    int fpsm = (int)c->fpsm, need_h = (int)c->sc[3] + 1, ti, cap;
    int ate = (int)c->ate, atst = (int)c->atst, afail = (int)c->afail;
    gtgt *t;
    __builtin_memset(&n, 0, sizeof n);
    /* a buffer's picture ends where the display's does: the rows after it in the last pages hold textures */
    cap = is_shown(fbp / 32) || fbp / 32 == shown_screen()->base ? disp_rows() : 512;
    if (need_h > cap) need_h = cap;
    ti = gt_get(fbp, fbw, fpsm == PSMCT24 ? PSMCT32 : fpsm, 0, need_h);     /* (24-bit: the same words, alpha kept) */
    t = &gt[ti];
    n.target = ti;
    n.ztarget = -1;
    n.texture = -1;
    n.wmask = 15;
    if (is16(fpsm)) {
        if ((fbmsk & 0xf8) == 0xf8) n.wmask &= ~1u;
        if ((fbmsk & 0xf800) == 0xf800) n.wmask &= ~2u;
        if ((fbmsk & 0xf80000) == 0xf80000) n.wmask &= ~4u;
        if (fbmsk & 0x80000000u) n.wmask &= ~8u;
        n.flags |= G_A16;
    } else {
        if ((fbmsk & 0xff) == 0xff) n.wmask &= ~1u;
        if ((fbmsk & 0xff00) == 0xff00) n.wmask &= ~2u;
        if ((fbmsk & 0xff0000) == 0xff0000) n.wmask &= ~4u;
        if ((fbmsk & 0xff000000u) == 0xff000000u || fpsm == PSMCT24) n.wmask &= ~8u;
    }
    if (c->zte && !noz) {
        int zpsm = (int)c->zpsm, ztst = (int)c->ztst;
        if (ztst == 0)
            n.skip = 1;
        /* PSMZ32 and PSMZ24 are one buffer: 24-bit depth is the low three bytes of the same words. The opening
           clears its depth as PSMZ32 and draws as PSMZ24; as two targets the scene tested against a depth buffer
           nothing had cleared. Both use the 24-bit scale (a 32-bit value beyond it is the largest). */
        if (zpsm == PSMZ24)
            zpsm = PSMZ32;
        n.ztarget = gt_get(c->zbp * 32, fbw, zpsm, 1, t->h);
        n.depth = (u32)ztst | 4 | (c->zmsk ? 0 : 8);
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
            n.flags |= G_ATE | (u32)atst << G_ATST_SHIFT;
            n.aref = (int)c->aref;
            n.fail = afail;
        }
    }
    if (attr->abe)
        n.blend = c->blend | c->fix << 8 | 1u << 16;
    if (attr->fge && !nofog) {
        n.flags |= G_FGE;
        n.fogcol = rs.fogcol;
    }
    if (c->fba)
        n.flags |= G_FBA;
    n.iip = (int)attr->iip;
    n.fst = (int)attr->fst;
    n.tw = 1 << bits(c->tex, 26, 4);
    n.th = 1 << bits(c->tex, 30, 4);
    g_static_texture = 0;
    if (attr->tme && !notex) {
        gtex *e = gtex_get(c);
        if (e) {
            g_static_texture = e->valid && !e->part && !e->tsrc && !e->fromfb && !e->tmask;
            g_static_entry = e;
            e->used_tick = g_tick;
            n.texture = e->handle;
            fromfb = e->fromfb;
            n.texkey = e->key ^ (e->chash * 0x9e3779b97f4a7c15ull);
            n.flags |= G_TME | (n.fst ? G_FST : 0) | c->tfx << G_TFX_SHIFT |
                       (c->tcc ? G_TCC : 0) |
                       /* a copy of the screen is at the GS's resolution: at a higher one its pixels are smoothed */
                       (c->linear || (e->fromfb && gpu->option(DW2_OPT_SCALE) > 1) ? G_LINEAR : 0) |
                       c->wms << G_WMS_SHIFT | c->wmt << G_WMT_SHIFT;
            n.clamp[0] = (int)c->minu; n.clamp[1] = (int)c->maxu;
            n.clamp[2] = (int)c->minv; n.clamp[3] = (int)c->maxv;
        }
    }
    n.sc[0] = (int)c->sc[0]; n.sc[2] = (int)c->sc[1];
    n.sc[1] = (int)c->sc[2]; n.sc[3] = (int)c->sc[3];
    n.ofx = c->ofx;
    n.ofy = c->ofy;
    n.thalf = 0;
    n.hud = g_hud;
    if (g_ymul == 2 && (n.ofy & 15) >= 8) {
        n.ofy -= 8;                         /* the field's half line: every picture is whole here */
        n.thalf = fromfb;
    }
    g_st = n;
}

/* Only indexed model textures outside all render targets are stable. A load,
   a new target layout, a texture eviction or a change of draw state forces
   the normal path. Preserve the target LRU order even on a hit. */
typedef struct { u64 span; u32 index; } skin_binding;
static skin_binding *skin_state(void)
{
    typedef struct {
        rsetup setup;
        rprim attr;
        gstate st;
        const gtex *texture;
        u64 texa;
        u32 tick, writes, owners, fog;
        int ymul;
        skin_binding binding;
    } entry;
#if __SIZEOF_POINTER__ == 8
    static entry cache[512];
#else
    static entry cache[128];
#endif
    const rsetup *c = cur_setup();
    const rprim *a = cur_prim();
    u32 tn_written(void);
    u32 psm = bits(c->tex, 20, 6);
    entry *e;
    if (!a->tme || (psm != PSMT8 && psm != PSMT4) || dw2_skin_between) {
        g_state_build(c, a);
        return 0;
    }
#if __SIZEOF_POINTER__ == 8
    {
        /* Several strips share a texture and alternate wrap or primitive.
           Spread those variants out. The full state checks below still
           decide whether the cached texture and targets can be reused. */
        u64 key = c->tex ^ (c->tex >> 31) ^
                  (c->wms | c->wmt << 2 | c->minu << 4 | c->minv << 14) ^
                  ((u64)(a->type | a->abe << 3 | a->fge << 4 | a->ctxt << 5) << 24);
        e = &cache[(key * 0x9e3779b97f4a7c15ull) >> 55];
    }
#else
    e = &cache[((c->tex ^ (c->tex >> 31)) * 0x9e3779b97f4a7c15ull) >> 57];
#endif
    if (e->texture && e->tick == g_tick && e->owners == g_own_gen && e->writes == tn_written() &&
        e->texa == texa_key() && e->fog == rs.fogcol && e->ymul == g_ymul && e->st.hud == g_hud &&
        e->texture->valid && !e->texture->part && !e->texture->fromfb && !e->texture->tsrc &&
        e->texture->handle == e->st.texture && !__builtin_memcmp(&e->setup, c, sizeof *c) &&
        !__builtin_memcmp(&e->attr, a, sizeof *a)) {
        g_st = e->st;
        gt[g_st.target].age = ++g_age;
        if (g_st.ztarget >= 0) gt[g_st.ztarget].age = ++g_age;
        g_static_texture = 1;
        return &e->binding;
    }
    g_state_build(c, a);
    if (g_static_texture && g_st.texture >= 0 && g_st.target >= 0) {
        e->setup = *c; e->attr = *a; e->st = g_st;
        e->texture = g_static_entry;
        e->texa = texa_key(); e->fog = rs.fogcol; e->ymul = g_ymul;
        e->tick = g_tick; e->writes = tn_written(); e->owners = g_own_gen;
        e->binding.span = 0;
        return &e->binding;
    }
    return 0;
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

/* DW2_SPRITELOG=N: after vertical blank N, each textured sprite once (by its texture coordinates): corners, texture
   coordinates, texture size, the draw's flags */
static int sprite_log_from = -1;            /* (draw_start reads it) */
static __attribute__((noinline, cold)) void sprite_log(const gstate *st, const dw2_gpu_vertex *a, const dw2_gpu_vertex *b,
                                                       float ua, float va, float ub, float vb)
{
    static int n;
    static float seen[400][4];
    char line[200];
    int k;
    if (n == 400 || !(st->flags & G_TME) || dw2_vblanks() <= (unsigned int)sprite_log_from)
        return;
    for (k = 0; k < n; k++)
        if (seen[k][0] == ua && seen[k][1] == va && seen[k][2] == ub && seen[k][3] == vb)
            return;
    seen[n][0] = ua; seen[n][1] = va; seen[n][2] = ub; seen[n][3] = vb;
    n++;
    snprintf(line, sizeof line, "x %.3f..%.3f y %.3f..%.3f u %.3f..%.3f v %.3f..%.3f of %d x %d flags %x%s", a->x, b->x,
             a->y, b->y, ua, ub, va, vb, st->tw, st->th, st->flags, ub < ua || vb < va ? " (backwards)" : "");
    dw2_log("sprite: ", line);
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
        stretch = full && !(st->flags & G_TME);
        /* A fade over a background picture (the title coming out of white after the opening): the black beside
           the picture is no part of what fades. Blended over the whole width it turned the bars grey. */
        if (stretch && g_bars_black && (st->blend >> 16 & 1))
            stretch = 0;
        if (g_bg && flat && !scene && (st->flags & G_TME) && !(st->blend >> 16 & 1) && hi - lo >= 100.0f &&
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
        if (sprite_log_from >= 0)
            sprite_log(st, a, b, ua, va, ub, vb);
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
    dw2_draw_stats[0]++;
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

static int g_hud_side(rname addr)
{
    static const struct { char *at; u32 size; int side; } hud[] = {
        /* The two left gauges vary with the text packets in 071_gagedisp/_data.c.
           A US range in a Japanese build also covers the right-side morale
           gauge. The shared game reserves the largest slot for each name. */
#if defined(DW2_UNIFIED) || DW2_REGION == DW2_REGION_DE
        { GdPlPkt, 18368, -1 }, { GdEnPkt, 29664, -1 },
#elif DW2_REGION == DW2_REGION_FR
        { GdPlPkt, 17856, -1 }, { GdEnPkt, 28640, -1 },
#elif DW2_REGION == DW2_REGION_JP
        { GdPlPkt, 7616, -1 }, { GdEnPkt, 8576, -1 },
#else
        { GdPlPkt, 14784, -1 }, { GdEnPkt, 22496, -1 },
#endif
        { GdMrPkt, 1344, 1 },              /* morale: top right */
        { KCntPkt, 9600, 1 },              /* the K.O. count: bottom right */
#if __SIZEOF_POINTER__ == 8
        /* (64-bit: the map's records hold a pointer (017_minimap.h: UnitBuff 216 bytes, GroupBuff 216, PlayerGroup
           408), and the data units give these globals twice the room: their sizes there. The 32-bit sizes left
           unit_buff's last markers out of the map's side: in a wide picture they stayed where 4:3 has them.) */
        { map_buff, 57408, 1 }, { map_u_buff, 6208, 1 }, { map_u_buff4, 7232, 1 }, { group_buff, 212176, 1 },
        { pgroup_buff, 816, 1 }, { focus_buff, 9984, 1 }, { unit_buff, 134800, 1 }, { player_buff, 400, 1 },
        { player_buff_child, 3344, 1 }, { compass, 288, 1 },      /* the map: right */
#else
        { map_buff, 57408, 1 }, { map_u_buff, 6208, 1 }, { map_u_buff4, 7232, 1 }, { group_buff, 106080, 1 },
        { pgroup_buff, 400, 1 }, { focus_buff, 9984, 1 }, { unit_buff, 67392, 1 }, { player_buff, 400, 1 },
        { player_buff_child, 1664, 1 }, { compass, 288, 1 },      /* the map: right */
#endif
    };
    unsigned int i;
    for (i = 0; i < sizeof hud / sizeof hud[0]; i++)
        if (hud[i].at && addr - (rname)hud[i].at < hud[i].size)
            return hud[i].side;
    return 0;
}

/* what the draws from here on are of: a block's address and size, and above bit 24 its mark (draw2d.c
   dw2_gpu_wide_mark: 15, 17 or 18) */
static void g_source(rname addr, u32 qwc)
{
    int side = addr ? g_hud_side(addr) : 0;
    if (!side)
        side = (int)(qwc >> 24);
    qwc &= 0xffffffu;
    if (side != g_hud) {
        g_hud = side;
        g_dirty = 1;
    }
    if (!addr || g_over[g_side] || g_nref[g_side] >= REF_MAX) {
        g_ref = -1;
        return;
    }
    g_ref = g_nref[g_side]++;
    g_refs[g_side][g_ref].addr = addr;
    g_refs[g_side][g_ref].size = qwc * 16;
    g_refs[g_side][g_ref].key = 0;
}

static void gpu_vertex(s32 x, s32 y, float z, u32 f, int kick, int stage)
{
    int type = (int)rs.prim.type, i;
    graw v;
    if (g_dirty || g_newprim) {
        if (g_dirty)
            g_state_build(cur_setup(), cur_prim());
        g_dirty = 0;
        if (g_newprim)
            g_nv = 0;
        g_newprim = 0;
        /* Once this picture cannot be interpolated (e.g. a GPU-skinned model),
           no later vertex or reference in it will be read by the interpolator. */
        if (!g_over[g_side] && g_nrun[g_side] < RUN_MAX) {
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
    v.v.z = (z > g_st.zmax ? g_st.zmax : z) * g_st.zscale;
    v.v.rgba = rs.rgba;
    if (g_st.fst) {
        v.v.s = (float)rs.u / 16.0f;
        v.v.t = (float)rs.v / 16.0f;
        v.v.q = 1.0f;
    } else {
        v.v.s = rs.s * (float)g_st.tw;
        v.v.t = rs.t * (float)g_st.th;
        v.v.q = rs.q != 0.0f ? rs.q : 1.0f;
    }
    if (g_st.thalf)
        v.v.t += 0.5f * v.v.q;              /* The texture is a piece of this screen, and the game's V is a line of
                                               the field as the PS2 draws it, half a line lower in every second
                                               one. Here the pictures do not move, so neither may the V. */
    v.v.f = (float)f;
    v.kick = (u16)kick;
    v.stage = stage && !g_st.fst;
    if (!g_over[g_side])
        g_run_push(&v);
    g_step(&g_st, type, gq, &g_nv, &v);
}

/* ---------------------------------------------------------------- skinned batches (render.c r_skin)

   A batch the host's GPU computes (dw2_host.h dw2_gpu_skin), drawn with the state its material and state words
   left, as gpu_vertex would draw its vertices: the drawing state built, the target marked drawn, a scene draw (in a
   wide picture over the whole width, as g_emit does with what is not flat). Interpolated skinned models retain
   their unit transforms and ordered spans separately from the ordinary vertices.

   A battle's crowd is a few hundred batches a model, ten-odd triangles each: batches that follow each other with
   one drawing state wait in `sk` and go to the host as one call (one draw there), with the units' blocks they need
   (RC_SKIN_UNIT, kept in sk.units until their batches are drawn). Every other call into the host draws them first
   (the g_api wrappers below), so the host's drawing keeps this thread's order. */
volatile int dw2_skin_gpu;                 /* the drawing thread can draw skinned batches now (native_model.c reads it) */
#define SK_ROWS 8192
#define SK_UNITS (2u << 20)
static struct {
    int n;                                 /* batches waiting */
    int before;                            /* replay after this many ordinary runs */
    gstate st;                             /* their drawing state */
    u64 span_id;
    u32 textures[32], ntex, limit;
    u32 wraps[64], allow_wrap, stage_sizes, varied;
    unsigned char indices[SK_ROWS];
    dw2_gpu_skin_row *row, *scratch;
    u8 *units;                             /* the units' blocks: lo the first the waiting batches need, cur the last */
    u8 *retained;                         /* contiguous scene inputs until their last use in this field */
    u32 used, cur, lo, have;
    u32 frame, span_frame, compact, borrowed;
} sk;
static const dw2_gpu_api *gpu_host;        /* the host's own table (gpu is g_api, its calls behind g_skin_flush) */

/* A 120 Hz picture reuses this tick's draw order, material spans and mesh
   references. Only the previous tick's pose blocks outlive presentation.
   The stable slot, model and consecutive draw number must all agree. */
/* Terrain can fill the entire 32 MiB model pool on its own. It is
   immutable and expires with this field, so it needs neither the other
   history side nor a mixed pose. Keep a single separate copy. */
#define SCENE_STAGE_BYTES (96u << 20)
#if __SIZEOF_POINTER__ == 8
/* The send thread writes complete, immutable terrain blocks. Their
   commands publish the offsets through q_head. Unlike the command
   queue, storage stays pinned through all camera samples of a field.
   Positions count quadwords, including any gap at the wrap. */
#define CELL_QW (1u << 20)
static struct {
    u32 *data;
    u32 head;
    u32 consumed __attribute__((aligned(64)));
    _Atomic(u32) released;
} cells;

static int cell_reserve(u32 words, u32 *start)
{
    u32 at = cells.head, tail = __atomic_load_n(&cells.released, __ATOMIC_ACQUIRE);
    u32 left = CELL_QW - (at & (CELL_QW - 1));
    if (left < words) at += left;
    if (at + words - tail > CELL_QW) return 0;
    if (!cells.data) cells.data = dw2_big_alloc(CELL_QW * 16);
    *start = at;
    cells.head = at + words;
    return 1;
}

static u32 *cell_data(u32 at)
{
    return cells.data + (at & (CELL_QW - 1)) * 4;
}

static void cell_release(void)
{
    __atomic_store_n(&cells.released, cells.consumed, __ATOMIC_RELEASE);
}

#define POSE_UNITS 16384
#define POSE_BYTES (32u << 20)
#define POSE_ROWS (1024u << 10)
#else
#define POSE_UNITS 8192
#define POSE_BYTES (16u << 20)
#define POSE_ROWS (512u << 10)
#endif
#define POSE_HASH (POSE_UNITS * 2)
#define POSE_SPANS 16384
typedef struct {
    u64 slot, model;
    u32 serial, at, size, previous;
} pose_unit;
typedef struct {
    u32 count, bytes;
    u32 hash[POSE_HASH];
    pose_unit unit[POSE_UNITS];
    u8 *data;
} pose_frame;
#if __SIZEOF_POINTER__ == 8
typedef struct {
    dw2_scene_pose pose;
    u32 at;
} scene_model;
#endif
typedef struct {
    int before;
    gstate st;
    u32 at, size, first, rows, ntex, textures[32];
    u32 varied, wraps[64], stage;
    const u8 *terrain;
    u64 capture_id;
} pose_span;
static struct {
    pose_frame *frame;
    pose_span *span;
    dw2_gpu_skin_row *row;
    u8 *index, *mixed, *stage;
    u32 stage_bytes;
    u32 spans, rows, pairs, singles, misses;
    u64 next_id;
#if __SIZEOF_POINTER__ == 8
    u32 model_count;
    scene_model model[POSE_UNITS];
#endif
} poses;

static void pose_overflow(u32 bytes, int rows)
{
    if (poses.misses++ < 3) {
        char line[184];
        const pose_frame *p = poses.frame ? &poses.frame[g_side] : 0;
        snprintf(line, sizeof line, "tick %u falling back at %u units, %u model bytes, %u stage bytes, %u rows, %u spans, next %u bytes and %d rows",
                 dw2_draw_clock, p ? p->count : 0, p ? p->bytes : 0, poses.stage_bytes, poses.rows, poses.spans, bytes, rows);
        dw2_log("pose history: ", line);
    }
    g_over[g_side] = 1;
}

static u8 *pose_save(const u32 *block, u32 bytes, const u32 *ids, u32 serial)
{
    pose_frame *cur, *prev;
    pose_unit *p;
    u32 h, i;
    if (!poses.frame) {
        poses.frame = dw2_big_alloc(2 * sizeof *poses.frame);
        __builtin_memset(poses.frame, 0, 2 * sizeof *poses.frame);
        for (i = 0; i < 2; ++i)
            poses.frame[i].data = dw2_big_alloc(POSE_BYTES);
        poses.mixed = dw2_big_alloc(POSE_BYTES);
        poses.span = dw2_big_alloc(POSE_SPANS * sizeof *poses.span);
        poses.row = dw2_big_alloc(POSE_ROWS * sizeof *poses.row);
        poses.index = dw2_big_alloc(POSE_ROWS);
    }
    if (scene_capture && bytes >= 32 && block[6] == DW2_RAW_STAGE) {
        u8 *dst;
        if (bytes < 18 * 16 || bytes > SCENE_STAGE_BYTES - poses.stage_bytes) {
            pose_overflow(bytes, 0);
            return 0;
        }
        if (sk.borrowed) {
            poses.stage_bytes += bytes;
            return (u8 *)block;
        }
        if (!poses.stage) poses.stage = dw2_big_alloc(SCENE_STAGE_BYTES);
        dst = poses.stage + poses.stage_bytes;
        __builtin_memcpy(dst, block, bytes);
        poses.stage_bytes += bytes;
        return dst;
    }
    cur = &poses.frame[g_side];
    prev = &poses.frame[g_side ^ 1];
    if (cur->count == POSE_UNITS || bytes > POSE_BYTES - cur->bytes || bytes < 10 * 16) {
        pose_overflow(bytes, 0);
        return 0;
    }
    p = &cur->unit[cur->count];
    p->slot = ids ? ids[0] | (u64)ids[1] << 32 : 0;
    p->model = ids ? ids[2] | (u64)ids[3] << 32 : 0;
    p->serial = serial;
    p->at = cur->bytes;
    p->size = bytes;
    p->previous = ~0u;
    __builtin_memcpy(cur->data + cur->bytes, block, bytes);
    cur->bytes += bytes;
    h = (u32)((p->slot * 0x9e3779b97f4a7c15ull) >> 50);
    if (!scene_capture && p->slot && serial > 1) {
        for (i = h; prev->hash[i]; i = (i + 1) & (POSE_HASH - 1)) {
            const pose_unit *a = &prev->unit[prev->hash[i] - 1];
            if (p->slot == a->slot && p->model == a->model && bytes == a->size && (a->serial + 1 == serial || a->serial == serial)) {
                /* Bone zero's translation in camera space. A cut, a jump
                   through the near plane or a teleport uses the new pose. */
                const float *x = (const float *)(prev->data + a->at) + 9 * 4;
                const float *y = (const float *)block + 9 * 4;
                if (x[3] > 1 && y[3] > 1 && __builtin_fabsf(x[3] - y[3]) < 1200.0f &&
                    __builtin_fabsf(x[0] / x[3] - y[0] / y[3]) < 120.0f &&
                    __builtin_fabsf(x[1] / x[3] - y[1] / y[3]) < 96.0f)
                    p->previous = a->at;
                break;
            }
        }
    }
    if (!scene_capture && p->slot) {
        while (cur->hash[h]) h = (h + 1) & (POSE_HASH - 1);
        cur->hash[h] = cur->count + 1;
    }
    cur->count++;
    return scene_capture ? cur->data + p->at : 0;
}

static void pose_capture(void)
{
    u32 size = sk.used - sk.lo;
    int stage = scene_capture && sk.compact == 2;
    u32 end = stage ? poses.stage_bytes : poses.frame ? poses.frame[g_side].bytes : 0;
    pose_span *s;
    if (!poses.frame || poses.spans >= POSE_SPANS || (u32)sk.n > POSE_ROWS - poses.rows ||
        size > end) {
        pose_overflow(size, sk.n);
        return;
    }
    s = &poses.span[poses.spans++];
    s->stage = stage;
    s->terrain = stage && sk.borrowed ? sk.retained + sk.lo : 0;
    s->capture_id = scene_capture ? ((u64)g_tick << 32) | (u32)++poses.next_id : 0;
    s->before = sk.before;
    s->st = sk.st;
    s->at = end - size;
    s->size = size;
    s->first = poses.rows;
    s->rows = (u32)sk.n;
    s->ntex = sk.ntex;
    s->varied = sk.varied;
    if (sk.varied)
        __builtin_memcpy(s->wraps, sk.wraps, sk.ntex * 2 * sizeof *sk.wraps);
    __builtin_memcpy(s->textures, sk.textures, sk.ntex * sizeof *s->textures);
    if (sk.row != poses.row + poses.rows)
        __builtin_memcpy(poses.row + poses.rows, sk.row, sk.n * sizeof *sk.row);
    __builtin_memcpy(poses.index + poses.rows, sk.indices, sk.n);
    poses.rows += sk.n;
}

/* A captured block already has stable storage for this entire field.
   Borrow a contiguous range for the original submit, too. If capture
   fails halfway through a span, preserve all pending units in sk.units. */
static void skin_detach(void)
{
    if (sk.retained) {
        __builtin_memcpy(sk.units, sk.retained, sk.used);
        sk.retained = 0;
    }
}

static void skin_store(const u32 *block, u32 bytes, u8 *saved)
{
    if (!sk.used) sk.retained = saved;
    if (sk.retained && saved != sk.retained + sk.used) skin_detach();
    if (!sk.retained) __builtin_memcpy(sk.units + sk.used, block, bytes);
    sk.cur = sk.used;
    sk.used += bytes;
    sk.have = 1;
}

static void g_skin_flush(void)
{
    dw2_gpu_draw d, df;
    dw2_gpu_skin s;
    if (!sk.n)
        return;
    if ((scene_capture || (!sk.compact && dw2_skin_between)) && !g_over[g_side])
        pose_capture();
    g_draw_of(&sk.st, &d);
    df = d;
    s.ofx = sk.st.ofx; s.ofy = sk.st.ofy;
    s.zmax = sk.st.zmax; s.zscale = sk.st.zscale;
    s.fst = sk.st.fst; s.iip = sk.st.iip; s.thalf = sk.st.thalf;
    s.textures = sk.textures;
    s.ntextures = sk.ntex;
    s.texture_indices = sk.indices;
    s.model_frame = sk.span_frame;
    s.wraps = sk.varied ? sk.wraps : 0;
    s.projection = 0;
    s.capture_id = scene_capture && !g_over[g_side] ? poses.span[poses.spans - 1].capture_id : 0;
    g_host[0]++;
    g_stats[0]++;
    G_HOST(1, gpu_host->skin_draw(&d, g_draw_failed(&sk.st, &df) ? &df : 0, &s, sk.row, sk.n, (sk.retained ? sk.retained : sk.units) + sk.lo, sk.used - sk.lo));
    sk.n = 0;
    if (sk.cur) {                          /* only the last unit's block is kept (its weapons may follow) */
        if (sk.retained) sk.retained += sk.cur;
        else __builtin_memmove(sk.units, sk.units + sk.cur, sk.used - sk.cur);
        sk.used -= sk.cur;
        sk.cur = 0;
    }
    sk.lo = 0;
}

/* RC_SKIN_UNIT: a unit's block (qwc quadwords) for the batches after it */
static void g_skin_unit(const u32 *block, u32 qwc, const u32 *ids, u32 serial, u32 borrowed)
{
    u32 n = qwc * 16;
    if (!sk.units) {
        sk.units = dw2_big_alloc(SK_UNITS);
        sk.scratch = sk.row = dw2_big_alloc(SK_ROWS * sizeof *sk.row);
    }
    if (qwc < 2 || qwc > SK_UNITS / 32) {
        sk.have = 0;
        return;
    }
    u32 compact = block[6] == DW2_RAW_STAGE ? 2 : block[6] == DW2_RAW_POSE;
    if (!scene_capture || g_over[g_side]) borrowed = 0;
    /* A span must use one contiguous allocation. End it on ring wrap,
       when switching to inline packets, or after a failed capture. */
    if (sk.used + n > SK_UNITS || sk.compact != compact || borrowed != sk.borrowed ||
        (borrowed && sk.used && (!sk.retained || sk.retained + sk.used != (const u8 *)block))) {
        g_skin_flush();
        sk.used = sk.cur = 0;              /* (the last block is not needed any more: this one follows it) */
    }
    sk.compact = compact;
    sk.borrowed = borrowed;
#if __SIZEOF_POINTER__ == 8
    /* Pin the snapshot when its first model arrives. A long driver call
       later in the field must not let the producer recycle this pose. */
    if (scene_capture && !scene_ticket && ids && (serial & DW2_SCENE_TAG)) {
        scene_ticket = serial;
        scene_phases = dw2_scene_acquire(serial);
    }
#endif
    u8 *saved = 0;
    if ((scene_capture || (!sk.compact && dw2_skin_between)) && !g_over[g_side]) {
        saved = pose_save(block, n, ids, serial);
    }
    sk.frame = ids || dw2_skin_between ? 0 : serial;
    if (sk.n && sk.span_frame != sk.frame) sk.span_frame = 0;
    skin_store(block, n, saved);
}

static u32 skin_wrap(const gstate *s, int axis)
{
    /* The game stores each texture dimension as a four-bit exponent.
       Keep it beside the clamp for mixed-size terrain materials. */
    u32 size = 0;
    if (sk.stage_sizes && sk.compact == 2) {
        u32 dim = axis ? s->th : s->tw;
        if (dim && dim <= 32768 && !(dim & (dim - 1)))
            size = (1u << 26) | ((u32)__builtin_ctz(dim) << 22);
    }
    return size | (u32)s->clamp[axis * 2] | ((u32)s->clamp[axis * 2 + 1] << 10) |
           (((s->flags >> (axis ? G_WMT_SHIFT : G_WMS_SHIFT)) & 3u) << 20);
}

static __inline__ u32 skin_row(dw2_gpu_skin_row *r, const void *mesh, u32 bytes, u32 count,
                              u32 kind, u32 bone, u32 type, u32 unit)
{
    r->mesh = mesh;
    r->mesh_bytes = bytes;
    r->count = count;
    r->kind = kind;
    r->prim = type;
    r->bone = bone;
    r->unit = unit;
    return type == 3 ? count / 3 : count - 2;
}

static __inline__ void skin_append(const void *mesh, u32 bytes, u32 count, u32 kind, u32 bone, u32 type, u32 index)
{
    sk.indices[sk.n] = (unsigned char)index;
    dw2_draw_stats[0] += skin_row(&sk.row[sk.n++], mesh, bytes, count, kind, bone, type, sk.cur - sk.lo);
}

/* The preceding row selected a static material. Fill the rest of its
   run in order, charging the target and primitive totals just once.
   Leave a changed material, malformed row or full span to g_skin. */
static __inline__ u32 skin_repeat(const r_skin_item *rows, u32 n, u32 kind, u32 type)
{
    u32 used = 0, primitives = 0, unit = sk.cur - sk.lo;
    u32 at = sk.n;
    unsigned char index = sk.indices[at - 1];
    if (n > SK_ROWS - at) n = SK_ROWS - at;
    for (; used < n; ++used) {
        const r_skin_item *r = rows + used;
        if (r->flags != rows->flags || r->descriptor != rows->descriptor || r->wrap != rows->wrap ||
            r->count < 3 || r->count > 256) break;
        sk.indices[at + used] = index;
        primitives += skin_row(&sk.row[at + used], (const void *)(dw2_uptr)r->mesh, r->bytes,
                               r->count, kind, r->bone, type, unit);
    }
    sk.n += used;
    gt[g_st.target].gen += used;
    dw2_draw_stats[0] += primitives;
    return used;
}

/* A successful append establishes a valid material for the next identical
   row of the same uninterrupted list. */
static int g_skin(const void *mesh, u32 bytes, u32 count, u32 kind, u32 bone)
{
    gstate ws;
    skin_binding *binding = 0;
    int type = (int)rs.prim.type;
    u32 index = 0;
    if (!gpu_on || !gpu_host || dw2_host->version < 12 || !gpu_host->skin_draw || !sk.have)
        return 0;
    /* Only a repeated compact material leaves g_dirty clear. The previous
       row already did the state transition and selected its table entry. */
    if (!g_dirty && g_static_texture && sk.n && sk.n < SK_ROWS && g_st.target >= 0 && !g_st.skip &&
        type >= 3 && type <= 5 && count >= 3 && count <= 256) {
        gt[g_st.target].gen++;
        index = sk.indices[sk.n - 1];
        goto append;
    }
    if (g_dirty)
        binding = skin_state();
    g_dirty = 0;
    g_newprim = 1;                          /* (what is drawn after it starts its own primitive) */
    g_nv = 0;
    g_run = 0;
    if (!dw2_skin_between && !scene_capture)
        g_over[g_side] = 1;
    if (g_st.target < 0 || g_st.skip || (type != 3 && type != 4 && type != 5) || count < 3 || count > 256)
        return 0;
    gt[g_st.target].dirty = 1;
    gt[g_st.target].live = 1;
    gt[g_st.target].gen++;
    int wide = g_st.wide;
    if (g_wide) {
        wide = !dw2_opening_runs;
        g_bg = 0;
        if (wide)
            g_bars_black = 0;
    }
    /* A validated texture binding keeps its slot until this span
       flushes. Avoid a second copy of the draw state on a hit. */
    if (!gb_n && sk.n && sk.n < SK_ROWS && binding && binding->span == sk.span_id &&
        sk.st.wide == wide) {
        index = binding->index;
        goto append;
    }
    ws = g_st;
    ws.wide = wide;
    g_flush();                              /* (in order with what came before) */
    if (sk.n >= SK_ROWS)
        g_skin_flush();
    if (sk.n && __builtin_memcmp(&sk.st, &ws, sizeof ws)) {
        /* Keep the order, including translucent triangles. A second pass on
           alpha failure must stay beside its own first pass. The wrappers
           below also split the span before uploads, frees or feedback. */
        int tex = ws.texture;
        u64 key = ws.texkey;
        if (sk.limit > 1 && !sk.st.fail && tex >= 0 && sk.st.texture >= 0) {
            const u32 bits = (3u << G_WMS_SHIFT) | (3u << G_WMT_SHIFT);
            u32 u = skin_wrap(&ws, 0), v = skin_wrap(&ws, 1);
            int varied = sk.allow_wrap && !dw2_skin_between && (u != sk.wraps[0] || v != sk.wraps[1]);
            if (varied) {
                ws.flags = (ws.flags & ~bits) | (sk.st.flags & bits);
                __builtin_memcpy(ws.clamp, sk.st.clamp, sizeof ws.clamp);
                if (u & v & sk.wraps[0] & sk.wraps[1] & (1u << 26)) {
                    ws.tw = sk.st.tw;
                    ws.th = sk.st.th;
                }
            }
            ws.texture = sk.st.texture;
            ws.texkey = sk.st.texkey;
            if (!__builtin_memcmp(&sk.st, &ws, sizeof ws)) {
                while (index < sk.ntex && (sk.textures[index] != (u32)tex ||
                       sk.wraps[2 * index] != u || sk.wraps[2 * index + 1] != v)) index++;
                if (index < sk.limit) {
                    if (index == sk.ntex) {
                        sk.wraps[2 * index] = u;
                        sk.wraps[2 * index + 1] = v;
                        sk.textures[sk.ntex++] = (u32)tex;
                    }
                    sk.varied |= varied;
                    goto append;
                }
            }
            if (varied) {
                ws.flags = g_st.flags;
                ws.tw = g_st.tw;
                ws.th = g_st.th;
                __builtin_memcpy(ws.clamp, g_st.clamp, sizeof ws.clamp);
            }
            ws.texture = tex;
            ws.texkey = key;
        }
        g_skin_flush();
    }
    if (!sk.n) {
        /* Fill the final history range directly. It survives through
           every view and cannot overlap the next group. Keep scratch
           for an uncaptured field or a partial last range. */
        sk.row = scene_capture && !g_over[g_side] && poses.row && poses.rows <= POSE_ROWS - SK_ROWS
               ? poses.row + poses.rows : sk.scratch;
        ++sk.span_id;
        sk.st = ws;
        sk.span_frame = sk.frame;
        sk.before = g_nrun[g_side];
        sk.lo = sk.cur;
        sk.textures[0] = (u32)ws.texture;
        sk.wraps[0] = skin_wrap(&ws, 0);
        sk.wraps[1] = skin_wrap(&ws, 1);
        sk.varied = 0;
        sk.ntex = 1;
        index = 0;
    }
append:
    if (binding) {
        binding->span = sk.span_id;
        binding->index = index;
    }
    skin_append(mesh, bytes, count, kind, bone, (u32)type, index);
    return 1;
}

/* the host's table as this file calls it: every call but option draws the waiting skinned batches first */
static dw2_gpu_api g_api;
static void w_target(int id, int w, int h, int ymul, int depth) { g_skin_flush(); gpu_host->target(id, w, h, ymul, depth); }
static int w_texture(int handle, int w, int h, const unsigned int *rgba) { g_skin_flush(); return gpu_host->texture(handle, w, h, rgba); }
static void w_texture_part(int handle, int x, int y, int w, int h, const unsigned int *rgba)
{
    g_skin_flush();
    gpu_host->texture_part(handle, x, y, w, h, rgba);
}
static void w_texture_free(int handle) { g_skin_flush(); gpu_host->texture_free(handle); }
static void w_draw(const dw2_gpu_draw *d) { g_skin_flush(); gpu_host->draw(d); }
static void w_read(int t, int x, int y, int w, int h, unsigned int *rgba) { g_skin_flush(); gpu_host->read(t, x, y, w, h, rgba); }
static void w_write(int t, int x, int y, int w, int h, const unsigned int *rgba) { g_skin_flush(); gpu_host->write(t, x, y, w, h, rgba); }
static void w_show(int t, int x, int y, int w, int h)
{
    g_skin_flush();
    gpu_host->show(t, x, y, w, h);
#if __SIZEOF_POINTER__ == 8
    /* Intervals between completed host shows, not GPU scanout. The existing averages
       can hide a missed refresh. Keep this entirely on the drawing thread. */
    static long long prev;
    static u32 hist[1001], samples, late, worst;
    long long now = dw2_now_us();
    if (prev && now >= prev) {
        u32 us = now - prev > 1000000000 ? 1000000000 : (u32)(now - prev);
        hist[us < 100000 ? (us + 50) / 100 : 1000]++;
        if (us >= 25000) late++;
        if (us > worst) worst = us;
        if (++samples == 600) {
            u32 i = 0, sum = hist[0], p95;
            char line[160];
            while (sum < 570) sum += hist[++i];
            p95 = i;
            while (sum < 594) sum += hist[++i];
            snprintf(line, sizeof line, "600 host intervals: p95 %u.%u%s ms, p99 %u.%u%s ms, max %u.%u ms, %u at least 25 ms",
                     p95 / 10, p95 % 10, p95 == 1000 ? "+" : "", i / 10, i % 10, i == 1000 ? "+" : "",
                     worst / 1000, worst / 100 % 10, late);
            dw2_log("pacing: ", line);
            __builtin_memset(hist, 0, sizeof hist);
            samples = late = worst = 0;
        }
    }
    prev = now;
#endif
}
static void w_flush(void) { g_skin_flush(); gpu_host->flush(); }
static void w_texture_copy(int handle, int x, int y, int w, int h, int target, int sx, int sy, const dw2_gpu_texalpha *alpha)
{
    g_skin_flush();
    gpu_host->texture_copy(handle, x, y, w, h, target, sx, sy, alpha);
}
static const dw2_gpu_api *g_api_of(const dw2_gpu_api *host)
{
    if (dw2_host->version < 12 || !host->skin_draw)
        return host;                        /* (an older host: no skinned batches, its table as it is) */
    gpu_host = host;
    sk.limit = 1;
    sk.allow_wrap = dw2_host->version >= 15 && host->option(DW2_OPT_GPU_WRAP);
    sk.stage_sizes = sk.allow_wrap && dw2_host->version >= 18;
    if (dw2_host->version >= 13) {
        int limit = host->skin_texture_limit ? host->skin_texture_limit() : 1;
        sk.limit = limit < 1 ? 1 : limit > 32 ? 32 : (u32)limit;
        g_api = *host;
    } else {
        __builtin_memcpy(&g_api, host, __builtin_offsetof(dw2_gpu_api, skin_texture_limit));
        g_api.skin_texture_limit = 0;
    }
    g_api.target = w_target; g_api.texture = w_texture; g_api.texture_part = w_texture_part;
    g_api.texture_free = w_texture_free; g_api.draw = w_draw; g_api.read = w_read; g_api.write = w_write;
    g_api.show = w_show; g_api.flush = w_flush;
    if (host->texture_copy)
        g_api.texture_copy = w_texture_copy;
    return &g_api;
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
   it refers to by address (r_object): each piece of the stage from its own block, the same in every tick; each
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
static struct { rname a, b; } *g_twin;       /* twins: a block and the other copy of it */

static rname tw_get(rname a)
{
    u32 h = (RN_HASH(a) * 0x9e3779b1u) >> 18, n;
    for (n = 0; n < 32 && g_twin[h].a; n++, h = (h + 1) & (TW_N - 1))
        if (g_twin[h].a == a)
            return g_twin[h].b;
    return 0;
}

static void tw_set(rname a, rname b)
{
    u32 h = (RN_HASH(a) * 0x9e3779b1u) >> 18, n;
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
    static rname *set, *cnt;
    rname unit = 0;
    int i, k;
    if (!set) {
        set = dw2_big_alloc(32768 * sizeof(rname));
        cnt = dw2_big_alloc(32768 * 2 * sizeof(rname));
    }
    __builtin_memset(set, 0, 32768 * sizeof(rname));
    __builtin_memset(cnt, 0, 32768 * 2 * sizeof(rname));
    for (i = 0; i < no; i++) {
        u32 h = (RN_HASH(other[i].addr) * 0x9e3779b1u) >> 17;
        for (k = 0; k < 64 && set[h] && set[h] != other[i].addr; k++)
            h = (h + 1) & 32767;
        set[h] = other[i].addr;
    }
    for (i = 0; i < n; i++) {                /* how often the tick draws from each address */
        u32 h = (RN_HASH(r[i].addr) * 0x9e3779b1u) >> 17;
        for (k = 0; k < 64 && cnt[h * 2] && cnt[h * 2] != r[i].addr; k++)
            h = (h + 1) & 32767;
        cnt[h * 2] = r[i].addr;
        cnt[h * 2 + 1]++;
    }
    for (i = 0; i < n; i++) {
        rname a = r[i].addr, t, name;
        u32 h = (RN_HASH(a) * 0x9e3779b1u) >> 17, both = 0, uses = 1;
        for (k = 0; k < 64 && set[h]; k++, h = (h + 1) & 32767)
            if (set[h] == a) {
                both = 1;
                break;
            }
        h = (RN_HASH(a) * 0x9e3779b1u) >> 17;
        for (k = 0; k < 64 && cnt[h * 2]; k++, h = (h + 1) & 32767)
            if (cnt[h * 2] == a) {
                uses = (u32)cnt[h * 2 + 1];
                break;
            }
        t = both ? 0 : tw_get(a);
        if (t) {                             /* a unit's own block */
            name = a < t ? a : t;
            unit = name;
            r[i].key = mix32(0x1234567u, RN_HASH(name));
        } else if (both) {
            /* the same block in both ticks: a piece of the stage (drawn once: its address names it), or a
               model's, shared by the units of its kind (the unit's block before it tells them apart) */
            name = a;
            r[i].key = mix32(mix32(0x1234567u, RN_HASH(name)), uses > 1 ? RN_HASH(unit) : 0);
        } else {                             /* new, twin not known yet: a block of its own, no partner */
            name = a;
            unit = a;
            r[i].key = mix32(0x7654321u, RN_HASH(name));
        }
        if (!r[i].key)
            r[i].key = 1;
    }
}

/* learn twins from two adjacent ticks' lists */
static void g_ref_twins(const gref *c, int nc, const gref *p, int np)
{
    static rname *set;
    int i, j, k, pass;
    if (!set)
        set = dw2_big_alloc(32768 * 2 * sizeof(rname));
    for (pass = 0; pass < 2; pass++) {       /* each list's addresses: set[0..] the previous tick's, then this one's */
        const gref *l = pass ? c : p;
        int n = pass ? nc : np;
        rname *sp = set + pass * 32768;
        __builtin_memset(sp, 0, 32768 * sizeof(rname));
        for (i = 0; i < n; i++) {
            u32 h = (RN_HASH(l[i].addr) * 0x9e3779b1u) >> 17;
            for (k = 0; k < 64 && sp[h] && sp[h] != l[i].addr; k++)
                h = (h + 1) & 32767;
            sp[h] = l[i].addr;
        }
    }
#define IN(pass, a) ({ u32 h_ = (RN_HASH(a) * 0x9e3779b1u) >> 17; int f_ = 0, k_; \
        for (k_ = 0; k_ < 64 && set[(pass) * 32768 + h_]; k_++, h_ = (h_ + 1) & 32767) \
            if (set[(pass) * 32768 + h_] == (a)) { f_ = 1; break; } f_; })
    /* the block beside it, the same size, that the other tick drew from and this one did not */
    for (i = 0; i < nc; i++) {
        rname a = c[i].addr;
        u32 sz = c[i].size;
        if (IN(0, a) || tw_get(a))
            continue;
        if (IN(0, a - sz) && !IN(1, a - sz)) { tw_set(a, a - sz); tw_set(a - sz, a); }
        else if (IN(0, a + sz) && !IN(1, a + sz)) { tw_set(a, a + sz); tw_set(a + sz, a); }
    }
    /* the block at the same place in the list, between blocks that are the same in both lists */
    for (i = 0, j = 0; i < nc && j < np; ) {
        rname a = c[i].addr, b = p[j].addr;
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

/* Interpolate only the floating-point matrix rows. The two transforms
   already contain the camera and lighting. Leave flags, bone counts, alpha
   and clipping constants in the current unit's header alone. */
static void pose_mix(void)
{
    pose_frame *b = &poses.frame[g_side], *a = &poses.frame[g_side ^ 1];
    u32 i, j;
    for (i = 0; i < b->count; ++i) {
        const pose_unit *u = &b->unit[i];
        const u8 *src = b->data + u->at;
        u8 *dst = poses.mixed + u->at;
        if (u->previous == ~0u) {
            __builtin_memcpy(dst, src, u->size);
            poses.singles++;
        } else {
            typedef float vec4 __attribute__((vector_size(16), may_alias));
            const vec4 *old = (const vec4 *)(a->data + u->previous);
            const vec4 *now = (const vec4 *)src;
            vec4 *out = (vec4 *)dst;
            __builtin_memcpy(dst, src, 6 * 16);
            for (j = 6; j < u->size / 16; ++j)
                out[j] = old[j] + (now[j] - old[j]) * g_frac;
            poses.pairs++;
        }
    }
}

static void pose_submit(const pose_span *span, const struct dw2_scene_projection *projection)
{
    dw2_gpu_draw d, df;
    dw2_gpu_skin s;
    const gstate *st = &span->st;
    if (st->target != g_ic_src)
        return;
    g_flush();
    g_draw_of(st, &d);
    d.target = g_ic_id;
    if (d.ztarget >= 0)
        d.ztarget = ID_IZ;
    df = d;
    s.ofx = st->ofx; s.ofy = st->ofy;
    s.zmax = st->zmax; s.zscale = st->zscale;
    s.fst = st->fst; s.iip = st->iip; s.thalf = st->thalf;
    s.textures = span->textures;
    s.ntextures = span->ntex;
    s.texture_indices = poses.index + span->first;
    s.model_frame = 0;
    s.wraps = span->varied ? span->wraps : 0;
    s.projection = projection;
    s.capture_id = span->capture_id;
    g_host[0]++;
    g_stats[0]++;
    G_HOST(1, gpu_host->skin_draw(&d, g_draw_failed(st, &df) ? &df : 0, &s,
                                  poses.row + span->first, (int)span->rows,
                                  span->terrain ? span->terrain : (span->stage ? poses.stage : poses.mixed) + span->at,
                                  span->size));
}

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
    u32 span = 0;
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
    if (poses.spans)
        pose_mix();
    for (i = 0; i < nc; i++) {
        grun *r = &g_runs[cur][i];
        const graw *b = B + r->first;
        graw *o = g_lerp + r->first;
        gstate st;
        while (span < poses.spans && poses.span[span].before <= i)
            pose_submit(&poses.span[span++], 0);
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
    while (span < poses.spans)
        pose_submit(&poses.span[span++], 0);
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
        return r->type == 6 && r->n >= 2 && !(r->st.blend >> 16) && !(r->st.flags & G_ATE) && !r->st.skip &&
               v[0].v.x <= 0.0f && v[0].v.y <= 0.0f && v[1].v.x >= (float)w && v[1].v.y >= (float)h;
    }
    return 0;
}

/* ---------------------------------------------------------------- the picture that turns grey

   In the opening's eighth scene the picture stops and loses its colour: CGrayOut fetches the frame buffer
   (sceGsExecStoreImage), moves every pixel's red and blue two steps toward its green each frame, and loads the
   result back into the buffer on show. Through GS memory that is the PS2's 640 x 224 again, in a sequence drawn
   at the internal resolution. Here the host keeps the picture as it drew it (texture_copy) and draws it back
   through the same arithmetic in its shader (G_GRAY). No game code is involved: the fetch of a whole
   frame buffer while the opening runs is the start (dw2_draw_store_image, gray_take, above), and each load of the
   picture's upper part into a buffer after that is a step (gpu_xfer); the loads themselves reach GS memory only. */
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
            return;                         /* (no GPU renderer: nothing draws) */
        if (dw2_host->version < 10 || !gpu->texture_copy || ti < 0 || !(gt[ti].dirty || gt[ti].live)) {
            char tl[100];
            snprintf(tl, sizeof tl, "block %x: host version %u, target %d", base, dw2_host->version, ti);
            dw2_log("gs gpu: the picture to turn grey is not the renderer's: ", tl);
            return;
        }
        if (g_gray_tex < 0) {
            __builtin_memset(g_px, 0, 1024u * 256u * 4u);
            g_gray_tex = gpu->texture(-1, 1024, 256, g_px);
        }
        g_gray_w = gt[ti].w; g_gray_h = gt[ti].h; g_gray_bw = (int)gt[ti].bw;
        {
            dw2_gpu_texalpha as32 = { 32, 0, 0, 0 };
            gpu->texture_copy(g_gray_tex, 0, 0, g_gray_w, g_gray_h, ti, 0, 0, &as32);
        }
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
        __builtin_memset(&bs, 0, sizeof bs);
        bs.target = ti; bs.ztarget = -1; bs.texture = g_gray_tex;
        bs.flags = G_TME | G_FST | 1u << G_TFX_SHIFT | G_TCC | G_GRAY |
                   1u << G_WMS_SHIFT | 1u << G_WMT_SHIFT;
        bs.aref = (int)level;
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

unsigned int dw2_draw_show_us[2];            /* how long the host took to show the last two pictures (DW2_OPENINGLOG) */

/* the pictures of the tick before that are due (now: no more waiting; of those left only the last is shown, the
   tick's own) */
static void gpu_pending(int now)
{
    while (g_pend_at < g_npend && (now || dw2_now_us() >= g_pend[g_pend_at].due)) {
        int k = g_pend_at++;
        int newer_due = scene_queue && k + 1 < g_npend && dw2_now_us() >= g_pend[k+1].due;
        if (!dw2_draw_present_hold && !newer_due && (!now || k == g_npend - 1)) {
            g_host[3]++;
            long long start = scene_queue ? dw2_now_us() : 0;
            G_HOST(2, gpu->show(g_pend[k].id, g_pend[k].x, g_pend[k].y, g_pend[k].w, g_pend[k].h));
            if (scene_queue) ++scene_shows;
            if (start) {
                u32 finish = (u32)dw2_now_us();
                u32 gap = finish - scene_time.last;
                if (scene_time.last && gap > scene_time.gap) {
                    scene_time.gap = gap;
                    scene_time.peak_phase = scene_time.phase;
                    scene_time.show = finish - (u32)start;
                    scene_time.late = start > g_pend[k].due ? (u32)(start - g_pend[k].due) : 0;
                }
                scene_time.last = finish;
            }
        } else if (scene_queue) ++scene_discarded;
    }
    if (g_npend == g_pend_at) g_npend = g_pend_at = scene_queue = 0;
}

static void pend_add(int id, int x, int y, int w, int h, long long due)
{
    if (g_npend < PEND_MAX) {
        g_pend[g_npend].id = id; g_pend[g_npend].x = x; g_pend[g_npend].y = y; g_pend[g_npend].w = w; g_pend[g_npend].h = h;
        g_pend[g_npend++].due = due;
    }
}

static volatile int g_opening_over;        /* dw2_pc_opening(0): its textures can go (the drawing thread frees them) */
static void gpu_tick_end(int was_gpu)
{
    int i;
#if __SIZEOF_POINTER__ == 8
    poses.model_count = 0;
    if (scene_phases) dw2_scene_release();
    scene_ticket = scene_phases = 0;
#endif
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
    skin_detach();
#if __SIZEOF_POINTER__ == 8
    sk.borrowed = 0;
    cell_release();
#endif
    g_gpu_frame[g_side] = was_gpu;
    g_side ^= 1;
    if (poses.frame) {
        pose_frame *next = &poses.frame[g_side];
        if (next->count)
            __builtin_memset(next->hash, 0, sizeof next->hash);
        next->count = next->bytes = 0;
        poses.stage_bytes = poses.spans = poses.rows = 0;
    }
    g_nrun[g_side] = g_nraw[g_side] = g_nref[g_side] = 0;
    /* At 60 Hz the stage never needs a second copy of every vertex.
       A switch to 120 collects two complete endpoints before interpolating. */
    g_over[g_side] = !g_want_history;
    g_ref = -1;
    g_run = 0;
    g_tick++;
    g_dirty = 1;
}

/* The attract opening. RunOpening (PC guard) says when it runs. It is drawn like everything else. */
static unsigned int opening_steps[2];      /* steps of the opening without their picture, and with */
void dw2_pc_opening_step(int drawn)        /* RunOpening (PC guard) */
{
    /* DW2_OPENINGLOG=1: for each step that had to go without its picture, what the picture before it took */
    static int on = -1;
    extern unsigned int dw2_sync_last[6], r_send_last[2], dw2_draw_show_us[2];
    static unsigned int lines, hist[16], seen;
    opening_steps[drawn != 0]++;
    if (on < 0)
        on = getenv("DW2_OPENINGLOG") != 0;
    if (on) {
        if (!drawn && lines++ < 400) {
            char line[200];
            snprintf(line, sizeof line, "step %u: VIF1 began %u us before the wait and took %u, the wait %u (for the transfer %u), all %u; the last pictures took %u and %u us to show",
                     opening_steps[0] + opening_steps[1], dw2_sync_last[0], dw2_sync_last[1], dw2_sync_last[2], dw2_sync_last[5], dw2_sync_last[3],
                     dw2_draw_show_us[0], dw2_draw_show_us[1]);
            dw2_log("opening: caught up ", line);
        }
        if (r_send_last[0] != seen) {    /* each VIF1 transfer once: how long they take, in 2 ms classes */
            seen = r_send_last[0];
            hist[r_send_last[1] / 2000 > 15 ? 15 : r_send_last[1] / 2000]++;
            if ((opening_steps[0] + opening_steps[1]) % 600 == 0) {
                char line[160];
                snprintf(line, sizeof line, "%u %u %u %u %u %u %u %u %u %u %u %u %u %u %u %u", hist[0], hist[1], hist[2], hist[3], hist[4],
                         hist[5], hist[6], hist[7], hist[8], hist[9], hist[10], hist[11], hist[12], hist[13], hist[14], hist[15]);
                dw2_log("opening: VIF1 transfers by length, 2 ms a class: ", line);
                __builtin_memset(hist, 0, sizeof hist);
            }
        }
    }
}
volatile int dw2_opening_runs;             /* (vu.c: the battle's native VU1 routines are off meanwhile) */
void dw2_pc_opening(int on)
{
    dw2_opening_runs = on;
    g_gray_have = 0;
    if (!on)
        g_opening_over = 3;
    {   /* a check that the opening returns with everything it allocated freed (heap.c; it frees nothing) */
        unsigned int dw2_heap_span(int on, int report);
        dw2_heap_span(on, getenv("DW2_HEAPSPAN") != 0);
    }
    dw2_log(on ? "the attract opening starts"
               : "the attract opening has ended", 0);
    {   /* how it went: the opening is made for one step a vertical blank (its music lasts as long as its steps) */
        extern unsigned int dw2_sync_stats[4], dw2_times[8];
        static unsigned int s0[4], t0[8];
        static long long began;
        if (!on && began) {
            char line[200];
            unsigned int blanks = dw2_times[7] - t0[7];
            snprintf(line, sizeof line, "%u steps (%u of them without their picture) in %u vertical blanks, %u ms; waiting for the paths %u ms, between the waits %u and %u ms, VIF1 %u ms, GS %u ms",
                     opening_steps[0] + opening_steps[1], opening_steps[0], blanks, (unsigned int)((dw2_now_us() - began) / 1000), (dw2_sync_stats[1] - s0[1]) / 1000,
                     (dw2_sync_stats[2] - s0[2]) / 1000, (dw2_sync_stats[3] - s0[3]) / 1000, (dw2_times[0] - t0[0]) / 1000, (dw2_times[2] - t0[2]) / 1000);
            dw2_log("the opening ran ", line);
        }
        opening_steps[0] = opening_steps[1] = 0;
        __builtin_memcpy(s0, dw2_sync_stats, sizeof s0);
        __builtin_memcpy(t0, dw2_times, sizeof t0);
        began = dw2_now_us();
    }
}

/* the GPU renderer always draws (the software one is gone): set on at the first picture, if the host's setting
   said otherwise */
static void gpu_mode(void)
{
    if (!gpu || gpu_on)
        return;
    g_dirty = g_newprim = 1;
    gpu_on = 1;
    dw2_log("gs: the GPU renderer draws", 0);
}

/* A frame is finished (done_fbp: the buffer the drawing left, or -1: whatever the display shows). Shows it from
   the GPU's target; returns 1 when something was drawn into it since what the game loaded there (then a frame shot
   is taken). */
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
            unsigned int t = dw2_draw_clock;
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
    {   /* DW2_SHOTWIDE=1: with the columns of a wide picture beside the game's 640 */
        static int wide_shots = -1;
        if (wide_shots < 0)
            wide_shots = getenv("DW2_SHOTWIDE") != 0;
        if (wide_shots && g_wide) {
            x -= g_wide;
            w += 2 * g_wide;
        }
    }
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
        {   /* a picture wider than the host reads (1024: DW2_SHOTWIDE at 21:9 has 1120) in pieces of 512 columns */
            int c, cw;
            for (c = 0; c < w; c += cw) {
                int r, j;
                cw = w <= 1024 ? w : w - c < 512 ? w - c : 512;
                gpu->read(ti, x + c, y, cw, rows, g_px);
                for (r = 0; r < rows; r++)
                    for (j = 0; j < cw; j++) {
                        u32 px = g_px[r * cw + j];
                        k = (r * w + c + j) * 3;
                        rgb[k] = (u8)px;
                        rgb[k + 1] = (u8)(px >> 8);
                        rgb[k + 2] = (u8)(px >> 16);
                    }
            }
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

/* ---------------------------------------------------------------- the feedback blur

   The stage intro and opening scene 06 (docs/pc_port/native/effects/feedback_blur.md): the PS2's display mixes
   screen 0, a buffer of an earlier picture, over the frame by the fixed alpha a = ALP / 255, and writes the mix back
   into a buffer: shown(t) = a x shown(t - k) + (1 - a) x drawn(t). The game names the buffers (screen 0's, the
   write-back's) by where they lie in GS memory; here each buffer written back is a history texture at the internal
   resolution, kept by that block (the stage intro turns through four, a pair per field, so each field reads the one
   its parity wrote two frames before; the opening reads and writes one). The game's frame buffer stays as drawn, as
   on the PS2: the mix goes into a target of its own (ID_FB), which is shown instead. Its state comes in order with
   the drawing (RC_FEEDBACK). Rounding: the GS manual does not give the merge circuit's. Here, with F = ALP / 255 in
   128ths, the nearest (116 for 232, 95 for 190): out = frame - [frame x F / 128] + [history x F / 128], each product
   truncated as the GS's own arithmetic truncates (the texture function's modulate; the sums exact): a still picture
   stays exact, and a trail fades out to the frame (the host's fixed blend in one pass rounds to the nearest instead,
   which left trails over black stuck at 5 / 255). */
#define ID_FB 12
#define FB_HIST 4
static struct { u32 block; int tex, w, h; } g_fbh[FB_HIST];
static int g_fbh_next, g_fb_frame = -1, g_fb_fw, g_fb_fh;
static int g_fb_from = -1;                  /* the frame target whose mix ID_FB holds, or -1 */

static int fb_tex(int tex, int w, int h)    /* a texture of w x h (black), or `tex` if it is that already */
{
    if (tex >= 0)
        g_free_later(tex);
    __builtin_memset(g_px, 0, (unsigned int)(w * h) * 4u);
    return gpu->texture(-1, w, h, g_px);
}

/* tex (tw x th texels, a target's copy, `wide` columns on each side) onto target `to` (w x h of the game's pixels),
   texel for pixel: `sign` 0 as it is; 1 or -1 its colour times scale / 128, truncated (the texture function's
   modulate), added to or taken from what is there (the colour only) */
static void fb_draw(int to, int tex, int tw, int th, int w, int h, int wide, int sign, int scale)
{
    dw2_gpu_draw d;
    dw2_gpu_vertex v[6];
    int k;
    u32 c = (u32)scale & 255;
    __builtin_memset(&d, 0, sizeof d);
    __builtin_memset(v, 0, sizeof v);
    d.target = to; d.ztarget = -1; d.texture = tex;
    d.textured = 1; d.texels = 1; d.texfunc = sign ? R_MODULATE : R_DECAL; d.texture_alpha = 1;
    d.wrap_u = d.wrap_v = R_CLAMP;
    d.tw = tw; d.th = th;
    d.ztest = R_ALWAYS;
    d.wmask = 15;
    if (sign) {                             /* (A - B) x 1 + D: (Cs - 0) + Cd, or (0 - Cs) + Cd */
        d.blend_on = 1; d.blend_c = R_FIXED; d.blend_d = R_DST; d.blend_fixed = 128;
        d.blend_a = sign > 0 ? R_SRC : R_ZERO; d.blend_b = sign > 0 ? R_ZERO : R_SRC;
        d.wmask = 7;
    }
    d.wide = wide > 0;
    d.sc[0] = 0; d.sc[1] = 0; d.sc[2] = w - 1; d.sc[3] = h - 1;
    for (k = 0; k < 6; k++) {
        static const u8 cx[6] = { 0, 1, 0, 1, 1, 0 }, cy[6] = { 0, 0, 1, 0, 1, 1 };
        v[k].x = cx[k] ? (float)(w + wide) : (float)-wide;
        v[k].y = cy[k] ? (float)h : 0.0f;
        v[k].rgba = sign ? (c | c << 8 | c << 16 | 0x80000000u) : 0x80808080u;
        /* (a pixel's centre is at its coordinate here; a copy's texel centres half a texel on: hires sampling) */
        v[k].s = v[k].x + (float)wide + 0.5f; v[k].t = v[k].y + 0.5f; v[k].q = 1.0f;
        v[k].f = 255.0f;
    }
    d.v = v; d.nv = 6;
    g_host[0]++; G_HOST(1, gpu->draw(&d));
    g_stats[0]++;
}

/* the frame in target ti is finished: the target to show it from (ti, or ID_FB with the mix) */
static int g_feedback(int ti)
{
    static int told;
    dw2_gpu_texalpha as32 = { 32, 0, 0, 0 };
    u32 f = g_fbk[0], alpha = ((f >> 8 & 255) * 128 + 127) / 255;   /* (F: ALP / 255 in 128ths, the nearest) */
    int w = gt[ti].w, h = gt[ti].h, wide = g_wide, tw = w + 2 * wide, src = ti, k;
    g_fb_from = -1;
    if (!(f & 5)) {                         /* nothing mixed, nothing written back: the histories go */
        for (k = 0; k < FB_HIST; k++)
            if (g_fbh[k].tex >= 0 && g_fbh[k].w) {
                g_free_later(g_fbh[k].tex);
                g_fbh[k].tex = -1;
                g_fbh[k].w = 0;
            }
        if (g_fb_frame >= 0) {
            g_free_later(g_fb_frame);
            g_fb_frame = -1;
            gpu->target(ID_FB, 8, 8, 1, 0); /* (the picture-sized target's memory back) */
        }
        return ti;
    }
    if (dw2_host->version < 11 || !gpu->texture_copy || tw * h > 1024 * 1024 || w <= 0 || h <= 0) {
        if (!(told & 1) && (told |= 1))
            dw2_log("gs gpu: the feedback blur needs the host's texture copies; not drawn", 0);
        return ti;
    }
    g_flush();
    if (f & 1) {                            /* screen 0 over the frame */
        for (k = 0; k < FB_HIST; k++)
            if (g_fbh[k].w && g_fbh[k].block == g_fbk[1])
                break;
        if (!(f & 2)) {
            if (!(told & 2)) {
                told |= 2;
                dw2_log("gs gpu: the feedback mixed by screen 0's own alpha (not seen in the game): not drawn", 0);
            }
        } else if (k < FB_HIST && g_fbh[k].w == tw && g_fbh[k].h == h) {
            if (g_fb_frame < 0 || g_fb_fw != tw || g_fb_fh != h) {
                g_fb_frame = fb_tex(g_fb_frame, tw, h);
                g_fb_fw = tw; g_fb_fh = h;
            }
            gpu->texture_copy(g_fb_frame, 0, 0, tw, h, ti, -wide, 0, &as32);
            gpu->target(ID_FB, w, h, g_ymul, 0);
            /* frame - frame x F / 128 + history x F / 128, each product truncated */
            fb_draw(ID_FB, g_fb_frame, tw, h, w, h, wide, 0, 0);
            fb_draw(ID_FB, g_fb_frame, tw, h, w, h, wide, -1, (int)alpha);
            fb_draw(ID_FB, g_fbh[k].tex, tw, h, w, h, wide, 1, (int)alpha);
            src = ID_FB;
            g_fb_from = ti;
        }
    }
    if (f & 4) {                            /* the shown picture written back */
        for (k = 0; k < FB_HIST; k++)
            if (g_fbh[k].w && g_fbh[k].block == g_fbk[2])
                break;
        if (k == FB_HIST) {
            for (k = 0; k < FB_HIST; k++)
                if (!g_fbh[k].w)
                    break;
            if (k == FB_HIST)
                k = g_fbh_next++ % FB_HIST;
            g_fbh[k].block = g_fbk[2];
        }
        if (g_fbh[k].w != tw || g_fbh[k].h != h) {
            g_fbh[k].tex = fb_tex(g_fbh[k].w ? g_fbh[k].tex : -1, tw, h);
            g_fbh[k].w = tw; g_fbh[k].h = h;
        }
        gpu->texture_copy(g_fbh[k].tex, 0, 0, tw, h, src, -wide, 0, &as32);
    }
    return src;
}

#if __SIZEOF_POINTER__ == 8
/* Build the display sample from this tick's retained geometry. No colour
   buffer, motion vectors or previous draws supply vertices to this path. */
typedef float SceneRow __attribute__((vector_size(16), aligned(4), may_alias));
static void scene_project(SceneRow *out, const SceneRow *m, const SceneRow *delta)
{
    int i;
    for (i = 0; i < 4; ++i) {
        SceneRow v = delta[i];
        out[i] = m[0] * v[0] + m[1] * v[1] + m[2] * v[2] + m[3] * v[3];
    }
}

/* delta in centred homogeneous screen coordinates. The last input is
   zero for matrix directions, one for the origin, or 1/Z after division. */
static inline SceneRow scene_displacement(const dw2_scene_projection *p, float x, float y, float z, float w)
{
    const SceneRow *d = (const SceneRow *)p->change;
    return d[0]*x + d[1]*y + d[2]*z + d[3]*w;
}

/* Stage_base_code2 and the CPU clipper emit screen-space vertices.
   Leaving these at the endpoint opens a sky-coloured crack along the
   neighbouring compute cell when the camera turns. Q is the original
   reciprocal depth. Adjust S, T, Q and depth together. */
static inline void scene_corner(dw2_gpu_vertex *v, const gstate *st, const dw2_scene_projection *p)
{
    float cx = 2048 - st->ofx * (1.0f/16), cy = 2048 - st->ofy * (1.0f/16);
    float x = v->x - cx, y = v->y - cy, q = v->q;
    if (!(q > 0 && q < 1)) return;
    SceneRow d = scene_displacement(p, x, y, 1, q);
    if (!(d[2] > -0.999f)) return;
    float f = 1 / (1 + d[2]);
    float px = 2048 + (x + d[0]) * f, py = 2048 + (y + d[1]) * f;
    /* Keep offscreen corners on the same side as the compute path.
       Only reject non-finite values and overflow of signed fixed point. */
    if (!(__builtin_fabsf(px) < 134217728 && __builtin_fabsf(py) < 134217728)) return;
    v->x = cx + ((float)(int)(px * 16) - 32768) * (1.0f/16);
    v->y = cy + ((float)(int)(py * 16) - 32768) * (1.0f/16);
    v->s *= f;
    v->t *= f;
    v->q *= f;
    float z = v->z + (v->q - q) * p->az * st->zscale;
    v->z = z < 0 ? 0 : z > 1 ? 1 : z;
}

/* Resolve ownership once per field. A moving actor supplies a full set
   of matrices at every phase, so only its 14-vector header needs to be
   copied in advance. Preserve unrecognised blocks and any extra payload. */
static void scene_prepare(const pose_frame *set, u32 ticket)
{
    enum { HEADER = 14 * 16, MATRIX = 4 * 16 };
    poses.model_count = 0;
    for (u32 i = 0; i < set->count; ++i) {
        const pose_unit *u = &set->unit[i];
        const u32 *src = (const u32 *)(set->data + u->at);
        u8 *dest = poses.mixed + u->at;
        if (u->size >= HEADER && src[6] == DW2_RAW_POSE && src[3] <= (u->size - HEADER) / MATRIX) {
            scene_model *model = &poses.model[poses.model_count++];
            model->at = u->at;
            model->pose = u->serial == ticket && u->slot ?
                dw2_scene_find_pose((const void *)u->slot, src[3]) : (dw2_scene_pose){0};
            if (model->pose.rows && u->size == HEADER + src[3] * MATRIX) {
                __builtin_memcpy(dest, src, HEADER);
                continue;
            }
        }
        __builtin_memcpy(dest, src, u->size);
    }
}

static u32 scene_build(const pose_frame *set, u32 phase)
{
    static const float identity[4][4] = { {1}, {0,1}, {0,0,1}, {0,0,0,1} };
    float delta[4][4];
    u32 actors = 0;
    dw2_scene_camera(phase, delta);
    int moved = __builtin_memcmp(delta, identity, sizeof delta) != 0;
    for (u32 i = 0; i < poses.model_count; ++i) {
        const scene_model *model = &poses.model[i];
        const SceneRow *base = (const SceneRow *)(set->data + model->at);
        SceneRow *out = (SceneRow *)(poses.mixed + model->at);
        if (moved) scene_project(out + 6, base + 6, (const SceneRow *)delta);
        else __builtin_memcpy(out + 6, base + 6, 64);
        actors += dw2_scene_sample(&model->pose, phase, out + 14);
    }
    return actors;
}

static void scene_draw(int ti, int id, u32 phase)
{
    const dw2_scene_projection *projection = dw2_scene_stage(phase);
    u32 span = 0;
    int i, j;
    graw q[3];
    g_bg = 1;
    g_bg_drawn = g_bars_black = 0;
    g_ic_src = ti;
    g_ic_id = id;
    gpu->target(id, gt[ti].w, gt[ti].h, g_ymul, 0);
    gpu->target(ID_IZ, gt[ti].w, gt[ti].h, g_ymul, 1);
    for (i = 0; i < g_nrun[g_side]; ++i) {
        const grun *r = &g_runs[g_side][i];
        gstate st = r->st;
        int nv = 0;
        while (span < poses.spans && poses.span[span].before <= i) {
            pose_submit(&poses.span[span++], projection);
            if (scene_queue) gpu_pending(0);
        }
        if (st.target != ti || !r->n) continue;
        st.target = id;
        if (st.ztarget >= 0) st.ztarget = ID_IZ;
        for (j = 0; j < r->n; ++j) {
            const graw *v = &g_raws[g_side][r->first + j];
            if (projection && v->stage && r->type >= 3 && r->type <= 5) {
                graw sample = *v;
                scene_corner(&sample.v, &st, projection);
                g_step(&st, r->type, q, &nv, &sample);
            } else g_step(&st, r->type, q, &nv, v);
        }
    }
    while (span < poses.spans) {
        pose_submit(&poses.span[span++], projection);
        if (scene_queue) gpu_pending(0);
    }
    g_flush();
}

/* Four samples can still be waiting when the next field supplies five.
   Rotate the normal six colour targets. Only allocate extras on demand
   so ordinary play doesn't need nine full-size images. ID_FB (12) and
   ID_IZ (9) are reserved for feedback and depth. */
static int scene_target(void)
{
    static const int targets[PEND_MAX] = { ID_IC, 10, 11, 13, 14, 15, 16, 17, 18 };
    static u32 next;
    u32 busy = 0;
    int i, id = targets[next];
    next = (next + 1) % 6;
    if (g_npend - g_pend_at == PEND_MAX) {
        ++g_pend_at;
        ++scene_discarded;
    }
    if (g_pend_at) {
        g_npend -= g_pend_at;
        __builtin_memmove(g_pend, g_pend + g_pend_at, g_npend * sizeof *g_pend);
        g_pend_at = 0;
    }
    for (i = 0; i < g_npend; ++i) busy |= 1u << g_pend[i].id;
    if (!(busy & (1u << id))) return id;
    /* At most PEND_MAX - 1 targets are queued. */
    for (i = 0; i < PEND_MAX; ++i)
        if (!(busy & (1u << targets[i]))) return targets[i];
    return id;
}

/* A completed field can arrive a few microseconds more than one
   field early. Do not flush the preceding four views in that case.
   If every colour target is reserved, wait at most one sample for
   the oldest target. A larger discontinuity still takes the bounded
   fallback in scene_target. */
static void scene_make_room(void)
{
    if (g_npend - g_pend_at < PEND_MAX) return;
    long long now = dw2_now_us(), next = g_pend[g_pend_at].due;
    if (next - now > 4167) return;
    while (now < next) {
        if (next - now > 600) {
            struct dw2_ts nap = {0, 250000};
            nanosleep(&nap, 0);
        } else __builtin_ia32_pause();
        now = dw2_now_us();
    }
    gpu_pending(0);
}

/* Retain the fractional clock through short variations in readiness.
   A small overrun must not defer the first sample by another whole
   interval. Larger stalls can retire elapsed samples before restarting. */
static int scene_reanchor(long long now, long long due, u32 residue)
{
    return !due || now > due + (1000000u + residue) / (240u * 4u);
}

/* A game tick can be delayed beyond multiple presentation deadlines.
   Keep its newest pose, but retire fully elapsed slots before starting
   the new clock. Replaying a whole missed field adds lasting input lag. */
static u32 scene_first_phase(long long now, long long due, u32 count, u32 last, int queued)
{
    if (!due || count < 2) return 0;
    /* Ordinary pictures clear last. After a break in native sampling
       the old deadline cannot expire phases of the new battle field.
       Leave short overruns and any still queued views on their clock. */
    if (!last && !queued && now - due >= 8 * 4167) return 0;
    /* A run of short stalls can move the display clock several ticks
       ahead of gameplay. During catch-up, skip the earliest new
       pose without disturbing any queued presentation times. */
    if (due - now > 5 * 4167LL) return 1;
    if (now <= due) return 0;
    long long elapsed = (now - due) / 4167;
    return elapsed >= count ? count - 1 : (u32)elapsed;
}

static long long scene_first_due(long long now, long long prior)
{
    /* Start with two slots of headroom. If the first sample is already
       due but still usable, present as soon as its draw finishes. Keep
       a slot to rebuild the queue after a fully missed deadline. */
    if (!prior) return now + 2000000 / 240;
    return now - prior < 4167 ? now : now + 1000000 / 240;
}

/* After a missed slot the restarted clock leaves one whole interval
   empty. If the previous views fit in half a slot each, use that time
   for one more phase of this field. Never replay a previous field, rush
   a recent show, or add work while the queue is backed up. */
static int scene_resume_early(long long now, long long due, u32 last, int queued, int spare)
{
    return spare && !queued && due && now - due >= 4167 && now - due < 8 * 4167 &&
           last && (u32)now - last >= 4167;
}

/* A pause in new input can consume the entire preceding field. If the
   restarted clock gets only its last phase, the next on-time field
   starts late too. Use the current field from its first phase when
   both the input and display have been idle for at least half a field
   beyond their usual deadlines. A busy renderer keeps retiring slots. */
static u32 scene_resume_index(u32 expired, u32 since_ready, u32 since_show)
{
    if (since_ready >= 6 * 4167 && since_ready < 12 * 4167 && since_show >= 3 * 4167)
        return 0;
    return expired - 1;
}

/* If the first view was already late when recording finished, the next
   interval would otherwise be shorter by the cost of that draw. Keep
   the first view due immediately. Move only future deadlines, by at
   most half a slot. Expired slots follow the usual retirement rule. */
static long long scene_first_draw_delay(long long deadline, long long ready)
{
    long long late = ready - deadline;
    if (late <= 1000000 / (240 * 5) || late >= 4167) return 0;
    return late < 1000000 / (240 * 2) ? late : 1000000 / (240 * 2);
}

static long long scene_advance_due(long long due, u32 *residue)
{
    u32 step = *residue + 1000000u;
    *residue = step % 240u;
    return due + step / 240u;
}

/* The extra phase precedes the restarted clock. Every later phase
   keeps the same deadline and fractional remainder. */
static long long scene_deadline(long long now, long long *due, u32 *residue, int early)
{
    if (early) return now;
    long long deadline = *due;
    *due = scene_advance_due(*due, residue);
    return deadline;
}

static int scene_terrain_corner(const graw *v)
{
    return v->stage && v->v.q > 0 && v->v.q < 1;
}

/* A nearby wall or a short fog range can leave only CPU-clipped terrain
   in view. scene_draw already reprojects its marked triangles. Look for
   one on the current target before falling back to an original field. */
static int scene_cpu_terrain(int target, const grun *runs, int count, const graw *raw)
{
    int i, j;
    for (i = 0; i < count; ++i) {
        const grun *r = runs + i;
        const graw *v;
        if (r->st.target != target || r->st.skip || r->type < 3 || r->type > 5 || r->n < 3)
            continue;
        v = raw + r->first;
        /* Match g_step's lists, strips and fans, including a run's lead-in. */
        for (j = 2; j < r->n; j += r->type == 3 ? 3 : 1)
            if (v[j].kick && scene_terrain_corner(&v[j]) && scene_terrain_corner(&v[j - 1]) &&
                scene_terrain_corner(&v[r->type == 5 ? 0 : j - 2]))
                return 1;
    }
    return 0;
}

/* When the GPU cannot draw every sample of a field (a large internal picture: 21:9 at x6 with MSAA 4x is 6720 x 2592
   with four samples a pixel), the samples fill the host's queue and the game itself waits for its drawing
   (dw2_settle_us, the wait for room in it): 16 to 22 ms a picture, and the battle went on at 32 to 39 ticks a second
   (Play log, 2026-12-20; a battle at 16:9 x5 that kept its 60 waited 1.4 to 2 ms). So 30 fields whose game
   waited over 6 ms each on average halve the samples
   drawn (every second, then only the field's first: 120, then 60 pictures a second), and calm brings them back,
   after a longer calm each time the step back up made the game wait again within the next 60 fields. */
static u32 scene_stride = 1;
extern unsigned int dw2_settle_us;          /* (render.c: the game's thread waiting for the drawing) */
static void scene_backoff(void)
{
    static u32 room_seen, fields, calm, need = 240, since_up = ~0u;
    static long long last;
    long long now = dw2_now_us();
    u32 room, waited;
    if (now - last > 500000) {              /* (the first field after a menu or a load: the wait counted from here) */
        room_seen = __atomic_load_n(&dw2_settle_us, __ATOMIC_RELAXED);
        fields = 0;
    }
    last = now;
    if (++fields < 30)
        return;
    fields = 0;
    room = __atomic_load_n(&dw2_settle_us, __ATOMIC_RELAXED);
    waited = room - room_seen;
    room_seen = room;
    if (since_up != ~0u) since_up += 30;
    if (waited > 30 * 6000) {
        if (scene_stride < 4) {
            if (since_up <= 60 && need < 3600) need *= 2;   /* the step back up was too soon */
            scene_stride *= 2;
            dw2_log("native240: the game waited for the GPU: ", scene_stride == 2 ? "every second sample" : "the first sample only");
        }
        calm = 0;
        since_up = ~0u;
    } else if (scene_stride > 1 && (calm += 30) >= need) {
        scene_stride /= 2;
        calm = 0;
        since_up = 0;
        dw2_log("native240: ", scene_stride == 2 ? "back to every second sample" : "back to every sample");
    }
}

/* Schedule on a continuous microsecond clock. If the driver is late,
   discard elapsed sample slots instead of delaying simulation to catch up. */
static int scene_present(int ti, int x, int y, int w, int h)
{
    static long long due;
    static u32 residue, intervals, submitted, skipped, fallback, last_ticket, resets;
    static int trace = -1;
    static u32 last_end, last_room, last_sent, last_host;
    static u32 late, lost, peak_lag, total_cost, fields, resumed, full, prior_ready;
    static u32 worst_input, worst_send, worst_room, prev_send, prev_room;
    static int spare;
    u32 entered = 0, ready = 0, cost[5] = {0}, lag = 0;
    u32 ticket = 0, n = 0, i, actors = 0, made = 0;
    pose_frame *set;
    char line[256];
    long long now;
    if (!scene_capture || !poses.frame || !poses.spans) return 0;
    set = &poses.frame[g_side];
    for (i = 0; i < set->count; ++i) {
        const pose_unit *u = &set->unit[i];
        if (!u->slot || !(u->serial & DW2_SCENE_TAG)) continue;
        if (ticket && ticket != u->serial) return 0;
        ticket = u->serial;
    }
    if (!ticket) return 0;
    if (trace < 0) trace = getenv("DW2_SCENE_TRACE") != 0;
    entered = ready = (u32)dw2_now_us();
    scene_time.phase = 1;
    ++intervals;
    if (!g_over[g_side] && ticket != last_ticket && !(g_fbk[0] & 5) &&
        (poses.stage_bytes || scene_cpu_terrain(ti, g_runs[g_side], g_nrun[g_side], g_raws[g_side]))) {
        /* Rebuilding a scene needs a full clear and a stable texture set. */
        for (i = 0; i < (u32)g_nrun[g_side]; ++i) {
            const grun *r = &g_runs[g_side][i];
            if (r->st.target != ti || !r->n) continue;
            const graw *v = g_raws[g_side] + r->first;
            if (r->type == 6 && r->n >= 2 && !r->st.skip && !(r->st.blend >> 16) && !(r->st.flags & G_ATE) &&
                v[0].v.x <= 0 && v[0].v.y <= 0 && v[1].v.x >= w && v[1].v.y >= h)
                n = ticket == scene_ticket ? scene_phases : 0;
            break;
        }
    }
    if (n) {
        last_ticket = ticket;
        scene_backoff();
        /* Mesh inputs, light and terrain corners remain immutable for this
           tick. Only the camera and animated bones vary between samples. */
        /* Submit the original offscreen field while this thread builds
           the sampled views. It is still needed for game reads and effects. */
        gpu->flush();
        scene_prepare(set, ticket);
        gpu_pending(0);
        now = dw2_now_us();
        if (due - now > (PEND_MAX + 1) * 4167LL) {
            gpu_pending(1);
            now = dw2_now_us();
            due = 0;
        }
        ready = (u32)now;
        u32 since_ready = ready - prior_ready;
        prior_ready = ready;
        lag = due ? (u32)(now - due) : 0;
        if (!trace) {
            u32 sent = dw2_times[0], room = dw2_times[5];
            ++fields;
            if (due && now > due) {
                if (now - due >= 4167) ++lost;
                ++late;
                if (lag > peak_lag) {
                    peak_lag = lag;
                    worst_input = since_ready;
                    worst_send = sent - prev_send;
                    worst_room = room - prev_room;
                }
            }
            prev_send = sent;
            prev_room = room;
        }
        i = scene_first_phase(now, due, n, scene_time.last, g_pend_at < g_npend);
        u32 early = n;
        if (i && scene_resume_early(now, due, scene_time.last, scene_queue, spare)) {
            early = scene_resume_index(i, since_ready, ready - scene_time.last);
            if (i > 1 && !early) ++full;
            i = early;
        }
        skipped += i;
        if (scene_reanchor(now, due, residue)) {
            if (due) ++resets;
            due = scene_first_due(now, due);
            residue = 0;
        }
        for (; i < n; ++i) {
            int id;
            long long deadline = scene_deadline(now, &due, &residue, i == early);
            u32 t0 = 0;
            scene_time.phase = i + 2;
            if (trace) t0 = (u32)dw2_now_us();
            gpu_pending(0);
            /* Even the last sample can expire while the driver presents
               the first. Never add another late draw to the same stall. */
            if (dw2_now_us() > due || (i % scene_stride && i != early && (made || i + 1 < n))) {   /* (with
                scene_stride: a field's last sample when none of the others was drawn) */
                skipped++;
                continue;
            }
            actors = scene_build(set, i);
            if (!actors) break;
            if (scene_queue) gpu_pending(0);
            scene_make_room();
            id = scene_target();
            scene_draw(ti, id, i);
            /* A queued target should already be on the GPU when its
               presentation becomes due, even if the next draw is early. */
            long long recorded = dw2_now_us();
            if (i == early) ++resumed;
            else if (!i) due += scene_first_draw_delay(deadline, recorded);
            if (deadline - recorded > 500) gpu->flush();
            scene_queue = 1;
            pend_add(id, x, y, w, h, deadline);
            gpu_pending(0);
            if (trace && i < 5) cost[i] = (u32)dw2_now_us() - t0;
            ++made;
        }
    }
    if (!made) {
        due = 0;
        fallback++;
    }
    submitted += made;
    spare = made && (u32)dw2_now_us() - ready < made * (1000000u / (240u * 2u));
    if (!trace && n) total_cost += (u32)dw2_now_us() - entered;
    scene_time.phase = 0;
    if (trace || intervals == 1 || intervals % 120 == 0) {
        snprintf(line, sizeof line, "tick %u slots %u drawn %u actors %u spans %u invalid %d total %u missed %u fallback %u shows %u discarded %u queued %d resets %u",
                 dw2_draw_clock, n, made, actors, poses.spans, g_over[g_side], submitted, skipped, fallback,
                 scene_shows, scene_discarded, g_npend - g_pend_at, resets);
        dw2_log("native240: ", line);
        if (trace) {
            u32 end = (u32)dw2_now_us(), room = dw2_times[5], sent = dw2_times[0], host = g_host[2];
            if (last_end) {
                snprintf(line, sizeof line, "tick %u us %u prior %u prep %u views %u %u %u %u %u lag %d send %u room %u host %u gap %u phase %u late %u call %u",
                         dw2_draw_clock, end, entered - last_end, ready - entered,
                         cost[0], cost[1], cost[2], cost[3], cost[4], (int)lag, sent - last_sent,
                         room - last_room, host - last_host, scene_time.gap, scene_time.peak_phase,
                         scene_time.late, scene_time.show);
                dw2_log("cadence: ", line);
            }
            last_end = end; last_room = room; last_sent = sent; last_host = host;
            scene_time.phase = scene_time.peak_phase = scene_time.gap = scene_time.late = scene_time.show = 0;
        } else {
            snprintf(line, sizeof line, "tick %u models %u model KiB %u terrain KiB %u rows %u",
                     dw2_draw_clock, set->count, set->bytes >> 10, poses.stage_bytes >> 10, poses.rows);
            dw2_log("scene inputs: ", line);
            if (fields) {
                snprintf(line, sizeof line, "tick %u fields %u ready %u late %u late by a slot %u peak lag %u us mean view loop %u us worst gap %u us phase %u overdue %u us show %u us resumed %u",
                         dw2_draw_clock, fields, fields - late, late, lost, peak_lag, total_cost / fields,
                         scene_time.gap, scene_time.peak_phase, scene_time.late, scene_time.show, resumed);
                dw2_log("scene pacing: ", line);
                if (lost) {
                    snprintf(line, sizeof line, "tick %u peak lag %u us between inputs %u us sending %u us waiting for room %u us full restarts %u",
                             dw2_draw_clock, peak_lag, worst_input, worst_send, worst_room, full);
                    dw2_log("scene delay: ", line);
                }
            }
            late = lost = peak_lag = total_cost = fields = resumed = full = 0;
            scene_time.peak_phase = scene_time.gap = scene_time.late = scene_time.show = 0;
        }
    }
    return made != 0;
}
#endif

static int gpu_frame(int done_fbp)
{
    const r_screen *s = shown_screen();
    int field = shown_field(), w, h, magh, i, ti = -1, si = -1, shown = 0, fps;
    u32 fbp = (done_fbp >= 0 ? (u32)done_fbp : s->base) * 32, fbw = s->width;
    int dbx = (int)s->x, dby = (int)s->y;
    static unsigned int frames;
    magh = (int)s->magh + 1;
    w = (int)(s->w + 1) / magh;
    h = (int)(s->h + 1) / ((int)s->magv + 1);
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
    si = ti;                                /* the target shown: the frame's, or the feedback's mix of it */
    if (ti >= 0 && gt[ti].live) {
        gtgt *t = &gt[ti];
        if (dbx + w > t->w) w = t->w - dbx;
        if (dby + h > t->h) h = t->h - dby;
        fps = gpu->option(DW2_OPT_FPS);
        g_skin_flush();
#if __SIZEOF_POINTER__ == 8
        {
            int requested = dw2_host && dw2_host->version >= 5 && dw2_host->setting &&
                            dw2_host->setting(DW2_OPT_FPS) == 240;
            static int digest = -1;             /* (read once: this runs for every picture shown) */
            if (digest < 0) digest = getenv("DW2_DIGEST") != 0;
            int active = requested && dw2_host->version >= 16 && fps == 240 && !digest;
            /* Numeric 240 is independent scene sampling. The existing
               unlocked choice retains its original interpolation mode. */
            if (requested) fps = 60;
            if (active != scene_capture) g_over[g_side] = 1;
            scene_capture = active;
        }
#endif
        {   /* Keep poses separate from ordinary raw vertices on the x64 interpolated path. */
            static int env = -1;
            static int between = -1;
            if (env < 0) {
                const char *e = getenv("DW2_SKIN");
                env = !e || atoi(e) != 0;
                e = getenv("DW2_POSEINTERP");
                between = sizeof(void *) == 8 && (!e || atoi(e) != 0) && !getenv("DW2_DIGEST");
            }
            g_skin_flush();
            dw2_skin_gpu = env && dw2_host->version >= 12 && gpu->skin_draw && (fps < 120 || between);
            dw2_skin_between = dw2_skin_gpu && fps >= 120;
            dw2_skin_compute = dw2_skin_gpu && !dw2_skin_between && sizeof(void *) == 8 && dw2_host->version >= 15 &&
                               gpu->option(DW2_OPT_GPU_POSE);
        }
#if __SIZEOF_POINTER__ == 8
        if (scene_capture && !dw2_skin_compute) scene_capture = 0;
        __atomic_store_n(&dw2_scene_enabled, scene_capture, __ATOMIC_RELEASE);
#endif
        g_want_history = scene_capture || fps >= 120;
        gpu_pending(!(scene_queue && scene_capture && done_fbp >= 0));
        frames++;
        if (done_fbp >= 0)
            si = g_feedback(ti);
        else if (g_fb_from == ti)
            si = ID_FB;                     /* (shown again: with the mix it had) */
        if (done_fbp >= 0)
            g_frameshot(si, dbx, dby, w, h);
        /* (no pictures between two ticks while the feedback runs: the PS2 mixes once a field) */
#if __SIZEOF_POINTER__ == 8
        if (done_fbp >= 0 && scene_capture && scene_present(ti, dbx, dby, w, h)) {
            /* Each submitted picture has a separate camera and skeletons. */
        } else
#endif
        if (done_fbp >= 0 && fps >= 120 && !(g_fbk[0] & 5) && g_can_between(ti, w, h)) {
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
                    { g_host[3]++; G_HOST(2, gpu->show(g_ic_id, dbx, dby, w, h)); }
                else
                    pend_add(g_ic_id, dbx, dby, w, h, now + (j - 1) * step);
            }
            pend_add(ti, dbx, dby, w, h, now + (n - 1) * step);
        } else if (fps > 30 || (frames & 1) || done_fbp < 0) {
            long long t0 = dw2_now_us();
            if (scene_queue) gpu_pending(1);
            scene_time.last = 0;
            { g_host[3]++; G_HOST(2, gpu->show(si, dbx, dby, w, h)); }
            dw2_draw_show_us[1] = dw2_draw_show_us[0];
            dw2_draw_show_us[0] = (unsigned int)(dw2_now_us() - t0);
        } else {
            gpu->flush();
        }
        shown = 1;
    } else {                                /* nothing drawn since what was loaded there: shown, no frame shot */
        gpu_pending(1);
        scene_time.last = 0;
        if (ti >= 0) {
            if (dbx + w > gt[ti].w) w = gt[ti].w - dbx;
            if (dby + h > gt[ti].h) h = gt[ti].h - dby;
            if (done_fbp >= 0)
                si = g_feedback(ti);
            else if (g_fb_from == ti)
                si = ID_FB;
            if (!dw2_draw_present_hold)
                { g_host[3]++; G_HOST(2, gpu->show(si, dbx, dby, w, h)); }
            gt[ti].dirty = 0;               /* (as when its picture went back to the GS's memory for the display) */
        } else if (!dw2_draw_present_hold && dw2_host->present) {   /* no picture there: black */
            static u8 *black;
            if (!black)
                black = dw2_big_alloc(640 * 1024 * 3);
            dw2_host->present(black, w, h * (field ? 2 : 1));
        }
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
            if (poses.pairs || poses.singles || poses.misses) {
                snprintf(tl, sizeof tl, "matched %u, current pose %u, skipped captures %u",
                         poses.pairs, poses.singles, poses.misses);
                dw2_log("interpolation: ", tl);
                poses.pairs = poses.singles = poses.misses = 0;
            }
        }
    }
    {   /* the textures' sources (Step 5): a line every 1800 frames */
        static unsigned int n;
        if (++n % 1800 == 0) {
            char tl[400], t2[200];
            tn_report(t2, sizeof t2);
            snprintf(tl, sizeof tl, "decodes from the table %u (with texels under another format's load %u), lying where no load "
                     "wrote %u, palettes or formats not in the table %u; %s", tn_stats[0], tn_stats[2], tn_stats[1], tn_stats[3], t2);
            dw2_log("textures: ", tl);
        }
    }
    g_wide = gpu_on && dw2_host->version >= 5 ? gpu->option(DW2_OPT_WIDE) : 0;   /* (the host changes it when it shows) */
    g_bg = 1;
    g_bg_drawn = 0;
    g_bars_black = 0;
    return shown;
}

/* the display's picture (the buffer done_fbp, or the one the display registers name) as RGB, 3 bytes a pixel, at
   the GS's resolution (a frame dump, DW2_FRAMES); 0 when no target is that buffer */
static int g_frame_rgb(int done_fbp, u8 *rgb, int *wp, int *hp)
{
    const r_screen *s = shown_screen();
    int w, h, i, ti = -1, k;
    u32 fbp = (done_fbp >= 0 ? (u32)done_fbp : s->base) * 32, fbw = s->width;
    int dbx = (int)s->x, dby = (int)s->y;
    w = (int)(s->w + 1) / ((int)s->magh + 1);
    h = (int)(s->h + 1) / ((int)s->magv + 1);
    if (shown_field()) h /= 2;
    if (w > 640) w = 640;
    if (h > 512) h = 512;
    if (w <= 0 || h <= 0) { w = 640; h = 448; }
    for (i = 0; i < GT_N; i++)
        if (gt[i].used && !gt[i].depth && gt[i].bp == fbp && gt[i].bw == fbw)
            ti = i;
    if (ti < 0)
        return 0;
    if (dbx + w > gt[ti].w) w = gt[ti].w - dbx;
    if (dby + h > gt[ti].h) h = gt[ti].h - dby;
    if (w <= 0 || h <= 0)
        return 0;
    g_flush();
    gpu->read(ti, dbx, dby, w, h, g_px);
    for (k = 0; k < w * h; k++) {
        rgb[k * 3] = (u8)g_px[k];
        rgb[k * 3 + 1] = (u8)(g_px[k] >> 8);
        rgb[k * 3 + 2] = (u8)(g_px[k] >> 16);
    }
    *wp = w;
    *hp = h;
    return 1;
}

/* A rectangle of a buffer as the GS's memory would hand it to the game (sceGsExecStoreImage: the opening's
   picture that turns grey): the pixels of the target that is that buffer, as the buffer stores them, 4 bytes a
   pixel for 32 bits, 3 for 24, 2 for 16 (0 where no target is). Every target's picture counts as handed back
   then (dirty 0), as the read-back of them all into the GS's memory did. */
static void g_store(u32 bp, u32 bw, u32 psm, int x0, int y0, int w, int h, u8 *dst)
{
    int i, ti = -1, x, y, bytes = psm == PSMCT24 ? 3 : (psm == PSMCT16 || psm == PSMCT16S) ? 2 : 4;
    g_flush();
    for (i = 0; i < GT_N; i++)
        if (gt[i].used && !gt[i].depth && gt[i].bp == bp && gt[i].bw == bw && psm_bits(gt[i].psm) == psm_bits((int)psm))
            ti = i;
    __builtin_memset(dst, 0, (unsigned int)(w * h * bytes));
    if (ti >= 0 && w > 0 && h > 0 && w * h <= 1024 * 1024) {
        int cw = x0 + w > gt[ti].w ? gt[ti].w - x0 : w, ch = y0 + h > gt[ti].h ? gt[ti].h - y0 : h;
        if (cw > 0 && ch > 0) {
            gpu->read(ti, x0, y0, cw, ch, g_px);
            g_stats[1]++;
            for (y = 0; y < ch; y++)
                for (x = 0; x < cw; x++) {
                    u32 v = gt_stored(gt[ti].psm, g_px[y * cw + x]), k;
                    for (k = 0; k < (u32)bytes; k++)
                        dst[(y * w + x) * bytes + (int)k] = (u8)(v >> (8 * k));
                }
        }
    }
    for (i = 0; i < GT_N; i++)
        gt[i].dirty = 0;
}

static void gpu_start(void)
{
    int i;
    if (!dw2_host || dw2_host->version < 3 || !dw2_host->gpu)
        return;
    gpu = g_api_of(dw2_host->gpu);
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
    gpu_on = 1;                             /* (the GPU renderer is the only one) */
    dw2_log("renderer: the GPU renderer draws", 0);
}

static void vertex(s32 x, s32 y, float z, u32 f, int kick, int stage)
{
    if (!gpu_on)
        return;                             /* (no GPU renderer: nothing draws; draw_start says so) */
    gpu_vertex(x, y, z, f, kick, stage);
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

   The render thread hands this file the renderer's commands through the drawing thread's queue (a RENDER_MARK
   quadword: 0, the quadwords that follow, the mark, 0; then the command): a material and its vertices, the drawing
   state by name, a transfer's pixels, what the draws are of. Each sets the named state above, and the GPU
   translator (below) draws from it. */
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
    case R_ST_VERTEX: vertex((s32)s->x, (s32)s->y, s->z, s->f, (int)s->kick, 0); return;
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

/* The three material fields accepted by skin_emit. No command may
   intervene between rows, so a repeated static material needs no work. */
static void render_skin_list(const r_skin_item *rows, u32 n)
{
    u32 i;
    int appended = 0;
    rs.q = 1.0f;
    for (i = 0; i < n; i++) {
        const r_skin_item *row = &rows[i];
        u32 f = row->flags;
        u32 kind = (f & R_SK_STAGE) ? 2 : !!(f & R_SK_WEAPON);
        const void *mesh = (const void *)(dw2_uptr)row->mesh;
        u64 t = row->descriptor, w = row->wrap;
        if (!i || g_dirty || !g_static_texture || f != row[-1].flags ||
            t != row[-1].descriptor || w != row[-1].wrap) {
            rsetup *c = &rs.c[!!(f & R_SK_CONTEXT)];
            c->wms = w & 3; c->wmt = w >> 2 & 3;
            c->minu = w >> 4 & 0x3ff; c->maxu = w >> 14 & 0x3ff;
            c->minv = w >> 24 & 0x3ff; c->maxv = w >> 34 & 0x3ff;
            if (f & R_SK_PALETTE) {
                const u64 keep = (0x3full << 20) | (0x7ffffffull << 37);
                c->tex = (c->tex & ~keep) | (t & keep);
            } else {
                c->tex = t & ~(7ull << 34);
                c->tcc = t >> 34 & 1;
                c->tfx = t >> 35 & 3;
            }
            rs.prim.type = f & 7; rs.prim.iip = f >> 3 & 1;
            rs.prim.tme = f >> 4 & 1; rs.prim.fge = f >> 5 & 1;
            rs.prim.abe = f >> 6 & 1; rs.prim.aa1 = f >> 7 & 1;
            rs.prim.fst = f >> 8 & 1; rs.prim.ctxt = f >> 9 & 1;
            g_dirty = g_newprim = 1;
        } else if (appended && sk.n < SK_ROWS && row->count >= 3 && row->count <= 256) {
            i += skin_repeat(row, n - i, kind, rs.prim.type) - 1;
            continue;
        }
        appended = g_skin(mesh, row->bytes, row->count, kind, row->bone);
    }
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
    case RC_OBJECT:                          /* what the draws are of (r_object) */
        if (gpu_on)
#if __SIZEOF_POINTER__ == 8
            g_source((rname)p[1] | (rname)p[3] << 32, p[2]);    /* (the address's high half in the fourth word) */
#else
            g_source(p[1], p[2]);
#endif
        return;
    case RC_TICK:                            /* dw2_draw_tick */
        __atomic_store_n(&dw2_draw_clock, p[1], __ATOMIC_RELEASE);
        return;
    case RC_GRAY:                            /* gray_take */
        g_gray(0, 0, p[1]);
        return;
    case RC_FEEDBACK:                        /* r_display_feedback (render.c): read when the frame is shown */
        g_fbk[0] = p[1]; g_fbk[1] = p[2]; g_fbk[2] = p[3];
        return;
    case RC_SKIN_UNIT:                       /* r_skin_unit: the unit's block for the skinned batches after it */
#if __SIZEOF_POINTER__ == 8
        if (p[2] == 2 && nqw == 1) {
            if (gpu_on && gpu_host)
                g_skin_unit(cell_data(p[3]), p[1], 0, 0, 1);
            cells.consumed = p[3] + p[1];
            return;
        }
#endif
        if (gpu_on && gpu_host && p[2] <= 1 && nqw > p[2] && p[1] <= nqw - 1 - p[2])
            g_skin_unit(p + 4 + 4 * p[2], p[1], p[2] ? p + 4 : 0, p[3], 0);
        return;
    case RC_SKIN_LIST: {
        static r_skin_list *slots;
        const r_skin_item *rows = (const r_skin_item *)(p + 4);
        u32 count = p[1], slot = p[2];
        if (!count || count > R_SK_MAX || slot > R_SK_SLOTS)
            return;
        if (slot && nqw == 1) {
            if (!slots || slots[slot - 1].header[0] != count) {
                dw2_log("skin: ", "undefined model list");
                return;
            }
            rows = slots[slot - 1].rows;
        } else {
            if (1 + 2 * count > nqw) return;
            if (slot) {
                if (!slots) slots = dw2_big_alloc(R_SK_SLOTS * sizeof *slots);
                slots[slot - 1].header[0] = count;
                __builtin_memcpy(slots[slot - 1].rows, rows, count * sizeof *rows);
            }
        }
        render_skin_list(rows, count);
        return;
    }
    case RC_SKIN:                            /* r_skin: a skinned batch */
        if (nqw >= 2 + (sizeof(r_material) + 15) / 16) {
            dw2_uptr mesh = p[4];
#if __SIZEOF_POINTER__ == 8
            mesh |= (dw2_uptr)p[5] << 32;
#endif
            render_material((const r_material *)(p + 8));
            rs.q = 1.0f;
            g_skin((const void *)mesh, p[2], p[1], p[3] & 1, p[3] >> 8);
        }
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
            vertex((s32)(v->x * 16.0f) & 0xffff, (s32)(v->y * 16.0f) & 0xffff, v->z, v->fog, !v->skip, v->stage);
        }
        return;
    }
    }
}

/* The consumer owns the span until it publishes q_tail. Read whole commands in place;
   gather only those split across a chunk boundary or the end of the ring. */
static struct { u32 left, at, cap; u32 *buf; } rc;
static void play(const u32 *q, unsigned int n)
{
    unsigned int i;
    for (i = 0; i < n; i++, q += 4) {
        if (rc.left) {
            u32 take = rc.left < n - i ? rc.left : n - i;
            __builtin_memcpy(rc.buf + rc.at * 4, q, take * 16);
            rc.at += take;
            rc.left -= take;
            i += take - 1;
            q += (take - 1) * 4;
            if (!rc.left)
                render_cmd(rc.buf, rc.at);
            continue;
        }
        if (q[0] == 0 && q[2] == RENDER_MARK && q[1]) {
            u32 len = q[1];
            if (q[1] > rc.cap) {
                rc.cap = q[1] < (1u << 16) ? 1u << 16 : q[1];
                rc.buf = dw2_big_alloc(rc.cap * 16);
            }
            if (len < n - i) {
                render_cmd(q + 4, len);
                i += len;
                q += len * 4;
                continue;
            }
            rc.left = q[1];
            rc.at = 0;
            continue;
        }
        if (dw2_draw_stats[3]++ < 4)
            dw2_log("gs: a quadword in the queue that is no command, passed over", 0);
    }
}

/* ---------------------------------------------------------------- the drawing thread

   The game sees a send end when its commands are in a queue, not when they are drawn: a thread of its own draws
   from the queue in order (and writes the frame dumps), so the game and the render thread never wait for the
   host's drawing. dw2_draw_drain waits until the queue is empty. */

typedef unsigned long dw2_pthread_t;
int pthread_create(dw2_pthread_t *t, const void *attr, void *(*fn)(void *), void *arg);
int pthread_sigmask(int how, const void *set, void *old);
void dw2_draw_poll(void);
void dw2_fpu_mode(void);

static long long presented_at;
static void note_shown(void);
static void frame_out(int done_fbp, int to_file);

#define QUEUE_QW (1u << 20)                 /* 16 MB of quadwords */
static u32 *queue;
/* Single producer and single consumer. Keep their publication writes on separate lines. */
static _Atomic(u32) q_head __attribute__((aligned(64)));
static _Atomic(u32) q_tail __attribute__((aligned(64)));
/* Each semaphore has just one waiter. Publish the waiter before checking
   the queue again. A timeout also services display and readback requests. */
static _Atomic(u32) room_waiter __attribute__((aligned(64)));
static _Atomic(u32) work_waiter __attribute__((aligned(64)));
static const dw2_host_api *queue_wait;
static volatile long long draw_busy_from;    /* when the drawing thread began the chunk it is drawing, or 0 (dw2_draw_queue_state) */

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

static void tl_blank(void)                   /* at a vertical blank (the game thread, in the tick's handler) */
{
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
}

static void *draw_self;                     /* the drawing thread's DW2_THREAD_BLOCK */
static volatile int view_req;               /* dw2_draw_store_image asks, the drawing thread answers */
static struct { u32 bp, bw, psm; int x, y, w, h; u8 *dst; } view;
static void *draw_thread(void *arg)
{
    struct dw2_ts nap = { 0, 50000 };
    unsigned int all[32];
    int i;
    (void)arg;
    draw_self = DW2_THREAD_BLOCK();
    for (i = 0; i < 32; i++)
        all[i] = 0xffffffffu;
    all[0] &= ~(1u << (27 - 1));            /* SIGPROF: the profiler and the watchdog */
    pthread_sigmask(0, all, 0);
    dw2_fpu_mode();                         /* the EE's float rounding for this thread */
    for (;;) {
        static unsigned int spins;
        u32 h = __atomic_load_n(&q_head, __ATOMIC_ACQUIRE), t = __atomic_load_n(&q_tail, __ATOMIC_RELAXED);
        if (h != t) {
            u32 n = h > t ? h - t : QUEUE_QW - t;
            if (n > 4096) n = 4096;
            spins = 0;
            {
                long long t0 = dw2_now_us();
                draw_busy_from = t0;
                play(queue + t * 4, n);
                draw_busy_from = 0;
                dw2_times[2] += (unsigned int)(dw2_now_us() - t0);
            }
            /* Pair with the producer's final check before parking. Claim
               its request once so a delayed producer does not generate a
               wake syscall for every 64 KiB that the consumer drains. */
            __atomic_store_n(&q_tail, (t + n) & (QUEUE_QW - 1), __ATOMIC_SEQ_CST);
            if (queue_wait && __atomic_load_n(&room_waiter, __ATOMIC_SEQ_CST) &&
                __atomic_exchange_n(&room_waiter, 0, __ATOMIC_ACQ_REL))
                queue_wait->wake_word((volatile u32 *)&q_tail);
            if (gpu_on)
                gpu_pending(0);
            dw2_draw_poll();                  /* frame dumps also while busy */
            continue;
        }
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
        if (queue_wait && !g_npend) {
            __atomic_store_n(&work_waiter, 1, __ATOMIC_SEQ_CST);
            if (!view_req && __atomic_load_n(&q_head, __ATOMIC_ACQUIRE) == t)
                queue_wait->wait_word((volatile u32 *)&q_head, t);
            __atomic_store_n(&work_waiter, 0, __ATOMIC_RELEASE);
        } else if (g_pend_at < g_npend) {
            /* A half-millisecond idle sleep is conspicuous on a 4.167 ms
               clock (and on 120 and 180 Hz's in-between pictures, which
               are pending without scene_queue). Leave a short guard at the deadline. This loop still
               accepts incoming commands and services reads on every turn. */
            long long left = g_pend[g_pend_at].due - dw2_now_us();
#ifdef DW2_HOST_WINDOWS
            const int guard = 550; /* short Windows waits round up */
#else
            const int guard = 160;
#endif
            if (left <= guard) {
                __builtin_ia32_pause();
            } else {
                struct dw2_ts wait = {0, left > guard + 500 ? NAP_MAX : (long)(left - guard) * 1000};
                nanosleep(&wait, 0);
            }
        } else nap_grown(&nap, spins - SPINS / 4);
    }
    return 0;
}

static void draw_start(void)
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
    {
        const char *e = getenv("DW2_SPRITELOG");
        if (e) sprite_log_from = atoi(e);
    }
    gpu_start();
    queue = dw2_big_alloc(QUEUE_QW * 16);
    if (dw2_host && dw2_host->version >= 14 && dw2_host->wait_word && dw2_host->wake_word)
        queue_wait = dw2_host;
    pthread_create(&th, 0, draw_thread, 0);
}

/* (render.c, a send that is not played: where the drawing thread is) */
void dw2_draw_queue_state(unsigned int *v)
{
    long long b = draw_busy_from;
    v[0] = (q_head - q_tail) & (QUEUE_QW - 1);
    v[1] = b ? (unsigned int)((dw2_now_us() - b) / 1000) : 0;
}

/* DW2_SENDHASH=1 (a measurement): the drawing thread's commands hashed as they are queued, one log line a lockstep
   tick (at each tick's first send): two builds that queue the same commands log the same lines, so a change of how
   the frame is recorded is compared command by command, not only by its pictures. What a draw is of (RC_OBJECT:
   an address) is hashed by its size only, since the game's data moves with the port's. DW2_SENDHASH=TICK also logs
   that tick's commands one by one. */
static struct { int on; u32 h, n, tick, detail; } *sendhash;
static void sendhash_add(const u32 *qw, unsigned int count)
{
    u32 i, k = qw[2] == RENDER_MARK ? qw[4] : 0, n = count * 16;
    const unsigned char *b = (const unsigned char *)qw;
    if (k == RC_TICK) {
        char line[64];
        snprintf(line, sizeof line, "tick %u: %08x, %u commands", sendhash->tick, sendhash->h, sendhash->n);
        dw2_log("sendhash ", line);
        sendhash->tick = qw[5];
        sendhash->h = 2166136261u;
        sendhash->n = 0;
        return;
    }
    if (k == RC_OBJECT) {
        b = (const unsigned char *)(qw + 6);
        n = 4;
        sendhash->h = (sendhash->h ^ 'S') * 16777619u;
    }
    for (i = 0; i < n; i++)
        sendhash->h = (sendhash->h ^ b[i]) * 16777619u;
    if (sendhash->tick + 1 == sendhash->detail) {   /* (DW2_SENDHASH=TICK: that tick's commands) */
        char line[160];
        u32 h = 2166136261u;
        for (i = 0; i < n; i++)
            h = (h ^ b[i]) * 16777619u;
        snprintf(line, sizeof line, "%u: kind %u, %u qw, %08x | %08x %08x %08x %08x %08x %08x %08x %08x", sendhash->n, k, count, h,
                 qw[4], qw[5], qw[6], qw[7], count > 2 ? qw[8] : 0, count > 2 ? qw[9] : 0, count > 2 ? qw[10] : 0,
                 count > 2 ? qw[11] : 0);
        dw2_log("sendhash ", line);
    }
    sendhash->n++;
}

static inline void queue_publish(u32 next)
{
    __atomic_store_n(&q_head, next, __ATOMIC_RELEASE);
    if (queue_wait && __atomic_load_n(&work_waiter, __ATOMIC_RELAXED) &&
        __atomic_exchange_n(&work_waiter, 0, __ATOMIC_ACQ_REL))
        queue_wait->wake_word((volatile u32 *)&q_head);
}

#if __SIZEOF_POINTER__ == 8
/* Same stream as r_object, r_skin_unit, r_skin_list_send. Leave the
   queue untouched on a wrap or shortage, including a short final row. */
int dw2_render_try_cell(__UINTPTR_TYPE__ name, u32 size, const void *block, u32 words,
                        const r_skin_item *rows, u32 count)
{
    if (!queue || !sendhash || sendhash->on || !count || count > R_SK_MAX || words > 1024)
        return 0;
    u32 h = __atomic_load_n(&q_head, __ATOMIC_RELAXED);
    u32 t = __atomic_load_n(&q_tail, __ATOMIC_ACQUIRE);
    u32 n = 6 + count * 2, room = (t - h - 1) & (QUEUE_QW - 1), at = 0;
    if (n > QUEUE_QW - h || n > room) return 0;
    /* Never block on terrain storage. If it is still being sampled,
       send the complete inline packet through the existing queue. */
    int borrowed = words >= 18 && ((const u32 *)block)[6] == DW2_RAW_STAGE && cell_reserve(words, &at);
    u32 payload = borrowed ? 0 : words;
    n += payload;
    if (n > QUEUE_QW - h || n > room) return 0;
    u32 *out = queue + h * 4;
    const u32 first[16] = {
        0, 1, RENDER_MARK, 0, RC_OBJECT, (u32)name, size, (u32)(name >> 32),
        0, 1 + payload, RENDER_MARK, 0, RC_SKIN_UNIT, words, borrowed ? 2u : 0u, at
    };
    const u32 last[8] = {0, 1 + count * 2, RENDER_MARK, 0, RC_SKIN_LIST, count, 0, 0};
    __builtin_memcpy(out, first, sizeof first);
    __builtin_memcpy(borrowed ? cell_data(at) : out + 16, block, words * 16);
    __builtin_memcpy(out + 16 + payload * 4, last, sizeof last);
    __builtin_memcpy(out + 24 + payload * 4, rows, count * sizeof *rows);
    queue_publish((h + n) & (QUEUE_QW - 1));
    return 1;
}

/* The producer owns the writable range until queue_publish. Assemble a
   whole unit directly in it. Startup, wrapping, a full queue and sendhash
   keep the ordinary path, with no partial writes here. */
int dw2_render_try_unit(const u32 *header, u32 prefix, const void *block, u32 words)
{
    if (!queue || !sendhash || sendhash->on) return 0;
    u32 h = __atomic_load_n(&q_head, __ATOMIC_RELAXED);
    u32 t = __atomic_load_n(&q_tail, __ATOMIC_ACQUIRE);
    u32 count = prefix + words;
    if (count > QUEUE_QW - h || count > ((t - h - 1) & (QUEUE_QW - 1))) return 0;
    u32 *out = queue + h * 4;
    __builtin_memcpy(out, header, prefix * 16);
    __builtin_memcpy(out + 4 * prefix, block, words * 16);
    queue_publish((h + count) & (QUEUE_QW - 1));
    return 1;
}
#endif

static void enqueue(const u32 *qw, unsigned int count)
{
    struct dw2_ts nap = { 0, 50000 };
    if (!sendhash) {
        sendhash = dw2_big_alloc(sizeof *sendhash);
        sendhash->on = getenv("DW2_SENDHASH") != 0;
        sendhash->detail = sendhash->on ? (u32)atoi(getenv("DW2_SENDHASH")) + 1 : 0;
        sendhash->h = 2166136261u;
    }
    if (sendhash->on)
        sendhash_add(qw, count);
    while (count) {
        u32 h = __atomic_load_n(&q_head, __ATOMIC_RELAXED), t = __atomic_load_n(&q_tail, __ATOMIC_ACQUIRE);
        u32 room = (t - h - 1) & (QUEUE_QW - 1), n;
        if (!room) {
            long long t0 = dw2_now_us();
            if (queue_wait) {
                __atomic_store_n(&room_waiter, 1, __ATOMIC_SEQ_CST);
                if (__atomic_load_n(&q_tail, __ATOMIC_SEQ_CST) == t)
                    queue_wait->wait_word((volatile u32 *)&q_tail, t);
                __atomic_store_n(&room_waiter, 0, __ATOMIC_RELEASE);
            } else nanosleep(&nap, 0);
            dw2_times[5] += (unsigned int)(dw2_now_us() - t0);
            continue;
        }
        n = count < room ? count : room;
        if (n > QUEUE_QW - h) n = QUEUE_QW - h;
        __builtin_memcpy(queue + h * 4, qw, n * 16);
        queue_publish((h + n) & (QUEUE_QW - 1));
        qw += n * 4;
        count -= n;
    }
}

/* The opening's picture that turns grey (g_gray, below): the game has fetched the buffer at block `base`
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
unsigned int dw2_draw_tick_sent;             /* (render thread) the tick of what it is queueing */
void dw2_draw_tick(unsigned int tick)
{
    u32 q[8] = { 0, 1, RENDER_MARK, 0, RC_TICK, tick, 0, 0 };
    dw2_draw_tick_sent = tick;
    if (!queue)
        return;
#if __SIZEOF_POINTER__ == 8
    /* With terrain outside the queue, a small field could otherwise
       overtake the lifetime of the pose pool. Allow a whole field to
       queue while the preceding field is drawn. Its first marker must
       have reached the consumer before we start another distinct tick. */
    static u32 previous;
    if (tick != previous && cells.data && __atomic_load_n(&dw2_scene_enabled, __ATOMIC_ACQUIRE) &&
        __atomic_load_n(&dw2_draw_clock, __ATOMIC_ACQUIRE) != previous) {
        struct dw2_ts nap = {0, 20000};
        u32 spins = 0;
        long long start = dw2_now_us();
        while (__atomic_load_n(&dw2_draw_clock, __ATOMIC_ACQUIRE) != previous && q_head != q_tail)
            relax(&spins, &nap);
        dw2_times[5] += (u32)(dw2_now_us() - start);
    }
    previous = tick;
#endif
    enqueue(q, 2);
}

/* heap.c: may something queued at `tick` still be undrawn? (never to the drawing thread itself, which cannot wait) */
int dw2_draw_pending(unsigned int tick)
{
    return queue && q_head != q_tail && (int)(tick - __atomic_load_n(&dw2_draw_clock, __ATOMIC_ACQUIRE)) >= 0 &&
           DW2_THREAD_BLOCK() != draw_self;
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
    draw_start();
    enqueue((const u32 *)qw, count);
}

/* A buffer's rectangle to the game (r_image_store, port/src/render.c), in the layout a local-to-host transfer
   delivers it (g_store, below), once everything queued has been drawn: the opening's last picture is fetched so,
   to turn it grey. The drawing thread reads it (view_req: the GPU is that thread's). */
void dw2_draw_store_image(unsigned int sbp, unsigned int sbw, unsigned int spsm, unsigned int x0, unsigned int y0,
                        unsigned int w, unsigned int h, unsigned char *dst)
{
    draw_start();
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
    tl_blank();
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
    if (to_host) {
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

/* the display to the host's window (below, gpu_frame: the buffer done_fbp, in 2048-pixel units, or the one the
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
