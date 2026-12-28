/* port/src/native_model.c: the battle's skinned models drawn without the vector unit (PC build only;
   docs/pc_port/NATIVE_PLAN.md, Step 1; docs/pc_port/native/model_format.md has the data's layout).

   On the PS2, draw_model_vu1 (008_mdlview) sends a unit's packet and its model's blocks to VU1, where MPG_Start's
   INIT_POLY multiplies every bone by the camera and DRAW_POLY turns each batch of vertices into a GS packet: for
   each vertex its texture coordinates, a colour lit by three directional lights and an ambient term, and its
   screen position, blended from two bones by weights already folded into the data, with the depth fog of the
   model's origin and the "do not draw" bit for a triangle beyond the far plane.

   Here the game's packet carries, in place of the unit's upload and the model's blocks, a VIF MARK naming the
   model (0xc000 | slot << 12 | index); when the stream reaches it (vu.c, on the DMA thread, in the stream's
   order), dw2_native_mark computes the model in C, from the same memory the vector unit would read at that moment
   (the unit's packet; the camera InitDrawVU1 handed over and the fog constants of the named state, port/src/
   native_stage.c),
   and hands each finished GS packet to the GS as the vector unit's kick would have. No VIF code is interpreted
   and no vector-unit program runs for it.

   Daniel's rule is pixel-identical (2026-11-30): every value is computed as the vector unit computes it (the
   EE's rounding, products and sums rounded one at a time in the program's order), so each GS packet is the one
   the vector unit kicks, word for word, but the fourth word of each STQ, which the GS does not read. A model
   whose arithmetic leaves the finite range is not drawn (logged: none seen in the measured runs); one whose blocks
   are not the shape described in model_format.md is not drawn (logged, none seen). Always on (the `native=` switch
   went with lane native-byname: no other path draws them since Step 6). */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float v4 __attribute__((vector_size(16), may_alias));
typedef int v4i __attribute__((vector_size(16), may_alias));
typedef float v4u __attribute__((vector_size(16), aligned(4), may_alias));

void *dw2_big_alloc(unsigned int size);
void dw2_log(const char *a, const char *b);
void r_list_job(void *packet, unsigned int imm);           /* render.c: a job at the place the frame's packet is written up to */
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);
#include "dw2_render.h"
#include "dw2_host.h"
#include "dw2_display_layout.h"
#include "dw2_event_view.h"
#include "pc_mods.h"
extern float GsWSMATRIX[4][4];

/* ---------------------------------------------------------------- the frame's models

   The game builds a frame's packets in one of two buffers (dw2_frame_parity, the PS2's scratchpad word 0x70003ffc),
   and the vertical-blank handler sends a finished frame's buffer (main_callback). A model to draw here is noted in
   the frame's table when its packet is built and computed when the stream reaches its MARK. The tables are kept in
   four slots by the frame's number, so a stream the DMA thread reads late still finds its own. */
#define SLOTS 4
#include "dw2_scene.h"
/* (4096 and 2048 until 2026-12-09: EVERY UNIT DRAWN gives a battle 3072 slots for units and 3072 for horses, each a
   model, and a unit's weapons and their textures up to three jobs more. A job's number has its low 11 bits in the
   MARK's place and the rest above bit 16 of the job's word, r_list_job keeping all 32: with 12 bits a model from the
   2048th on had the weapons' bit 0x800 set.) */
#define JOBS 8192
#define WJOBS (JOBS * 2)
#define JOB_MARK(base, s, k) ((base) | (u32)(s) << 12 | ((u32)(k) & 0x7ff) | ((u32)(k) >> 11) << 16)
#define JOB_INDEX(imm) ((int)(((imm) & 0x7ff) | ((imm) >> 16) << 11))
#define OUT_QW (64 * 1024)
typedef struct {
    const u32 *unit;
    const void *header;
    const u32 *camera;
    float depth;
    u32 serial, model_epoch;
    int event_clip;
} njob;
static const void *(*pose_slot)[JOBS];       /* allocated only for interpolated skinned models */
static njob (*jobs)[JOBS];                  /* [SLOTS] (dw2_big_alloc: statics this large would take the game's heap) */
static int njobs[SLOTS];
static int nwjobs[SLOTS];
static int last_parity = -1;
static u32 frames;                           /* frames the game has started building */
static u32 generation[SLOTS];                /* same lifetime as this slot's jobs */
static u32 skin_generation;                  /* renderer's current model frame */

/* The PC model loaders allocate a fresh parts array for each immutable file.
   A heap change invalidates prior checks even when a new file reuses every
   address. Only the game thread reads the counter. Queue its value with the
   job, independently of the frame that owns the GPU uploads. */
static u32 model_epoch(const void *refs)
{
#if __SIZEOF_POINTER__ == 8
    extern unsigned int dw2_heap_changes;
    extern int dw2_in_heap(__UINTPTR_TYPE__);
    /* Display-pool addresses can be recycled outside the regular heap. */
    return dw2_in_heap((__UINTPTR_TYPE__)refs) ? dw2_heap_changes : 0;
#else
    (void)refs;
    return frames;
#endif
}

static u32 *out;                             /* one model's GS packets, on their way (DMA thread) */

extern int dw2_frame_parity;                 /* which packet buffer the game is building (port/src/frame_parity.c) */
static int slot_now(void)
{
    int p = *(volatile int *)&dw2_frame_parity & 1;    /* (include/frame_parity.h) */
    if (!jobs)
        jobs = dw2_big_alloc(SLOTS * sizeof *jobs);
    if (p != last_parity) {
        last_parity = p;
        frames++;
        generation[frames & (SLOTS - 1)] = frames;
        njobs[frames & (SLOTS - 1)] = 0;
        nwjobs[frames & (SLOTS - 1)] = 0;
    }
    return (int)(frames & (SLOTS - 1));
}

/* ---------------------------------------------------------------- state from the game's side

   What the vector unit's registers would hold when a model is drawn:
   * the camera and the depth range of the entry InitDrawVU1 starts (INITIALIZE_NEAR, _NORMAL or _EVENT), handed
     over by InitDrawVU1 (port/src/native_stage.c, dw2_native_initdraw: a copy of the 12 quadwords it uploaded);
   * the fog constants base and scale (register vf30 .z .w), as the stage's set-ups left them in the named state
     (native_stage.c, dw2_native_fog), read at the model's MARK in the stream's order. */
static const u32 *camera_at;
static float depth_range;
static int camera_event_clip;
static u32 camera_frame;

