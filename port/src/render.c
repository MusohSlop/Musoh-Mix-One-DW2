/* render.c: the renderer's calls (port/include/dw2_render.h; native plan, Step 0.1).

   During the packet period a draw goes into the GS thread's queue as a command (a RENDER_MARK quadword: 0, the
   quadwords that follow, the mark, 0), in order with the packets drawn before and after it, and the GS thread
   plays it (port/src/gs.c, render_cmd). Calls come from the thread that feeds that queue at the time (the one
   reading the game's drawing stream). */
#include "dw2_render.h"

typedef unsigned int u32;
typedef unsigned long long u64;

void dw2_render_enqueue(const void *qw, unsigned int count);    /* gs.c */
void *dw2_big_alloc(unsigned int size);

#define RENDER_MARK 0x44573249u
enum { RC_DRAW = 1, RC_OBJECT = 2 };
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

u64 dw2_render_texture_word(int handle)             /* (gs.c) */
{
    u32 h = (u32)(handle - GAME_BASE);
    return gtab && h < GT_N ? gtab[h * 2] : 0;
}

int r_texture_create(int w, int h, const unsigned int *rgba) { (void)w; (void)h; (void)rgba; return -1; }
void r_texture_update(int handle, int x, int y, int w, int h, const unsigned int *rgba)
{
    (void)handle; (void)x; (void)y; (void)w; (void)h; (void)rgba;
}
void r_texture_free(int handle) { (void)handle; }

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
        m->setup = reg & 1;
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
static r_vertex *nv;

static int native_scan(const u32 *q, u32 n, int play)
{
    u32 i = 0;
    int nvert = 0;
    r_material m;
    r_vertex cur;
    __builtin_memset(&cur, 0, sizeof cur);
    cur.q = 1.0f;
    while (i < n) {
        u64 lo = q[i * 4] | (u64)q[i * 4 + 1] << 32, hi = q[i * 4 + 2] | (u64)q[i * 4 + 3] << 32;
        u32 nloop = (u32)(lo & 0x7fff), flg = (u32)(lo >> 58 & 3), nreg = (u32)(lo >> 60 & 15), j, r;
        int eop = (int)(lo >> 15 & 1);
        if (!nreg) nreg = 16;
        i++;
        if (flg != 0)
            return 0;                               /* (only the packed layout) */
        __builtin_memset(&m, 0, sizeof m);
        if (lo >> 46 & 1)
            r_material_word(&m, 0, lo >> 47 & 0x7ff);
        if (i + nloop * nreg > n)
            return 0;
        nvert = 0;
        cur.q = 1.0f;
        for (j = 0; j < nloop; j++)
            for (r = 0; r < nreg; r++, i++) {
                const u32 *d = q + i * 4;
                u32 reg = (u32)(hi >> (r * 4) & 15);
                switch (reg) {
                case 0x1:                           /* colour */
                    cur.rgba = (d[0] & 0xff) | (d[1] & 0xff) << 8 | (d[2] & 0xff) << 16 | (d[3] & 0xff) << 24;
                    break;
                case 0x2:                           /* texture coordinate S T Q */
                    __builtin_memcpy(&cur.u, d, 4);
                    __builtin_memcpy(&cur.v, d + 1, 4);
                    __builtin_memcpy(&cur.q, d + 2, 4);
                    break;
                case 0x3:                           /* texels */
                    cur.u = (float)(d[0] & 0x3fff) / 16.0f;
                    cur.v = (float)(d[1] & 0x3fff) / 16.0f;
                    break;
                case 0x4: case 0x5:                 /* position, with fog (4) or without */
                    cur.x = (float)(d[0] & 0xffff) / 16.0f;
                    cur.y = (float)(d[1] & 0xffff) / 16.0f;
                    if (reg == 4) {
                        cur.z = d[2] >> 4 & 0xffffff;
                        cur.fog = (unsigned char)(d[3] >> 4);
                    } else {
                        cur.z = d[2];
                        cur.fog = 0;
                    }
                    cur.skip = (unsigned char)(d[3] >> 15 & 1);
                    if (play) {
                        if (nvert == CHUNK) {
                            r_draw(&m, nv, nvert);
                            __builtin_memset(&m, 0, sizeof m);
                            nvert = 0;
                        }
                        nv[nvert++] = cur;
                    }
                    break;
                case 0x0: case 0xe: {               /* the primitive, or a drawing-state word: a draw of its own */
                    r_material one;
                    __builtin_memset(&one, 0, sizeof one);
                    if (play && (m.set || nvert)) {
                        r_draw(&m, nv, nvert);
                        __builtin_memset(&m, 0, sizeof m);
                        nvert = 0;
                    }
                    if (!r_material_word(play ? &m : &one, reg ? (int)(d[2] & 0xff) : 0,
                                         reg ? d[0] | (u64)d[1] << 32 : (d[0] & 0x7ff)))
                        return 0;
                    break;
                }
                case 0xf:
                    break;
                default:
                    return 0;
                }
            }
        if (play)
            r_draw(&m, nv, nvert);
        (void)eop;                              /* (the next tag is the next packet: the GS reads them all) */
    }
    return 1;
}

int dw2_native_draw(const u32 *qw, u32 n, u32 name, u32 size)
{
    if (!nv)
        nv = dw2_big_alloc(CHUNK * sizeof(r_vertex));
    if (!native_scan(qw, n, 0))
        return 0;
    r_object(name, size / 16);
    native_scan(qw, n, 1);
    return 1;
}

/* ---------------------------------------------------------------- draws */

void r_origin(float x, float y) { (void)x; (void)y; }

int r_ready(void) { return 1; }

void r_object(unsigned int id, unsigned int size)
{
    u32 q[8] __attribute__((aligned(16))) = { 0, 1, RENDER_MARK, 0, RC_OBJECT, id, size, 0 };
    dw2_render_enqueue(q, 2);
}

static u32 *cmd;

void r_draw(const r_material *m, const r_vertex *v, int n)
{
    static const r_material none;
    int at = 0;
    if (!cmd)
        cmd = dw2_big_alloc((1 + 1 + MQ + CHUNK * 2) * 16);
    while (at < n || (at == 0 && n == 0)) {
        int c = n - at < CHUNK ? n - at : CHUNK;
        u32 nq = 1 + (u32)MQ + (u32)c * 2;
        cmd[0] = 0; cmd[1] = nq; cmd[2] = RENDER_MARK; cmd[3] = 0;
        cmd[4] = RC_DRAW; cmd[5] = (u32)c; cmd[6] = 0; cmd[7] = 0;
        /* a long draw goes in pieces; the later ones leave the state, so a strip goes on where it was */
        __builtin_memcpy(cmd + 8, at ? &none : m, sizeof(r_material));
        __builtin_memcpy(cmd + 8 + MQ * 4, v + at, (unsigned int)c * sizeof(r_vertex));
        dw2_render_enqueue(cmd, 1 + nq);
        at += c;
        if (!n)
            break;
    }
}
