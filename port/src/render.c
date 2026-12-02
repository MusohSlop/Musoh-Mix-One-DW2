/* render.c: the renderer's calls (port/include/dw2_render.h; native plan, Step 0.1).

   During the packet period a draw goes into the GS thread's queue as a command (a RENDER_MARK quadword: 0, the
   quadwords that follow, the mark, 0), in order with the packets drawn before and after it, and the GS thread
   plays it (port/src/gs.c, render_cmd). Calls come from the thread that feeds that queue at the time (the one
   reading the game's drawing stream). */
#include "dw2_render.h"

typedef unsigned int u32;
typedef unsigned long long u64;

void dw2_render_enqueue(const void *qw, unsigned int count);    /* gs.c */
void dw2_vif1_data(const void *data, unsigned int qwc, int unit);   /* vu.c */
void dw2_gif_data(const void *qw, unsigned int count);              /* gs.c */
int dw2_render_direct(const void *data, unsigned int qwc);
int dw2_render_gif(const void *data, unsigned int qwc);
void r_state_pixels(const unsigned int *qw, unsigned int n);
void *dw2_big_alloc(unsigned int size);
char *getenv(const char *name);
int snprintf(char *out, unsigned int size, const char *format, ...);
void dw2_log(const char *a, const char *b);

#define RENDER_MARK 0x44573249u
enum { RC_DRAW = 1, RC_OBJECT = 2, RC_WORD = 3, RC_PIXELS = 4, RC_REF = 5 };
#define MQ ((sizeof(r_material) + 15) / 16)
#define CHUNK 16384                                 /* vertices in one command */

/* ---------------------------------------------------------------- textures

   A game texture's handle is its place in a table of the descriptors the game's data has named (kept for the
   run: there are a few thousand). Handles of textures made from pixels (Step 5) come after them. */
#define GT_N (1u << 16)
#define GAME_BASE 0x40000000
static u64 *gtab;
static volatile int glock;
static u32 gcount;

int r_texture_game(unsigned long long descriptor)
{
    u32 h, k;
    descriptor &= ~(7ull << 34);                    /* (its texel use is the material's) */
    while (__sync_lock_test_and_set(&glock, 1))
        ;
    if (!gtab)
        gtab = dw2_big_alloc(GT_N * 16);            /* the descriptor, and its index + 1 */
    h = (u32)((descriptor * 0x9e3779b97f4a7c15ull) >> 48);
    for (k = 0; k < GT_N; k++, h = (h + 1) & (GT_N - 1)) {
        if (gtab[h * 2 + 1] && gtab[h * 2] == descriptor)
            break;
        if (!gtab[h * 2 + 1]) {
            gtab[h * 2] = descriptor;
            gtab[h * 2 + 1] = ++gcount;
            break;
        }
    }
    __sync_lock_release(&glock);
    return k < GT_N ? GAME_BASE + (int)h : -1;
}

/* Textures made from pixels (r_texture_create). A handle names the texture; each r_texture_update makes a new
   version of its pixels (the old one stays for the draws recorded before the update, which the stream plays
   later), and a draw names the version current when it is recorded (r_draw). Versions are what the GS thread
   reads (r_pixels_get): the packet period gives each version a TEX0 word of its own that no game texture can have
   (TBP0 0x3fff, CSM 1; the version in CBP and CSA), so a material with such a handle plays through the same
   drawing state as the game's textures (gs.c's render_material) and gs_gpu.h decodes it from here, not from GS
   memory. */
#define PIX_BASE 0x60000000
#define PIX_N 4096                                  /* handles */
#define PIXV_N 16384                                /* versions (a ring: a version is kept until 16384 later ones) */
typedef struct pixv { int w, h; u32 *px; u32 bytes; int handle; u32 serial; } pixv;
#define PIXS_N 0x80000u                             /* version names (19 bits of a TEX0 word) */
static pixv *pixvs;
static u32 pix_ver[PIX_N];                          /* per handle: 1 + its current version, 0 free */
static u32 pixv_next;
static volatile int plock;

static u32 tw_of(int n) { u32 e = 0; while ((1 << e) < n && e < 10) e++; return e; }

u64 dw2_render_texture_word(int handle)             /* (gs.c) */
{
    u32 h = (u32)(handle - GAME_BASE);
    if (handle >= PIX_BASE + PIX_N && handle < PIX_BASE + PIX_N + (int)PIXS_N && pixvs) {   /* a version */
        u32 k = (u32)(handle - PIX_BASE - PIX_N);
        const pixv *v = &pixvs[k & (PIXV_N - 1)];
        return 0x3fffull | (u64)((v->w + 63) / 64) << 14 | (u64)tw_of(v->w) << 26 | (u64)tw_of(v->h) << 30 |
               1ull << 34 | (u64)(k & 0x3fff) << 37 | 1ull << 55 | (u64)(k >> 14) << 56;
    }
    return gtab && h < GT_N ? gtab[h * 2] : 0;
}

/* (gs_gpu.h) the pixels of the TEX0 word of a version, or 0 when t0 is no such word */
const unsigned int *r_pixels_get(unsigned long long t0, int *w, int *h)
{
    u32 k = (u32)(t0 >> 37 & 0x3fff) | (u32)(t0 >> 56 & 31) << 14;
    const pixv *v;
    if ((t0 & 0x3fff) != 0x3fff || !(t0 >> 55 & 1) || (t0 >> 20 & 63) != 0 || !pixvs)
        return 0;
    v = &pixvs[k & (PIXV_N - 1)];
    if (!v->px || v->serial != k)
        return 0;                                   /* (written over since: by the version 16384 later) */
    *w = v->w;
    *h = v->h;
    return v->px;
}

static int pix_version(int handle, int w, int h, const u32 *from, int x, int y, int uw, int uh, const u32 *rgba)
{
    u32 k, need = (u32)(w * h) * 4u;
    int j;
    pixv *v;
    if (!pixvs)
        pixvs = dw2_big_alloc(PIXV_N * sizeof *pixvs);
    k = pixv_next++ & (PIXS_N - 1);
    v = &pixvs[k & (PIXV_N - 1)];
    v->serial = k;
    if (v->bytes < need) {                          /* (a version's memory is reused by the one 16384 later) */
        v->px = dw2_big_alloc(need);
        v->bytes = need;
    }
    v->w = w; v->h = h; v->handle = handle;
    if (from)
        __builtin_memcpy(v->px, from, need);
    else
        __builtin_memset(v->px, 0, need);
    for (j = 0; j < uh && rgba; j++)
        if (y + j >= 0 && y + j < h) {
            int i;
            for (i = 0; i < uw; i++)
                if (x + i >= 0 && x + i < w)
                    v->px[(y + j) * w + x + i] = rgba[j * uw + i];
        }
    pix_ver[handle - PIX_BASE] = k + 1;
    return PIX_BASE + PIX_N + (int)k;
}

