/* draw2d.c: the game's 2D builders' draws as renderer calls (port/include/dw2_draw2d.h; native plan Step 6, lane
   native-libs; docs/pc_port/native/layouts/index.md, "How a builder records under the PC guard").

   A builder says what its packet held, in its order, and this turns it into the renderer's draws exactly as the
   2D reader made them from the packet when the frame was played (render.c's gif_scan, Step 4, proved
   pixel-identical): the same materials, vertices, state and draw boundaries, so the frame's commands are the same.
   Only the game's thread records (between d2_open and d2_close). */
#include "dw2_render.h"
#include "dw2_draw2d.h"

typedef unsigned int u32;
typedef unsigned long long u64;
void *dw2_big_alloc(unsigned int size);
char *getenv(const char *name);
int snprintf(char *out, unsigned int size, const char *format, ...);
void dw2_log(const char *a, const char *b);

#define D2_CHUNK 16384                              /* vertices in one draw (as the reader's) */

typedef struct d2_state {
    r_material m;
    r_vertex cur;
    int n;
    u32 object, qwc;
    int check;                                      /* DW2_D2CHECK: 1 on, 2 reading the packet (nothing drawn) */
    u32 hash[2], count[2];                          /* (the check: the recorded calls, the packet's) */
    r_vertex v[D2_CHUNK];
} d2_state;
static d2_state *d2;

/* ---------------------------------------------------------------- what reaches the renderer */

static u32 d2_fnv(u32 h, const void *p, u32 n)
{
    const unsigned char *b = (const unsigned char *)p;
    u32 i;
    for (i = 0; i < n; i++)
        h = (h ^ b[i]) * 16777619u;
    return h;
}

static void out_draw(const r_material *m, const r_vertex *v, int n)
{
    if (d2->check) {
        int k = d2->check == 2;
        d2->hash[k] = d2_fnv(d2_fnv(d2_fnv(d2->hash[k], "D", 1), m, sizeof *m), v, (u32)n * sizeof *v);
        d2->count[k]++;
        if (k)
            return;
    }
    r_draw(m, v, n);
}

static void out_state(int reg, u64 value)
{
    if (d2->check) {
        int k = d2->check == 2;
        d2->hash[k] = d2_fnv(d2_fnv(d2_fnv(d2->hash[k], "S", 1), &reg, 4), &value, 8);
        d2->count[k]++;
        if (k)
            return;
    }
    r_state_word(reg, value);
}

/* ---------------------------------------------------------------- the recording */

/* the address a builder's buffer is named by (as the 2D reader named a reference's data) */
static u32 d2_name(const void *p)
{
    u32 a = (u32)p;
    if (a & 0x80000000u)                            /* the scratchpad */
        return 0x70000000u + (a & 0x3fffu);
    if ((a & 0xf0000000u) == 0x70000000u)
        return a;
    return a & 0x01ffffffu;
}

static void d2_flush(void)
{
    if (d2->m.set || d2->n) {
        out_draw(&d2->m, d2->v, d2->n);
        __builtin_memset(&d2->m, 0, sizeof d2->m);
        d2->n = 0;
    }
}

void d2_block(void)
{
    d2_flush();
    __builtin_memset(&d2->cur, 0, sizeof d2->cur);
    __builtin_memset(&d2->m, 0, sizeof d2->m);
    d2->cur.q = 1.0f;
}

void d2_open(const void *object, unsigned int qwc)
{
    if (!d2) {
        d2 = dw2_big_alloc(sizeof *d2);
        d2->check = getenv("DW2_D2CHECK") != 0;
    }
    d2->object = d2_name(object);
    d2->qwc = qwc;
    r_record_begin();
    r_object(d2->object, qwc);
    d2->n = 0;
    d2->hash[0] = d2->hash[1] = 2166136261u;
    d2->count[0] = d2->count[1] = 0;
    d2_block();
}

static void check_packet(void);
static void seen_add(void);

void d2_close(void *pk)
{
    d2_flush();
    if (d2->check) {
        check_packet();
        seen_add();
    }
    r_record_mark(pk);
}

void d2_tag(int pre, d2_u64 prim)
{
    d2_flush();
    if (pre)
        r_material_word(&d2->m, 0, prim & 0x7ff);
    d2->cur.q = 1.0f;                               /* (a tag sets Q to 1) */
}

void d2_tag_end(void)
{
    d2_flush();
}

void d2_ad(int reg, d2_u64 value)
{
    d2_flush();
    if (!r_material_word(&d2->m, reg, value))
        out_state(reg, value);
}

void d2_ads(const d2_u64 *pairs, int n)
{
    int i;
    for (i = 0; i < n; i++)
        d2_ad((int)(pairs[i * 2 + 1] & 0xff), pairs[i * 2]);
}