/* InitDrawVU1 (through native_stage.c): the camera of this frame's models, and INITIALIZE's entry */
float dw2_near_range(const u32 *ws, float range);   /* native_stage.c: the constant for this camera (NO FOG) */
void dw2_native_camera_set(const u32 *camera, int entry)
{
    extern int gGameMode;
    camera_at = camera;
    /* A job can be consumed after the director returns to battle.
       Capture the choice alongside the matrix on the game thread. */
    camera_event_clip = entry == 0x0c && dw2_wide_event(gGameMode, dw2_pc_wide());
    slot_now();
    camera_frame = frames;
    depth_range = dw2_near_range(camera, entry == 0x0c ? 4185600.0f : entry == 0x0e ? 4192000.0f : 4166400.0f);
}
void dw2_native_fog(float *base, float *scale);  /* native_stage.c */

/* a loud line for what should never happen */
static void never(u32 *count, const char *what, u32 a, u32 b)
{
    if (++*count <= 5 || *count % 1000 == 0) {
        char line[200];
        snprintf(line, sizeof line, "NOT DRAWN: %s (%08x %08x; %u such)", what, a, b, *count);
        dw2_log("native models: ", line);
    }
}

/* ---------------------------------------------------------------- the arithmetic

   The vector unit's MULA/MADDA/MADD: a product rounded, then the sum rounded, in the program's order. With the
   EE's rounding mode on the DMA thread (dw2_fpu_mode: toward zero, denormals flushed, exceptions masked) a C
   product and sum round the same way. */
#define SPLAT(x, k) ((v4)__builtin_ia32_shufps((x), (x), (k) * 0x55))
static __inline__ v4 ld(const void *p) { return *(const v4u *)p; }

static __inline__ v4 mat4_mul(const v4 *rows, v4 b)        /* rows[0]*b.x + rows[1]*b.y + rows[2]*b.z + rows[3]*b.w */
{
    v4 acc = rows[0] * SPLAT(b, 0);
    acc = acc + rows[1] * SPLAT(b, 1);
    acc = acc + rows[2] * SPLAT(b, 2);
    return acc + rows[3] * SPLAT(b, 3);
}

/* the VU's FTOI0/FTOI4: x times 1 or 16, truncated, the positive overflow saturated */
static __inline__ v4i ftoi(v4 x, float scale)
{
    v4 sc = x * (v4){ scale, scale, scale, scale };
    v4i r = (v4i)__builtin_ia32_cvttps2dq(sc);
    return r ^ (v4i)(sc >= (v4){ 2147483648.0f, 2147483648.0f, 2147483648.0f, 2147483648.0f });
}

static __inline__ int finite_lane(float f)
{
    u32 u;
    __builtin_memcpy(&u, &f, 4);
    return ((u >> 23) & 0xff) != 0xff;
}

static __inline__ int finite3(v4 x) { return finite_lane(x[0]) && finite_lane(x[1]) && finite_lane(x[2]); }
static __inline__ int finite4(v4 x) { return finite3(x) && finite_lane(x[3]); }

/* ---------------------------------------------------------------- a skinned model

   The unit's packet (draw_model_vu1's `temp_s4`, uploaded to VU data from quadword 4):
     qw 0-3    FLUSH, DIRECT 3: the GIF tag and the A+D writes of TEX0 and ALPHA (sent to the GS as they are)
     qw 4      the UNPACK of what follows
     qw 5-8    the light-direction matrix (normal to light space), SetLightWithLocal
     qw 9-12   the light-colour matrix: three light colours and the ambient
     qw 13     .y added to every batch's TEX0 word .y (the palette's place), .z the bones, .w the alpha
     qw 14 ..  four rows per bone: the bone's matrix (local to world)
   The model's blocks (header->references): batches of [UNPACK V4-32 n to 0 +TOPS][n quadwords][MSCAL 0x00 or
   0x10] (0x00, INIT_POLY, for the first: it falls through into DRAW_POLY). A batch:
     qw 0-2    a GIF tag and two A+D writes (qw 2: TEX0, its .y moved by the unit's qw 13 .y)
     qw 3      the vertices' GIF tag; .x & 0x7fff the vertex count
     qw 4 ..   per vertex S, T and the quadword offsets of its two bones' rows (in .z and .w)
     then      per vertex four quadwords: normal and position, each as two parts already weighted for the two
               bones (n0, n1, p0, p1); n0.w is the vertex's fog offset
   The kicked packet: qw 0-3 as given (qw 2 moved), then per vertex STQ (S, T, 1), RGBA (the lit colour, the
   unit's alpha), XYZF2 (screen x, y, z times 16, and (fog + n0.w) times 16 with the ADC bit when the triangle
   ending here lies beyond the far plane). */
typedef struct { u32 first, qwc; const u32 *data; u32 last; } nref;
#if __SIZEOF_POINTER__ == 8
/* (64-bit: the header is the game's Model (set_draw_model, slot_A63 setup_model): its third member is the model
   file's pointer, 8 bytes, then the count and the items, which are these references at 24 bytes each) */
typedef struct { u32 tag[2]; const void *file; u32 ref_count; const nref *refs; } nheader;
#else
typedef struct { u32 tag[2]; u32 reserved, ref_count; const nref *refs; } nheader;
#endif

#define MAX_BONES DW2_SKIN_MAX_BONES
static v4 light_rows[MAX_BONES * 4];         /* per bone: rows 0-2 of the normal transform (row 3 unused) */
static v4 screen_rows[MAX_BONES * 4];        /* per bone: the four rows to the screen */
static unsigned int stats[4];                /* drawn natively; given to the vector unit: shape, range; of the first, on the GPU */
static int unit_ok;                          /* the last unit's MARK was drawn here (its weapons follow it) */
static const u32 *unit_drawn;
static float unit_fog;
static float unit_near[2];                   /* the weapons' depth ranges, first vertex and the rest (dw2_near_range) */
static int unit_gpu;                         /* the last unit's batches went to the GPU (skinned: its weapons follow) */
static u32 unit_nb;                          /* ... its bones */

static u32 batch_count(const u32 *in);           /* (below: the model file's batch header) */
/* the model's blocks are this program's batches (game thread, when the packet is built) */
static int model_shape(const nheader *h, u32 epoch)
{
    static struct shape_entry {
        const nheader *model;
        const nref *refs;
        u32 epoch, count;
    } cache[256];
    struct shape_entry *e = &cache[(u32)(((__UINTPTR_TYPE__)h >> 3) * 2654435761u) >> 24];
    u32 r;
    if (!h->ref_count)
        return 0;
    if (epoch && e->epoch == epoch && e->model == h && e->refs == h->refs && e->count == h->ref_count)
        return 1;
    for (r = 0; r < h->ref_count; r++) {
        const u32 *w = h->refs[r].data;
        u32 nw = h->refs[r].qwc * 4, i = 0;
        while (i < nw) {
            u32 code = w[i], n;
            if (code == 0) {                      /* NOP */
                i++;
                continue;
            }
            if (((code >> 24) & 0x7f) != 0x6c || (code & 0x3ff) != 0 || !(code & 0x8000))
                return 0;                         /* UNPACK V4-32 to 0 with TOPS, else not this program's batch */
            n = (code >> 16) & 0xff;
            if (!n) n = 256;
            if (i + 1 + n * 4 + 1 > nw)
                return 0;
            if (w[i + 1 + n * 4] != 0x14000000u && w[i + 1 + n * 4] != 0x14000002u)
                return 0;                         /* MSCAL INIT_POLY or DRAW_POLY */
            if (4 + 5 * batch_count(w + i + 1) > n)
                return 0;
            i += 1 + n * 4 + 1;
        }
    }
    e->epoch = epoch;
    e->model = h;
    e->refs = h->refs;
    e->count = h->ref_count;
    return 1;
}