/* rgba: w x h pixels, R in the low byte, alpha 0x80 opaque (the game's scale) */
int r_texture_create(int w, int h, const unsigned int *rgba)
{
    int i, r = -1;
    if (w <= 0 || h <= 0 || w > 1024 || h > 1024)
        return -1;
    while (__sync_lock_test_and_set(&plock, 1))
        ;
    for (i = 0; i < PIX_N; i++)
        if (!pix_ver[i]) {
            r = PIX_BASE + i;
            pix_version(r, w, h, 0, 0, 0, w, h, rgba);
            break;
        }
    __sync_lock_release(&plock);
    return r;
}

void r_texture_update(int handle, int x, int y, int w, int h, const unsigned int *rgba)
{
    u32 k;
    if (handle < PIX_BASE || handle >= PIX_BASE + PIX_N)
        return;
    while (__sync_lock_test_and_set(&plock, 1))
        ;
    k = pix_ver[handle - PIX_BASE];
    if (k) {
        const pixv *v = &pixvs[k - 1];
        pix_version(handle, v->w, v->h, v->px, x, y, w, h, rgba);
    }
    __sync_lock_release(&plock);
}

void r_texture_free(int handle)
{
    if (handle >= PIX_BASE && handle < PIX_BASE + PIX_N)
        pix_ver[handle - PIX_BASE] = 0;             /* (its versions stay for the draws already recorded) */
}

/* the version a draw recorded now names (r_draw) */
static int pix_now(int handle)
{
    if (handle >= PIX_BASE && handle < PIX_BASE + PIX_N && pix_ver[handle - PIX_BASE])
        return PIX_BASE + PIX_N + (int)pix_ver[handle - PIX_BASE] - 1;
    return handle;
}

/* ---------------------------------------------------------------- drawing-state words

   The game's model, stage and effect data carry their drawing state as the 64-bit words the PS2 drawing chip
   took (a file format, like a texture's header): a material field per part of the word. 0 for a word that is no
   part of a material (it then goes to the packet path). */
int dw2_render_unknown;                      /* (the last word r_material_word did not know: the log) */

int r_material_word(r_material *m, int reg, unsigned long long v)
{
    switch (reg) {
    case 0x3f:                                  /* the texture cache flush */
        m->set |= R_SET_REREAD;
        return 1;
    case 0x00:
        m->set |= R_SET_PRIM;
        m->prim = v & 7; m->gouraud = v >> 3 & 1; m->textured = v >> 4 & 1; m->fog = v >> 5 & 1;
        m->blend_on = v >> 6 & 1; m->antialias = v >> 7 & 1; m->texels = v >> 8 & 1; m->context = v >> 9 & 1;
        return 1;
    case 0x06: case 0x07:
        m->setup = reg & 1;
        m->set |= R_SET_TEXTURE;
        m->texture = r_texture_game(v);
        m->texture_alpha = v >> 34 & 1; m->texfunc = v >> 35 & 3;
        return m->texture >= 0;
    case 0x08: case 0x09:
        m->setup = reg & 1;
        m->set |= R_SET_WRAP;
        m->wrap_u = v & 3; m->wrap_v = v >> 2 & 3;
        m->region[0] = v >> 4 & 0x3ff; m->region[1] = v >> 14 & 0x3ff;
        m->region[2] = v >> 24 & 0x3ff; m->region[3] = v >> 34 & 0x3ff;
        return 1;
    case 0x14: case 0x15:
        m->setup = reg & 1;
        m->set |= R_SET_SAMPLER;
        m->sampler = v;
        return 1;
    case 0x42: case 0x43:
        m->setup = reg & 1;
        m->set |= R_SET_BLEND;
        m->blend_a = v & 3; m->blend_b = v >> 2 & 3; m->blend_c = v >> 4 & 3; m->blend_d = v >> 6 & 3;
        m->blend_fixed = (unsigned char)(v >> 32);
        return 1;
    case 0x47: case 0x48:
        m->setup = reg - 0x47;
        m->set |= R_SET_TESTS;
        m->atest_on = v & 1; m->atest = v >> 1 & 7; m->atest_ref = (unsigned char)(v >> 4);
        m->atest_fail = v >> 12 & 3; m->dtest_on = v >> 14 & 1; m->dtest_one = v >> 15 & 1;
        m->ztest_on = v >> 16 & 1; m->ztest = v >> 17 & 3;
        return 1;
    case 0x16: case 0x17:
        m->setup = reg & 1;
        m->set |= R_SET_PALETTE;
        m->palette = r_texture_game(v);
        return m->palette >= 0;
    case 0x4a: case 0x4b:
        m->setup = reg & 1;
        m->set |= R_SET_ALPHA_BIT;
        m->alpha_bit = v & 1;
        return 1;
    }
    dw2_render_unknown = reg;
    return 0;
}

/* ---------------------------------------------------------------- the native programs' output

   port/src/native_model.c and native_stage.c compute what the game's vector-unit programs computed, in the
   layout those programs left it for the drawing chip: a tag (how many, and which of position, colour, texture
   coordinate each quadword is), then the quadwords. dw2_native_draw reads that layout into draws. It goes when
   those files write r_vertex themselves. 0: something it does not know (the caller sends the packet as it is). */
static r_vertex *nvs[2];                            /* (the stream thread's, the recording thread's) */
static int recording(void);

