/* render.c: the renderer's calls (port/include/dw2_render.h; native plan, Step 0.1).

   During the packet period a draw goes into the GS thread's queue as a command (a RENDER_MARK quadword: 0, the
   quadwords that follow, the mark, 0), in order with the packets drawn before and after it, and the GS thread
   plays it (port/src/render_gpu.c, render_cmd). Calls come from the thread that feeds that queue at the time (the one
   reading the game's drawing stream). */
#include "dw2_render.h"

typedef unsigned int u32;
typedef unsigned long long u64;

void dw2_render_enqueue(const void *qw, unsigned int count);    /* render_gpu.c */
int dw2_render_direct(const void *data, unsigned int qwc);
int dw2_render_gif(const void *data, unsigned int qwc);
void r_state_pixels(const unsigned int *qw, unsigned int n);
void *dw2_big_alloc(unsigned int size);
char *getenv(const char *name);
int snprintf(char *out, unsigned int size, const char *format, ...);
void dw2_log(const char *a, const char *b);

#define RENDER_MARK 0x44573249u
enum { RC_DRAW = 1, RC_OBJECT = 2, RC_PIXELS = 4, RC_REF = 5, RC_STATE = 6, RC_SOURCE = 7, RC_TICK = 8, RC_GRAY = 9 };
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
   drawing state as the game's textures (render_gpu.c's render_material), which decodes it from here, not from GS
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

u64 dw2_render_texture_word(int handle)             /* (render_gpu.c) */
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