/* A batch of the model file (model_format.md): its vertices' count and primitive, as the file holds them (the
   vertices' GIF tag in its quadword 3, a format the file carries: read here and in the shape checks only). The
   batch's output (`o` below) holds them by name in its quadword 3 (o[12] the count, o[13] 1 when the batch gives its
   primitive, o[14] the PRIM register's value), the two drawing-state pairs in quadwords 1-2, and nothing in quadword
   0; emit() reads that. */
static u32 batch_count(const u32 *in)
{
    return in[12] & 0x7fff;
}
static void batch_head(const u32 *in, u32 *o, u32 count)
{
    __builtin_memset(o, 0, 16);
    o[12] = count;
    o[13] = in[13] >> 14 & 1;
    o[14] = in[13] >> 15 & 0x7ff;
    o[15] = 0;
}

/* one batch at `in`, its packet at `o`; the quadwords written, or 0 if a value left the finite range */
static u32 draw_batch(const u32 *in, u32 *o, const u32 *unit, float fog, float depth)
{
    const u32 *qw13 = unit + 13 * 4;
    u32 count = batch_count(in), j, clip = 0;
    float w26 = depth < 0 ? -depth : depth;
    v4 c12 = ld(unit + 9 * 4), c13 = ld(unit + 10 * 4), c14 = ld(unit + 11 * 4), c15 = ld(unit + 12 * 4);
    const v4 lim = { 255.0f, 255.0f, 255.0f, 255.0f }, zero = { 0, 0, 0, 0 };
    {   /* the header: qw 2 .y plus the unit's qw 13 .y (as floats, then back to an integer) */
        float y = (float)(s32)in[9] + (float)(s32)qw13[1];
        __builtin_memcpy(o, in, 64);
        o[9] = (u32)ftoi((v4){ 0, y, 0, 0 }, 1.0f)[1];
        batch_head(in, o, count);
    }
    for (j = 0; j < count; j++) {
        const u32 *e = in + (4 + j) * 4;
        const u32 *d = in + (4 + count + 4 * j) * 4;     /* (the data follows a VIF word: 4-byte aligned) */
        u32 a = e[2] & 0xffff, b = e[3] & 0xffff, *v = o + (4 + 3 * j) * 4, f = 0;
        v4 n0 = ld(d), n1 = ld(d + 4), p0 = ld(d + 8), p1 = ld(d + 12), nrm, col, pos, scr;
        v4i ci, pi;
        float w, qv, w18;
        if (a + 3 >= MAX_BONES * 4 || b + 3 >= MAX_BONES * 4)
            return 0;
        /* normal: rows 0-2 of bone a times n0, of bone b times n1 */
        nrm = light_rows[a] * SPLAT(n0, 0);
        nrm = nrm + light_rows[a + 1] * SPLAT(n0, 1);
        nrm = nrm + light_rows[a + 2] * SPLAT(n0, 2);
        nrm = nrm + light_rows[b] * SPLAT(n1, 0);
        nrm = nrm + light_rows[b + 1] * SPLAT(n1, 1);
        nrm = nrm + light_rows[b + 2] * SPLAT(n1, 2);
        if (!finite3(nrm))
            return 0;
        nrm = __builtin_ia32_maxps(nrm, zero);
        /* colour */
        col = c12 * SPLAT(nrm, 0);
        col = col + c13 * SPLAT(nrm, 1);
        col = col + c14 * SPLAT(nrm, 2);
        col = col + c15;
        if (!finite3(col))
            return 0;
        col = __builtin_ia32_minps(col, lim);
        /* position: the four rows of bone a times p0, of bone b times p1 */
        pos = screen_rows[a] * SPLAT(p0, 0);
        pos = pos + screen_rows[a + 1] * SPLAT(p0, 1);
        pos = pos + screen_rows[a + 2] * SPLAT(p0, 2);
        pos = pos + screen_rows[a + 3] * SPLAT(p0, 3);
        pos = pos + screen_rows[b] * SPLAT(p1, 0);
        pos = pos + screen_rows[b + 1] * SPLAT(p1, 1);
        pos = pos + screen_rows[b + 2] * SPLAT(p1, 2);
        pos = pos + screen_rows[b + 3] * SPLAT(p1, 3);
        if (!finite4(pos) || !finite_lane(n0[3]))
            return 0;
        w = pos[3];
        if (w == 0.0f) {                          /* the VU's division by zero: the largest value, w's sign */
            u32 u, sg;
            __builtin_memcpy(&sg, &w, 4);
            u = (sg & 0x80000000u) | 0x7f7fffffu;
            __builtin_memcpy(&qv, &u, 4);
        } else {
            qv = 1.0f / w;
        }
        if (pos[0] > w26) f |= 1; if (pos[0] < -w26) f |= 2;
        if (pos[1] > w26) f |= 4; if (pos[1] < -w26) f |= 8;
        if (pos[2] > w26) f |= 16; if (pos[2] < -w26) f |= 32;
        clip = ((clip << 6) | f) & 0xffffffu;
        w18 = fog + n0[3];
        if (clip & 0x010410u)                     /* this vertex or either of the two before beyond the near cut */
            w18 = w18 + 2048.0f;
        scr = pos * (v4){ qv, qv, qv, qv };
        ci = ftoi(col, 1.0f);
        pi = ftoi(scr, 16.0f);
        v[0] = e[0];                              /* STQ: S, T, 1 */
        v[1] = e[1];
        v[2] = 0x3f800000u;
        v[3] = 0;
        v[4] = (u32)ci[0];                        /* RGBA */
        v[5] = (u32)ci[1];
        v[6] = (u32)ci[2];
        v[7] = qw13[3];
        v[8] = (u32)pi[0];                        /* XYZF2 */
        v[9] = (u32)pi[1];
        v[10] = (u32)pi[2];
        v[11] = (u32)ftoi((v4){ w18, 0, 0, 0 }, 16.0f)[0];
    }
    return 4 + 3 * count;
}

