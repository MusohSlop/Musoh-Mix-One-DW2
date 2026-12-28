/* draw2d.c: the game's 2D builders' draws as renderer calls (port/include/dw2_draw2d.h; native plan Step 6, lanes
   native-libs and native-lists; docs/pc_port/native/layouts/index.md, "How a builder records under the PC guard").

   A builder says what its packet held, in its order, and this turns it into the renderer's draws exactly as the
   2D reader made them from the packet when the frame was played (render.c's gif_scan of Step 4, proved
   pixel-identical): the same materials, vertices, state and draw boundaries, so the frame's commands are the same.
   The game's thread records (between d2_open and d2_close, d2_list_begin and d2_list_end); the render thread may
   draw with the same calls at once (not recording), each thread with its own state. */
#include "dw2_render.h"
#include "dw2_draw2d.h"

typedef unsigned int u32;
typedef unsigned long long u64;
void *dw2_big_alloc(unsigned int size);
void r_state_pixels(const unsigned int *qw, unsigned int n);   /* (render.c: a transfer's pixels, read when played) */
int r_recording(void);                                         /* (render.c: this thread records) */

#define D2_CHUNK 16384                              /* vertices in one draw (as the reader's) */

typedef struct d2_state {
    r_material m;
    r_vertex cur;
    int n;
    r_vertex v[D2_CHUNK];
} d2_state;
static d2_state *d2s[2];                            /* the recording thread's, the drawing one's */

static d2_state *d2_now(void)
{
    int k = !r_recording();
    if (!d2s[k])
        d2s[k] = dw2_big_alloc(sizeof(d2_state));
    return d2s[k];
}

/* ---------------------------------------------------------------- the recording */

/* the name of a builder's buffer: its address. (The 2D reader masked it to the PS2's RAM window and read bit 31 as
   the scratchpad; there is no window, mirror or scratchpad any more, and a buffer on the host's stack or in an
   arena above 0x80000000 has an address like any other.) */
static __UINTPTR_TYPE__ d2_name(const void *p)
{
    return (__UINTPTR_TYPE__)p;
}

static void d2_flush(d2_state *d)
{
    if (d->m.set || d->n) {
        r_draw(&d->m, d->v, d->n);
        __builtin_memset(&d->m, 0, sizeof d->m);
        d->n = 0;
    }
}

static void d2_fresh(d2_state *d)
{
    d2_flush(d);
    __builtin_memset(&d->cur, 0, sizeof d->cur);
    __builtin_memset(&d->m, 0, sizeof d->m);
    d->cur.q = 1.0f;
}

void d2_block(void)
{
    d2_fresh(d2_now());
}

/* Blocks the game's PC code marks for a wide picture, as the battle HUD's groups are known by their addresses
   (render_gpu.c g_hud_side): side -1 or 1 moves the block out with that edge of the picture; 2 leaves it where it is
   but does not cut it at the game's 640 (text that runs across the whole picture). A mark holds for what is recorded
   in the same tick, and what it says goes to the drawing thread with the block's name. (The drawing thread used to
   look the marks up itself, by its own clock: when it was some ticks behind, the running help line lost its ends
   beside the 640, and text parked beside the screen showed there in a block the line had left.) */
#define MARK_MAX 1600
static struct { __UINTPTR_TYPE__ at; unsigned int size; int side; } marks[MARK_MAX];
static unsigned int nmark, marks_tick;
unsigned int dw2_vblanks(void);              /* (goes on only while the game waits) */

void dw2_gpu_wide_mark(const void *at, unsigned int size, int side)
{
    if (marks_tick != dw2_vblanks()) {
        marks_tick = dw2_vblanks();
        nmark = 0;
    }
    if (nmark && marks[nmark - 1].at == d2_name(at))
        nmark--;
    if (nmark == MARK_MAX)
        return;
    marks[nmark].at = d2_name(at);
    marks[nmark].size = size;
    marks[nmark++].side = side;
}