void r_state_word(int reg, unsigned long long value);
void r_state_pixels(const unsigned int *qw, unsigned int n);
static int gif_scan(const u32 *q, u32 n, int play)
{
    r_vertex *nv;
    u32 i = 0;
    int nvert = 0;
    r_material m;
    r_vertex cur;
    if (!nvs[recording()])
        nvs[recording()] = dw2_big_alloc(CHUNK * sizeof(r_vertex));
    nv = nvs[recording()];
    __builtin_memset(&cur, 0, sizeof cur);
    __builtin_memset(&m, 0, sizeof m);
    cur.q = 1.0f;
#define FLUSH() do { if (play && (m.set || nvert)) { r_draw(&m, nv, nvert); __builtin_memset(&m, 0, sizeof m); nvert = 0; } } while (0)
    while (i < n) {
        u64 lo = q[i * 4] | (u64)q[i * 4 + 1] << 32, hi = q[i * 4 + 2] | (u64)q[i * 4 + 3] << 32;
        u32 nloop = (u32)(lo & 0x7fff), flg = (u32)(lo >> 58 & 3), nreg = (u32)(lo >> 60 & 15), j, r;
        if (!nreg) nreg = 16;
        i++;
        if (flg >= 2) {                             /* pixels for the transfer the state words set up */
            if (i + nloop > n)
                return 0;
            FLUSH();
            if (play)
                r_state_pixels(q + i * 4, nloop);
            i += nloop;
            continue;
        }
        FLUSH();
        if (lo >> 46 & 1)
            r_material_word(&m, 0, lo >> 47 & 0x7ff);
        cur.q = 1.0f;                               /* (a tag sets Q to 1) */
        if (flg == 0 ? i + nloop * nreg > n : i + (nloop * nreg + 1) / 2 > n)
            return 0;
        for (j = 0; j < nloop; j++)
            for (r = 0; r < nreg; r++) {
                u32 reg = (u32)(hi >> (r * 4) & 15), d[4], vreg = reg;
                u64 v;
                if (flg == 0) {                     /* packed: a quadword a register */
                    __builtin_memcpy(d, q + i * 4, 16);
                    i++;
                    switch (reg) {                  /* (the register's 64 bits, as the GIF makes them) */
                    case 0x1: v = (d[0] & 0xff) | (d[1] & 0xff) << 8 | (d[2] & 0xff) << 16 | (u64)(d[3] & 0xff) << 24; break;
                    case 0x2: v = d[0] | (u64)d[1] << 32; break;
                    case 0x3: v = (d[0] & 0x3fff) | (u64)(d[1] & 0x3fff) << 16; break;
                    case 0x4:
                        v = (d[0] & 0xffff) | (u64)(d[1] & 0xffff) << 16 | (u64)(d[2] >> 4 & 0xffffff) << 32 |
                            (u64)(d[3] >> 4 & 0xff) << 56;
                        if (d[3] >> 15 & 1) vreg = 0xc;
                        break;
                    case 0x5:
                        v = (d[0] & 0xffff) | (u64)(d[1] & 0xffff) << 16 | (u64)d[2] << 32;
                        if (d[3] >> 15 & 1) vreg = 0xd;
                        break;
                    case 0xa: v = (u64)(d[3] >> 4 & 0xff) << 56; break;
                    case 0xe: vreg = d[2] & 0xff; v = d[0] | (u64)d[1] << 32; reg = 0x100; break;
                    default: v = d[0] | (u64)d[1] << 32; break;
                    }
                } else {                            /* the register list: 64 bits a register */
                    u32 k = (j * nreg + r);
                    __builtin_memcpy(&v, q + (i + k / 2) * 4 + (k & 1) * 2, 8);
                    if (reg == 0xe)
                        continue;                   /* (no A+D in a list) */
                }
                if (reg == 0x100) {                 /* a drawing-state word */
                    FLUSH();
                    if (!r_material_word(&m, (int)vreg, v)) {
                        if (play)
                            r_state_word((int)vreg, v);
                    }
                    continue;
                }
                switch (vreg) {
                case 0x0:
                    FLUSH();
                    r_material_word(&m, 0, v & 0x7ff);
                    break;
                case 0x1:
                    cur.rgba = (u32)v;
                    if (flg == 1)
                        __builtin_memcpy(&cur.q, (const char *)&v + 4, 4);
                    break;
                case 0x2:
                    __builtin_memcpy(&cur.u, &v, 4);
                    __builtin_memcpy(&cur.v, (const char *)&v + 4, 4);
                    if (flg == 0)
                        __builtin_memcpy(&cur.q, d + 2, 4);
                    break;
                case 0x3:
                    cur.u = (float)(v & 0x3fff) / 16.0f;
                    cur.v = (float)(v >> 16 & 0x3fff) / 16.0f;
                    break;
                case 0x4: case 0x5: case 0xc: case 0xd:
                    cur.x = (float)(v & 0xffff) / 16.0f;
                    cur.y = (float)(v >> 16 & 0xffff) / 16.0f;
                    if (vreg == 0x4 || vreg == 0xc) {
                        cur.z = (u32)(v >> 32) & 0xffffff;
                        cur.fog = (unsigned char)(v >> 56);
                    } else {
                        cur.z = (u32)(v >> 32);
                        cur.fog = 0;
                    }
                    cur.skip = vreg >= 0xc;
                    if (play) {
                        if (nvert == CHUNK) {
                            r_draw(&m, nv, nvert);
                            __builtin_memset(&m, 0, sizeof m);
                            nvert = 0;
                        }
                        nv[nvert++] = cur;
                    }
                    break;
                case 0xf:
                    break;
                default:                            /* TEX0, CLAMP, FOG by their numbers in a tag */
                    FLUSH();
                    if (!r_material_word(&m, (int)(vreg == 0xa ? 0x0a : vreg), v)) {
                        if (play)
                            r_state_word((int)vreg, v);
                    }
                    break;
                }
            }
        if (flg == 1)
            i += (nloop * nreg + 1) / 2;
        FLUSH();
    }
#undef FLUSH
    return 1;
}

int dw2_native_draw(const u32 *qw, u32 n, u32 name, u32 size)
{
    if (!gif_scan(qw, n, 0))
        return 0;
    r_object(name, size / 16);
    gif_scan(qw, n, 1);
    return 1;
}

/* ---------------------------------------------------------------- draws */

void r_origin(float x, float y) { (void)x; (void)y; }

int r_ready(void) { return 1; }

/* ---------------------------------------------------------------- the game thread's draws

   The game builds a frame's packets while the stream draws the frame before. Its draws are kept (a ring of the
   commands they become) from r_record_begin, and r_record_mark puts a VIF MARK (0x8000 | the piece's number)
   into the game's packet; when the stream reaches it, dw2_render_play sends that piece to the GS thread's queue,
   in order with the packets around it. Only the thread that began recording records. */
#include "dw2_host.h"
#define REC_QW (1u << 21)                           /* 32 MB of commands */
#define REC_PIECES 0x4000
static u32 *rec;
static u32 rec_head;                                /* quadwords written, ever (the ring's place: & (REC_QW - 1)) */
static u32 rec_from;                                /* where the open piece starts */
static void *rec_thread;
static u32 rec_seq;
static struct { u32 from, n, seq; } pieces[REC_PIECES];

static int recording(void)
{
    return rec_thread && DW2_THREAD_BLOCK() == rec_thread;
}

static void put(const u32 *q, u32 n)
{
    if (recording()) {
        u32 i;
        for (i = 0; i < n; i++, rec_head++)
            __builtin_memcpy(rec + (rec_head & (REC_QW - 1)) * 4, q + i * 4, 16);
        return;
    }
    dw2_render_enqueue(q, n);
}

void r_record_begin(void)
{
    if (!rec)
        rec = dw2_big_alloc(REC_QW * 16);
    rec_from = rec_head;
    rec_thread = DW2_THREAD_BLOCK();
}