/* (render_gpu.c) the pixels of the TEX0 word of a version, or 0 when t0 is no such word */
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
    if (gif) {                                      /* (a quadword of its own: the list entry names it) */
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
            if (p[1] == 0 && !dw2_render_direct(d, p[3])) {
                static u32 told;                    /* (the VIF is gone: the 2D reader took it when it was added) */
                if (told++ < 10)
                    dw2_log("2d: ", "a reference the 2D reader no longer takes, not drawn");
            }
            else if (p[1] == 1 && !dw2_render_gif(d, p[3])) {
                static u32 told;                    /* (none in the tests) */
                if (told++ < 10)
                    dw2_log("2d: ", "a GIF packet the 2D reader does not take, not drawn");
            }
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
   dither, a transfer's set-up): read into the drawing state by name (r_state, r_state_set), the one place a word
   of the drawing chip is read by its number besides r_material_word */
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
    {   /* the word's fields by name (the game's data holds the drawing chip's words: a file format, read here) */
        r_state s;
        u32 lo = (u32)value, hi = (u32)(value >> 32);
        __builtin_memset(&s, 0, sizeof s);
        s.reg = (u32)reg;
        switch (reg) {
        case 0x01: s.set = R_ST_COLOUR; s.rgba = lo; s.q = hi; break;
        case 0x02: s.set = R_ST_TEXCOORD; s.s = lo; s.t = hi; break;
        case 0x03: s.set = R_ST_TEXELS; s.u = lo & 0x3fff; s.v = lo >> 16 & 0x3fff; break;
        case 0x04: case 0x05: case 0x0c: case 0x0d:
            s.set = R_ST_VERTEX; s.x = lo & 0xffff; s.y = lo >> 16;
            s.z = reg == 0x04 || reg == 0x0c ? hi & 0xffffff : hi;
            s.f = reg == 0x04 || reg == 0x0c ? hi >> 24 : 0;
            s.kick = reg <= 0x05;
            break;
        case 0x0a: s.set = R_ST_FOG; s.f = hi >> 24; break;
        case 0x18: case 0x19:
            s.set = R_ST_ORIGIN; s.setup = (u32)reg & 1; s.origin_x = (int)(lo & 0xffff); s.origin_y = (int)(hi & 0xffff);
            break;
        case 0x1a: s.set = R_ST_PRMODECONT; s.prim_from_mode = !(lo & 1); break;
        case 0x1b:
            s.set = R_ST_PRMODE;
            s.gouraud = lo >> 3 & 1; s.textured = lo >> 4 & 1; s.fog = lo >> 5 & 1; s.blend_on = lo >> 6 & 1;
            s.antialias = lo >> 7 & 1; s.texels = lo >> 8 & 1; s.context = lo >> 9 & 1;
            break;
        case 0x1c: s.set = R_ST_CLUTLINE; s.clut_width = lo & 63; s.clut_u = lo >> 6 & 63; s.clut_v = lo >> 12 & 0x3ff; break;
        case 0x3b: s.set = R_ST_TEXALPHA; s.ta0 = lo & 0xff; s.aem = lo >> 15 & 1; s.ta1 = hi & 0xff; break;
        case 0x3d: s.set = R_ST_FOGCOL; s.fogcol = lo & 0xffffff; break;
        case 0x40: case 0x41:
            s.set = R_ST_SCISSOR; s.setup = (u32)reg & 1;
            s.scissor[0] = lo & 0x7ff; s.scissor[1] = lo >> 16 & 0x7ff; s.scissor[2] = hi & 0x7ff; s.scissor[3] = hi >> 16 & 0x7ff;
            break;
        case 0x45: s.set = R_ST_DITHER; s.dither = lo & 1; break;
        case 0x46: s.set = R_ST_COLCLAMP; s.colclamp = lo & 1; break;
        case 0x49: s.set = R_ST_PABE; s.pabe = lo & 1; break;
        case 0x4c: case 0x4d:
            s.set = R_ST_TARGET; s.setup = (u32)reg & 1;
            s.target_base = lo & 0x1ff; s.target_width = lo >> 16 & 63; s.target_format = lo >> 24 & 63; s.target_mask = hi;
            break;
        case 0x4e: case 0x4f:
            s.set = R_ST_DEPTH; s.setup = (u32)reg & 1;
            s.depth_base = lo & 0x1ff; s.depth_format = lo >> 24 & 15; s.depth_nowrite = hi & 1;
            break;
        case 0x50:
            s.set = R_ST_XFER_BUF;
            s.from_base = lo & 0x3fff; s.from_width = lo >> 16 & 63; s.from_format = lo >> 24 & 63;
            s.to_base = hi & 0x3fff; s.to_width = hi >> 16 & 63; s.to_format = hi >> 24 & 63;
            break;
        case 0x51:
            s.set = R_ST_XFER_POS;
            s.from_x = lo & 0x7ff; s.from_y = lo >> 16 & 0x7ff; s.to_x = hi & 0x7ff; s.to_y = hi >> 16 & 0x7ff;
            break;
        case 0x52: s.set = R_ST_XFER_SIZE; s.w = lo & 0xfff; s.tag = lo >> 12; s.h = hi & 0xfff; break;
        case 0x53: s.set = R_ST_XFER_START; s.dir = lo & 3; break;
        case 0x61: s.set = R_ST_FINISH; break;
        case 0x60: s.set = R_ST_SIGNAL; break;
        case 0x22: case 0x34: case 0x35: case 0x36: case 0x37: case 0x3f: case 0x44: case 0x62:
            s.set = R_ST_NOTHING;
            break;
        default:
            s.set = R_ST_UNKNOWN;
            break;
        }
        r_state_set(&s);
    }
}