/* 0, or 16 + a marked block's side */
static unsigned int d2_marked(const void *object)
{
    unsigned int i;
    if (nmark && marks_tick == dw2_vblanks())
        for (i = 0; i < nmark; i++)
            if (d2_name(object) - marks[i].at < marks[i].size)
                return (unsigned int)(16 + marks[i].side);
    return 0;
}

void d2_open(const void *object, unsigned int qwc)
{
    d2_state *d;
    r_record_begin();
    d = d2_now();
    r_object(d2_name(object), qwc | d2_marked(object) << 24);
    d->n = 0;
    d2_fresh(d);
}

/* a recording of drawing data the frame's packet held itself (a DIRECT block a builder wrote into it): no r_object, the
   draws stay of what the frame drew before, as the list played such a block */
void d2_open_inline(void)
{
    d2_state *d;
    r_record_begin();
    d = d2_now();
    d->n = 0;
    d2_fresh(d);
}

void d2_close(void *pk)
{
    d2_flush(d2_now());
    r_record_mark(pk);
}

/* ---------------------------------------------------------------- the attract opening's display lists

   The opening's builders (the C++ scenes, the textures, the effects) wrote a display list of DMA records: blocks of
   drawing data in the list itself (cnt and DIRECT) and blocks referenced where the game keeps them (ref and DIRECT:
   a texture's transfer set-up and image, its register block, a sprite). Under the PC guard they say the same blocks
   as calls, in the list's order, and the recording plays where the list was written up to (r_record_at): what a
   referenced block is drawn as is named by its address (as the reader named it); a block in the list after a
   referenced one is named by nothing. */
static int src_ref;                                 /* (the last block was a referenced one) */

void d2_list_begin(void)
{
    d2_open_inline();
}

void d2_ref(const void *data, unsigned int qwc)
{
    d2_state *d = d2_now();
    d2_flush(d);
    r_object(d2_name(data), qwc);
    src_ref = 1;
    d2_fresh(d);
}

void d2_direct(void)
{
    d2_state *d = d2_now();
    d2_flush(d);
    if (src_ref)
        r_object(0, 0);
    src_ref = 0;
    d2_fresh(d);
}

void d2_image(const void *texels, unsigned int qwc)
{
    d2_flush(d2_now());
    r_state_pixels((const unsigned int *)texels, qwc);
}

/* a block whose data the game may still change before the list is played (one the list referenced, which the DMA
   read when it was played): fn(arg) says it then, on the render thread, with the calls above (a fresh block state;
   its draw ends with it) */
void r_record_late(void (*fn)(const void *), const void *arg);   /* (render.c) */
void d2_late(void (*fn)(const void *), const void *arg)
{
    d2_flush(d2_now());
    r_record_late(fn, arg);
}

void d2_late_play(void (*fn)(const void *), const void *arg)
{
    d2_state *d = d2_now();
    d->n = 0;
    d2_fresh(d);
    fn(arg);
    d2_flush(d);
}

void d2_list_end(const void *at)
{
    d2_flush(d2_now());
    r_record_at(at);
}

void d2_source_none(void *pk)
{
    r_record_begin();
    r_object(0, 0);
    r_record_mark(pk);
}

/* the same for a packet of the GIF channel (a sceGifPacket: the frame's gPacket) */
void r_record_mark_gif(void *gif_packet);   /* (render.c) */
void d2_close_gif(void *pk)
{
    d2_flush(d2_now());
    r_record_mark_gif(pk);
}

/* ---------------------------------------------------------------- what a block holds */

void d2_tag(int pre, d2_u64 prim)
{
    d2_state *d = d2_now();
    d2_flush(d);
    if (pre)
        r_material_word(&d->m, 0, prim & 0x7ff);
    d->cur.q = 1.0f;                                /* (a tag sets Q to 1) */
}

void d2_tag_end(void)
{
    d2_flush(d2_now());
}

static void d2_state_word(d2_state *d, int reg, d2_u64 value)
{
    d2_flush(d);
    if (!r_material_word(&d->m, reg, value))
        r_state_word(reg, value);
}

void d2_ad(int reg, d2_u64 value)
{
    d2_state_word(d2_now(), reg, value);
}