void sceVif1PkCnt(void *packet, unsigned int flag);
void sceVif1PkAlign(void *packet, unsigned int bit, unsigned int pos);
void sceVif1PkAddCode(void *packet, unsigned int code);
unsigned int *sceVif1PkTerminate(void *packet);

void r_record_cancel(void)
{
    rec_head = rec_from;
    rec_thread = 0;
}

/* A piece goes on while nothing else is added to the packet after its mark: the game's packets have room for
   its own references, not for a mark in place of each. */
static void *last_packet;
static u32 *last_end;
static u32 last_piece;

static void record_mark(void *vif1_packet, int gif);
void r_list_piece(const void *at, unsigned int k);
void r_list_code(void *packet, unsigned int code);
void r_record_mark(void *vif1_packet) { record_mark(vif1_packet, 0); }
void r_record_mark_gif(void *gif_packet) { record_mark(gif_packet, 1); }

void sceGifPkCnt(void *packet, unsigned int opt1, unsigned int opt2, unsigned int flag);
unsigned int *sceGifPkTerminate(void *packet);
#define PLAY_MARK 0x4457324au

static void record_mark(void *vif1_packet, int gif)
{
    u32 k;
    rec_thread = 0;
    if (!rec || rec_head == rec_from)
        return;
    if (vif1_packet == last_packet && *(u32 **)vif1_packet == last_end &&
        pieces[last_piece].from + pieces[last_piece].n == rec_from) {
        pieces[last_piece].n = rec_head - pieces[last_piece].from;
        __sync_synchronize();
        return;
    }
    k = rec_seq++ & (REC_PIECES - 1);
    pieces[k].from = rec_from;
    pieces[k].n = rec_head - rec_from;
    pieces[k].seq = rec_seq;
    __sync_synchronize();
    if (gif) {                                      /* (a quadword of its own, which dmac.c knows) */
        u32 *p;
        sceGifPkCnt(vif1_packet, 0, 0, 0);
        p = *(u32 **)vif1_packet;
        p[0] = 0; p[1] = 0; p[2] = PLAY_MARK; p[3] = k;
        r_list_piece(p, k);
        *(u32 **)vif1_packet = p + 4;
        sceGifPkTerminate(vif1_packet);
    } else {
        sceVif1PkCnt(vif1_packet, 0);
        sceVif1PkAlign(vif1_packet, 2, 0);
        r_list_code(vif1_packet, 0x07000000u | 0x8000u | k);
        sceVif1PkTerminate(vif1_packet);
    }
    last_packet = vif1_packet;
    last_end = *(u32 **)vif1_packet;
    last_piece = k;
}

/* the stream reached a MARK of r_record_mark (port/src/native_model.c, dw2_native_mark) */
static u32 data_hash(u32 id, u32 qwc)
{
    const u32 *w = (const u32 *)(id >= 0x70000000u ? id : id & 0x01ffffffu);
    u32 h = 2166136261u, i;
    for (i = 0; i < qwc * 4; i++)
        h = (h ^ w[i]) * 16777619u;
    return h;
}

void dw2_render_play(unsigned int imm)
{
    u32 k = imm & (REC_PIECES - 1), i, from = pieces[k].from, n = pieces[k].n;
    if (!rec || rec_head - from > REC_QW)
        return;                                     /* (written over since: lost) */
    {   /* DW2_2DCHECK=1: the packets that changed between their reading (the game adding them) and now (the stream
           reaching them, when the vector unit's DMA would have read them) */
        static int on = -1;
        if (on < 0)
            on = getenv("DW2_2DCHECK") != 0;
        if (on)
            for (i = 0; i < n;) {
                const u32 *c = rec + ((from + i) & (REC_QW - 1)) * 4, *p = rec + ((from + i + 1) & (REC_QW - 1)) * 4;
                if (c[2] != RENDER_MARK)
                    break;
                if (p[0] == RC_OBJECT && p[3] && data_hash(p[1], p[2]) != p[3]) {
                    static u32 told;
                    if (told++ < 40) {
                        char line[80];
                        snprintf(line, sizeof line, "%08x (%u quadwords) changed after the game added it", p[1], p[2]);
                        dw2_log("2d check: ", line);
                    }
                }
                i += 1 + c[1];
            }
    }
    for (i = 0; i < n;) {                           /* each command: the references read now, the rest as they are */
        const u32 *c = rec + ((from + i) & (REC_QW - 1)) * 4, *p = rec + ((from + i + 1) & (REC_QW - 1)) * 4;
        u32 len = 1 + c[1], j;
        if (c[2] != RENDER_MARK)
            break;
        if (p[0] == RC_REF) {
            const void *d = (const void *)p[2];
            if (p[1] == 0 && !dw2_render_direct(d, p[3]))
                dw2_vif1_data(d, p[3], 0);
            else if (p[1] == 1 && !dw2_render_gif(d, p[3]))
                dw2_gif_data(d, p[3]);
            else if (p[1] == 2)
                r_state_pixels((const unsigned int *)d, p[3]);
        } else if (((from + i) & (REC_QW - 1)) + len <= REC_QW) {
            dw2_render_enqueue(c, len);
        } else {
            static u32 tmp[(1 + 1 + MQ + CHUNK * 2) * 4];
            for (j = 0; j < len; j++)
                __builtin_memcpy(tmp + j * 4, rec + ((from + i + j) & (REC_QW - 1)) * 4, 16);
            dw2_render_enqueue(tmp, len);
        }
        i += len;
    }
}

/* a word of the drawing state that is no part of a material (the drawing area, its origin and clip, the
   dither, a transfer's set-up): the packet period passes it to the GS thread as it is (Step 6 gives each a call
   of its own) */
static u32 last_obj[2], last_obj_size[2];     /* (the stream thread's, the recording thread's: a check's report) */
void r_state_word(int reg, unsigned long long value)
{
    if (reg >= 0x4c && reg <= 0x4f) {          /* FRAME, ZBUF: a format the GS has, else say whose packet it was */
        u32 psm = (u32)(value >> 24) & (reg <= 0x4d ? 0x3fu : 0xfu);
        int ok = reg <= 0x4d ? (psm == 0 || psm == 1 || psm == 2 || psm == 0xa || psm == 0x30 || psm == 0x31 ||
                                psm == 0x32 || psm == 0x3a) : (psm <= 2 || psm == 0xa);
        static u32 told;
        if (!ok && told++ < 12) {
            char line[120];
            snprintf(line, sizeof line, "register %02x = %016llx from the packet at %08x (%u quadwords)%s", reg, value,
                     last_obj[recording()], last_obj_size[recording()], recording() ? ", recorded" : "");
            dw2_log("2d: an impossible buffer format: ", line);
        }
    }
    {
        u32 q[8] __attribute__((aligned(16))) = { 0, 1, RENDER_MARK, 0, RC_WORD, (u32)reg, (u32)value,
                                                   (u32)(value >> 32) };
        put(q, 2);
    }
}