/* ---------------------------------------------------------------- at the MARK (DMA thread) */

/* compute job `jb` into `out`; the blocks' ends (per reference) in ends[]; 0 if a value left the finite range */
/* INIT_POLY: the unit's rows, its fog and the weapons' depth ranges; 0 if it has no bones or too many */
static int init_rows(const njob *jb, int compact)
{
    const u32 *unit = jb->unit;
    u32 nb = unit[13 * 4 + 2], k, r;
    float fog;
    v4 nl[4], wsr[4];
    if (!nb || nb > MAX_BONES)
        return 0;
    /* INIT_POLY: every bone through the light-direction matrix and through the camera */
    for (r = 0; r < 4; r++) {
        nl[r] = ld(unit + (5 + r) * 4);
        wsr[r] = ld(jb->camera + r * 4);
    }
    /* The game still needs the origin for fog. The compute path sends
       the original matrices instead of both sets of transformed rows. */
    if (compact)
        screen_rows[3] = mat4_mul(wsr, ld(unit + 17 * 4));
    else for (k = 0; k < nb * 4; k++) {
        v4 row = ld(unit + (14 + k) * 4);
        light_rows[k] = mat4_mul(nl, row);
        screen_rows[k] = mat4_mul(wsr, row);
    }
    {   /* the fog of the model: its origin's depth (bone 0's row 3 .w, at least 1) */
        float w = screen_rows[3][3], qv, t, base, scale;
        dw2_native_fog(&base, &scale);
        if (!(w > 1.0f))
            w = 1.0f;
        qv = 1.0f / w;
        t = scale * qv;
        t = t + base;
        if (t > 255.0f) t = 255.0f;
        if (!(t > 0.0f)) t = 0.0f;
        fog = t;
    }
    unit_fog = fog;
    unit_nb = nb;
    unit_near[0] = dw2_near_range(jb->camera, 4192000.0f);
    unit_near[1] = dw2_near_range(jb->camera, 4185600.0f);
    return 1;
}

static int compute(const njob *jb, u32 *ends)
{
    const u32 *unit = jb->unit;
    const nheader *h = (const nheader *)jb->header;
    u32 r, used = 0;
    float fog;
    if (!init_rows(jb, 0))
        return 0;
    fog = unit_fog;
    for (r = 0; r < h->ref_count; r++) {
        const u32 *w = h->refs[r].data;
        u32 nw = h->refs[r].qwc * 4, i = 0;
        while (i < nw) {
            u32 code = w[i], n, got;
            if (code == 0) {
                i++;
                continue;
            }
            n = (code >> 16) & 0xff;
            if (!n) n = 256;
            if (used + 4 + 3 * 256 > OUT_QW)
                return 0;
            got = draw_batch(w + i + 1, out + used * 4, unit, fog, jb->depth);
            if (!got)
                return 0;
            used += got;
            i += 1 + n * 4 + 1;
        }
        ends[r] = used;
    }
    return 1;
}

/* ---------------------------------------------------------------- the draws

   What DRAW_POLY and DRAW_POLY_NW computed above into `out`, given to the renderer as draws (dw2_render.h): per
   batch its two drawing-state words (qw 1-2), the vertex count and the primitive by name (qw 3: batch_head), then per
   vertex S, T, Q, the colour, the screen position in sixteenths of a pixel, its depth and fog four bits up and the
   "no triangle ends here" bit 15 of the fourth word (the vertex's ADC bit), as the drawing chip took them. The draws
   are named by the block they are of (r_object). */
static r_vertex *vtx;                      /* (allocated in native_mark, after `out`, whichever path a model takes) */
static void emit(const u32 *o, u32 qwc, __UINTPTR_TYPE__ name, u32 size)
{
    u32 at = 0;
    r_object(name, size / 16);
    while (at < qwc) {
        const u32 *b = o + at * 4;
        u32 count = b[12], j;
        r_material m;
        r_state_pairs((const unsigned long long *)(b + 4), 2);
        __builtin_memset(&m, 0, sizeof m);
        if (b[13])
            r_material_word(&m, 0, b[14]);
        for (j = 0; j < count && j < 256; j++) {
            const u32 *w = b + (4 + 3 * j) * 4;
            r_vertex *v = &vtx[j];
            __builtin_memcpy(&v->u, w, 4);
            __builtin_memcpy(&v->v, w + 1, 4);
            __builtin_memcpy(&v->q, w + 2, 4);
            v->rgba = (w[4] & 0xff) | (w[5] & 0xff) << 8 | (w[6] & 0xff) << 16 | (w[7] & 0xff) << 24;
            v->x = (float)(w[8] & 0xffff) / 16.0f;
            v->y = (float)(w[9] & 0xffff) / 16.0f;
            /* CPU fallback batches already retain four fractional bits. */
            v->z = (int)w[10] > 0 ? (float)w[10] * (1.0f/16) : 0;
            v->fog = (unsigned char)(w[11] >> 4);
            v->skip = w[11] >> 15 & 1;
            v->stage = v->pad = 0;
        }
        if (m.set || count)
            r_draw(&m, vtx, (int)j);
        at += 4 + 3 * count;
    }
}

/* ---------------------------------------------------------------- skinned on the GPU

   With extra units, extended sight or independent 240 Hz views, compatible hosts can prepare the
   bone rows in pose.comp and compute DRAW_POLY's and DRAW_POLY_NW's vertices on the GPU from the model file's
   batches as they lie in memory (render.c r_skin, port/host_windows/skin.vert): the same arithmetic in the GPU's
   rounding, so these pictures are not the PS2's to the bit. A model with a batch
   that goes on with the strip before it (no PRIM of its own) is computed here, as is everything else otherwise. */
extern volatile int dw2_skin_gpu;            /* render_gpu.c */
extern volatile int dw2_skin_between;
extern volatile int dw2_skin_compute;
static int skin_on(void)
{
    if (!dw2_skin_gpu) return 0;
    if (MOD(UNIT_PERCENT) || MOD(FOG_PERCENT) < 100) return 1;
#if __SIZEOF_POINTER__ == 8
    return __atomic_load_n(&dw2_scene_enabled, __ATOMIC_ACQUIRE);
#else
    return 0;
#endif
}

/* the batch's header with qw 2 .y moved by y: drawing-state pairs at o + 4 */
static void skin_head(const u32 *in, u32 *o, u32 y)
{
    float fy = (float)(s32)in[9] + (float)(s32)y;
    __builtin_memcpy(o, in, 64);
    o[9] = (u32)ftoi((v4){ 0, fy, 0, 0 }, 1.0f)[1];
}