void d2_ads(const d2_u64 *pairs, int n)
{
    d2_state *d = d2_now();
    int i;
    for (i = 0; i < n; i++)
        d2_state_word(d, (int)(pairs[i * 2 + 1] & 0xff), pairs[i * 2]);
}

void d2_prim(d2_u64 prim)
{
    d2_state *d = d2_now();
    d2_flush(d);
    r_material_word(&d->m, 0, prim & 0x7ff);
}

void d2_rgbaq(unsigned int rgba, float q, int with_q)
{
    d2_state *d = d2_now();
    d->cur.rgba = rgba;
    if (with_q)
        d->cur.q = q;
}

void d2_rgba_packed(const unsigned int c[4])
{
    d2_now()->cur.rgba = (c[0] & 0xff) | (c[1] & 0xff) << 8 | (c[2] & 0xff) << 16 | (c[3] & 0xff) << 24;
}

void d2_st(float s, float t, float q, int with_q)
{
    d2_state *d = d2_now();
    d->cur.u = s;
    d->cur.v = t;
    if (with_q)
        d->cur.q = q;
}

void d2_uv(d2_u64 uv)
{
    d2_state *d = d2_now();
    d->cur.u = (float)(uv & 0x3fff) / 16.0f;
    d->cur.v = (float)(uv >> 16 & 0x3fff) / 16.0f;
}

void d2_xyz(int reg, d2_u64 v)
{
    d2_state *d = d2_now();
    r_vertex *c = &d->cur;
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
    if (d->n == D2_CHUNK) {
        r_draw(&d->m, d->v, d->n);
        __builtin_memset(&d->m, 0, sizeof d->m);
        d->n = 0;
    }
    d->v[d->n++] = *c;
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
    d2_state *d;
    switch (reg) {
    case 0x0: d2_prim(v); return;
    case 0x3: d2_uv(v); return;
    case 0x4: case 0x5: case 0xc: case 0xd: d2_xyz(reg, v); return;
    case 0xf: return;
    }
    d = d2_now();
    switch (reg) {
    case 0x1: d->cur.rgba = (u32)v; __builtin_memcpy(&d->cur.q, (const char *)&v + 4, 4); return;
    case 0x2: __builtin_memcpy(&d->cur.u, &v, 4); __builtin_memcpy(&d->cur.v, (const char *)&v + 4, 4); return;
    }
    d2_state_word(d, reg, v);
}

/* ---------------------------------------------------------------- the frame's packets (set_main_callback, main_callback,
   movie_endingfunc; PC guard)

   The frame's command lists (render.c) are kept per packet of the game's (gVif1Packet, gPacket): an entry's place is
   where the packet was written up to when it was added (the game still reserves room there for the natives' job data:
   d2_reserve), and nothing else is written into the packet. The game side begins them here instead of with the packet
   library (a packet's first three words: where it is written up to, where it begins, its open DMA tag); main_callback
   sends a list that has entries (r_list_entries). */
void r_list_open(void *packet, int gif);           /* (render.c) */

void d2_packet_init(void *pk, void *base, int gif)
{
    void **p = (void **)pk;
    p[1] = base;
    p[0] = base;                            /* (nothing written yet: dw2_packet_used) */
    d2_packet_reset(pk, gif);
}

void dw2_packet_used(const void *base, const void *end);   /* (named_memory.c) */
void d2_packet_reset(void *pk, int gif)
{
    void **p = (void **)pk;
    dw2_packet_used(p[1], p[0]);
    p[0] = p[1];
    p[2] = 0;
    r_list_open(pk, gif);
}

/* A DMA channel's handle for the opening's code, which sets bits in its control word (TTE, the 0x40 of chcr) and
   hands it to its sends: a word of its own here, which nothing reads (there is no DMA controller; the sends go to
   render.c's r_send). In place of sceDmaGetChan. */
void *d2_channel(int id)
{
    static unsigned int (*channel)[4];
    if (!channel)
        channel = dw2_big_alloc(10 * sizeof *channel);
    return channel[(unsigned int)id % 10];
}