/* the pixels of a transfer the state words set up (r_state_word), n quadwords: the packet period's textures (Step 5
   makes them r_texture_create) */
static void record_ref(u32 kind, const void *data, u32 qwc);
void r_state_pixels(const unsigned int *qw, unsigned int n)
{
    static u32 *buf[2];
    int k = recording();
    if (k) {                                        /* (read when the stream reaches it) */
        record_ref(2, qw, n);
        return;
    }
    while (n) {
        u32 c = n < 4096 ? n : 4096;
        if (!buf[k])
            buf[k] = dw2_big_alloc((4096 + 1) * 16);
        buf[k][0] = 0; buf[k][1] = 1 + c; buf[k][2] = RENDER_MARK; buf[k][3] = 0;
        buf[k][4] = RC_PIXELS; buf[k][5] = c; buf[k][6] = 0; buf[k][7] = 0;
        __builtin_memcpy(buf[k] + 8, qw, c * 16);
        put(buf[k], 2 + c);
        qw += c * 4;
        n -= c;
    }
}

void r_object(unsigned int id, unsigned int size)
{
    last_obj[recording()] = id;
    last_obj_size[recording()] = size;
    u32 q[8] __attribute__((aligned(16))) = { 0, 1, RENDER_MARK, 0, RC_OBJECT, id, size, 0 };
    if (recording() && getenv("DW2_2DCHECK"))
        q[7] = data_hash(id, size);
    put(q, 2);
}

static u32 *cmds[2];                                /* (the stream thread's, the recording thread's) */

void r_draw(const r_material *m, const r_vertex *v, int n)
{
    static const r_material none;
    int at = 0, k = recording();
    u32 *cmd;
    if (!cmds[k])
        cmds[k] = dw2_big_alloc((1 + 1 + MQ + CHUNK * 2) * 16);
    cmd = cmds[k];
    while (at < n || (at == 0 && n == 0)) {
        int c = n - at < CHUNK ? n - at : CHUNK;
        u32 nq = 1 + (u32)MQ + (u32)c * 2;
        cmd[0] = 0; cmd[1] = nq; cmd[2] = RENDER_MARK; cmd[3] = 0;
        cmd[4] = RC_DRAW; cmd[5] = (u32)c; cmd[6] = 0; cmd[7] = 0;
        /* a long draw goes in pieces; the later ones leave the state, so a strip goes on where it was */
        __builtin_memcpy(cmd + 8, at ? &none : m, sizeof(r_material));
        if (!at && (m->set & R_SET_TEXTURE))        /* (a texture made from pixels: its pixels as they are now) */
            ((r_material *)(cmd + 8))->texture = pix_now(m->texture);
        __builtin_memcpy(cmd + 8 + MQ * 4, v + at, (unsigned int)c * sizeof(r_vertex));
        put(cmd, 1 + nq);
        at += c;
        if (!n)
            break;
    }
}

/* ---------------------------------------------------------------- the game's 2D packets

   Most of the game's 2D is packets of its own (sprites, text, the HUD) that it hands to the frame's chain by
   reference (sceVif1PkRef): drawing data for the drawing chip, behind VIF codes that only pass it on (DIRECT) or
   wait (FLUSH, NOP). With DW2_NATIVE=2d such a packet is read into the renderer's draws when the game adds it to
   the frame (port/src/render_pk.c), and plays where the reference would have been. 0: something else is in it
   (it stays a reference). */
static int direct_scan(const u32 *w, u32 qwc, int play)
{
    u32 k = 0, nw = qwc * 4;
    while (k < nw) {
        u32 code = w[k], cmd = code >> 24 & 0x7f, n;
        switch (cmd) {
        case 0x00: case 0x10: case 0x11: case 0x13:     /* NOP, FLUSHE, FLUSH, FLUSHA */
            k++;
            break;
        case 0x50: case 0x51:                           /* DIRECT, DIRECTHL */
            if ((k & 3) != 3)
                return 0;
            n = code & 0xffff;
            if (!n) n = 0x10000;
            if ((k + 1) / 4 + n > qwc || !gif_scan(w + k + 1, n, play))
                return 0;
            k += 1 + n * 4;
            break;
        default:
            return 0;
        }
    }
    return 1;
}

static void record_ref(u32 kind, const void *data, u32 qwc)
{
    u32 q[8] __attribute__((aligned(16))) = { 0, 1, RENDER_MARK, 0, RC_REF, kind, (u32)data, qwc };
    put(q, 2);
}

/* Recording, a reference is kept as one, and the packet read when the stream reaches it (dw2_render_play), as the
   DMA would have read it then: the game writes some packets again after adding them (a register packet it adds
   twice in a frame with two values goes to the GS with the last, both times). */
int dw2_render_direct(const void *data, unsigned int qwc)
{
    if (!direct_scan((const u32 *)data, qwc, 0))
        return 0;
    if (recording()) {
        record_ref(0, data, qwc);
        return 1;
    }
    r_object((u32)data, qwc);
    direct_scan((const u32 *)data, qwc, 1);
    return 1;
}

/* the recording so far as a piece of its own, played when the stream reaches the quadword the caller puts in its
   place (port/src/gslib.c): its number */
unsigned int dw2_render_piece(void)
{
    u32 k = rec_seq++ & (REC_PIECES - 1);
    rec_thread = 0;
    pieces[k].from = rec_from;
    pieces[k].n = rec_head - rec_from;
    pieces[k].seq = rec_seq;
    last_packet = 0;
    __sync_synchronize();
    return k;
}

/* the same for a packet the game hands to the GIF channel's chain (sceGifPkRef): drawing data only */
int dw2_render_gif(const void *data, unsigned int qwc)
{
    if (!gif_scan((const u32 *)data, qwc, 0))
        return 0;
    if (recording()) {
        record_ref(1, data, qwc);
        return 1;
    }
    r_object((u32)data, qwc);
    gif_scan((const u32 *)data, qwc, 1);
    return 1;
}

/* ---------------------------------------------------------------- the frame's command lists (Step 6)

   The game builds each frame in packets of its own: gVif1Packet (two, at 0x120000 and 0x190000, sent on the VIF1
   channel by main_callback) and gPacket (two, the GIF channel's). A list keeps, for one such packet, what the
   stream would act on, each with its place in the packet: the MARKs of the natives' jobs and of the recorded 2D
   pieces, the DIRECT data written into it (sceVif1PkCloseDirectCode), the GIF data of a GIF packet
   (sceGifPkCloseGifTag), and a reference the 2D reader left as one. The libraries write a packet forward, and the
   skips over room reserved for a job go forward too, so the stream met these in the order of their places: a list
   is played in that order (sorted when it is sent), without a DMA tag or VIF code read. Data an entry names is read
   when it is played, as the DMA read it. sceDmaSend of a packet with a list plays the list (dmac.c, run_chain);
   DW2_LIST=0 walks the chain as before, DW2_LIST=check walks it and compares what it meets with the list (the
   default: the lists). */