/* the drawing state by name (dw2_render.h), in order with the draws */
#define SQ ((sizeof(r_state) + 15) / 16)
void r_state_set(const r_state *s)
{
    u32 q[(2 + SQ) * 4] __attribute__((aligned(16)));
    __builtin_memset(q, 0, sizeof q);
    q[1] = 1 + SQ; q[2] = RENDER_MARK; q[4] = RC_STATE;
    __builtin_memcpy(q + 8, s, sizeof *s);
    put(q, 2 + SQ);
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
   place (r_draw_env, r_image_load, below): its number */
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
   when it is played, as the DMA read it. sceDmaSend of a packet plays its list on the render thread
   (below). Until the lists replaced it the DMA controller walked the chain (dmac.c, deleted); DW2_LIST=check
   compared the two event by event (render.c at 599cfcea). */
enum { LE_MARK = 1, LE_DIRECT, LE_REF, LE_GIF, LE_PIECE, LE_REFD, LE_VIFS };   /* LE_REFD: DIRECT data a ref tag at `at` names; LE_VIFS: VIF codes and data after a cnt tag */
typedef struct lent { u32 at, kind, a, b; } lent;
typedef struct rlist { u32 base, *const *cur, end; int gif; lent *e; u32 n, sorted; } rlist;   /* cur: the packet's write pointer; 0: a list of fixed room (end) */
#define LISTS 16
#define LIST_E (1u << 17)
static rlist lists[LISTS];
static int nlists;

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
    if (!l)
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

int dw2_src_marked;              /* a reference's data came last: the next data says the source is 0 (as the DMA controller's deliveries did) */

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

/* playing: what the VIF and the DMA controller did with each */
void dw2_native_mark(unsigned int imm);
void dw2_draw_source(unsigned int address, unsigned int qwc);
/* GIF data a list hands on (DIRECT blocks, a GIF packet's tags): read into the renderer's draws and state words, as
   the 2D reader reads the game's 2D packets; what it does not know is not drawn (logged; none in the tests) */
static void play_gif(u32 a, u32 b)
{
    if (gif_scan((const u32 *)a, b, 0)) {
        gif_scan((const u32 *)a, b, 1);
        return;
    }
    {                                                /* (counted in dw2_draw_stats[7]: no static of its own, the data stays put) */
        extern unsigned int dw2_draw_stats[8];
        if (dw2_draw_stats[7]++ < 10) {
            char line[96];
            snprintf(line, sizeof line, "%08x, %u quadwords: %08x %08x %08x %08x", a, b, ((const u32 *)a)[0],
                     ((const u32 *)a)[1], ((const u32 *)a)[2], ((const u32 *)a)[3]);
            dw2_log("lists: GIF data the renderer does not read, not drawn: ", line);
        }
    }
}

static void play_event(u32 kind, u32 a, u32 b)
{
    switch (kind) {
    case EV_MARK: dw2_native_mark(a); break;
    case EV_DIRECT: play_gif(a, b); break;
    case EV_GIF: play_gif(a, b); break;
    case EV_PIECE: dw2_render_play(a); break;
    case EV_SOURCE: dw2_draw_source(a, b); break;
    }
}


/* ---------------------------------------------------------------- sending: the render thread (Step 6)

   What the game sends goes to the render thread in the order it is sent: a packet's list (sceDmaSend of a
   packet that has one, on the VIF1 or the GIF channel) or a recorded 2D piece (the draw environment, an image
   load: r_draw_env, r_image_load). The thread plays each where the DMA controller ran a transfer before (port/src/dmac.c, gone):
   the natives at their jobs, the 2D pieces, the packets' DIRECT and GIF data, into the GS thread's queue. The game
   sees a channel busy until what it sent on it has been played, as it saw a transfer: it waits for that before
   writing a packet again (r_send_wait), and main_callback's frame is let end before the game goes on
   (r_send_settle). */
typedef unsigned long dw2_pthread_t;
int pthread_create(dw2_pthread_t *t, const void *attr, void *(*fn)(void *), void *arg);
int pthread_sigmask(int how, const void *set, void *old);
struct dw2_timespec { long tv_sec, tv_nsec; };
int nanosleep(const struct dw2_timespec *req, struct dw2_timespec *rem);
long long dw2_now_us(void);
extern unsigned int dw2_times[8];
void dw2_fpu_mode(void);
void dw2_field_update(void);
void dw2_draw_tick(unsigned int tick);
void dw2_draw_queue_state(unsigned int *v);
unsigned int dw2_script_clock(void);
#define SPINS 3000u
#define NAP_MAX 500000
static void nap_grown(const struct dw2_timespec *nap, unsigned int naps)
{
    struct dw2_timespec t = *nap;
    t.tv_nsec = naps < 6 ? nap->tv_nsec << naps : NAP_MAX;
    if (t.tv_nsec > NAP_MAX)
        t.tv_nsec = NAP_MAX;
    nanosleep(&t, 0);
}

enum { S_LIST = 1, S_PIECE };
#define SENDS 256
static struct { u32 kind, chan, tick; rlist *l; u32 k; } sends[SENDS];
static volatile u32 s_head, s_tail;                  /* written by the game's thread / by the render thread */
static volatile u32 s_pending[2];                    /* per channel (0 VIF1, 1 GIF): sent and not yet played */
unsigned int r_send_last[2];                         /* the last VIF1 send: when it began playing (us, low word), how long */
volatile unsigned int r_send_at[4];                  /* where the render thread is: the send, how many, the MARK, in it */

static void *render_thread(void *arg)
{
    struct dw2_timespec nap = { 0, 20000 };
    unsigned int all[32], idle = 0;
    int i;
    (void)arg;
    /* signals (the vertical blank, the watchdog, crashes of the game thread) go to the game's thread: the
       interrupt handlers are game code and must not run here */
    for (i = 0; i < 32; i++)
        all[i] = 0xffffffffu;
    all[0] &= ~(1u << (27 - 1));                     /* SIGPROF stays: the profiler and the watchdog are port code */
    pthread_sigmask(0, all, 0);
    dw2_fpu_mode();
    for (;;) {
        u32 t = s_tail;
        if (t != s_head) {
            u32 k = t & (SENDS - 1), ch = sends[k].chan;
            long long t0 = dw2_now_us();
            __sync_synchronize();
            r_send_at[0] = sends[k].l ? sends[k].l->base : sends[k].k;
            r_send_at[1]++;
            if (sends[k].tick)
                dw2_draw_tick(sends[k].tick - 1);
            if (sends[k].kind == S_LIST) {
                dw2_src_marked = list_events(sends[k].l, play_event, dw2_src_marked);
            } else {
                dw2_render_play(sends[k].k);
            }
            dw2_times[ch] += (unsigned int)(dw2_now_us() - t0);
            if (ch == 0) {
                r_send_last[0] = (unsigned int)t0;
                r_send_last[1] = (unsigned int)(dw2_now_us() - t0);
            }
            __sync_synchronize();
            s_tail = t + 1;
            __sync_fetch_and_sub(&s_pending[ch], 1);
            dw2_field_update();
            idle = 0;
            continue;
        }
        if (++idle < SPINS) {
            __asm__ volatile("pause");
            continue;
        }
        dw2_field_update();                          /* GS CSR FIELD follows real time (platform.c) */
        nap_grown(&nap, idle - SPINS);
    }
    return 0;
}

static void send_add(u32 kind, u32 chan, rlist *l, u32 k, u32 tick)
{
    static volatile int started;
    struct dw2_timespec nap = { 0, 20000 };
    u32 h = s_head, waits = 0;
    if (!started && !__sync_lock_test_and_set(&started, 1)) {
        dw2_pthread_t th;
        if (pthread_create(&th, 0, render_thread, 0))
            dw2_log("lists: ", "cannot start the render thread");
    }
    while (h - s_tail >= SENDS)                      /* (full: the game waits, as for a busy channel) */
        nap_grown(&nap, waits < 6 ? waits++ : 6);
    sends[h & (SENDS - 1)].kind = kind;
    sends[h & (SENDS - 1)].chan = chan;
    sends[h & (SENDS - 1)].l = l;
    sends[h & (SENDS - 1)].k = k;
    sends[h & (SENDS - 1)].tick = tick;
    __sync_fetch_and_add(&s_pending[chan], 1);
    __sync_synchronize();
    s_head = h + 1;
}

/* 1 while something sent on the channel (0 VIF1, 1 GIF) is not played yet */
int r_send_busy(int chan) { return s_pending[chan & 1] != 0; }

/* wait until what was sent on the channel has been played (the game writes the packet again after this). It does
   not give up: it says every 6 seconds where the render and GS threads are. */
void r_send_wait(int chan)
{
    struct dw2_timespec nap = { 0, 20000 };
    unsigned int spins = 0;
    int n = 0;
    extern volatile int dw2_render_waiting;             /* (platform.c: lockstep holds the blank meanwhile) */
    int was = dw2_render_waiting;
    dw2_render_waiting = 1;
    while (s_pending[chan & 1]) {
        if (++spins < SPINS) {
            __asm__ volatile("pause");
            continue;
        }
        if (++n % 12000 == 0) {                      /* about 6 seconds of naps */
            char line[200];
            unsigned int g[2];
            dw2_draw_queue_state(g);
            snprintf(line, sizeof line, "channel %d for %d s; the render thread at send %u (%x, MARK %04x, %s); the GS "
                     "queue %u quadwords, the GS thread %u ms in a chunk", chan, n / 2000, r_send_at[1], r_send_at[0],
                     r_send_at[2] & 0xffff, r_send_at[3] ? "inside it" : "done", g[0], g[1]);
            dw2_log("a send is not played: ", line);
        }
        nap_grown(&nap, spins - SPINS);
    }
    dw2_render_waiting = was;
}

/* the game sends a packet (tag: its start) on the VIF1 channel (chan 0) or the GIF channel (1): its list */
void r_send(int chan, const void *tag)
{
    rlist *l;
    r_send_wait(chan);                               /* (a packet is not sent again while it is being played) */
    l = list_sent((u32)tag);
    if (!l || l->gif != (chan == 1)) {
        static u32 told;
        if (told++ < 10) {
            char line[64];
            snprintf(line, sizeof line, "%08x on channel %d", (u32)tag, chan);
            dw2_log("lists: a packet sent without its list, not drawn: ", line);
        }
        return;
    }
    send_add(S_LIST, (u32)chan & 1, l, 0, dw2_script_clock() + 1);
}

/* r_draw_env, r_image_load: the recorded 2D piece k, on the GIF channel */
void r_send_piece(unsigned int k)
{
    send_add(S_PIECE, 1, 0, k, 0);
}

/* After the vertical-blank handlers (platform.c): the frame main_callback has just sent is played before the
   game's thread goes back to building the next one: on the PS2 a frame's transfer always ended early in the next
   frame, before the game came back to the buffers it reads (the unit slots, the text printer's letters, the effect
   packets, the 2D buffers: one copy each, written again every frame). The wait ends after a second at most, and
   says so, so that a send that waits on something else cannot hold the game. */
void r_send_settle(void)
{
    long long until = dw2_now_us() + 1000000;
    struct dw2_timespec nap = { 0, 20000 };
    unsigned int spins = 0;
    while (s_pending[0] || s_pending[1]) {
        if (++spins < SPINS) {
            __asm__ volatile("pause");
            continue;
        }
        if (dw2_now_us() > until) {
            static unsigned int told;
            if (told++ < 20)
                dw2_log("lists: ", "a frame's sends were not played within a second of its vertical blank");
            return;
        }
        nap_grown(&nap, spins - SPINS);
    }
}

/* The game's DMA library call (main_callback, the opening, the ending): a channel is its registers' address,
   0x10009000 VIF1 and 0x1000a000 GIF, as sceDmaGetChan (platform.c) gives it */
void sceDmaSend(void *chan, void *tag)
{
    r_send((u32)chan == 0x1000a000u, tag);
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

/* ---------------------------------------------------------------- the game's drawing set-ups and images

   A drawing set-up record the game sends on its own (its double buffer's, r_dbuff_swap, or the opening's: a tag and
   the set-up's words), and an image load or store with its set-up record (the layout the SDK's library gave them:
   the game fills and keeps them, LoadImageEnv and the rest). What the record sends is read into the renderer's
   draws and state words now (the 2D reader, above) and the piece it became goes to the render thread in its place
   among the game's sends (r_send_piece): the drawing set-up reaches the drawing before the scene sent after it.
   Each first waits until what was sent on the GIF channel before has been played, as the library waited for the
   channel. (Before Step 6's end these were the SDK's sceGsPutDrawEnv, sceGsExecLoadImage, sceGsExecStoreImage,
   port/src/gslib.c.) */
static void not_drawn(const char *who)
{
    static unsigned int told;
    if (told++ < 10)
        dw2_log(who, ": GIF data the 2D reader does not take, not drawn");
}

/* record: a GIF tag followed by the set-up's words; NLOOP + 1 quadwords. Read when the piece is played (the game
   writes the set-up again after sending it, as the DMA read it late). */
int r_draw_env(const void *record)
{
    const u32 *giftag = (const u32 *)record;
    r_send_wait(1);
    r_record_begin();
    if (!dw2_render_gif(giftag, (giftag[0] & 0x7fff) + 1)) {
        r_record_cancel();
        not_drawn("a drawing set-up");
        return 0;
    }
    r_send_piece(dw2_render_piece());
    return 0;
}

/* (the library's u_long casts of shorts: sign-extended) */
static u64 sx64(int v) { return (u64)(long long)v; }

/* an image load's set-up record (6 quadwords: a tag and the transfer's four words, then the image's tag, whose
   NLOOP is the image's quadword count); 0 for an image too large for one */
int r_image_load_init(void *record, short base, short width, short format, short x, short y, short w, short h)
{
    u64 *lp = (u64 *)record;
    int size = 0;
    switch (format) {
    case 0x00: case 0x30: size = w * h >> 2; break;
    case 0x01: case 0x31: size = w * h * 3 >> 4; break;
    case 0x02: case 0x0a: case 0x32: case 0x3a: size = w * h >> 3; break;
    case 0x13: case 0x1b: size = w * h >> 4; break;
    case 0x14: case 0x24: case 0x2c: size = w * h >> 5; break;
    }
    if (size > 32767) {
        dw2_log("images: ", "a load too large for one transfer, not set up");
        return 0;
    }
    /* (the tags whole: the library set their fields only, and a record on the caller's stack, PutKanji's and
       KanjiLoadUV's in the Japanese release, kept whatever the stack held in the others, which the reader then took
       for a prim, a flag or a count) */
    lp[0] = 4 | 1ull << 60;
    lp[1] = 0xe;
    lp[2] = sx64(base) << 32 | sx64(width) << 48 | sx64(format) << 56;
    lp[3] = 0x50;
    lp[4] = sx64(x) << 32 | sx64(y) << 48;
    lp[5] = 0x51;
    lp[6] = sx64(w) | sx64(h) << 32;
    lp[7] = 0x52;
    lp[8] = 0;
    lp[9] = 0x53;
    lp[10] = (u64)(size & 0x7fff) | 1ull << 15 | 2ull << 58;
    lp[11] = 0;
    return 6;
}

/* the image: the set-up is read now (the caller's may be on its stack: the Japanese release's PutKanji), the
   texels when the piece is played */
int r_image_load(const void *record, const void *texels)
{
    const u32 *lp = (const u32 *)record;
    r_send_wait(1);
    r_record_begin();
    if (!dw2_render_gif_now(lp, 5)) {
        r_record_cancel();
        not_drawn("an image load");
        return 0;
    }
    r_state_pixels((const unsigned int *)texels, lp[20] & 0x7fff);
    r_send_piece(dw2_render_piece());
    return 0;
}

/* an image store's set-up record (7 quadwords: the words of the transfer back) */
int r_image_store_init(void *record, short base, short width, short format, short x, short y, short w, short h)
{
    u32 *v = (u32 *)record;
    u64 *sp = (u64 *)record;
    v[0] = 0; v[1] = 0x06008000; v[2] = 0x13000000; v[3] = 0x50000006;
    sp[2] = 5 | 1ull << 15 | 1ull << 60;
    sp[3] = 0xe;
    sp[4] = sx64(base) | sx64(width) << 16 | sx64(format) << 24;
    sp[5] = 0x50;
    sp[6] = sx64(x) | sx64(y) << 16;
    sp[7] = 0x51;
    sp[8] = sx64(w) | sx64(h) << 32;
    sp[9] = 0x52;
    sp[10] = 0;
    sp[11] = 0x61;
    sp[12] = 1;
    sp[13] = 0x53;
    return 7;
}

/* the rectangle the record names, from the buffer once everything sent before has been drawn (render_gpu.c) */
void dw2_draw_store_image(unsigned int sbp, unsigned int sbw, unsigned int spsm, unsigned int x0, unsigned int y0,
                          unsigned int w, unsigned int h, unsigned char *dst);
int r_image_store(const void *record, void *dst)
{
    const u32 *sp = (const u32 *)record;
    u64 bitblt = sp[8] | (u64)sp[9] << 32, trxpos = sp[12] | (u64)sp[13] << 32, trxreg = sp[16] | (u64)sp[17] << 32;
    r_send_wait(1);
    r_send_wait(0);
    dw2_draw_store_image((u32)(bitblt & 0x3fff), (u32)(bitblt >> 16 & 0x3f), (u32)(bitblt >> 24 & 0x3f),
                         (u32)(trxpos & 0x7ff), (u32)(trxpos >> 16 & 0x7ff),
                         (u32)(trxreg & 0xfff), (u32)(trxreg >> 32 & 0xfff), (unsigned char *)dst);
    return 0;
}