/* every batch of these blocks gives its primitive (PRE), with 3..256 vertices */
static int skin_blocks_ok(const nref *refs, u32 count, u32 epoch)
{
    static struct block_entry { const nref *refs; u32 epoch, count; } cache[256];
    struct block_entry *e = &cache[(u32)(((__UINTPTR_TYPE__)refs >> 3) * 2654435761u) >> 24];
    u32 r;
    if (epoch && e->epoch == epoch && e->refs == refs && e->count == count)
        return 1;
    for (r = 0; r < count; r++) {
        const u32 *w = refs[r].data;
        u32 nw = refs[r].qwc * 4, i = 0;
        while (i < nw) {
            u32 code = w[i], n, c;
            if (code == 0) {
                i++;
                continue;
            }
            n = (code >> 16) & 0xff;
            if (!n) n = 256;
            c = batch_count(w + i + 1);
            if (!(w[i + 1 + 13] >> 14 & 1) || c < 3 || c > 256)
                return 0;
            i += 1 + n * 4 + 1;
        }
    }
    e->epoch = epoch;
    e->refs = refs;
    e->count = count;
    return 1;
}

extern unsigned int dw2_draw_tick_sent;                      /* render_gpu.c */
void dw2_heap_drawn(const void *p, unsigned int tick);       /* heap.c */

/* a unit's blocks: kind 0 its body (y the unit's qw 13 .y), 1 a weapon on the rows of `bone` */
static void skin_emit(const nref *refs, u32 count, u32 kind, u32 y, u32 bone, u32 epoch)
{
    /* Publish complete lists in order, then refer to their slot. The drawing
       thread owns its own copy, so no pointers into this cache cross threads. */
    static struct template_entry {
        const u32 *data;
        u32 frame, words, kind, y, bone, n, epoch;
    } *cache;
    u32 r, head[16] __attribute__((aligned(8)));
    r_skin_list list __attribute__((aligned(16)));
#if __SIZEOF_POINTER__ == 8
    static r_skin_list *decoded;
    if (!decoded)
        decoded = dw2_big_alloc(R_SK_SLOTS * sizeof *decoded);
#endif
    if (!cache)
        cache = dw2_big_alloc(R_SK_SLOTS * sizeof *cache);
    for (r = 0; r < count; r++) {
        const u32 *w = refs[r].data;
        u32 nw = refs[r].qwc * 4, i = 0, used = 0;
        /* One mesh often serves a dozen palette variants. Include the
           palette and attachment in the probe, then compare the full key. */
        u32 key = (u32)((__UINTPTR_TYPE__)w >> 3) ^ (y * 0x85ebca6bu) ^ (bone << 13) ^ kind;
        u32 slot = (key * 2654435761u) >> 23, probe;
        struct template_entry *e = &cache[slot];
        int whole = 1;
        r_object((__UINTPTR_TYPE__)w, refs[r].qwc);
        dw2_heap_drawn(w, dw2_draw_tick_sent);    /* (read by the drawing thread: heap.c keeps it until then) */
        for (probe = 0; probe < 4; ++probe) {
            e = &cache[(slot + probe) & (R_SK_SLOTS - 1)];
            if (e->data == w && e->words == nw && e->kind == kind && e->y == y && e->bone == bone &&
                e->epoch == epoch) {
                if (e->frame == skin_generation)
                    r_skin_template(0, e->n, (u32)(e - cache));
#if __SIZEOF_POINTER__ == 8
                else if (epoch) {
                    /* A new frame needs its own definition in the draw queue.
                       Reuse only the immutable rows, never a queue reference. */
                    r_skin_template(&decoded[e - cache], e->n, (u32)(e - cache));
                    e->frame = skin_generation;
                }
#endif
                break;
            }
            if (e->frame != skin_generation) break;
        }
        if (probe == 4) e = &cache[slot];
        else if (e->frame == skin_generation) continue;
        while (i < nw) {
            u32 code = w[i], n, a, b;
            const u32 *in = w + i + 1;
            if (code == 0) {
                i++;
                continue;
            }
            n = (code >> 16) & 0xff;
            if (!n) n = 256;
            a = in[6] & 255;
            b = in[10] & 255;
            if ((a & ~1u) == 0x08 && ((b & ~1u) == 0x16 || (b & ~1u) == 0x06) && !((a ^ b) & 1)) {
                r_skin_item *row = &list.rows[used++];
                float fy = (float)(s32)in[9] + (float)(s32)y;
                u32 high = (u32)ftoi((v4){ 0, fy, 0, 0 }, 1.0f)[1];
                row->mesh = (__UINTPTR_TYPE__)in;
                row->wrap = in[4] | (unsigned long long)in[5] << 32;
                row->descriptor = in[8] | (unsigned long long)high << 32;
                row->bytes = n * 16;
                row->count = batch_count(in);
                row->flags = (in[13] >> 15 & 0x7ff) | ((a & 1) ? R_SK_CONTEXT : 0) |
                             ((b & 0x10) ? R_SK_PALETTE : 0) | (kind ? R_SK_WEAPON : 0);
                row->bone = bone;              /* validated against MAX_BONES * 4 */
                if (used == R_SK_MAX && i + 1 + n * 4 + 1 < nw) {
                    whole = 0;
                    r_skin_list_send(&list, used);
                    used = 0;
                }
            } else {
                /* Unusual state writes must still run at their exact place. */
                whole = 0;
                if (used) r_skin_list_send(&list, used);
                used = 0;
                skin_head(in, head, y);
                r_skin(in, n * 16, batch_count(in), kind, bone,
                       (const unsigned long long *)(head + 4), in[13] >> 15 & 0x7ff);
            }
            i += 1 + n * 4 + 1;
        }
        if (used) {
            if (whole) {
#if __SIZEOF_POINTER__ == 8
                if (epoch)
                    __builtin_memcpy(decoded[e - cache].rows, list.rows, used * sizeof list.rows[0]);
#endif
                r_skin_template(&list, used, (u32)(e - cache));
                e->epoch = epoch;
                e->frame = skin_generation;
                e->data = w; e->words = nw;
                e->kind = kind; e->y = y; e->bone = bone;
                e->n = used;
            } else r_skin_list_send(&list, used);
        }
    }
}

/* the unit's block (render.c r_skin_unit, skin.vert): fog, alpha, near cut, bones; the weapons' near cuts; the light
   colours; the screen rows, then the light rows */