enum { LE_MARK = 1, LE_DIRECT, LE_REF, LE_GIF, LE_PIECE, LE_REFD, LE_VIFS };   /* LE_REFD: DIRECT data a ref tag at `at` names; LE_VIFS: VIF codes and data after a cnt tag */
typedef struct lent { u32 at, kind, a, b; } lent;
typedef struct rlist { u32 base, *const *cur, end; int gif; lent *e; u32 n, sorted; } rlist;   /* cur: the packet's write pointer; 0: a list of fixed room (end) */
#define LISTS 16
#define LIST_E (1u << 17)
static rlist lists[LISTS];
static int nlists;

int r_list_mode(void)                               /* 0 the chain, 1 the lists, 2 both, compared */
{
    static int mode = -1;
    if (mode < 0) {
        const char *e = getenv("DW2_LIST");
        mode = !e ? 1 : e[0] == 'c' ? 2 : e[0] != '0';
    }
    return mode;
}

/* sceVif1PkInit/Reset, sceGifPkInit/Reset (render_pk.c): the packet starts again, its list with it */
void r_list_open(void *packet, int gif)
{
    u32 base = ((u32 *)packet)[1];
    int i;
    for (i = 0; i < nlists && lists[i].base != base; i++)
        ;
    if (i == nlists) {
        if (nlists == LISTS)
            return;
        lists[i].e = dw2_big_alloc(LIST_E * sizeof(lent));
        lists[i].base = base;
        nlists++;
    }
    lists[i].cur = (u32 *const *)packet;
    lists[i].gif = gif;
    lists[i].n = 0;
    lists[i].sorted = 1;
}

/* the list of the packet that holds the place `at` (between its start and where it is written up to) */
static rlist *list_at(u32 at)
{
    int i;
    for (i = 0; i < nlists; i++)
        if (at >= lists[i].base && (lists[i].cur ? at <= (u32)*lists[i].cur + 64 : at < lists[i].end))
            return &lists[i];
    return 0;
}

static rlist *raw_list;                              /* (r_list_read_raw: the list being read) */
static void list_add(const void *at, u32 kind, u32 a, u32 b)
{
    rlist *l = raw_list ? raw_list : list_at((u32)at);
    lent *e;
    if (!l || r_list_mode() == 0)
        return;
    if (l->n == LIST_E) {
        static u32 told;
        if (told++ < 5)
            dw2_log("lists: ", "a packet with too many entries");
        return;
    }
    e = &l->e[l->n++];
    e->at = (u32)at; e->kind = kind; e->a = a; e->b = b;
    if (l->n > 1 && e[-1].at > e->at)
        l->sorted = 0;
}

/* a VIF MARK the packet carries at `at` */
void r_list_mark(const void *at, unsigned int imm) { list_add(at, LE_MARK, imm & 0xffff, 0); }
/* the same, in the upper words of a DMA tag without data (the chain delivered nothing with it: no source mark) */
void r_list_mark_tag(const void *at, unsigned int imm) { list_add(at, LE_MARK, imm & 0xffff, 1); }
/* VIF DIRECT data (qwc quadwords of GIF data at `data`) whose code is at `at` */
void r_list_direct(const void *at, const void *data, unsigned int qwc) { list_add(at, LE_DIRECT, (u32)data, qwc); }
/* a reference (the tag at `at`) to qwc quadwords of VIF codes and their data, which the 2D reader left as one */
void r_list_ref(const void *at, const void *data, unsigned int qwc) { list_add(at, LE_REF, (u32)data, qwc); }
/* GIF data of a GIF packet: a GIF tag and its data, n quadwords */
void r_list_gif(const void *at, unsigned int n) { list_add(at, LE_GIF, (u32)at, n); }
/* a recorded 2D piece the GIF packet carries at `at` (the quadword that names it) */
void r_list_piece(const void *at, unsigned int k) { list_add(at, LE_PIECE, k, 0); }

/* A list the game writes without the libraries (the opening's display lists, RunOpening): `bytes` of room at `base`,
   begun again (PC guard, before the scene renders into it) */
void r_list_open_raw(void *base, unsigned int bytes)
{
    static int recycle;
    u32 b = (u32)base;
    int i;
    for (i = 0; i < nlists && lists[i].base != b; i++)
        ;
    if (i == nlists && nlists == LISTS) {        /* (full: a list of fixed room is used again, the oldest first) */
        int k;
        for (k = 0; k < LISTS && lists[(recycle + k) % LISTS].cur; k++)
            ;
        if (k == LISTS)
            return;
        i = (recycle + k) % LISTS;
        recycle = i + 1;
        lists[i].base = b;
    }
    if (i == nlists) {
        lists[i].e = dw2_big_alloc(LIST_E * sizeof(lent));
        lists[i].base = b;
        nlists++;
    }
    lists[i].cur = 0;
    lists[i].end = b + bytes;
    lists[i].gif = 0;
    lists[i].n = 0;
    lists[i].sorted = 1;
}

/* A DMA tag a builder has just written into such a list (PC guard, after writing it): what its VIF codes (the tag's
   upper words) hand on, with the data the tag names: DIRECT n (the n quadwords after a cnt tag, or at a ref tag's
   address) and MARKs. The tag is the builder's own, read as it writes it; no chain is followed. */
static int raw_reading;                              /* (r_list_read_raw: MARKs are recorded by their builders) */
void r_list_tag(const void *tag)
{
    const u32 *t = (const u32 *)tag;
    u32 id = t[0] >> 28 & 7, k;
    int ref = id == 3 || id == 4;
    const u32 *data = !ref ? t + 4 : t[1] & 0x80000000u ? (const u32 *)(0x70000000u + (t[1] & 0x3fffu)) :
                      (const u32 *)(t[1] & 0x01ffffffu);
    u32 qwc = t[0] & 0xffff;
    int used = 0;
    for (k = 2; k < 4; k++) {
        u32 cmd = t[k] >> 24 & 0x7f;
        if (cmd == 0x50 || cmd == 0x51) {
            list_add(t + k, ref ? LE_REFD : LE_DIRECT, (u32)data, (t[k] & 0xffff) ? t[k] & 0xffff : 0x10000);
            used = 1;
        }
        else if (cmd == 0x07 && (t[k] & 0xc000) && !raw_reading)
            list_add(t + k, LE_MARK, t[k] & 0xffff, 0);
    }
    if (!used && qwc)                                /* the data is VIF codes and their data: read when played */
        list_add(t + 3, ref ? LE_REF : LE_VIFS, (u32)data, qwc);
}