void d2_prim(d2_u64 prim)
{
    d2_flush();
    r_material_word(&d2->m, 0, prim & 0x7ff);
}

void d2_rgbaq(unsigned int rgba, float q, int with_q)
{
    d2->cur.rgba = rgba;
    if (with_q)
        d2->cur.q = q;
}

void d2_rgba_packed(const unsigned int c[4])
{
    d2->cur.rgba = (c[0] & 0xff) | (c[1] & 0xff) << 8 | (c[2] & 0xff) << 16 | (c[3] & 0xff) << 24;
}

void d2_st(float s, float t, float q, int with_q)
{
    d2->cur.u = s;
    d2->cur.v = t;
    if (with_q)
        d2->cur.q = q;
}

void d2_uv(d2_u64 uv)
{
    d2->cur.u = (float)(uv & 0x3fff) / 16.0f;
    d2->cur.v = (float)(uv >> 16 & 0x3fff) / 16.0f;
}

void d2_xyz(int reg, d2_u64 v)
{
    r_vertex *c = &d2->cur;
    c->x = (float)(v & 0xffff) / 16.0f;
    c->y = (float)(v >> 16 & 0xffff) / 16.0f;
    if (reg == 0x4 || reg == 0xc) {
        c->z = (u32)(v >> 32) & 0xffffff;
        c->fog = (unsigned char)(v >> 56);
    } else {
        c->z = (u32)(v >> 32);
        c->fog = 0;
    }
    c->skip = reg >= 0xc;
    if (d2->n == D2_CHUNK) {
        out_draw(&d2->m, d2->v, d2->n);
        __builtin_memset(&d2->m, 0, sizeof d2->m);
        d2->n = 0;
    }
    d2->v[d2->n++] = *c;
}

void d2_xyz_packed(int reg, const unsigned int c[4])
{
    u64 v;
    if (reg == 0x4) {
        v = (c[0] & 0xffff) | (u64)(c[1] & 0xffff) << 16 | (u64)(c[2] >> 4 & 0xffffff) << 32 |
            (u64)(c[3] >> 4 & 0xff) << 56;
        d2_xyz(c[3] >> 15 & 1 ? 0xc : 0x4, v);
    } else {
        v = (c[0] & 0xffff) | (u64)(c[1] & 0xffff) << 16 | (u64)c[2] << 32;
        d2_xyz(c[3] >> 15 & 1 ? 0xd : 0x5, v);
    }
}

void d2_word(int reg, d2_u64 v)
{
    switch (reg) {
    case 0x0: d2_prim(v); return;
    case 0x1: d2->cur.rgba = (u32)v; __builtin_memcpy(&d2->cur.q, (const char *)&v + 4, 4); return;
    case 0x2: __builtin_memcpy(&d2->cur.u, &v, 4); __builtin_memcpy(&d2->cur.v, (const char *)&v + 4, 4); return;
    case 0x3: d2_uv(v); return;
    case 0x4: case 0x5: case 0xc: case 0xd: d2_xyz(reg, v); return;
    case 0xf: return;
    }
    d2_flush();
    if (!r_material_word(&d2->m, reg, v))
        out_state(reg, v);
}

/* ---------------------------------------------------------------- DW2_D2CHECK (a measurement while the builders are
   rewritten; it goes when they are done): at d2_close the PS2 packet the builder also wrote (its buffer, d2_open's
   object) is read as the 2D reader read it when the frame was played (render.c's direct_scan and gif_scan) into
   the same calls, and the two are compared; a difference is logged once per buffer. */
static int chk_gif(const u32 *q, u32 n)
{
    u32 i = 0;
    while (i < n) {
        u64 lo = q[i * 4] | (u64)q[i * 4 + 1] << 32, hi = q[i * 4 + 2] | (u64)q[i * 4 + 3] << 32;
        u32 nloop = (u32)(lo & 0x7fff), flg = (u32)(lo >> 58 & 3), nreg = (u32)(lo >> 60 & 15), j, r;
        if (!nreg) nreg = 16;
        i++;
        if (flg >= 2)
            return 0;                               /* (no image data in the 2D builders) */
        d2_tag(lo >> 46 & 1, lo >> 47 & 0x7ff);
        if (flg == 0 ? i + nloop * nreg > n : i + (nloop * nreg + 1) / 2 > n)
            return 0;
        for (j = 0; j < nloop; j++)
            for (r = 0; r < nreg; r++) {
                u32 reg = (u32)(hi >> (r * 4) & 15);
                if (flg == 0) {
                    const u32 *d = q + i * 4;
                    i++;
                    switch (reg) {
                    case 0x1: d2_rgba_packed(d); break;
                    case 0x2: { float s, t, qq; __builtin_memcpy(&s, d, 4); __builtin_memcpy(&t, d + 1, 4);
                                __builtin_memcpy(&qq, d + 2, 4); d2_st(s, t, qq, 1); } break;
                    case 0x3: d2_uv((d[0] & 0x3fff) | (u64)(d[1] & 0x3fff) << 16); break;
                    case 0x4: case 0x5: d2_xyz_packed((int)reg, d); break;
                    case 0xa: d2_word(0xa, (u64)(d[3] >> 4 & 0xff) << 56); break;
                    case 0xe: d2_ad((int)(d[2] & 0xff), d[0] | (u64)d[1] << 32); break;
                    default: d2_word((int)reg, d[0] | (u64)d[1] << 32); break;
                    }
                } else {
                    u32 k = j * nreg + r;
                    u64 v;
                    __builtin_memcpy(&v, q + (i + k / 2) * 4 + (k & 1) * 2, 8);
                    if (reg == 0xe)
                        continue;
                    if (reg == 0x2) {               /* (a list's ST carries no Q) */
                        float s, t;
                        __builtin_memcpy(&s, &v, 4); __builtin_memcpy(&t, (const char *)&v + 4, 4);
                        d2_st(s, t, 0, 0);
                    } else
                        d2_word((int)reg, v);
                }
            }
        if (flg == 1)
            i += (nloop * nreg + 1) / 2;
        d2_tag_end();
    }
    return 1;
}