static v4 skin_block[6 + 8 * MAX_BONES];
static int compact_pose;
static int skin_ready(const njob *jb)
{
    const nheader *h = (const nheader *)jb->header;
    const u32 *unit = jb->unit;
    float w26 = jb->depth < 0 ? -jb->depth : jb->depth;
    u32 k, nb;
    compact_pose = dw2_skin_compute && (!jb->serial || (jb->serial & DW2_SCENE_TAG));
    if (!skin_blocks_ok(h->refs, h->ref_count, jb->model_epoch) || !init_rows(jb, compact_pose))
        return 0;
    nb = unit_nb;
    {
        u32 q0[4];
        float f[4] = { unit_fog, 0, w26, 0 };
        __builtin_memcpy(q0, f, 16);
        q0[1] = unit[13 * 4 + 3];
        q0[3] = nb;
        __builtin_memcpy(&skin_block[0], q0, 16);
    }
    skin_block[1] = (v4){ unit_near[0], unit_near[1], 0, (float)jb->event_clip };
    for (k = 0; k < 4; k++)
        skin_block[2 + k] = ld(unit + (9 + k) * 4);
    if (compact_pose) {
        u32 tag = DW2_RAW_POSE;
        __builtin_memcpy((char *)&skin_block[1] + 8, &tag, 4);
        __builtin_memcpy(skin_block + 6, jb->camera, 64);
        __builtin_memcpy(skin_block + 10, unit + 5 * 4, 64);
        __builtin_memcpy(skin_block + 14, unit + 14 * 4, nb * 64);
        return 1;
    }
    for (k = 0; k < nb * 4; k++) {
        skin_block[6 + k] = screen_rows[k];
        skin_block[6 + nb * 4 + k] = light_rows[k];
    }
    return 1;
}

/* the unit's block and its batches to the drawing thread */
static void skin_send(const njob *jb, const void *slot)
{
    const nheader *h = (const nheader *)jb->header;
    const u32 *unit = jb->unit;
    r_skin_unit(skin_block, compact_pose ? 14 + 4 * unit_nb : 6 + 8 * unit_nb,
                slot, jb->header, slot ? jb->serial : skin_generation);
    r_object((__UINTPTR_TYPE__)jb->unit, 4);
    r_state_pairs((const unsigned long long *)(jb->unit + 8), 2);
    skin_emit(h->refs, h->ref_count, 0, unit[13 * 4 + 1], 0, jb->model_epoch);
}

/* ---------------------------------------------------------------- a unit's weapon

   disp_unit draws a unit's weapons right after the unit (draw_weapon): a DIRECT write of the weapon's TEX0, an
   upload of VU quadword 12 (.y the palette's place, .z the bone whose rows hold the weapon: 128 for the first,
   132 for the second hand), and the weapon's blocks, batches of [UNPACK V4-32 n to 0 +TOPS][n quadwords][MSCAL
   0x50] for DRAW_POLY_NW. That program reads what the unit's INIT_POLY left: the bone's screen and light rows,
   the light colours, the fog of the unit's origin, its alpha (vf19.w) and the guard window (vf27.w 1708,
   vf25.w 2388, vf27.x 2048). A batch:
     qw 0-3    as DRAW_POLY's (qw 2 .y moved by quadword 12 .y)
     qw 4 ..   per vertex S, T
     then      per vertex two quadwords: the normal (w: the fog offset) and the position
   For each vertex: position through the bone's four screen rows, normal through its three light rows, the colour
   as DRAW_POLY's; the vertex lies beyond the far plane when z - I is not negative (I 4192000 for the first vertex
   of a batch, 4185600 for the rest); its XYZF2 gets the ADC bit when it does, or when its screen x or y is over
   2388 or under -1708 (the program's two CLIPW against the guard window). As in skin.vert, extend the
   positive x limit by the extra columns on the right of a wide battle view. */
typedef struct { const nref *refs; u32 count, y, bone, model_epoch; unsigned long long tex0; } wjob;   /* (refs 0: the weapons' TEX0, by name) */
static wjob (*wjobs)[WJOBS];              /* [SLOTS], dw2_big_alloc */

static u32 draw_batch_nw(const u32 *in, u32 *o, const u32 *unit, float fog, u32 y12, u32 bone, float guard_right)
{
    const u32 *qw13 = unit + 13 * 4;
    u32 count = batch_count(in), j;
    v4 c12 = ld(unit + 9 * 4), c13 = ld(unit + 10 * 4), c14 = ld(unit + 11 * 4), c15 = ld(unit + 12 * 4);
    const v4 lim = { 255.0f, 255.0f, 255.0f, 255.0f }, zero = { 0, 0, 0, 0 };
    const v4 *S = &screen_rows[bone], *L = &light_rows[bone];
    {
        float y = (float)(s32)in[9] + (float)(s32)y12;
        __builtin_memcpy(o, in, 64);
        o[9] = (u32)ftoi((v4){ 0, y, 0, 0 }, 1.0f)[1];
        batch_head(in, o, count);
    }
    for (j = 0; j < count; j++) {
        const u32 *st = in + (4 + j) * 4, *d = in + (4 + count + 2 * j) * 4;
        u32 *v = o + (4 + 3 * j) * 4, flags = 0;
        v4 n = ld(d), p = ld(d + 4), pos, nrm, col, scr;
        v4i ci, pi;
        float qv, wout, z_minus_i, aw;
        int beyond;
        pos = S[0] * SPLAT(p, 0);
        pos = pos + S[1] * SPLAT(p, 1);
        pos = pos + S[2] * SPLAT(p, 2);
        pos = pos + S[3] * SPLAT(p, 3);
        nrm = L[0] * SPLAT(n, 0);
        nrm = nrm + L[1] * SPLAT(n, 1);
        nrm = nrm + L[2] * SPLAT(n, 2);
        if (!finite4(pos) || !finite3(nrm) || !finite_lane(n[3]))
            return 0;
        z_minus_i = pos[2] - unit_near[j != 0];
        beyond = !(z_minus_i < 0.0f);
        if (pos[3] == 0.0f) {
            u32 u, sg;
            __builtin_memcpy(&sg, &pos[3], 4);
            u = (sg & 0x80000000u) | 0x7f7fffffu;
            __builtin_memcpy(&qv, &u, 4);
        } else {
            qv = 1.0f / pos[3];
        }
        nrm = __builtin_ia32_maxps(nrm, zero);
        wout = fog + n[3];
        scr = pos * (v4){ qv, qv, qv, qv };
        col = c12 * SPLAT(nrm, 0);
        col = col + c13 * SPLAT(nrm, 1);
        col = col + c14 * SPLAT(nrm, 2);
        col = col + c15;
        if (!finite3(col) || !finite3(scr))
            return 0;
        col = __builtin_ia32_minps(col, lim);
        /* CLIPW against w 1708 (the older six flags) and 2388 (the newer): +x 1, -x 2, +y 4, -y 8 */
        aw = 1708.0f;
        if (scr[0] < -aw) flags |= 2 << 6;
        if (scr[1] < -aw) flags |= 8 << 6;
        aw = 2388.0f;
        if (scr[0] > guard_right) flags |= 1;
        if (scr[1] > aw) flags |= 4;
        if (beyond || (flags & 0x285))
            wout = wout + 2048.0f;
        ci = ftoi(col, 1.0f);
        pi = ftoi(scr, 16.0f);
        v[0] = st[0];
        v[1] = st[1];
        v[2] = 0x3f800000u;
        v[3] = 0;
        v[4] = (u32)ci[0];
        v[5] = (u32)ci[1];
        v[6] = (u32)ci[2];
        v[7] = qw13[3];
        v[8] = (u32)pi[0];
        v[9] = (u32)pi[1];
        v[10] = (u32)pi[2];
        v[11] = (u32)ftoi((v4){ wout, 0, 0, 0 }, 16.0f)[0];
    }
    return 4 + 3 * count;
}