/* The opening's display lists (RunOpening, CScene00's vertical-blank list, InitGraphics, WriteFrameBufferImmediate):
   their builders still write the PS2's DMA tags and VIF codes. Where the game sends such a list (PC guard), its
   records are read into the list in the order they lie: cnt, ref and refs records and the end record, one after
   the other, with their VIF codes (what r_list_tag reads); the MARKs are the scene jobs', which their builders
   recorded already (native_stage.c), so they are passed over here. Nothing is followed: a next, call or ret record
   (which the opening's builders do not write) ends the reading and is logged. Like Step 4's 2D reader, this reads
   the layout the builders still write; their rewrite to record directly is what is left. */
void r_list_read_raw(const void *list)
{
    const u32 *t = (const u32 *)list;
    u32 n;
    int i;
    rlist *was = raw_list;                           /* (the vertical-blank handler can read its list in the middle of another) */
    int was_reading = raw_reading;
    for (i = 0; i < nlists && lists[i].base != (u32)list; i++)
        ;
    if (i == nlists)
        return;
    raw_list = &lists[i];
    raw_reading = 1;
    for (n = 0; n < 0x8000; n++) {
        u32 id = t[0] >> 28 & 7, qwc = t[0] & 0xffff;
        if (id != 1 && id != 3 && id != 4 && id != 7) {
            static u32 told;
            if (told++ < 10) {
                char line[80];
                snprintf(line, sizeof line, "a record of kind %u at %08x (list %08x): not read further", id, (u32)t, (u32)list);
                dw2_log("lists: ", line);
            }
            break;
        }
        r_list_tag(t);
        if (id == 7)
            break;
        t += id == 1 ? 4 * (1 + qwc) : 4;
    }
    raw_reading = was_reading;
    raw_list = was;
}

/* sceVif1PkAddCode of a MARK, with its entry */
void r_list_code(void *packet, unsigned int code)
{
    void sceVif1PkAddCode(void *pk, unsigned int code);
    list_add(*(u32 **)packet, LE_MARK, code & 0xffff, 0);
    sceVif1PkAddCode(packet, code);
}

static rlist *list_sent(u32 tag)
{
    int i;
    tag &= 0x0fffffffu;
    for (i = 0; i < nlists; i++)
        if (lists[i].base == tag)
            break;
    if (i == nlists)
        return 0;
    if (!lists[i].sorted) {                          /* (stable: entries at one place keep their order) */
        lent *e = lists[i].e, t;
        u32 n = lists[i].n, j, k;
        for (j = 1; j < n; j++) {
            t = e[j];
            for (k = j; k > 0 && e[k - 1].at > t.at; k--)
                e[k] = e[k - 1];
            e[k] = t;
        }
        lists[i].sorted = 1;
    }
    return &lists[i];
}

/* The events a list stands for, as the stream met them: a MARK (a: imm), DIRECT data (a: data, b: qwc), GIF data
   (a: the tag, b: quadwords), a 2D piece of the GIF channel (a: its number), the start of a reference's data (a, b)
   (DW2_LIST=check compares them). VIF codes in referenced data are read here: that is the 2D reader's part (the
   data a game's 2D builder made), not the chain's. */
enum { EV_MARK = 1, EV_DIRECT, EV_GIF, EV_PIECE, EV_SOURCE };
typedef void (*ev_fn)(u32 kind, u32 a, u32 b);
static void ref_events(const u32 *w, u32 qwc, ev_fn fn)
{
    u32 k = 0, nw = qwc * 4;
    while (k < nw) {
        u32 code = w[k], cmd = code >> 24 & 0x7f, n;
        if (cmd == 0x07) {
            if (code & 0xc000)
                fn(EV_MARK, code & 0xffff, 0);
            k++;
        } else if (cmd == 0x50 || cmd == 0x51) {
            n = code & 0xffff;
            if (!n) n = 0x10000;
            fn(EV_DIRECT, (u32)(w + ((k + 4) & ~3u)), n);
            k = ((k + 4) & ~3u) + n * 4;
        } else {
            k++;
        }
    }
}

int dw2_src_marked;              /* a reference's data came last: the next data says the source is 0 (dmac.c's deliver, the lists) */

/* GIF data: each tag and its data (n quadwords from q) as an event */
void r_gif_events(const unsigned int *q, unsigned int n, void (*fn)(unsigned int, unsigned int, unsigned int))
{
    u32 i = 0;
    while (i < n) {
        u32 nloop = q[i * 4] & 0x7fff, flg = q[i * 4 + 1] >> 26 & 3, nreg = q[i * 4 + 1] >> 28, len;
        if (!nreg) nreg = 16;
        len = flg == 0 ? nloop * nreg : flg == 1 ? (nloop * nreg + 1) / 2 : nloop;
        fn(EV_GIF, (u32)(q + i * 4), 1 + len);
        i += 1 + len;
    }
}

/* the list's events; `marked` the source state to start from (returned as it ends) */
static int list_events(const rlist *l, ev_fn fn, int marked)
{
    u32 i;
    for (i = 0; i < l->n; i++) {
        const lent *e = &l->e[i];
        if (!l->gif) {
            if (e->kind == LE_REF) {
                fn(EV_SOURCE, e->a & 0x01ffffffu, e->b);
                marked = 1;
                ref_events((const u32 *)e->a, e->b, fn);
                continue;
            }
            if (e->kind == LE_REFD) {                 /* (the tag's quadwords are the source's size) */
                fn(EV_SOURCE, e->a & 0x01ffffffu, *(const u32 *)(e->at & ~15u) & 0xffff);
                marked = 1;
                fn(EV_DIRECT, e->a, e->b);
                continue;
            }
            if (marked && !(e->kind == LE_MARK && e->b)) {
                fn(EV_SOURCE, 0, 0);
                marked = 0;
            }
        }
        if (e->kind == LE_VIFS)
            ref_events((const u32 *)e->a, e->b, fn);
        else         if (e->kind == LE_MARK)
            fn(EV_MARK, e->a, 0);
        else if (e->kind == LE_DIRECT)
            fn(EV_DIRECT, e->a, e->b);
        else if (e->kind == LE_GIF)
            r_gif_events((const u32 *)e->a, 1, fn);         /* (one tag: its length as the tag says when played) */
        else if (e->kind == LE_REF)
            r_gif_events((const u32 *)e->a, e->b, fn);      /* (a GIF packet's reference: the tags in it) */
        else if (e->kind == LE_PIECE)
            fn(EV_PIECE, e->a, 0);
    }
    return marked;
}