static void check_packet(void)
{
    const u32 *w = (const u32 *)d2->object;
    u32 k = 0, nw = d2->qwc * 4, ok = 1;
    d2->check = 2;
    while (ok && k < nw) {
        u32 code = w[k], cmd = code >> 24 & 0x7f, n;
        switch (cmd) {
        case 0x00: case 0x10: case 0x11: case 0x13:
            k++;
            break;
        case 0x50: case 0x51:
            n = code & 0xffff;
            if (!n) n = 0x10000;
            if ((k & 3) != 3 || (k + 1) / 4 + n > d2->qwc) {
                ok = 0;
                break;
            }
            d2_block();
            ok = chk_gif(w + k + 1, n);
            d2_flush();
            k += 1 + n * 4;
            break;
        default:
            ok = 0;
            break;
        }
    }
    d2->check = 1;
    {   /* (how many were compared: the log says so at the first and every 100,000th) */
        static u32 checked;
        if (checked++ % 100000 == 0) {
            char line[64];
            snprintf(line, sizeof line, "%u recordings compared with their packets", checked);
            dw2_log("d2 check: ", line);
        }
    }
    if (!ok || d2->hash[0] != d2->hash[1] || d2->count[0] != d2->count[1]) {
        static u32 told[64], ntold;
        u32 i;
        for (i = 0; i < ntold && told[i] != d2->object; i++)
            ;
        if (i == ntold && ntold < 64) {
            char line[120];
            told[ntold++] = d2->object;
            snprintf(line, sizeof line, "%08x (%u quadwords): %s, %u calls recorded, %u read", d2->object, d2->qwc,
                     ok ? "differs" : "the packet is not one the reader takes", d2->count[0], d2->count[1]);
            dw2_log("d2 check: ", line);
        }
    }
}

/* DW2_D2CHECK, second part: a buffer the game writes again after recording it, before the frame is sent (the DMA
   read it when the frame was played: then, after the game's frame; a recording keeps it as it was recorded).
   main_callback calls d2_check_sent as it sends a frame (PC guard): every buffer recorded since the last send is
   read again and compared with what it held when it was recorded. `again`: the frame sent is the one sent before
   (the game had not finished the next). */
#define D2_SEEN 4096
static struct { u32 object, qwc, hash; } *seen;
static u32 nseen;

static void seen_add(void)
{
    if (!seen)
        seen = dw2_big_alloc(D2_SEEN * sizeof *seen);
    if (nseen < D2_SEEN) {
        seen[nseen].object = d2->object;
        seen[nseen].qwc = d2->qwc;
        seen[nseen].hash = d2_fnv(2166136261u, (const void *)d2->object, d2->qwc * 16);
        nseen++;
    }
}

void d2_check_sent(int again)
{
    u32 i;
    static u32 agains;
    if (!d2 || !d2->check)
        return;
    if (again && agains++ < 10)
        dw2_log("d2 check: ", "a frame sent again (the next was not finished)");
    for (i = 0; i < nseen; i++)
        if (d2_fnv(2166136261u, (const void *)seen[i].object, seen[i].qwc * 16) != seen[i].hash) {
            static u32 told[64], ntold;
            u32 j;
            for (j = 0; j < ntold && told[j] != seen[i].object; j++)
                ;
            if (j == ntold && ntold < 64) {
                char line[96];
                told[ntold++] = seen[i].object;
                snprintf(line, sizeof line, "%08x (%u quadwords) written again between its recording and the send",
                         seen[i].object, seen[i].qwc);
                dw2_log("d2 check: ", line);
            }
        }
    nseen = 0;
}