static void weapon_mark(int s, int i)
{
    const wjob *w;
    u32 r, used = 0;
    static u32 ends[64];
    if (!wjobs || i >= nwjobs[s])
        return;
    w = &wjobs[s][i];
    if (!w->refs) {                             /* the weapons' TEX0 (draw_weapon's DIRECT on the PS2: TEX0_2) */
        r_material m;
        unsigned long long tex0 = w->tex0;
        r_object((__UINTPTR_TYPE__)&w->tex0, 2);
        __builtin_memset(&m, 0, sizeof m);
        if (!r_material_word(&m, 7, tex0))        /* (TEX0_2 given as its register, not as a pair) */
            r_state_word(7, tex0);
        if (m.set)
            r_draw(&m, 0, 0);
        return;
    }
    if (unit_ok && unit_gpu && w->bone + 3 < unit_nb * 4 && skin_blocks_ok(w->refs, w->count, w->model_epoch)) {
        skin_emit(w->refs, w->count, 1, w->y, w->bone, w->model_epoch);
        return;
    }
    if (unit_ok && w->count <= 64 && w->bone + 3 < MAX_BONES * 4) {
        const float guard_right = 2388.0f + dw2_pc_wide();
        /* A CPU attachment may follow a GPU body. Rebuild from the copy
           belonging to this body, even when the source packet has moved. */
        if (unit_gpu && compact_pose) {
            for (r = 0; r < unit_nb * 4; r++) {
                screen_rows[r] = mat4_mul(skin_block + 6, skin_block[14 + r]);
                light_rows[r] = mat4_mul(skin_block + 10, skin_block[14 + r]);
            }
        }
        for (r = 0; r < w->count; r++) {
            const u32 *d = w->refs[r].data;
            u32 nw = w->refs[r].qwc * 4, k = 0;
            while (k < nw) {
                u32 code = d[k], n, got;
                if (code == 0) {
                    k++;
                    continue;
                }
                n = (code >> 16) & 0xff;
                if (!n) n = 256;
                if (used + 4 + 3 * 256 > OUT_QW)
                    goto vu;
                got = draw_batch_nw(d + k + 1, out + used * 4, unit_drawn, unit_fog, w->y, w->bone, guard_right);
                if (!got)
                    goto vu;
                used += got;
                k += 1 + n * 4 + 1;
            }
            ends[r] = used;
        }
        used = 0;
        for (r = 0; r < w->count; r++) {
            emit(out + used * 4, ends[r] - used, (__UINTPTR_TYPE__)w->refs[r].data, w->refs[r].qwc * 16);
            used = ends[r];
        }
        return;
    }
vu: {
        static u32 range;
        never(&range, unit_ok ? "a weapon whose arithmetic leaves the finite range" : "a weapon of a model not drawn", (u32)(__UINTPTR_TYPE__)w->refs, w->count);
    }
}

static int last_native;                      /* (game thread) the last model drawn was taken here */

/* draw_weapon (PC guard): the weapons' TEX0, which the PS2 sent by DIRECT before their blocks; 1 if handed over here
   (a MARK in `pk`), 0 if the caller is to send it (the unit was not drawn here) */
int dw2_native_weapon_tex(void *pk, unsigned long long tex0)
{
    int s, k;
    wjob *w;
    if (!last_native)
        return 0;
    s = slot_now();
    if (!wjobs)
        wjobs = dw2_big_alloc(SLOTS * sizeof *wjobs);
    if (nwjobs[s] >= WJOBS)
        return 0;
    k = nwjobs[s]++;
    w = &wjobs[s][k];
    w->refs = 0;
    w->count = 0;
    w->tex0 = tex0;
    r_list_job(pk, JOB_MARK(0xc800u, s, k));
    return 1;
}

/* draw_weapon (PC guard): 1 if the weapon is drawn here (the packet `pk` has its MARK in place of the upload of
   quadword 12 and of the blocks), 0 if not (nothing added) */
int dw2_native_weapon(void *pk, const void *weapon, unsigned int y, unsigned int bone)
{
#if __SIZEOF_POINTER__ == 8
    const struct { u32 tex[2]; const void *file; u32 count; const nref *refs; } *wp = weapon;   /* (a Model: nheader) */
#else
    const struct { u32 tex[2]; u32 unused, count; const nref *refs; } *wp = weapon;
#endif
    u32 r;
    int s, k;
    if (!last_native)
        return 0;
    for (r = 0; r < wp->count; r++) {          /* this program's batches only */
        const u32 *d = wp->refs[r].data;
        u32 nw = wp->refs[r].qwc * 4, i = 0;
        while (i < nw) {
            u32 code = d[i], n;
            if (code == 0) {
                i++;
                continue;
            }
            if (((code >> 24) & 0x7f) != 0x6c || (code & 0x3ff) != 0 || !(code & 0x8000))
                return 0;
            n = (code >> 16) & 0xff;
            if (!n) n = 256;
            if (i + 1 + n * 4 + 1 > nw || d[i + 1 + n * 4] != 0x1400000au || 4 + 3 * batch_count(d + i + 1) > n)
                return 0;
            i += 1 + n * 4 + 1;
        }
    }
    s = slot_now();
    if (!wjobs)
        wjobs = dw2_big_alloc(SLOTS * sizeof *wjobs);
    if (nwjobs[s] >= WJOBS)
        return 0;
    k = nwjobs[s]++;
    wjobs[s][k].refs = wp->refs;
    wjobs[s][k].count = wp->count;
    wjobs[s][k].y = y;
    wjobs[s][k].bone = bone;
    wjobs[s][k].model_epoch = model_epoch(wp->refs);
    r_list_job(pk, JOB_MARK(0xc800u, s, k));
    return 1;
}

/* the VIF reached a MARK of ours (vu.c) */
static void native_mark(unsigned int imm);
void dw2_native_mark(unsigned int imm)
{
    extern volatile unsigned int r_send_at[4];    /* (render.c: where the render thread is) */
    r_send_at[2] = imm;
    r_send_at[3] = 1;
    native_mark(imm);
    r_send_at[3] = 0;
}