/* playing: what vu.c's VIF and dmac.c's deliver did with each */
extern unsigned int dw2_gs_path;
void dw2_native_mark(unsigned int imm);
void dw2_gs_source(unsigned int address, unsigned int qwc);
static void play_event(u32 kind, u32 a, u32 b)
{
    switch (kind) {
    case EV_MARK: dw2_native_mark(a); break;
    case EV_DIRECT: dw2_gs_path = 2; dw2_gif_data((const void *)a, b); dw2_gs_path = 0; break;
    case EV_GIF: dw2_gs_path = 3; dw2_gif_data((const void *)a, b); dw2_gs_path = 0; break;
    case EV_PIECE: dw2_render_play(a); break;
    case EV_SOURCE: dw2_gs_source(a, b); break;
    }
}

/* the check: the events of the list being compared, and how far the chain has come */
static struct { u32 kind, a, b; } *chk_ev;
static u32 chk_n, chk_at, chk_bad, chk_sends, chk_events;
static const rlist *chk_list;
int dw2_list_checking;
static void chk_put(u32 kind, u32 a, u32 b)
{
    if (chk_n < LIST_E * 2) {
        chk_ev[chk_n].kind = kind; chk_ev[chk_n].a = a; chk_ev[chk_n].b = b;
        chk_n++;
    }
}
/* (check mode) who reserved which room of a packet: a ring of the last 65536 */
static struct rsv_ { u32 from, to, caller; } *rsv;
static u32 rsv_n;
void r_list_reserved(const void *at, unsigned int words, unsigned int caller)
{
    u32 k;
    if (!rsv)
        rsv = dw2_big_alloc(65536 * sizeof *rsv);
    k = rsv_n++ & 65535;
    rsv[k].from = (u32)at; rsv[k].to = (u32)at + words * 4; rsv[k].caller = caller;
}
static u32 rsv_caller(u32 a)
{
    u32 i;
    if (!rsv)
        return 0;
    for (i = 0; i < 65536; i++) {
        u32 k = (rsv_n - 1 - i) & 65535;
        if (a >= rsv[k].from && a < rsv[k].to)
            return rsv[k].caller;
    }
    return 0;
}

static void chk_report(const char *what, u32 kind, u32 a, u32 b)
{
    static u32 seen[512];
    u32 key = kind == EV_DIRECT ? ((const u32 *)a)[1] ^ ((const u32 *)a)[2] * 31u ^ ((const u32 *)a)[4] * 977u ^ b : kind << 24 ^ b ^ (a & 0xf000u), i;
    key |= 1;
    chk_bad++;
    for (i = 0; i < 512 && seen[i] && seen[i] != key; i++)
        ;
    if (i < 512 && !seen[i]) {                     /* (each kind of difference once: by the data's first words) */
        seen[i] = key;
        char line[200];
        snprintf(line, sizeof line, "%s at event %u of %u (list %08x, %u entries): the chain %u %08x %u, the list %u %08x %u",
                 what, chk_at, chk_n, chk_list ? chk_list->base : 0, chk_list ? chk_list->n : 0, kind, a, b,
                 chk_at < chk_n ? chk_ev[chk_at].kind : 0, chk_at < chk_n ? chk_ev[chk_at].a : 0,
                 chk_at < chk_n ? chk_ev[chk_at].b : 0);
        dw2_log("list check: ", line);
        if (kind == EV_DIRECT) {                     /* (whose: the data and the two quadwords before it) */
            const u32 *d = (const u32 *)a - 8;
            snprintf(line, sizeof line, "%08x %08x %08x %08x | %08x %08x %08x %08x | %08x %08x %08x %08x | %08x %08x %08x %08x",
                     d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7], d[8], d[9], d[10], d[11], d[12], d[13], d[14], d[15]);
            dw2_log("list check: the DIRECT block: ", line);
            snprintf(line, sizeof line, "reserved by the code at %08x", rsv_caller(a));
            dw2_log("list check: ", line);
        }
    }
}

/* dmac.c, run_chain: a transfer starts at `tag` on channel ch (1 VIF1, 2 GIF). 1: its list was played (the chain is
   not to be walked); 0: walk it (in check mode, compared with the list) */
int r_list_play(unsigned int tag, int ch)
{
    rlist *l;
    int mode = r_list_mode();
    if (!mode || !(l = list_sent(tag)) || l->gif != (ch == 2))
        return 0;
    if (mode == 1) {
        dw2_src_marked = list_events(l, play_event, dw2_src_marked);
        return 1;
    }
    if (!chk_ev)
        chk_ev = dw2_big_alloc(LIST_E * 2 * sizeof *chk_ev);
    chk_n = chk_at = 0;
    {
        list_events(l, chk_put, dw2_src_marked);     /* (the chain's deliveries keep the state while walking) */
    }
    chk_list = l;
    dw2_list_checking = 1;
    return 0;
}

/* (check mode) the chain met an event: vu.c (MARK, DIRECT), dmac.c (GIF data, a piece, a source) */
void r_list_seen(unsigned int kind, unsigned int a, unsigned int b)
{
    if (!chk_list)
        return;
    chk_events++;
    if (chk_at >= chk_n)
        chk_report("an event the list does not have", kind, a, b);
    else if (chk_ev[chk_at].kind != kind || chk_ev[chk_at].a != a || (b && chk_ev[chk_at].b && chk_ev[chk_at].b != b)) {
        chk_report("a different event", kind, a, b);
        if (kind != EV_SOURCE && chk_ev[chk_at].kind == EV_SOURCE)
            chk_at++;                                /* (resynchronise past a source mark) */
        else if (kind == EV_SOURCE)
            return;
    }
    chk_at++;
}

void r_list_check_end(void)
{
    if (!chk_list)
        return;
    while (chk_at < chk_n && chk_ev[chk_at].kind == EV_SOURCE)
        chk_at++;                                    /* (the chain says it at its next delivery) */
    if (chk_at < chk_n)
        chk_report("the chain ended before the list", 0, 0, 0);
    if (++chk_sends % 2000 == 0) {
        char line[96];
        snprintf(line, sizeof line, "%u sends, %u events compared, %u different", chk_sends, chk_events, chk_bad);
        dw2_log("list check: ", line);
    }
    chk_list = 0;
    dw2_list_checking = 0;
}

/* the same, read now even while recording (its values go into the recording, not a reference to it): for drawing
   data that is gone by the time the stream reaches it. sceGsExecLoadImage's set-up is such: the library sends it
   before it returns, and the Japanese release's PutKanji keeps it on its stack (read later, it was the next call's
   stack: garbage formats and coordinates, and the host's textures ran out, 2026-12-01) */
int dw2_render_gif_now(const void *data, unsigned int qwc)
{
    if (!gif_scan((const u32 *)data, qwc, 0))
        return 0;
    r_object((u32)data, qwc);
    gif_scan((const u32 *)data, qwc, 1);
    return 1;
}