unsigned int dw2_model_time[2];               /* models computed, microseconds computing them (dw2.log's timing line) */
long long dw2_now_us(void);
static void native_mark(unsigned int imm)
{
    int s = (int)((imm >> 12) & (SLOTS - 1)), i = JOB_INDEX(imm);
    const njob *jb;
    const nheader *h;
    static u32 ends[256];
    u32 r, at = 0;
    long long t0;
    int ok;
    if ((imm & 0xc000) == 0x8000) {             /* the game thread's draws (port/src/render.c) */
        void dw2_render_play(unsigned int imm);
        dw2_render_play(imm);
        return;
    }
    if ((imm & 0xc000) == 0x4000) {             /* the stage's cells (port/src/native_stage.c) */
        void dw2_native_cells_mark(unsigned int imm);
        dw2_native_cells_mark(imm);
        return;
    }
    if ((imm & 0xc800) == 0xc800) {
        weapon_mark(s, i);
        return;
    }
    if ((imm & 0xc000) != 0xc000 || !jobs || i >= njobs[s]) {
        static u32 lost;
        if (++lost <= 5 || lost % 5000 == 0) {
            char line[96];
            snprintf(line, sizeof line, "a MARK %04x without its model (slot %d has %d, frame %u; %u such)", imm, s,
                     jobs ? njobs[s] : -1, frames, lost);
            dw2_log("native models: ", line);
        }
        if ((imm & 0xc000) == 0xc000)
            unit_ok = unit_gpu = 0;             /* (its weapons are dropped, not drawn on the unit before it) */
        return;
    }
    jb = &jobs[s][i];
    skin_generation = generation[s];
    h = (const nheader *)jb->header;
    if (!out)
        out = dw2_big_alloc(OUT_QW * 16);
    if (!vtx)                                   /* (here, not at the first emit: the GPU path allocates the same) */
        vtx = dw2_big_alloc(256 * sizeof *vtx);
    unit_ok = unit_gpu = 0;
    t0 = dw2_now_us();
    if ((skin_on() || (jb->event_clip && dw2_skin_gpu)) && skin_ready(jb)) {          /* on the GPU */
        dw2_model_time[0]++;
        skin_send(jb, jb->serial ? pose_slot[s][i] : 0);
        dw2_model_time[1] += (unsigned int)(dw2_now_us() - t0);
        stats[0]++;
        stats[3]++;
        unit_ok = unit_gpu = 1;
        unit_drawn = jb->unit;
        return;
    }
    ok = h->ref_count <= 256 && compute(jb, ends);
    dw2_model_time[0]++;
    dw2_model_time[1] += (unsigned int)(dw2_now_us() - t0);
    if (!ok) {                                  /* (a value out of the finite range; on the PS2 the vector unit's) */
        static u32 range;
        stats[2]++;
        never(&range, "a model whose arithmetic leaves the finite range", (u32)(__UINTPTR_TYPE__)jb->unit, h->ref_count);
        return;
    }
    stats[0]++;
    unit_ok = 1;
    unit_drawn = jb->unit;
    r_object((__UINTPTR_TYPE__)jb->unit, 4);                 /* qw 2-3: TEX0 and ALPHA, as DIRECT 3 gave them */
    r_state_pairs((const unsigned long long *)(jb->unit + 8), 2);
    for (r = 0; r < h->ref_count; r++) {
        emit(out + at * 4, ends[r] - at, (__UINTPTR_TYPE__)h->refs[r].data, h->refs[r].qwc * 16);
        at = ends[r];
    }
    if (stats[0] % 100000 == 1) {
        char line[96];
        snprintf(line, sizeof line, "%u natively (%u on the GPU); to the vector unit: %u (shape), %u (range)", stats[0], stats[3],
                 stats[1], stats[2]);
        dw2_log("native models: ", line);
    }
}

/* draw_model_vu1 (PC guard): 1 if the model is to be drawn here and the packet `pk` has its MARK; 0 if the vector
   unit is to draw it (in check mode after a MARK naming it, else nothing was added to `pk`) */
int dw2_native_skinned(void *pk, const void *unit_packet, const void *header_p, const void *owner, unsigned int serial)
{
    const u32 *unit = (const u32 *)unit_packet;
    const nheader *h = (const nheader *)header_p;
    u32 epoch;
    int s, k;
    static u32 nocam, full, shape;
    last_native = 0;
    /* (the vector unit draws what is not taken here: with the camera and fog the named state hands it, but
       none of these is seen in the measured runs) */
    s = slot_now();
    if (!camera_at || camera_frame != frames) {
        never(&nocam, "(to the vector unit) a model before its frame's camera", (u32)(__UINTPTR_TYPE__)unit, frames);
        return 0;
    }
    if (njobs[s] >= JOBS) {
        never(&full, "(to the vector unit) a frame with too many models", (u32)(__UINTPTR_TYPE__)unit, frames);
        return 0;
    }
    epoch = model_epoch(h->refs);
    if (!model_shape(h, epoch) || unit[13 * 4 + 2] - 1 >= MAX_BONES) {
        stats[1]++;
        never(&shape, "(to the vector unit) a model of another shape", (u32)(__UINTPTR_TYPE__)unit, unit[13 * 4 + 2]);
        return 0;
    }
    k = njobs[s]++;
    jobs[s][k].unit = unit;
    jobs[s][k].header = header_p;
    jobs[s][k].camera = camera_at;
    jobs[s][k].depth = depth_range;
    jobs[s][k].event_clip = camera_event_clip;
    jobs[s][k].serial = 0;
    jobs[s][k].model_epoch = epoch;
#if __SIZEOF_POINTER__ == 8
    if (__atomic_load_n(&dw2_scene_enabled, __ATOMIC_ACQUIRE)) {
        serial = dw2_scene_ticket(owner, frames);
        if (serial) {
            if (!pose_slot)
                pose_slot = dw2_big_alloc(SLOTS * sizeof *pose_slot);
            pose_slot[s][k] = owner;
            jobs[s][k].serial = serial;
        }
    } else
#endif
    if (dw2_skin_between) {
        if (!pose_slot)
            pose_slot = dw2_big_alloc(SLOTS * sizeof *pose_slot);
        pose_slot[s][k] = owner;
        jobs[s][k].serial = serial;
    }
    /* a data tag holding the MARK: aligned past the tag itself (the game's chains do not send a tag's upper
       half to the VIF), then closed, as draw_weapon builds its own */
    r_list_job(pk, JOB_MARK(0xc000u, s, k));
    last_native = 1;
    return 1;
}
