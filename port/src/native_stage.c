/* port/src/native_stage.c: the battle stage's cells drawn without the vector unit (PC build only;
   docs/pc_port/NATIVE_PLAN.md, Step 2).

   draw_one_cell (020_stage) builds each visible cell of the battle's ground on the CPU every frame, straight into the
   packet: per cell a 5-quadword header (a set count, a run of two drawing-state pairs: the cell's TEX0 and the
   texture's own, and the vertices' run: port/include/dw2_native.h, where the PS2 had GIF tags), then 4 positions and 4 normals, 4 colours and 4 texture coordinates;
   FlushCells (and close_stage_base_data, flush_blocks) closes a batch with the cell count. On the PS2 these were
   UNPACKs relative to TOPS and an MSCNT; with the stage drawn here the PC build writes the batch as the program reads
   it at TOP, in whole quadwords (dw2_native_cell_image). The program the MSCNT resumes is
   the one init_env_packet started (Stage_base_code3, THIRD_*, in the battle: lit, textured, fogged, no clipper).

   Here the batch's data tag becomes a `next` tag that sends only a VIF MARK and goes on after the batch; the batch
   stays where it is. When the stream reaches the MARK (vu.c, DMA thread), the batch is laid out as the program sees
   it and Stage_base_code3's arithmetic runs in C, the vector unit's rules throughout (an operand's Inf/NaN pattern
   read as the largest finite value, products and sums rounded toward zero one at a time in the program's order), and
   the program's output (the runs it copied and the vertices it computed) is drawn by the runs' names (runs_draw).

   Native plan, Step 6: the set-ups (set_stage_draw_env's draw environment, init_env_packet's matrices and program,
   InitDrawVU1's camera, the GS register writes of Stage_Giftag_trans) reach the natives the same way, as jobs named
   by a MARK, and leave what the drawing programs read in named state here (`denv`, `st` below), not in VU1's
   registers and memory: the stage's and the models' drawing never touches the vector unit or the VIF. So do the
   arrows, the battle particles and the attract opening's C++ scenes (their engines and ParticleVu1, below): no
   program here reads or writes the vector unit's registers or memory.

   Always on (the `native=` switch went with lane native-byname). */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float v4 __attribute__((vector_size(16), may_alias));
typedef int v4i __attribute__((vector_size(16), may_alias));
typedef float v4u __attribute__((vector_size(16), aligned(4), may_alias));

#include "dw2_native.h"
#include "dw2_render.h"
#include "dw2_scene.h"
#include "dw2_draw2d.h"
#include "dw2_host.h"
#include "pc_mods.h"

char *getenv(const char *name);
void *dw2_big_alloc(unsigned int size);
void dw2_log(const char *a, const char *b);
void r_list_job(void *packet, unsigned int imm);           /* render.c: a job at the place the frame's packet is written up to */
void r_list_mark(const void *at, unsigned int imm);
void r_list_scene(const void *at, unsigned int s, unsigned int k);    /* render.c: the opening's scene jobs */
int r_list_scene_last(const void *at, unsigned int s, unsigned int k);
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);

/* ---------------------------------------------------------------- the vector unit's arithmetic */

static __inline__ u32 fbits(float f) { u32 u; __builtin_memcpy(&u, &f, 4); return u; }
static __inline__ float bitsf(u32 u) { float f; __builtin_memcpy(&f, &u, 4); return f; }

/* an Inf/NaN pattern read or written as the largest finite value of its sign (denormals are flushed by MXCSR) */
static __inline__ v4 vfix(v4 r)
{
    v4i u = (v4i)r, ex = { 0x7f800000, 0x7f800000, 0x7f800000, 0x7f800000 };
    v4i bad = (v4i)((u & ex) == ex);
#if __SIZEOF_POINTER__ == 8
    /* Replace only the magnitude. Keep the sign, including for a NaN in a packed
       input word. No movemask and branch in each lane group of a matrix multiply. */
    v4i max = { 0x7f7fffff, 0x7f7fffff, 0x7f7fffff, 0x7f7fffff };
    return (v4)(u ^ ((u ^ max) & bad & 0x7fffffff));
#else
    if (__builtin_ia32_movmskps((v4)bad)) {
        v4i fix = (u & (v4i){ (int)0x80000000u, (int)0x80000000u, (int)0x80000000u, (int)0x80000000u }) |
                  (v4i){ 0x7f7fffff, 0x7f7fffff, 0x7f7fffff, 0x7f7fffff };
        return (v4)((bad & fix) | (~bad & u));
    }
    return r;
#endif
}
#if __SIZEOF_POINTER__ == 8
/* dw2_fpu_mode sets MXCSR to round toward zero. With finite operands, overflow
   therefore gives signed FLT_MAX already, including on the intermediate product.
   Keep MULPS then ADDPS, and only fix values entering the operation. */
static __inline__ v4 vmul(v4 a, v4 b) { return vfix(a) * vfix(b); }
static __inline__ v4 vmadd(v4 acc, v4 a, v4 b) { return vfix(acc) + vfix(a) * vfix(b); }
static __inline__ v4 vmax(v4 a, v4 b) { return __builtin_ia32_maxps(vfix(a), vfix(b)); }
static __inline__ v4 vmin(v4 a, v4 b) { return __builtin_ia32_minps(vfix(a), vfix(b)); }
#else
static __inline__ v4 vmul(v4 a, v4 b) { return vfix(vfix(a) * vfix(b)); }
static __inline__ v4 vmadd(v4 acc, v4 a, v4 b) { return vfix(vfix(acc) + vfix(vfix(a) * vfix(b))); }
static __inline__ v4 vmax(v4 a, v4 b) { return vfix(__builtin_ia32_maxps(vfix(a), vfix(b))); }
static __inline__ v4 vmin(v4 a, v4 b) { return vfix(__builtin_ia32_minps(vfix(a), vfix(b))); }
#endif
static const u32 lane_mask[16][4] = {
    { 0, 0, 0, 0 }, { 0, 0, 0, ~0u }, { 0, 0, ~0u, 0 }, { 0, 0, ~0u, ~0u },
    { 0, ~0u, 0, 0 }, { 0, ~0u, 0, ~0u }, { 0, ~0u, ~0u, 0 }, { 0, ~0u, ~0u, ~0u },
    { ~0u, 0, 0, 0 }, { ~0u, 0, 0, ~0u }, { ~0u, 0, ~0u, 0 }, { ~0u, 0, ~0u, ~0u },
    { ~0u, ~0u, 0, 0 }, { ~0u, ~0u, 0, ~0u }, { ~0u, ~0u, ~0u, 0 }, { ~0u, ~0u, ~0u, ~0u } };
static __inline__ v4 lanes(v4 d, v4 r, int mask)        /* mask: 8 x, 4 y, 2 z, 1 w */
{
    v4i m = *(const v4i *)lane_mask[mask];
    return (v4)((m & (v4i)r) | (~m & (v4i)d));
}
#define B(x, k) ((v4){ (x)[k], (x)[k], (x)[k], (x)[k] })

static __inline__ double vu_in(float f)
{
    u32 u = fbits(f), e = (u >> 23) & 0xff;
    if (e == 0)
        return (u & 0x80000000u) ? -0.0 : 0.0;
    if (e == 0xff)
        return (double)bitsf((u & 0x80000000u) | 0x7f7fffffu);
    return (double)f;
}
static __inline__ float vu_out(double r)
{
    float f;
    u32 u, e;
    if (r != r)
        return bitsf(0x7f7fffffu);
    if (r > 3.4028234663852886e38)
        return bitsf(0x7f7fffffu);
    if (r < -3.4028234663852886e38)
        return bitsf(0xff7fffffu);
    f = (float)r;                                    /* (the thread rounds toward zero) */
    u = fbits(f);
    e = (u >> 23) & 0xff;
    if (e == 0)
        return bitsf(u & 0x80000000u);
    return f;
}
#if __SIZEOF_POINTER__ == 8
/* FTOI0/FTOI4 scale by an exact power of two. CVTTPS2DQ returns INT_MIN for
   either overflow; invert that sentinel for positive overflow only. */
static __inline__ v4 ftoi_finite(v4 x, float scale)
{
    v4 sc = x * scale;
    v4i i = __builtin_ia32_cvttps2dq(sc);
    return (v4)(i ^ (v4i)(sc >= 2147483648.0f));
}
static __inline__ v4 ftoi_lanes(v4 x, float scale) { return ftoi_finite(vfix(x), scale); }
#else
static int ftoi_sat(double d)
{
    if (d >= 2147483647.0) return 2147483647;
    if (d <= -2147483648.0) return (int)0x80000000u;
    return (int)d;
}
static v4 ftoi_lanes(v4 x, double sc)
{
    v4 out;
    int i;
    for (i = 0; i < 4; i++)
        out[i] = bitsf((u32)ftoi_sat(vu_in(x[i]) * sc));
    return out;
}
#endif

/* ---------------------------------------------------------------- jobs

   What the game's builders hand over under the PC guard, one table a frame, kept four frames (the DMA thread can
   read a frame late): a cells batch (FlushCells, close_stage_base_data, flush_blocks), init_env_packet's set-up, the
   draw environment of set_stage_draw_env, set_world_env and draw_stage_transparent, the GS register writes the stage
   sends through Stage_Giftag_trans (set_mipmap_off and the others), and InitDrawVU1's camera. Each is announced in
   the frame's packet by a VIF MARK 0x4000 | slot << 12 | index and read when the stream reaches the MARK, as the DMA
   read the packet: callers may still change the data after handing it over (draw_briefing_stage rewrites its set-up,
   set_alphatest_on2's callers fill the blend). */

#define SLOTS 4
#define JOBS 2048
enum { JOB_CELLS, JOB_ENV, JOB_DRAWENV, JOB_GS, JOB_CAMERA, JOB_ARROWS, JOB_PARTICLES };
typedef struct { const u32 *batch, *aux; u32 qwc, kind; } sjob;   /* the data; its quadwords (JOB_CAMERA: the entry) */
static void arrows_mark(const sjob *j);
static void particles_mark(const sjob *j);
static void family_count(int k);
static sjob (*jobs)[JOBS];
static int njobs[SLOTS], nbjobs[SLOTS];
#define SNAP_BYTES (8u << 20)
/* A large no-fog battle can fill the first page before effects are
   queued. A published job holds a pointer, so growing a frame must not
   move earlier blocks. Reuse each slot's pages at the next parity turn. */
typedef struct snapshot_page {
    struct snapshot_page *next;
    unsigned char bytes[SNAP_BYTES] __attribute__((aligned(16)));
} snapshot_page;
static snapshot_page *snap[SLOTS], *active_page[SLOTS];
static u32 snap_used[SLOTS];

static u32 *snap_reserve(u32 s, u32 qwc)
{
    snapshot_page *p = active_page[s];
    u32 *copy;
    if (!qwc || qwc > SNAP_BYTES / 16) return 0;
    if (!p || qwc * 16 > SNAP_BYTES - snap_used[s]) {
        snapshot_page **slot = p ? &p->next : &snap[s];
        if (!*slot) {
            snapshot_page *fresh = dw2_big_alloc(sizeof *fresh);
            if (!fresh) return 0;
            fresh->next = 0;
            *slot = fresh;
        }
        p = active_page[s] = *slot;
        snap_used[s] = 0;
    }
    copy = (u32 *)(p->bytes + snap_used[s]);
    snap_used[s] += qwc * 16;
    return copy;
}
#define CAMS 32
static u32 (*cams)[CAMS][12 * 4];            /* InitDrawVU1's camera, copied when queued as the PS2 copied it */
static int ncams[SLOTS];
static int last_parity = -1;
static u32 frames;
static int jobs_most;                        /* the most jobs one frame has had */

extern int dw2_frame_parity;                 /* which packet buffer the game is building (port/src/frame_parity.c) */
static int slot_now(void)
{
    int p = *(volatile int *)&dw2_frame_parity & 1;    /* (include/frame_parity.h) */
    if (!jobs) {
        jobs = dw2_big_alloc(SLOTS * sizeof *jobs);
        cams = dw2_big_alloc(SLOTS * sizeof *cams);
    }
    if (p != last_parity) {
        last_parity = p;
        frames++;
        njobs[frames & (SLOTS - 1)] = 0;
        nbjobs[frames & (SLOTS - 1)] = 0;
        active_page[frames & (SLOTS - 1)] = snap[frames & (SLOTS - 1)];
        snap_used[frames & (SLOTS - 1)] = 0;
        ncams[frames & (SLOTS - 1)] = 0;
    }
    return (int)(frames & (SLOTS - 1));
}

/* a loud line for what should never happen (each kind: the first five, then every thousandth) */
static void never(u32 *count, const char *what, u32 a, u32 b)
{
    if (++*count <= 5 || *count % 1000 == 0) {
        char line[200];
        snprintf(line, sizeof line, "NOT DRAWN: %s (%08x %08x; %u such)", what, a, b, *count);
        dw2_log("native stage: ", line);
    }
}

/* a new job of this frame: its index, or -1 when the frame's table is full (the MARK holds 11 bits of it) */
static int job_new(const u32 *data, u32 qwc, u32 kind, u32 *slot)
{
    static u32 full;
    u32 s = (u32)slot_now();
    int k;
    *slot = s;
    if (njobs[s] >= 0x7ff) {                        /* (a MARK with 0x800 is the briefing's) */
        never(&full, "a frame with more than 2047 jobs", kind, frames);
        return -1;
    }
    k = njobs[s]++;
    if (k + 1 > jobs_most) {
        jobs_most = k + 1;
        if (jobs_most % 128 == 0) {
            char line[64];
            snprintf(line, sizeof line, "a frame with %d jobs", jobs_most);
            dw2_log("native stage: ", line);
        }
    }
    jobs[s][k].batch = data;
    jobs[s][k].aux = 0;
    jobs[s][k].qwc = qwc;
    jobs[s][k].kind = kind;
    return k;
}

/* job k of slot s at the place `t` (the room the builder reserved for it in the frame's packet) */
static void mark_tag(u32 *t, u32 s, int k)
{
    if (k >= 0)
        r_list_mark(t + 4, 0x4000u | s << 12 | (u32)k);
}

/* FlushCells / close_stage_base_data / flush_blocks (PC guard): a batch of cells as the program reads it at TOP, from
   the third quadword of `start` (the cell count) to the one before `end`; the first two become the MARK's */
void dw2_native_cell_image(void *start, void *end)
{
    u32 *t = (u32 *)start, s;
    u32 qwc = (u32)((char *)end - (char *)start) / 16 + 1;
    int k;
    k = job_new(t, qwc, JOB_CELLS, &s);
    mark_tag(t, s, k);
}

/* init_env_packet (PC guard): its 19 quadwords. Quadwords 2-17 hold the world, light, clip and colour matrices; 18
   the stage program it starts, by name (port/include/dw2_native.h: DW2_STAGE_*). Read at the
   MARK: callers may still change them (draw_briefing_stage puts in the briefing map's program). 1 if the natives
   take it. */
int dw2_native_env(void *env)
{
    u32 *t = (u32 *)env, s;
    int k;
    k = job_new(t, 19, JOB_ENV, &s);
    mark_tag(t, s, k);
    return 1;
}

/* set_stage_draw_env, set_world_env, draw_stage_transparent (PC guard): the 13 quadwords they reserve, quadwords 2-11
   holding what the PS2 uploaded to VU qw 98-107 (the fog constants, the vertices' GIF tag, the world-to-screen and
   clip-to-screen matrices) for Stage_initialize_code. The MARK goes with the double buffer's BASE 0x6c and OFFSET
   0x1ca, which the families still on the VIF may rely on. 1 if the natives take it. */
int dw2_native_drawenv(void *q)
{
    u32 *t = (u32 *)q, s;
    int k;
    k = job_new(t + 2 * 4, 10, JOB_DRAWENV, &s);
    mark_tag(t, s, k);
    return 1;
}

/* set_stage_draw_env's drawing state (PC guard): the n + 3 quadwords it reserves, the GIF tag at quadword 2 and its
   n A+D writes, which the PS2 sent with FLUSH and DIRECT; handed to the GS at the MARK. 1 if the natives take it. */
int dw2_native_direct(void *q, int n)
{
    u32 *t = (u32 *)q, s;
    int k;
    k = job_new(t + 2 * 4, 1 + (u32)n, JOB_GS, &s);
    mark_tag(t, s, k);
    return 1;
}

/* set_mipmap_off and the other Stage_Giftag_trans builders (PC guard): the n + 4 quadwords they reserve, the GIF tag
   at quadword 2 and its n A+D writes after it, handed to the GS at the MARK as the program's kick did. 1 if the
   natives take them. */
int dw2_native_gs(void *q, int n)
{
    u32 *t = (u32 *)q, s;
    int k;
    k = job_new(t + 2 * 4, 1 + (u32)n, JOB_GS, &s);
    mark_tag(t, s, k);
    return 1;
}

/* InitDrawVU1 (PC guard), after its reference to gInitVU1Packet (drawing state, read by the 2D path): the camera and
   the light matrices and INITIALIZE's entry (0x0c EVENT, 0x0e NEAR, 0x10 NORMAL), in place of their upload and the
   MSCALF: a job. The 12 quadwords are copied now, as the PS2 copied them into the packet; this frame's models take
   their camera from the copy. 1 if the natives take it. */
void dw2_native_camera_set(const u32 *camera, int entry);   /* native_model.c */
int dw2_native_initdraw(void *pk, int entry, const void *ws, const void *nl, const void *nc)
{
    u32 s = 0, *c = 0;
    int k = -1;
    s = (u32)slot_now();
    if (ncams[s] < CAMS) {
        c = cams[s][ncams[s]++];
        __builtin_memcpy(c, ws, 64);
        __builtin_memcpy(c + 16, nl, 64);
        __builtin_memcpy(c + 32, nc, 64);
        k = job_new(c, (u32)entry, JOB_CAMERA, &s);
    }
    if (k < 0)
        dw2_native_camera_set(0, entry);         /* (its models are not drawn: logged) */
    if (k >= 0) {
        dw2_native_camera_set(c, entry);
        r_list_job(pk, 0x4000u | s << 12 | (u32)k);
    }
    return k >= 0;
}

/* ---------------------------------------------------------------- the set-ups' state, by name

   What the set-up programs leave for the drawing programs. `denv` is set_stage_draw_env's upload (VU qw 98-107 on the
   PS2). `st` holds what Stage_initialize_code, MulMatrix and INITIALIZE put in VU1's registers, by name, laid out in
   the registers' order: the arrows and the battle particles read and leave registers there as the programs did
   on the vector unit (DRAW_ARROW reads the camera INITIALIZE left; the models' fog reads vf30, which the arrows and
   particles overwrite). On the vector unit INITIALIZE loads the camera over MulMatrix's products (vf04-15) and its
   depth range into vf01.w: here too, into the same fields. */
static struct {
    v4 fog;          /* .z .w the fog base and scale (Fog_inf[4], [5]) */
    v4 gif;          /* the vertices' run (dw2_run, where the PS2 had their GIF tag template) */
    v4 ws[4];        /* world to screen (GsWSMATRIX): MulMatrix's left factor */
    v4 scrnclip[4];  /* clip to screen (SCRNCLIP2): the clipper's projection */
    float cz, az;    /* depth = cz + az * Q for this batch's camera */
    int set;         /* one has arrived */
} denv;

static union {
    struct {
        v4 screen[4];    /* vf01-04: world to screen times the object's world matrix (MulMatrix) */
        v4 light[4];     /* vf05-08: the light directions; light[3].x the alpha (qw 7 .x) */
        v4 colour[4];    /* vf09-12: the light colours and the ambient */
        v4 clip[4];      /* vf13-16: the clip matrix times the world matrix */
        v4 world[4];     /* vf17-20: the world matrix */
        v4 none[4];      /* vf21-24: no set-up writes them */
        v4 clipm[4];     /* vf25-28: the clip matrix */
        v4 v29;          /* vf29: INITIALIZE's 255 */
        v4 fog;          /* vf30: .x the alpha (MulMatrix), .z .w the fog base and scale (Stage_initialize) */
        v4 gif;          /* vf31: the vertices' GIF tag template (Stage_initialize) */
    } n;
    v4 vf[31];           /* vf[r - 1]: register r */
} st;
static float st_I;                     /* I: 255 (Stage_initialize, INITIALIZE) */
static u32 st_clip;                    /* the clip flags, carried from one batch to the next */
static int st_prog;                    /* the stage program init_env_packet's set-up left at its START: 1-5, 0 none */
static unsigned char st_lanes[32];     /* the lanes (8 x, 4 y, 2 z, 1 w) of each register set here */
static int st_own_I, st_own_clip;

/* the lanes the game's VU0 code has stored since (below): the last to write a register has it, as on the PS2. The
   game's thread marks them and this state's thread takes them. */
static unsigned int vu0_new[32], vu0_any;
static __attribute__((noinline, cold)) void vu0_take(void)
{
    int r;
    __atomic_store_n(&vu0_any, 0, __ATOMIC_SEQ_CST);
    for (r = 0; r < 32; r++)
        st_lanes[r] &= (unsigned char)~__atomic_exchange_n(&vu0_new[r], 0, __ATOMIC_ACQ_REL);
}
static inline void vu0_check(void)
{
    if (__builtin_expect(__atomic_load_n(&vu0_any, __ATOMIC_ACQUIRE), 0))
        vu0_take();
}

static void st_set(int r, v4 x, int mask)
{
    vu0_check();
    st.vf[r - 1] = lanes(st.vf[r - 1], x, mask);
    st_lanes[r] |= (unsigned char)mask;
}

/* What the game's VU0 code stores at VU1's register addresses (VU0 data addresses 0x4000-0x43ff: VF00-VF31, then
   VI00-VI31, a quadword each, the value in its first word): the game turns the models' fog off by storing
   (0, 0, 255, 0) to quadword 1054, VF30 (the title and the character select). No VU1 program writes them any more
   (none runs): these are only what that code put there, and the drawing programs read a lane no set-up here has set
   from them, or one stored there since (rd() below; 5,373 reads of vf30 in a US Free Mode run, counted and logged).
   A battle's set-ups leave its fog in VF30, and the character select after it stores there. */
static u32 vu0_put_vf[32][4], vu0_put_vi[32];
void dw2_stage_vu1_store(unsigned int offset, unsigned int word)   /* (native_vu0.c dw2m_vumem_store) */
{
    offset &= 0x3ffu;
    if (offset < 0x200u) {
        u32 lane = (offset >> 2) & 3;
        __atomic_store_n(&vu0_put_vf[offset >> 4][lane], word, __ATOMIC_RELAXED);
        __atomic_fetch_or(&vu0_new[offset >> 4], 8u >> lane, __ATOMIC_ACQ_REL);
        __atomic_store_n(&vu0_any, 1, __ATOMIC_SEQ_CST);
    } else if (!(offset & 0xcu)) {
        vu0_put_vi[(offset - 0x200u) >> 4] = word;
    }
}

/* register r, I and the clip flags as the stage's, models', arrows' and particles' programs read them: what a
   set-up here left, else what the game's VU0 code stored (above) */
static u32 vu1_reads;
static void vu1_note(const char *what, int r, const u32 *w)
{
    if (++vu1_reads <= 10 || vu1_reads % 1000000 == 0) {
        char line[160];
        snprintf(line, sizeof line, "%s %d as the game's VU0 code left it (%08x %08x %08x %08x; %u such)", what, r,
                 w[0], w[1], w[2], w[3], vu1_reads);
        dw2_log("native stage: ", line);
    }
}
static v4 rd(int r)
{
    vu0_check();
    if (st_lanes[r] != 15) {
        u32 w[4];
        v4 x;
        __builtin_memcpy(w, vu0_put_vf[r & 31], 16);
        __builtin_memcpy(&x, w, 16);
        vu1_note("register vf", r, w);
        return lanes(x, st.vf[r - 1], st_lanes[r]);
    }
    return st.vf[r - 1];
}
static float rd_I(void)
{
    if (!st_own_I) {
        u32 w[4] = { vu0_put_vi[21], 0, 0, 0 };
        vu1_note("the I register", 21, w);
        return bitsf(w[0]);
    }
    return st_I;
}
static u32 rd_clip(void)
{
    if (!st_own_clip) {                /* (the flags are carried on: not counted) */
        st_clip = vu0_put_vi[18];
        st_own_clip = 1;
    }
    return st_clip;
}
static void wr_clip(u32 c)
{
    st_clip = c;
    st_own_clip = 1;
}

/* the models' fog constants (port/src/native_model.c, at a model's MARK): vf30 .z .w as INIT_POLY reads them */
void dw2_native_fog(float *base, float *scale)
{
    v4 f = rd(30);
    *base = f[2];
    *scale = f[3];
}

/* ---- the set-up programs */

/* Stage_initialize_code (MSCAL 0x400): vf30 = qw 98, vf31 = qw 99, I = 255, and qw 67 = qw 99: the clipper's
   polygons take their run from qw 67 (DrawScissorPolygon writes only its count) */
static v4 st_qw67;
static void stage_initialize(void)
{
    st_qw67 = denv.gif;
    st_set(30, denv.fog, 15);
    st_set(31, denv.gif, 15);
    st_I = 255.0f;
    st_own_I = 1;
}

/* MulMatrix: m is init_env_packet's 16 quadwords (the world matrix, the light directions, the clip matrix, the light
   colours), the left factor the draw environment's world-to-screen matrix. (The ACC and vi01, vi02, vi15 it leaves
   are read by no program after it.) */
static void mul_matrix(const u32 *m)
{
    v4 w0, w1, w2, w3, s0, s1, s2, s3, c0, c1, c2, c3, acc, r;
    int k;
    static u32 nodenv;
    if (!denv.set)
        never(&nodenv, "a stage set-up before any draw environment (drawn with zero matrices)", 0, frames);
#define Q(i) (*(const v4u *)(m + (i) * 4))
    w0 = Q(0); w1 = Q(1); w2 = Q(2); w3 = Q(3);
    c0 = Q(8); c1 = Q(9); c2 = Q(10); c3 = Q(11);
    s0 = denv.ws[0]; s1 = denv.ws[1]; s2 = denv.ws[2]; s3 = denv.ws[3];
#define ROW(d, a0, a1, a2, a3, v) do { \
        acc = vmul(a0, B(v, 0)); acc = vmadd(acc, a1, B(v, 1)); acc = vmadd(acc, a2, B(v, 2)); \
        r = vmadd(acc, a3, B(v, 3)); st_set(d, r, 15); } while (0)
    ROW(1, s0, s1, s2, s3, w0);
    ROW(2, s0, s1, s2, s3, w1);
    ROW(3, s0, s1, s2, s3, w2);
    ROW(4, s0, s1, s2, s3, w3);
    ROW(13, c0, c1, c2, c3, w0);
    ROW(14, c0, c1, c2, c3, w1);
    ROW(15, c0, c1, c2, c3, w2);
    ROW(16, c0, c1, c2, c3, w3);
#undef ROW
    for (k = 0; k < 4; k++) {
        st_set(5 + k, Q(4 + k), 15);
        st_set(9 + k, Q(12 + k), 15);
        st_set(17 + k, Q(k), 15);
        st_set(25 + k, Q(8 + k), 15);
    }
    st_set(30, (v4){ bitsf(m[7 * 4]), 0, 0, 0 }, 8);      /* lq.x vf30, 7(vi00) */
#undef Q
}

/* The depth range of the vector unit's programs with the camera `ws` (its world-to-screen matrix, columns): a
   vertex whose clip z is past it lies nearer than the near plane and is not drawn. The programs' constants (4185600,
   4192000, 4166400, and 4192000 for a weapon's first vertex) are for SetView's projection, 65535 x 64 at the near
   distance 64 and 0 at the far distance 12000, where they cut at 88.6, 70.4 and 143.2. NO FOG (SetView's PC branch)
   puts the far distance at DW2_NOFOG_FAR, and with the same constants the cut moved out to 311 and more: the units
   and objects nearest the camera, the player too, were not drawn (2026-12-09). The camera says its far distance:
   its z row is cz times its w row plus az (sceVu0ViewScreenMatrix), F = -az / cz. Keep the unmodified constant
   through the original far plane, allowing one unit for matrix rounding. Even a small fog range extension
   must use the adjusted threshold so nearby geometry keeps the same cutoff. */
static int depth_projection(const u32 *ws, float *cz, float *az)
{
    const float *m = (const float *)ws;          /* m[c * 4 + r]: column c, row r */
    int k, best = 0;
    if (!ws)
        return 0;
    for (k = 1; k < 3; k++)
        if (__builtin_fabsf(m[k * 4 + 3]) > __builtin_fabsf(m[best * 4 + 3]))
            best = k;
    if (!(__builtin_fabsf(m[best * 4 + 3]) > 1e-6f))
        return 0;
    *cz = m[best * 4 + 2] / m[best * 4 + 3];
    *az = m[3 * 4 + 2] - *cz * m[3 * 4 + 3];
    return *cz < 0.0f;
}

float dw2_near_range(const u32 *ws, float range)
{
    float cz, az, far, at;
    if (!depth_projection(ws, &cz, &az))
        return range;
    far = -az / cz;
    if (!(far > 12001.0f))
        return range;
    at = 64.0f + (4194240.0f - range) * (12000.0f - 64.0f) / 4194240.0f;   /* (the distance the constant cuts at) */
    return az + cz * at;
}

/* MPG_Start's INITIALIZE (InitDrawVU1's MSCALF 0x0c, 0x0e, 0x10): the depth range into vf01.w (and qw 383.w, which
   the native models do not read: they take it from their job), vf29 255, the camera and light quadwords into
   vf04-15, I 255 */
static void initialize(const u32 *q, u32 entry)
{
    u32 depth = entry == 0x0c ? 0x4a7f7800u : entry == 0x0e ? 0x4a7fdc00u : 0x4a7e4c00u;  /* 4185600, 4192000, 4166400 */
    int k;
    st_set(1, (v4){ 0, 0, 0, dw2_near_range(q, bitsf(depth)) }, 1);   /* (NO FOG: dw2_near_range) */
    st_set(29, (v4){ 255.0f, 255.0f, 255.0f, 255.0f }, 15);
    for (k = 0; k < 12; k++)
        st_set(4 + k, *(const v4u *)(q + k * 4), 15);
    st_I = 255.0f;
    st_own_I = 1;
}

/* init_env_packet's set-up (the briefing map's too): the program it starts, by name in the first word of its last
   quadword (port/include/dw2_native.h: DW2_STAGE_*, which are st_prog's numbers), and the matrices MulMatrix multiplies
   (on the PS2 its MSCAL ran PRE_CALC_ and the MSCNT after it took the program to START). A set-up without a program
   changes nothing (the PS2's would have had no MSCAL). */
static void env_mark(const u32 *t)
{
    static u32 odd;
    u32 program = t[18 * 4];
    if (program == DW2_STAGE_NONE || program > DW2_STAGE_FOURTH) {
        never(&odd, "a set-up without a stage program", program, 0);
        return;
    }
    st_prog = (int)program;
    mul_matrix(t + 2 * 4);
}

/* ---------------------------------------------------------------- Stage_base_code3 */

#define IN_QW 1024
#define OUT_QW 4096
static u32 *in_mem, *out_mem;
#define QWU(i) (in_mem + (i) * 4)
#define LDQ(i) (*(const v4u *)(in_mem + (i) * 4))

/* Only a prefix of this 16 KiB allocation typically receives any data. Clear
   that prefix before a sparse unpack. A complete image can overwrite its own
   prefix directly. Record writes as we go, including for a rejected segment,
   so gaps and the missing lanes of V2/V3 remain zero even after a short input. */
static u32 in_written = IN_QW;
static void clear_input(u32 overwrite)
{
    if (in_written > overwrite)
        __builtin_memset(QWU(overwrite), 0, (in_written - overwrite) * 16);
    in_written = overwrite;
}

/* a cells batch as the program sees it at TOP (0 here); 0 if too long */
static int lay_out(const u32 *w, u32 nw)
{
    if (nw < 12 || (nw & 3) || nw - 8 > IN_QW * 4)
        return 0;
    clear_input((nw - 12) / 4);
    __builtin_memcpy(in_mem, w + 8, (nw - 12) * 4);     /* (the count to the quadword before the end) */
    return 1;
}

/* Both THIRD implementations consume the same sequence of groups, sets and four vertex arrays. */
static int third_valid(void)
{
    const u32 top = 0;
    {   /* every set has vertices (with none the program would count 65535 down) */
        u32 groups = QWU(top)[0] & 0xffffu, base = top + 1, g;
        if (!groups || groups > 64)
            return 0;
        for (g = 0; g < groups; g++) {
            u32 sets, s, t = base + 4;
            if (base > 0x106)
                return 0;
            sets = QWU(base)[0] & 0xffffu;
            if (!sets || sets > 256)
                return 0;
            for (s = 0; s < sets; s++) {
                u32 nv;
                if (t > 0x106)                          /* (past the input: not a cells batch, as below) */
                    return 0;
                nv = ((const dw2_run *)QWU(t))->count;            /* (a run: dw2_native.h) */
                if (!nv || nv > 0x106 / 4)
                    return 0;
                t += 1 + 4 * nv;
            }
            base = t;
        }
        if (base > 0x106)
            return 0;
    }
    return 1;
}

#if __SIZEOF_POINTER__ == 8
/* THIRD's operands are made finite on entry. As in vmadd, the render thread's
   round-toward-zero MULPS then ADDPS keeps every intermediate finite. No input
   repair is needed on a broadcast component or a result of these operations. */
static __inline__ v4 stage_xyz(v4 a, v4 b, v4 c, v4 p)
{
    return (a * B(p, 0) + b * B(p, 1)) + c * B(p, 2);
}

/* The 6 clip bits are x+, x-, y+, y-, z+, z-. Interleave the comparison masks
   to keep their exact order, including a zero result on the plane. */
static __inline__ u32 clip_finite(v4 p)
{
    v4 w = B(p, 3);
    v4 ww = (v4)((v4i)w & 0x7fffffff);
    v4 plus = (v4)(p > ww), minus = (v4)(p < -ww);
    u32 xy = __builtin_ia32_movmskps(__builtin_ia32_unpcklps(plus, minus));
    u32 z = __builtin_ia32_movmskps(__builtin_ia32_unpckhps(plus, minus));
    return xy | ((z & 3) << 4);
}

#if !defined(DW2_TEST_THIRD)
/* Lit battle cells with complete material and primitive records can share
   the ordered GPU list. Keep partial state and the other stage programs
   on their existing paths. The record owns all input data.
   No GPU submission refers to the temporary cell unpacking area. */
extern volatile int dw2_skin_compute;
typedef struct {
    v4 data[18 + 4 * 64];
    r_skin_list list;
    u32 qwc, count;
} gpu_cell;
static int prepare_cell(gpu_cell *cell, u32 *clipp)
{
    static int enabled = -1;
    v4 *raw = cell->data;
    u32 groups, base = 1, rows = 0, vertices = 0, g, j, i, last = 0;
    u32 tag = DW2_RAW_STAGE, clip = 0;
    u32 group_at[64];
    if (!dw2_skin_compute) return 0;
    /* Native camera samples need terrain reprojection even if just one
       slider, or both, are at the original game setting. */
    if (!MOD(UNIT_PERCENT) || MOD(FOG_PERCENT) == 100) {
#if __SIZEOF_POINTER__ == 8
        if (!__atomic_load_n(&dw2_scene_enabled, __ATOMIC_ACQUIRE)) return 0;
#else
        return 0;
#endif
    }
    if (enabled < 0) {
        const char *opt = getenv("DW2_GPUSTAGE");
        enabled = !opt || *opt != '0';
    }
    if (!enabled) return 0;
    groups = QWU(0)[0] & 65535;
    if (!groups || groups > 64) return 0;
    for (i = 1; i <= 16; i++)
        if (i != 8) raw[i < 8 ? i + 2 : i + 1] = vfix(rd(i));
    raw[1] = vfix((v4){ rd_I(), 0, 0, 0 });
    __builtin_memcpy((char *)&raw[1] + 8, &tag, 4);
    raw[2] = vfix(rd(30));
    for (g = 0; g < groups; g++) {
        u32 sets, at = base + 4, s;
        /* Fold third_valid into the read. Each supported set needs a
           header and at least three vertices with four quadwords each.
           Commit the counters only after every group passes. */
        if (at >= 0x106) return 0;
        group_at[g] = base;
        sets = QWU(base)[0] & 65535;
        if (!sets || sets > (0x106 - at) / 13) return 0;
        const dw2_run *h = (const dw2_run *)QWU(base + 1);
        const u32 *mat = QWU(base + 2);
        if (h->kind != DW2_RUN_PAIRS || h->count != 2 || mat[2] != 9 || mat[6] != 7)
            return 0;
        for (s = 0; s < sets; s++) {
            if (at >= 0x106) return 0;
            const dw2_run *r = (const dw2_run *)QWU(at);
            const v4u *p = (const v4u *)QWU(at + 1);
            u32 n = r->count;
            r_skin_item *row;
            if (r->kind != DW2_RUN_VERTICES_PRIM || n < 3 || n > 64 - vertices || at + 1 + 4 * n > 0x106 ||
                (r->prim != 572 && r->prim != 636 && r->prim != 571 && r->prim != 635))
                return 0;
            row = &cell->list.rows[rows++];
            row->mesh = 0;
            row->bytes = 0;
            row->count = n;
            row->flags = R_SK_STAGE | R_SK_CONTEXT | r->prim;
            row->bone = last = vertices;
            row->wrap = mat[0] | (unsigned long long)mat[1] << 32;
            row->descriptor = mat[4] | (unsigned long long)mat[5] << 32;
            if (n == 4) {
                /* One lane per corner. DIVPS obeys the thread's round-to-zero
                   mode. vfix turns a signed infinity from division by zero
                   into the same signed maximum as the scalar path. */
                v4 *v = raw + 18 + 4 * vertices;
                v4 a = vfix(p[0]), b = vfix(p[1]), c = vfix(p[2]), d = vfix(p[3]);
                v4 ab = __builtin_ia32_unpcklps(a, b), cd = __builtin_ia32_unpcklps(c, d);
                v4 az = __builtin_ia32_unpckhps(a, b), cz = __builtin_ia32_unpckhps(c, d);
                v4 x = __builtin_shufflevector(ab, cd, 0, 1, 4, 5);
                v4 y = __builtin_shufflevector(ab, cd, 2, 3, 6, 7);
                v4 z = __builtin_shufflevector(az, cz, 0, 1, 4, 5);
                v4 w = ((raw[3][3] * x + raw[4][3] * y) + raw[5][3] * z) + raw[6][3];
                v4 q = vfix((v4){ 1, 1, 1, 1 } / w);
                v[0] = a; v[4] = b; v[8] = c; v[12] = d;
                for (j = 0; j < 4; j++) {
                    v[4 * j][3] = (float)j;
                    v[4 * j + 1] = vfix(p[4 + j]);
                    v[4 * j + 2] = vfix(p[8 + j]);
                    v[4 * j + 3] = vfix(p[12 + j]);
                    v[4 * j + 3][3] = q[j];
                }
                vertices += 4;
            } else for (j = 0; j < n; j++) {
                v4 *v = raw + 18 + 4 * vertices++;
                v4 pos = vfix(p[j]);
                float w = raw[3][3] * pos[0] + raw[4][3] * pos[1];
                w = w + raw[5][3] * pos[2];
                w = w + raw[6][3];
                v[0] = pos;
                v[0][3] = (float)j;
                v[1] = vfix(p[n + j]);
                v[2] = vfix(p[2 * n + j]);
                v[3] = vfix(p[3 * n + j]);
                v[3][3] = w == 0 ? bitsf((fbits(w) & 0x80000000u) | 0x7f7fffffu) : 1.0f / w;
            }
            at += 1 + 4 * n;
        }
        base = at;
    }
    for (i = vertices - last > 4 ? vertices - 4 : last; i < vertices; i++) {
        v4 p = raw[18 + 4 * i];
        v4 plane = stage_xyz(raw[14], raw[15], raw[16], p) + raw[17];
        clip = (clip << 6) | clip_finite(plane);
    }
    *clipp = clip;
    /* Match the consumed counters in THIRD, including in the sparse input. */
    for (g = 0; g < groups; g++)
        QWU(group_at[g])[0] = 0;
    QWU(0)[0] = 0;
    __builtin_memcpy((char *)raw + 12, &vertices, 4);
    cell->qwc = 18 + vertices * 4;
    cell->count = rows;
    return 1;
}

static void draw_cell(gpu_cell *cell, const void *name, u32 size)
{
    r_skin_cell((__UINTPTR_TYPE__)name, size, cell->data, cell->qwc, &cell->list, cell->count);
}

static int gpu_third(const void *name, u32 size, u32 *clipp)
{
    static gpu_cell cell;
    if (!prepare_cell(&cell, clipp)) return 0;
    draw_cell(&cell, name, size);
    return 1;
}
#endif

/* Lit, textured stage geometry. Express one complete vertex at a time, so a
   four-corner ground cell needs four projections, without a fifth throwaway
   projection in the last iteration. The group header and run flags are raw
   words. In particular, STQ.w carries the original flags even for NaN patterns. */
static u32 third(u32 *out, u32 room, u32 *clipp)
{
    const v4 zero = { 0, 0, 0, 0 };
    v4 m[17], fog, limit;
    u32 groups, base = 1, written = 0, clip = 0;
    int i;
    if (!third_valid())
        return 0;
    for (i = 1; i <= 16; i++)
        if (i != 8)
            m[i] = vfix(rd(i));
    fog = vfix(rd(30));
    limit = vfix(B(((v4){ rd_I(), 0, 0, 0 }), 0));
    groups = QWU(0)[0] & 0xffff;
    while (groups) {
        u32 sets = QWU(base)[0] & 0xffff, at = base + 4;
        if (written + 4 > room)
            return 0;
        __builtin_memcpy(out + written * 4, QWU(base + 1), 48);
        written += 3;
        while (sets) {
            u32 n = QWU(at)[0], flags = QWU(at)[3], j;
            const v4u *pos = (const v4u *)QWU(at + 1);
            const v4u *norm = pos + n, *colour = norm + n, *uv = colour + n;
            if (written + 1 + 3 * n + 4 > room)
                return 0;
            __builtin_memcpy(out + written * 4, QWU(at), 16);
            written++;
            clip = 0;
            for (j = 0; j < n; j++) {
                v4 p = vfix(pos[j]), normal = vfix(norm[j]), rgb = vfix(colour[j]), tex = vfix(uv[j]);
                v4 screen = stage_xyz(m[1], m[2], m[3], p) + m[4];
                v4 light = __builtin_ia32_maxps(stage_xyz(m[5], m[6], m[7], normal), zero);
                v4 lit = stage_xyz(m[9], m[10], m[11], light) + m[12];
                v4 plane_pos = stage_xyz(m[13], m[14], m[15], p) + m[16];
                v4 rgba = rgb * lit, xyzf, stq;
                /* The reciprocal and its float conversion both truncate toward
                   zero, so a single DIVSS gives the same bits for nonzero W. */
                float q = screen[3] == 0 ? bitsf((fbits(screen[3]) & 0x80000000u) | 0x7f7fffffu)
                                         : 1.0f / screen[3];
                u32 *v = out + written * 4;
                rgba[3] = fog[0];
                rgba = ftoi_finite(__builtin_ia32_minps(rgba, limit), 1.0f);
                xyzf = screen * q;
                xyzf[3] = fog[2] + fog[3] * q;
                xyzf = lanes(xyzf, __builtin_ia32_maxps(__builtin_ia32_minps(xyzf, limit), zero), 1);
                xyzf = ftoi_finite(xyzf, 16.0f);
                clip = ((clip << 6) & 0xffffffu) | clip_finite(plane_pos);
                stq = tex * q;
                stq[2] = q;
                stq[3] = bitsf(flags);
                __builtin_memcpy(v, &stq, 16);
                __builtin_memcpy(v + 4, &rgba, 16);
                __builtin_memcpy(v + 8, &xyzf, 16);
                if (clip & 0x3ffffu)
                    v[11] = (v[11] + 0x8000u) & 0xffffu;
                written += 3;
            }
            QWU(base)[0] = --sets;
            at += 1 + 4 * n;
        }
        QWU(0)[0] = --groups;
        base = at;
    }
    *clipp = clip;
    return written;
}
#endif

#if __SIZEOF_POINTER__ != 8 || defined(DW2_TEST_THIRD)
/* The original instruction order is also the oracle for the x64 stage test. */
#if __SIZEOF_POINTER__ == 8
static u32 third_reference(u32 *out, u32 room, u32 *clipp)
#else
static u32 third(u32 *out, u32 room, u32 *clipp)
#endif
{
    const v4 f0 = { 0.0f, 0.0f, 0.0f, 1.0f };
    v4 m1, m2, m3, m4, m5, m6, m7, m9, m10, m11, m12, m13, m14, m15, m16, f30, iv, qv;
    v4 f8 = f0, f17 = f0, f18 = f0, f20 = f0, f21 = f0, f24 = f0, f25, f26, f27, f28 = f0, f29 = f0, f31 = f0, acc = f0;
    u32 vi1, vi2, vi3, vi4, vi5, vi6, vi7, vi8, vi9, vi10, vi12, vi13, clip = *clipp, top = 0, k, outn = 0;
    float q = 0;
    if (!third_valid())
        return 0;
    m1 = rd(1); m2 = rd(2); m3 = rd(3); m4 = rd(4); m5 = rd(5); m6 = rd(6); m7 = rd(7);
    m9 = rd(9); m10 = rd(10); m11 = rd(11); m12 = rd(12); m13 = rd(13); m14 = rd(14); m15 = rd(15); m16 = rd(16);
    f30 = rd(30);
    iv = B(((v4){ rd_I(), 0, 0, 0 }), 0);
#define OUT(i) (out + ((i) - 0x106) * 4)
#define STQ(i, x) __builtin_memcpy(OUT(i), &(x), 16)
#define DIVQ() do { \
        double a_ = 1.0, b_ = vu_in(f28[3]); \
        int neg_ = (fbits(f28[3]) & 0x80000000u) != 0; \
        double r_ = b_ == 0 ? (neg_ ? -3.4028234663852886e38 : 3.4028234663852886e38) : a_ / b_; \
        q = vu_out(r_); \
    } while (0)
    vi1 = top;
    vi2 = (vi1 + 0x106) & 0xffff;
    vi8 = (vi1 + 1) & 0xffff;
    for (;;) {                                         /* THIRD_GROUP_LOOP */
        f25 = LDQ(vi8 + 1); f26 = LDQ(vi8 + 2); f27 = LDQ(vi8 + 3);
        vi3 = 3;
        if (vi2 + 4 > 0x106 + room)
            return 0;
        STQ(vi2 + 0, f25); STQ(vi2 + 1, f26); STQ(vi2 + 2, f27);
        vi7 = (vi2 + vi3) & 0xffff;
        vi3 = 4;
        vi6 = (vi3 + vi8) & 0xffff;
        for (;;) {                                     /* THIRD_SETDATA_LOOP */
            vi10 = QWU(vi6)[0] & 0xffff;
            vi3 = (vi6 + 1) & 0xffff;
            vi12 = vi10;                                /* (the run's count: no end bit to mask off) */
            vi4 = (vi3 + vi12) & 0xffff;
            vi5 = (vi4 + vi12) & 0xffff;
            f8 = LDQ(vi4); vi4 = (vi4 + 1) & 0xffff;
            f17 = LDQ(vi3); vi3 = (vi3 + 1) & 0xffff;
            f20 = LDQ(vi6);
            vi13 = 0x8000;
            acc = vmul(m5, B(f8, 0));
            acc = vmadd(acc, m6, B(f8, 1));
            vi6 = (vi5 + vi12) & 0xffff;
            f29 = vmadd(acc, m7, B(f8, 2));
            STQ(vi7, f20); vi7 = (vi7 + 1) & 0xffff;
            acc = vmul(m1, B(f17, 0));
            acc = vmadd(acc, m2, B(f17, 1));
            acc = vmadd(acc, m3, B(f17, 2));
            f28 = vmadd(acc, m4, B(f0, 3));
            clip = 0;
            f8 = vmax(f29, B(f0, 0));
            DIVQ();
            for (;;) {                                 /* THIRD_LOOP */
                v4 t;
                acc = vmul(m9, B(f8, 0));
                acc = vmadd(acc, m10, B(f8, 1));
                acc = vmadd(acc, m11, B(f8, 2));
                f21[3] = f30[0];                                                  /* mr32.w vf21, vf30 */
                f8 = vmadd(acc, m12, B(f0, 3));
                f21 = lanes(f21, LDQ(vi5), 14); vi5 = (vi5 + 1) & 0xffff;         /* lqi.xyz */
                qv = B(((v4){ q, 0, 0, 0 }), 0);
                acc = lanes(acc, vmul(f0, B(f30, 2)), 1);                         /* mula.w ACC, vf00, vf30z */
                f28 = lanes(f28, vmadd(acc, f30, qv), 1);                         /* madd.w vf28, vf30, Q */
                f31 = lanes(f31, vmul(f28, qv), 14);                              /* mul.xyz vf31, vf28, Q */
                f21 = lanes(f21, vmul(f21, f8), 14);                              /* mul.xyz vf21, vf21, vf08 */
                acc = vmul(m13, B(f17, 0));
                f20[2] = f0[3];                                                   /* mr32.z vf20, vf00 */
                acc = vmadd(acc, m14, B(f17, 1));
                f20 = lanes(f20, LDQ(vi6), 12); vi6 = (vi6 + 1) & 0xffff;         /* lqi.xy */
                f31 = lanes(f31, vmin(f28, iv), 1);                               /* mini.w vf31, vf28, I */
                f21 = vmin(f21, iv);
                acc = vmadd(acc, m15, B(f17, 2));
                f24 = vmadd(acc, m16, B(f0, 3));
                f17 = LDQ(vi3); vi3 = (vi3 + 1) & 0xffff;
                f31 = lanes(f31, vmax(f31, B(f0, 0)), 1);                         /* max.w vf31, vf31, vf00x */
                f21 = ftoi_lanes(f21, 1.0);
                f8 = LDQ(vi4); vi4 = (vi4 + 1) & 0xffff;
                acc = vmul(m5, B(f8, 0));
                acc = vmadd(acc, m6, B(f8, 1));
                f18 = ftoi_lanes(f31, 16.0);
                {                                                                 /* clipw.xyz vf24, vf24 */
                    double wv = vu_in(f24[3]), ww = wv < 0 ? -wv : wv;
                    double x = vu_in(f24[0]), y = vu_in(f24[1]), z = vu_in(f24[2]);
                    u32 c = (clip << 6) & 0xffffffu;
                    if (x > ww) c |= 1; if (x < -ww) c |= 2;
                    if (y > ww) c |= 4; if (y < -ww) c |= 8;
                    if (z > ww) c |= 16; if (z < -ww) c |= 32;
                    clip = c;
                }
                vi7 = (vi7 + 3) & 0xffff;
                f29 = vmadd(acc, m7, B(f8, 2));
                STQ(vi7 - 2, f21);
                acc = vmul(m1, B(f17, 0));
                acc = vmadd(acc, m2, B(f17, 1));
                vi2 = fbits(f18[3]) & 0xffff;                                     /* mtir vi02, vf18w */
                acc = vmadd(acc, m3, B(f17, 2));
                STQ(vi7 - 1, f18);
                f28 = vmadd(acc, m4, B(f0, 3));
                vi12 = (vi12 - 1) & 0xffff;
                t = vmul(f20, qv);                                                /* mul.xyz vf20, vf20, Q */
                f20 = lanes(f20, t, 14);
                vi1 = (clip & 0x3ffff) != 0;                                      /* fcand vi01, 0x3ffff */
                f8 = vmax(f29, B(f0, 0));
                vi9 = (vi2 + vi13) & 0xffff;
                k = vi1 != 0;
                DIVQ();
                if (k)
                    OUT(vi7 - 1)[3] = vi9;                                        /* isw.w vi09, -1(vi07) */
                k = vi12 != 0;
                STQ(vi7 - 3, f20);
                if (vi7 + 4 > 0x106 + room)
                    return 0;
                if (!k)
                    break;
            }
            vi1 = QWU(vi8)[0] & 0xffff;
            vi3 = top;
            vi4 = QWU(vi3)[0] & 0xffff;
            vi1 = (vi1 - 1) & 0xffff;
            QWU(vi8)[0] = vi1;
            k = (short)vi1 > 0;
            vi4 = (vi4 - 1) & 0xffff;
            if (!k)
                break;
        }
        vi2 = vi7;
        vi8 = vi6;
        QWU(top)[0] = vi4;
        if (!((short)vi4 > 0))
            break;
    }
    outn = vi7 - 0x106;
    *clipp = clip;
#undef OUT
#undef STQ
#undef DIVQ
    return outn;
}
#endif

/* ---------------------------------------------------------------- the briefing map: Stage_base_code

   draw_briefing_stage and draw_briefing_object (the map of the briefing and of the pause screen) send
   init_env_packet's set-up with MSCAL 0x380 (PRE_CALC_: MulMatrix, then it stops at START) and then the map's blocks
   straight from the file: STCYCL 4,4, UNPACK of a group count, per group a header (the set count in .x; when .y is
   not 0, a GIF tag and two A+D writes follow) and per set a GIF tag, V3 positions, normals and colours, then MSCNT.
   Here each block's reference becomes a VIF MARK; at the MARK each MSCNT segment of the block is laid out as the
   program sees it at TOP and Stage_base_code's arithmetic runs in C (the same rules as THIRD above): the screen
   position through vf01-04 with Q = 1 / w, the light vf05-07 . normal (not below 0), the colour (vf09-12 x light)
   times the vertex colour, not above I, the alpha vf30.x, the fog vf30.z + vf30.w Q clamped to 0..I, and the ADC bit
   when any of the last three vertices' clip flags (vf13-16 x position against its own w; the flags carried on from
   the block before, as the vector unit's are) is set. The block itself still goes into the VIF, each MSCNT turned
   into a MARK that only flips the double buffer, for the vector unit's memory as the stream would leave it. */

/* (1024 until 2026-12-09: the stage's objects in view with NO FOG, and the items and banners with EVERY UNIT DRAWN,
   took up to 1940 a frame, and the blocks past the 1024th were not drawn: fences, gates and trees went missing. The
   index's low 11 bits are in the MARK's place, the rest above bit 16 of the job's word: r_list_job keeps all 32.) */
#define BJOBS 16384
#define BJOB_MARK(s, k) (0x4800u | (u32)(s) << 12 | ((u32)(k) & 0x7ff) | ((u32)(k) >> 11) << 16)
#define BJOB_INDEX(imm) ((int)(((imm) & 0x7ff) | ((imm) >> 16) << 11))
typedef struct { const u32 *data; u32 qwc; } bjob;
static bjob (*bjobs)[BJOBS];

/* draw_briefing_stage, draw_briefing_object, draw_general_object_one and the other stage drawers (PC guard): in
   place of sceVif1PkRef(pk, data, qwc, 0, 0, 0) of a block of the stage's file; 1 if the MARK went into the packet,
   0 if the reference should be made as before */
int dw2_native_ref(void *pk, const void *data, unsigned int qwc)
{
    int s, k;
    if (!qwc || qwc > OUT_QW)
        return 0;
    s = slot_now();
    if (!bjobs)
        bjobs = dw2_big_alloc(SLOTS * sizeof *bjobs);
    if (nbjobs[s] >= BJOBS) {
        static u32 full;
        never(&full, "a frame with more blocks than its table holds", qwc, frames);
        return 0;
    }
    /* Water and animated objects can change before the render thread
       reaches their marks. Never retain a live pointer on page overflow. */
    u32 *copy = snap_reserve(s, qwc);
    if (!copy) return 0;
    __builtin_memcpy(copy, data, qwc * 16);
    k = nbjobs[s]++;
    bjobs[s][k].data = copy;
    bjobs[s][k].qwc = qwc;
    r_list_job(pk, BJOB_MARK(s, k));
    return 1;
}

/* one MSCNT segment (the seg-th) of a block from word *at: the image at TOP in in_mem; 1 at an MSCNT (*at after it), 2 at the
   block's end without one, 0 another shape */
static int lay_segment(const u32 *w, u32 nw, u32 *at)
{
    u32 i = *at;
    int any = 0;
    clear_input(0);
    while (i < nw) {
        u32 code = w[i], cmd = (code >> 24) & 0x7f, n = (code >> 16) & 0xff, a = code & 0x3ff, k;
        if (cmd == 0) {                              /* NOP */
            i++;
            continue;
        }
        if (cmd == 0x01) {                           /* STCYCL: CL = WL only (the writes are then contiguous) */
            if ((code & 0xff) != ((code >> 8) & 0xff) || !(code & 0xff))
                return 0;
            i++;
            continue;
        }
        if (cmd == 0x17) {                           /* MSCNT */
            *at = i + 1;
            return any ? 1 : 0;
        }
        if (!(code & 0x8000))
            return 0;
        if (!n)
            n = 256;
        if (cmd == 0x6c) {
            if (a + n > IN_QW || i + 1 + n * 4 > nw)
                return 0;
            __builtin_memcpy(in_mem + a * 4, w + i + 1, n * 16);
            i += 1 + n * 4;
        } else if (cmd == 0x68) {
            if (a + n > IN_QW || i + 1 + n * 3 > nw)
                return 0;
            for (k = 0; k < n; k++)
                __builtin_memcpy(in_mem + (a + k) * 4, w + i + 1 + k * 3, 12);
            i += 1 + n * 3;
        } else if (cmd == 0x64) {
            if (a + n > IN_QW || i + 1 + n * 2 > nw)
                return 0;
            for (k = 0; k < n; k++)
                __builtin_memcpy(in_mem + (a + k) * 4, w + i + 1 + k * 2, 8);
            i += 1 + n * 2;
        } else
            return 0;
        if (a + n > in_written)
            in_written = a + n;
        any = 1;
    }
    *at = i;
    return 2;
}

/* a GIF tag a file holds in its data (the stage file's blocks: a group's A+D tag before its two pairs, a set's
   vertices' tag; the models' prim packets: the batch's tag at TOP) read into the run (dw2_run) that takes its place
   in the program's input, as the game's own data holds them; 0 if of a kind the programs' output has no run for (not
   drawn: logged). A run already (the game's data under its PC guard: its second word a run's kind, where a tag's bits
   32-45 are zero) is left as it is. */
static int file_run(u32 *q)
{
    unsigned long long lo = q[0] | (unsigned long long)q[1] << 32;
    u32 nloop = (u32)lo & 0x7fff, pre = (u32)(lo >> 46) & 1, prim = (u32)(lo >> 47) & 0x7ff;
    u32 flg = (u32)(lo >> 58) & 3, nreg = (u32)(lo >> 60) & 15, end = (u32)(lo >> 15) & 1, kind;
    dw2_run *r = (dw2_run *)q;
    if (r->kind >= DW2_RUN_PAIRS && r->kind <= DW2_RUN_COLOURED_PRIM)
        return 1;
    if (!nloop && !pre)
        kind = DW2_RUN_PAIRS;                                         /* (nothing: an empty run) */
    else if (flg)
        return 0;
    else if (nreg == 1 && (q[2] & 15) == 0xe)
        kind = DW2_RUN_PAIRS;                                         /* A+D */
    else if (nreg == 3 && (q[2] & 0xfff) == 0x412)
        kind = pre ? DW2_RUN_VERTICES_PRIM : DW2_RUN_VERTICES;        /* ST, RGBAQ, XYZF2 */
    else if (nreg == 2 && (q[2] & 0xff) == 0x41)
        kind = pre ? DW2_RUN_COLOURED_PRIM : DW2_RUN_COLOURED;        /* RGBAQ, XYZF2 */
    else
        return 0;
    r->flags = (q[3] & DW2_RUN_LIST) | (end ? DW2_RUN_LAST : 0);   /* (the stage sets' list bit: in the tag's fourth
                                                                       word, past its NREG registers) */
    r->count = nloop;
    r->kind = kind;
    r->prim = pre ? prim : 0;
    return 1;
}

/* Even an empty tag in a gap can become a run. Other input writes by the
   drawing programs only update headers that already have a nonzero count. */
static int stage_file_run(u32 at)
{
    if (at >= in_written)
        in_written = at + 1;
    return file_run(QWU(at));
}

/* the tags of one MSCNT segment laid out in in_mem (lay_segment) read into runs, by the layout the program `prog`
   reads: per group a set count (and for Stage_base_code, when its .y is not 0, otherwise always) three header
   quadwords, per set its tag and three (Stage_base_code) or four arrays of its vertex count; 0 another shape */
static int file_runs(int prog)
{
    u32 groups = QWU(0)[0] & 0xffffu, base = 1, g;
    if (!groups || groups > 0x7fff)
        return 0;
    for (g = 0; g < groups; g++) {
        u32 sets, s, t, head;
        if (base + 4 > IN_QW)
            return 0;
        sets = QWU(base)[0] & 0xffffu;
        head = prog != DW2_STAGE_BASE || (QWU(base)[1] & 0xffffu);
        if (!sets || sets > 0x7fff || (head && !stage_file_run(base + 1)))
            return 0;
        t = base + (head ? 4 : 1);
        for (s = 0; s < sets; s++) {
            u32 nv;
            if (t >= IN_QW || !stage_file_run(t))
                return 0;
            nv = ((const dw2_run *)QWU(t))->count;
            t += 1 + (prog == DW2_STAGE_BASE ? 3 : 4) * nv;
        }
        base = t;
    }
    return 1;
}

/* Stage_base_code from START on in_mem (TOP 0), its GS packet at out (room quadwords); the quadwords written, 0 if
   it cannot be done here. *clipp: the clip flags, in and out. */
static u32 base_code(u32 *out, u32 room, u32 *clipp)
{
    const v4 f0 = { 0.0f, 0.0f, 0.0f, 1.0f };
    v4 m1, m2, m3, m4, m5, m6, m7, m9, m10, m11, m12, m13, m14, m15, m16, f30, iv, qv;
    v4 f8, f17, f18 = f0, f19 = f0, f20 = f0, f24, f25, f26, f27 = f0, acc = f0;
    u32 vi1, vi2, vi3, vi4, vi5, vi6, vi7, vi8, vi9, vi10, vi13, clip = *clipp, top = 0, k;
    float q = 0;
    {   /* the shape: every count above 0, the data below the output area */
        u32 groups = QWU(top)[0] & 0xffffu, base = top + 1, g;
        if (!groups || groups > 0x7fff)
            return 0;
        for (g = 0; g < groups; g++) {
            u32 sets, s, t;
            if (base + 4 > IN_QW)
                return 0;
            sets = QWU(base)[0] & 0xffffu;
            t = base + ((QWU(base)[1] & 0xffffu) ? 4 : 1);
            if (!sets || sets > 0x7fff)
                return 0;
            for (s = 0; s < sets; s++) {
                u32 nv;
                if (t >= IN_QW)
                    return 0;
                nv = ((const dw2_run *)QWU(t))->count;            /* (a run: dw2_native.h) */
                if (!nv)
                    return 0;
                t += 1 + 3 * nv;
            }
            base = t;
        }
        if (base > 0x106)
            return 0;
    }
    m1 = rd(1); m2 = rd(2); m3 = rd(3); m4 = rd(4); m5 = rd(5); m6 = rd(6); m7 = rd(7);
    m9 = rd(9); m10 = rd(10); m11 = rd(11); m12 = rd(12); m13 = rd(13); m14 = rd(14); m15 = rd(15); m16 = rd(16);
    f30 = rd(30);
    iv = B(((v4){ rd_I(), 0, 0, 0 }), 0);
#define OUT(i) (out + ((i) - 0x106) * 4)
#define STQ(i, x) __builtin_memcpy(OUT(i), &(x), 16)
#define DIVQ(d) do { \
        double b_ = vu_in((d)[3]); \
        int neg_ = (fbits((d)[3]) & 0x80000000u) != 0; \
        q = vu_out(b_ == 0 ? (neg_ ? -3.4028234663852886e38 : 3.4028234663852886e38) : 1.0 / b_); \
    } while (0)
    vi1 = top;
    vi2 = (vi1 + 0x106) & 0xffff;
    vi8 = (vi1 + 1) & 0xffff;
    for (;;) {                                         /* GROUP_LOOP */
        vi1 = QWU(vi8)[1] & 0xffff;                    /* ilw.y */
        f25 = LDQ(vi8 + 1); f26 = LDQ(vi8 + 2); f27 = LDQ(vi8 + 3);
        vi3 = 0;
        if (vi1) {
            vi3 = 3;
            if (vi2 + 3 > 0x106 + room)
                return 0;
            STQ(vi2 + 0, f25); STQ(vi2 + 1, f26); STQ(vi2 + 2, f27);
        }
        vi7 = (vi2 + vi3) & 0xffff;                    /* _00 */
        vi3 = (vi3 + 1) & 0xffff;
        vi6 = (vi3 + vi8) & 0xffff;
        for (;;) {                                     /* SETDATA_LOOP */
            f20 = LDQ(vi6);
            vi10 = QWU(vi6)[0] & 0xffff;
            vi13 = 0x8000;
            if (vi7 + 1 > 0x106 + room)
                return 0;
            STQ(vi7, f20); vi7 = (vi7 + 1) & 0xffff;
            /* (vi10: the run's count, no end bit to mask off) */
            vi3 = (vi6 + 1) & 0xffff;
            vi4 = (vi3 + vi10) & 0xffff;
            f17 = LDQ(vi3); vi3 = (vi3 + 1) & 0xffff;
            vi5 = (vi4 + vi10) & 0xffff;
            f8 = LDQ(vi4); vi4 = (vi4 + 1) & 0xffff;
            vi6 = (vi5 + vi10) & 0xffff;
            acc = vmul(m1, B(f17, 0));
            acc = vmadd(acc, m2, B(f17, 1));
            acc = vmadd(acc, m3, B(f17, 2));
            f24 = vmadd(acc, m4, B(f0, 3));
            acc = vmul(m5, B(f8, 0));
            acc = vmadd(acc, m6, B(f8, 1));
            f25 = vmadd(acc, m7, B(f8, 2));
            DIVQ(f24);
            f25 = vmax(f25, B(f0, 0));
            for (;;) {                                 /* LOOP */
                qv = B(((v4){ q, 0, 0, 0 }), 0);
                acc = lanes(acc, vmul(f0, B(f30, 2)), 1);                         /* mula.w ACC, vf00, vf30z */
                f20 = lanes(f20, vmadd(acc, f30, qv), 1);                         /* madd.w vf20, vf30, Q */
                f20 = lanes(f20, vmul(f24, qv), 14);                              /* mul.xyz vf20, vf24, Q */
                acc = vmul(m9, B(f25, 0));
                f19 = LDQ(vi5); vi5 = (vi5 + 1) & 0xffff;
                acc = vmadd(acc, m10, B(f25, 1));
                acc = vmadd(acc, m11, B(f25, 2));
                f20 = lanes(f20, vmin(f20, iv), 1);                               /* mini.w vf20, vf20, I */
                f26 = vmadd(acc, m12, B(f0, 3));
                acc = vmul(m13, B(f17, 0));
                acc = vmadd(acc, m14, B(f17, 1));
                f20 = lanes(f20, vmax(f20, B(f0, 0)), 1);                         /* max.w vf20, vf20, vf00x */
                f19[3] = f30[0];                                                  /* mr32.w vf19, vf30 */
                f27 = lanes(f27, vmul(f19, f26), 14);                             /* mul.xyz vf27, vf19, vf26 */
                acc = vmadd(acc, m15, B(f17, 2));
                f17 = LDQ(vi3); vi3 = (vi3 + 1) & 0xffff;
                f26 = vmadd(acc, m16, B(f0, 3));
                f8 = LDQ(vi4); vi4 = (vi4 + 1) & 0xffff;
                f18 = ftoi_lanes(f20, 16.0);
                f19 = lanes(f19, vmin(f27, iv), 14);                              /* mini.xyz vf19, vf27, I */
                acc = vmul(m1, B(f17, 0));
                {                                                                 /* clipw.xyz vf26, vf26 */
                    double wv = vu_in(f26[3]), ww = wv < 0 ? -wv : wv;
                    double x = vu_in(f26[0]), y = vu_in(f26[1]), z = vu_in(f26[2]);
                    u32 c = (clip << 6) & 0xffffffu;
                    if (x > ww) c |= 1; if (x < -ww) c |= 2;
                    if (y > ww) c |= 4; if (y < -ww) c |= 8;
                    if (z > ww) c |= 16; if (z < -ww) c |= 32;
                    clip = c;
                }
                acc = vmadd(acc, m2, B(f17, 1));
                if (vi7 + 2 > 0x106 + room)
                    return 0;
                STQ(vi7 + 1, f18);
                f19 = ftoi_lanes(f19, 1.0);
                vi2 = fbits(f18[3]) & 0xffff;                                     /* mtir vi02, vf18w */
                acc = vmadd(acc, m3, B(f17, 2));
                vi10 = (vi10 - 1) & 0xffff;
                f24 = vmadd(acc, m4, B(f0, 3));
                vi1 = (clip & 0x3ffff) != 0;                                      /* fcand vi01, 0x3ffff */
                acc = vmul(m5, B(f8, 0));
                k = vi1 != 0;
                acc = vmadd(acc, m6, B(f8, 1));
                STQ(vi7, f19);
                if (k) {
                    vi9 = (vi2 + vi13) & 0xffff;
                    OUT(vi7 + 1)[3] = vi9;                                        /* isw.w vi09, 1(vi07) */
                }
                f25 = vmadd(acc, m7, B(f8, 2));                                   /* NOTEX_03 */
                DIVQ(f24);
                vi7 = (vi7 + 2) & 0xffff;
                k = vi10 != 0;
                f25 = vmax(f25, B(f0, 0));
                if (!k)
                    break;
            }
            vi1 = QWU(vi8)[0] & 0xffff;
            vi3 = top;
            vi4 = QWU(vi3)[0] & 0xffff;
            vi1 = (vi1 - 1) & 0xffff;
            QWU(vi8)[0] = (QWU(vi8)[0] & 0xffff0000u) | vi1;
            vi4 = (vi4 - 1) & 0xffff;
            if (!((short)vi1 > 0))
                break;
        }
        vi2 = vi7;
        vi8 = vi6;
        QWU(top)[0] = (QWU(top)[0] & 0xffff0000u) | vi4;
        if (!((short)vi4 > 0))
            break;
    }
#undef OUT
#undef STQ
#undef DIVQ
    *clipp = clip;
    return vi7 - 0x106;
}

static u32 *bcopy_mem;

/* ---------------------------------------------------------------- Stage_base_code2 (SECOND) and its clipper

   SECOND draws what init_env_packet mode 1 sets up (objects near the camera): THIRD's lighting and fog, the vertices
   as a strip or, when the set's GIF tag .w has bit 1, a triangle list, and a triangle with a vertex outside the
   clip volume (vf13-16) handed to the clipper: rejected (the ADC bit) when a vertex is beyond the far plane or all
   three lie outside one plane, else drawn by SCISSOR (PUSHTRIANGLE grows it by 1% around its centre; Sutherland-
   Hodgman against z-, x-, x+, y-, y+ with colour and texture coordinate interpolated; DrawScissorPolygon projects
   it with qw 104-107, set_stage_draw_env's SCRNCLIP2, and kicks it from VU qw 64) and the triangle itself given the
   ADC bit. The clipper works in VU memory below TOP (its polygons at 0x10 and 0x28, its packet at 0x40, a stack at
   0x5c-0x63 saving registers around it): here a memory of its own (`sm_mem`), with the draw environment's
   SCRNCLIP2 at qw 104-107 and Stage_initialize's vertices' run at qw 67 (the polygon's run: only its count is
   written per polygon). Everything else it reads there it has written itself in the same triangle (the grown
   triangle and its closing vertex, each plane's polygon and closing vertex, the stack, the packet's A+D tag), so what
   the vector unit's memory held before does not reach its output. */

typedef struct { v4 f[32]; v4 acc; float q, I; u32 vi[16]; u32 clip; } vregs;
static u32 *sm_mem;                                  /* VU memory qw 0-127, for the clipper */
static int sm_loaded;
static u32 *kick_mem;                                /* the clipper's packets */
static u32 kick_used;
#define KICK_QW 16384
#define KICKS 4096
static const u32 *kick_at[KICKS];
static u32 kick_len[KICKS], nkicks;
static void runs_draw(const u32 *q, u32 n, __UINTPTR_TYPE__ name, u32 size, int stage);

/* the clipper's memory before its first triangle of a batch: the draw environment's projection at qw 104-107 and
   Stage_initialize's GIF tag at qw 67 */
static void sm_ready(void)
{
    __builtin_memcpy(sm_mem + 104 * 4, denv.scrnclip, 64);
    __builtin_memcpy(sm_mem + 67 * 4, &st_qw67, 16);      /* (Stage_initialize's copy of the GIF tag template) */
}

/* the registers a stage drawing program reads that a set-up left (vf01-07, 09-16, vf30, I); the others it writes
   before it reads them */
static void stage_regs(vregs *R, u32 clip)
{
    int k;
    for (k = 1; k <= 16; k++)
        R->f[k] = k == 8 ? R->f[k] : rd(k);
    R->f[30] = rd(30);
    R->f[0] = (v4){ 0.0f, 0.0f, 0.0f, 1.0f };
    R->acc = R->f[0];
    R->I = rd_I();
    R->q = 0;
    R->clip = clip;
    for (k = 0; k < 16; k++)
        R->vi[k] = 0;
}

#define SMQ(a) (*(v4u *)(sm_mem + ((a) & 127) * 4))
static __inline__ v4 vadd(v4 a, v4 b) { return vfix(vfix(a) + vfix(b)); }
static __inline__ v4 vsub(v4 a, v4 b) { return vfix(vfix(a) - vfix(b)); }
static __inline__ v4 mr32(v4 a) { return (v4){ a[1], a[2], a[3], a[0] }; }
static __inline__ v4 itof0(v4 a)
{
    v4 r;
    int i;
    for (i = 0; i < 4; i++)
        r[i] = (float)(int)fbits(a[i]);
    return r;
}
static __inline__ float vu_div(float a, float b)
{
    double av = vu_in(a), bv = vu_in(b);
    int neg = ((fbits(a) ^ fbits(b)) & 0x80000000u) != 0;
    return vu_out(bv == 0 ? (neg ? -3.4028234663852886e38 : 3.4028234663852886e38) : av / bv);
}
static __inline__ u32 clip_bits(v4 p)
{
#if __SIZEOF_POINTER__ == 8
    return clip_finite(vfix(p));
#else
    double wv = vu_in(p[3]), ww = wv < 0 ? -wv : wv;
    double x = vu_in(p[0]), y = vu_in(p[1]), z = vu_in(p[2]);
    u32 c = 0;
    if (x > ww) c |= 1; if (x < -ww) c |= 2;
    if (y > ww) c |= 4; if (y < -ww) c |= 8;
    if (z > ww) c |= 16; if (z < -ww) c |= 32;
    return c;
#endif
}
#define CLIPW(R, p) ((R)->clip = (((R)->clip << 6) & 0xffffffu) | clip_bits(p))
static const v4 vf0 = { 0.0f, 0.0f, 0.0f, 1.0f };
#define BI(R) B(((v4){ (R)->I, 0, 0, 0 }), 0)
#define BQ(R) B(((v4){ (R)->q, 0, 0, 0 }), 0)

/* the clipper's output in its memory from qw a, its runs (dw2_run) of n quadwords (the program knows how many it
   wrote, where the PS2's XGKICK read tags up to EOP), onto the clipper's list; 0 if full */
static int sm_kick(u32 a, u32 n)
{
    u32 k;
    if (n > 120 || kick_used + n > KICK_QW || nkicks >= KICKS)
        return 0;
    for (k = 0; k < n; k++)
        __builtin_memcpy(kick_mem + (kick_used + k) * 4, sm_mem + ((a + k) & 127) * 4, 16);
    kick_at[nkicks] = kick_mem + kick_used * 4;
    kick_len[nkicks++] = n;
    kick_used += n;
    return 1;
}

static void interpolate(vregs *R)
{
    v4 *f = R->f;
    u32 n;
    f[25] = lanes(f[25], vmul(f[17], B(f[28], 0)), 1);       /* mul.w vf25, vf17, vf28x */
    f[26] = lanes(f[26], vmul(f[21], B(f[28], 0)), 1);
    f[25] = vsub(f[17], B(f[25], 3));
    f[26] = vsub(f[21], B(f[26], 3));
    for (n = R->vi[7]; n; n--) {
        f[25] = mr32(f[25]);
        f[26] = mr32(f[26]);
    }
    f[27] = lanes(f[27], vsub(f[26], f[25]), 14);
    R->q = vu_div(f[25][0], f[27][0]);
    f[29] = lanes(f[29], vadd(vf0, BQ(R)), 8);              /* add.x vf29, vf00, Q */
    f[29][0] = bitsf(fbits(f[29][0]) & 0x7fffffffu);        /* abs.x */
    f[25] = vsub(f[21], f[17]);
    f[26] = vsub(f[22], f[18]);
    f[27] = vsub(f[23], f[19]);
    f[25] = vmul(f[25], B(f[29], 0));
    f[26] = vmul(f[26], B(f[29], 0));
    f[27] = vmul(f[27], B(f[29], 0));
    f[25] = vadd(f[25], f[17]);
    f[26] = vadd(f[26], f[18]);
    f[27] = vadd(f[27], f[19]);
}

static void clip_inter(vregs *R)
{
    v4 *f = R->f;
    u32 *vi = R->vi, c;
    v4 t17 = vadd(f[31], f[21]);
    f[21] = SMQ(vi[8]); vi[8] = (vi[8] + 1) & 0xffff;
    f[18] = vadd(f[31], f[22]);
    f[22] = SMQ(vi[8]); vi[8] = (vi[8] + 1) & 0xffff;
    f[19] = vadd(f[31], f[23]);
    f[23] = SMQ(vi[8]); vi[8] = (vi[8] + 1) & 0xffff;
    f[17] = t17;
    CLIPW(R, f[17]);
    CLIPW(R, f[21]);
    c = R->clip & 0xfff;                                       /* fcget */
    vi[1] = c;
#define PUT(x) do { SMQ(vi[9]) = (x); vi[9] = (vi[9] + 1) & 0xffff; } while (0)
    if (!(c & vi[5])) {                                        /* CUR_IN */
        if (!(c & vi[6])) {
            PUT(f[17]); PUT(f[18]); PUT(f[19]);
            vi[11] = (vi[11] + 1) & 0xffff;
        } else {
            interpolate(R);
            PUT(f[17]); PUT(f[18]); PUT(f[19]); PUT(f[25]); PUT(f[26]); PUT(f[27]);
            vi[11] = (vi[11] + 2) & 0xffff;
        }
    } else if (!(c & vi[6])) {                                 /* CUR_OUT, CO_NEXT_IN */
        interpolate(R);
        PUT(f[25]); PUT(f[26]); PUT(f[27]);
        vi[11] = (vi[11] + 1) & 0xffff;
    }
#undef PUT
}

/* one plane: 1 if a polygon is left */
static int plane(vregs *R, u32 cur, u32 next, u32 rot, u32 src, u32 dst, u32 count, int plus)
{
    v4 *f = R->f;
    u32 *vi = R->vi;
    vi[5] = cur; vi[6] = next; vi[7] = rot; vi[8] = src; vi[9] = dst; vi[10] = count; vi[11] = 0;
    f[28] = lanes(f[28], plus ? vadd(vf0, B(vf0, 3)) : vsub(vf0, B(vf0, 3)), 8);
    f[21] = SMQ(vi[8]); vi[8]++;
    f[22] = SMQ(vi[8]); vi[8]++;
    f[23] = SMQ(vi[8]); vi[8]++;
    do {
        clip_inter(R);
        vi[10] = (vi[10] - 1) & 0xffff;
    } while (vi[10]);
    vi[8] = dst;                                               /* SAVE_LAST_LOOP */
    f[21] = SMQ(vi[8]); f[22] = SMQ(vi[8] + 1); f[23] = SMQ(vi[8] + 2);
    SMQ(vi[9]) = f[21]; vi[9]++;
    SMQ(vi[9]) = f[22]; vi[9]++;
    SMQ(vi[9]) = f[23]; vi[9]++;
    return vi[11] != 0;
}

/* SCISSOR for the triangle f22-f24 (clip space), its colours at out qw -8, -5, -2 from vi07 and its texture
   coordinates at in qw -3..-1 from vi06; 0 if the packet list is full */
static int scissor(vregs *R, const u32 *in, u32 *outq)
{
    v4 *f = R->f;
    u32 *vi = R->vi, nv;
#define INQ(a) (*(const v4u *)(in + (a) * 4))
#define OUTQ(a) (*(const v4u *)(outq + ((a) - 0x106) * 4))
    R->acc = vadd(f[22], f[23]); R->I = 1.0f;                                        /* PUSHTRIANGLE */
    f[28] = vmadd(R->acc, f[24], BI(R)); R->I = bitsf(0x3eaaaaaau);
    f[31] = vmul(f[31], B(vf0, 0)); f[18] = OUTQ(vi[7] - 8);
    f[19] = OUTQ(vi[7] - 5);
    f[20] = OUTQ(vi[7] - 2);
    f[28] = vmul(f[28], BI(R));
    f[18] = itof0(f[18]); vi[3] = vi[8];
    f[19] = itof0(f[19]); vi[8] = 0x10;
    f[20] = itof0(f[20]); vi[9] = 0x28;
    f[25] = vsub(f[22], f[28]);
    f[26] = vsub(f[23], f[28]);
    f[27] = vsub(f[24], f[28]);
    R->acc = vmul(f[28], B(vf0, 3)); R->I = bitsf(0x3f8147aeu);
    f[22] = vmadd(R->acc, f[25], BI(R)); SMQ(0x11) = f[18];
    R->acc = vmul(f[28], B(vf0, 3)); SMQ(0x14) = f[19];
    f[23] = vmadd(R->acc, f[26], BI(R)); SMQ(0x17) = f[20];
    R->acc = vmul(f[28], B(vf0, 3)); SMQ(0x1a) = f[18];
    f[24] = vmadd(R->acc, f[27], BI(R));
    SMQ(0x10) = f[22]; SMQ(0x13) = f[23]; SMQ(0x16) = f[24]; SMQ(0x19) = f[22];
    f[22] = INQ(vi[6] - 3); f[23] = INQ(vi[6] - 2); f[24] = INQ(vi[6] - 1);
    R->I = 255.0f;
    SMQ(0x12) = f[22]; SMQ(0x15) = f[23]; SMQ(0x18) = f[24]; SMQ(0x1b) = f[22];
    if (!plane(R, 0x800, 0x20, 2, 0x10, 0x28, 3, 0) ||
        !plane(R, 0x80, 0x2, 0, 0x28, 0x10, vi[11], 0) ||
        !plane(R, 0x40, 0x1, 0, 0x10, 0x28, vi[11], 1) ||
        !plane(R, 0x200, 0x8, 1, 0x28, 0x10, vi[11], 0) ||
        !plane(R, 0x100, 0x4, 1, 0x10, 0x28, vi[11], 1))
        return 1;
    vi[8] = 0x28; vi[10] = vi[11]; vi[11] = 0;
    {   /* DrawScissorPolygon */
        vi[4] = vi[3];
        f[26] = INQ(vi[4] + 1);
        vi[2] = 0x40;
        vi[11] = 0;                            /* (an empty run of pairs: the PS2 kicked the tag with no loop, ended) */
        SMQ(64) = f[26];
        sm_mem[64 * 4] = vi[11];
        f[17] = SMQ(104); f[18] = SMQ(105); f[19] = SMQ(106);
        if (!sm_kick(0x40, 1))
            return 0;
        f[20] = SMQ(107);
        vi[3] = vi[8];
        f[21] = SMQ(vi[3]);
        vi[7] = vi[2] + 5;
        f[27] = INQ(vi[4] + 2);
        R->acc = vmul(f[17], B(f[21], 0)); f[28] = INQ(vi[4] + 3);
        R->acc = vmadd(R->acc, f[18], B(f[21], 1)); vi[11] = vi[10];   /* (the vertices' run's count: no end bit) */
        R->acc = vmadd(R->acc, f[19], B(f[21], 2)); nv = vi[10];
        f[25] = vmadd(R->acc, f[20], B(f[21], 3)); sm_mem[(vi[2] + 3) * 4] = vi[11];
        vi[11] = 2;
        sm_mem[vi[2] * 4] = vi[11];
        R->q = vu_div(1.0f, f[25][3]);
        SMQ(65) = f[27];
        f[22] = lanes(f[22], vadd(vf0, B(vf0, 3)), 2); SMQ(66) = f[28];
        f[22] = lanes(f[22], SMQ(vi[3] + 2), 12);
        f[27] = SMQ(vi[3] + 1);
        do {                                                                         /* LOOP2 */
            R->acc = lanes(R->acc, vmul(vf0, B(R->f[30], 2)), 1); f[21] = SMQ(vi[3] + 3);
            f[26] = lanes(f[26], vmadd(R->acc, f[30], BQ(R)), 1);
            f[24] = vmul(f[25], BQ(R));
            f[29] = ftoi_lanes(f[27], 1.0);
            f[28] = lanes(f[28], vmul(f[22], BQ(R)), 14);
            f[26] = lanes(f[26], vmin(f[26], BI(R)), 1);
            R->acc = vmul(f[17], B(f[21], 0));
            R->acc = vmadd(R->acc, f[18], B(f[21], 1)); SMQ(vi[7]) = f[29];
            R->acc = vmadd(R->acc, f[19], B(f[21], 2)); SMQ(vi[7] - 1) = f[28];
            f[24] = lanes(f[24], vmax(f[26], B(vf0, 0)), 1);
            f[25] = vmadd(R->acc, f[20], B(f[21], 3)); vi[7] = (vi[7] + 3) & 0xffff;
            vi[3] = (vi[3] + 3) & 0xffff;
            vi[10] = (vi[10] - 1) & 0xffff;
            f[26] = ftoi_lanes(f[24], 16.0);
            f[22] = lanes(f[22], vadd(vf0, B(vf0, 3)), 2); R->q = vu_div(1.0f, f[25][3]);
            f[22] = lanes(f[22], SMQ(vi[3] + 2), 12);
            f[27] = SMQ(vi[3] + 1);
            SMQ(vi[7] - 2) = f[26];
        } while (vi[10]);
        if (!sm_kick(0x40, 3 + 1 + 3 * nv))    /* (the pairs' run and its two, the vertices' run and its vertices) */
            return 0;
    }
    return 1;
#undef INQ
#undef OUTQ
}

static void push_regs(vregs *R)                                 /* PushStackIFRegs, from vi14 = 0x64 */
{
    u32 *vi = R->vi, a;
    vi[14] = (vi[14] - 1) & 0xffff; SMQ(vi[14]) = R->f[17];
    vi[14] = (vi[14] - 1) & 0xffff; SMQ(vi[14]) = R->f[22];
    vi[14] = (vi[14] - 1) & 0xffff; SMQ(vi[14]) = R->f[23];
    vi[14] = (vi[14] - 1) & 0xffff; SMQ(vi[14]) = R->f[24];
    vi[14] = (vi[14] - 1) & 0xffff; SMQ(vi[14]) = R->f[28];
    vi[14] = (vi[14] - 1) & 0xffff; a = (vi[14] & 127) * 4;
    sm_mem[a] = vi[2]; sm_mem[a + 1] = vi[3]; sm_mem[a + 2] = vi[4]; sm_mem[a + 3] = vi[5];
    vi[14] = (vi[14] - 1) & 0xffff; a = (vi[14] & 127) * 4;
    sm_mem[a] = vi[6]; sm_mem[a + 1] = vi[7]; sm_mem[a + 2] = vi[8]; sm_mem[a + 3] = vi[9];
    vi[14] = (vi[14] - 1) & 0xffff; a = (vi[14] & 127) * 4;
    sm_mem[a] = vi[10]; sm_mem[a + 1] = vi[11]; sm_mem[a + 2] = vi[12]; sm_mem[a + 3] = vi[13];
}

static void pop_regs(vregs *R)                                  /* PopStackIFRegs */
{
    u32 *vi = R->vi, a;
    a = (vi[14] & 127) * 4;
    vi[10] = sm_mem[a] & 0xffff; vi[11] = sm_mem[a + 1] & 0xffff; vi[12] = sm_mem[a + 2] & 0xffff; vi[13] = sm_mem[a + 3] & 0xffff;
    vi[14] = (vi[14] + 1) & 0xffff; a = (vi[14] & 127) * 4;
    vi[6] = sm_mem[a] & 0xffff; vi[7] = sm_mem[a + 1] & 0xffff; vi[8] = sm_mem[a + 2] & 0xffff; vi[9] = sm_mem[a + 3] & 0xffff;
    vi[14] = (vi[14] + 1) & 0xffff; a = (vi[14] & 127) * 4;
    vi[2] = sm_mem[a] & 0xffff; vi[3] = sm_mem[a + 1] & 0xffff; vi[4] = sm_mem[a + 2] & 0xffff; vi[5] = sm_mem[a + 3] & 0xffff;
    vi[14] = (vi[14] + 1) & 0xffff;
    R->f[28] = SMQ(vi[14]); vi[14] = (vi[14] + 1) & 0xffff;
    R->f[24] = SMQ(vi[14]); vi[14] = (vi[14] + 1) & 0xffff;
    R->f[23] = SMQ(vi[14]); vi[14] = (vi[14] + 1) & 0xffff;
    R->f[22] = SMQ(vi[14]); vi[14] = (vi[14] + 1) & 0xffff;
    R->f[17] = SMQ(vi[14]); vi[14] = (vi[14] + 1) & 0xffff;
}

/* SECOND from START on in_mem (TOP 0); the main packet at out, the clipper's packets onto the kick list; the main
   packet's quadwords, 0 if not here */
static u32 second(u32 *out, u32 room, u32 *clipp)
{
    static vregs RR;
    vregs *R = &RR;
    v4 *f = R->f;
    u32 *vi = R->vi, top = 0, k;
    {   /* the shape */
        u32 groups = QWU(top)[0] & 0xffffu, base = top + 1, g;
        if (!groups || groups > 0x7fff)
            return 0;
        for (g = 0; g < groups; g++) {
            u32 sets, s, t = base + 4;
            if (base + 4 > IN_QW)
                return 0;
            sets = QWU(base)[0] & 0xffffu;
            if (!sets || sets > 0x7fff)
                return 0;
            for (s = 0; s < sets; s++) {
                u32 nv;
                if (t >= IN_QW)
                    return 0;
                nv = ((const dw2_run *)QWU(t))->count;            /* (a run: dw2_native.h) */
                if (!nv)
                    return 0;
                t += 1 + 4 * nv;
            }
            base = t;
        }
        if (base > 0x106)
            return 0;
    }
    stage_regs(R, *clipp);
#define IQ(a) (*(const v4u *)(in_mem + ((a) & 0xffff) * 4))
#define OUT(i) (out + ((i) - 0x106) * 4)
#define STQ(i, x) __builtin_memcpy(OUT(i), &(x), 16)
#define M(n) f[n]
    vi[1] = top;
    vi[2] = (vi[1] + 0x106) & 0xffff;
    vi[8] = (vi[1] + 1) & 0xffff;
    for (;;) {                                                         /* SECOND_GROUP_LOOP */
        f[25] = IQ(vi[8] + 1); f[26] = IQ(vi[8] + 2); f[27] = IQ(vi[8] + 3);
        vi[3] = 3;
        if (vi[2] + 4 > 0x106 + room)
            return 0;
        STQ(vi[2], f[25]); STQ(vi[2] + 1, f[26]); STQ(vi[2] + 2, f[27]);
        vi[7] = (vi[2] + vi[3]) & 0xffff;
        vi[3] = (vi[3] + 1) & 0xffff;
        vi[6] = (vi[3] + vi[8]) & 0xffff;
        for (;;) {                                                     /* SECOND_SETDATA_LOOP */
            f[22] = vmul(f[22], B(vf0, 0)); vi[12] = QWU(vi[6])[0] & 0xffff;
            f[23] = vmul(f[23], B(vf0, 0)); vi[14] = QWU(vi[6])[3] & 0xffff;
            f[24] = vmul(f[24], B(vf0, 0)); vi[11] = 0x7fff;
            vi[3] = (vi[6] + 1) & 0xffff;
            f[22] = lanes(f[22], vadd(f[22], vf0), 1); vi[2] = 2;
            f[23] = lanes(f[23], vadd(f[23], vf0), 1); vi[2] = vi[14] & vi[2];
            f[24] = lanes(f[24], vadd(f[24], vf0), 1); vi[12] = vi[12] & vi[11];
            vi[13] = 0xffff;
            if (vi[2])
                vi[13] = 3;
            vi[4] = (vi[3] + vi[12]) & 0xffff;                             /* SECOND_STRIP */
            vi[5] = (vi[4] + vi[12]) & 0xffff;
            f[8] = IQ(vi[4]); vi[4] = (vi[4] + 1) & 0xffff;
            f[17] = IQ(vi[3]); vi[3] = (vi[3] + 1) & 0xffff;
            f[20] = IQ(vi[6]);
            vi[6] = (vi[5] + vi[12]) & 0xffff;
            R->acc = vmul(M(5), B(f[8], 0)); R->clip = 0;
            R->acc = vmadd(R->acc, M(6), B(f[8], 1)); f[30][1] = bitsf((u32)(int)(short)vi[13]);
            f[29] = vmadd(R->acc, M(7), B(f[8], 2));
            if (vi[7] + 1 > 0x106 + room)
                return 0;
            STQ(vi[7], f[20]); vi[7] = (vi[7] + 1) & 0xffff;
            R->acc = vmul(M(1), B(f[17], 0)); vi[11] = 0xfffe;
            R->acc = vmadd(R->acc, M(2), B(f[17], 1)); vi[10] = 0xfffe;
            R->acc = vmadd(R->acc, M(3), B(f[17], 2)); vi[9] = 0xfffe;
            f[8] = vmax(f[29], B(vf0, 0));
            f[28] = vmadd(R->acc, M(4), B(vf0, 3));
            for (;;) {                                                     /* SECOND_LOOP */
                R->acc = vmul(M(9), B(f[8], 0));
                R->acc = vmadd(R->acc, M(10), B(f[8], 1)); R->q = vu_div(1.0f, f[28][3]);
                R->acc = vmadd(R->acc, M(11), B(f[8], 2)); f[21][3] = f[30][0];
                f[8] = vmadd(R->acc, M(12), B(vf0, 3)); f[21] = lanes(f[21], IQ(vi[5]), 14); vi[5] = (vi[5] + 1) & 0xffff;
                R->acc = vmul(M(13), B(f[17], 0)); f[22] = f[23];
                R->acc = vmadd(R->acc, M(14), B(f[17], 1)); f[23] = f[24];
                R->acc = vmadd(R->acc, M(15), B(f[17], 2));
                f[24] = vmadd(R->acc, M(16), B(vf0, 3));
                R->acc = lanes(R->acc, vmul(vf0, B(f[30], 2)), 1); f[20][2] = vf0[3];
                f[28] = lanes(f[28], vmadd(R->acc, f[30], BQ(R)), 1); f[20] = lanes(f[20], IQ(vi[6]), 12); vi[6] = (vi[6] + 1) & 0xffff;
                f[31] = lanes(f[31], vmul(f[28], BQ(R)), 14);
                f[21] = lanes(f[21], vmul(f[21], f[8]), 14);
                CLIPW(R, f[22]);
                f[31] = lanes(f[31], vmin(f[28], BI(R)), 1); f[8] = IQ(vi[4]); vi[4] = (vi[4] + 1) & 0xffff;
                CLIPW(R, f[23]); vi[9] = vi[10];
                CLIPW(R, f[24]); vi[10] = vi[11];
                f[21] = vmin(f[21], BI(R));
                f[20] = lanes(f[20], vmul(f[20], BQ(R)), 14); f[17] = IQ(vi[3]); vi[3] = (vi[3] + 1) & 0xffff;
                f[31] = lanes(f[31], vmax(f[31], B(vf0, 0)), 1);
                R->acc = vmul(M(5), B(f[8], 0)); vi[1] = (R->clip & 0x3f) != 0;
                f[21] = ftoi_lanes(f[21], 1.0); vi[11] = vi[1];
                R->acc = vmadd(R->acc, M(6), B(f[8], 1));
                f[29] = vmadd(R->acc, M(7), B(f[8], 2));
                if (vi[7] + 3 > 0x106 + room)
                    return 0;
                R->acc = vmul(M(1), B(f[17], 0)); STQ(vi[7], f[20]);
                f[18] = ftoi_lanes(f[31], 16.0); STQ(vi[7] + 1, f[21]);
                R->acc = vmadd(R->acc, M(2), B(f[17], 1)); vi[13] = (vi[13] - 1) & 0xffff;
                R->acc = vmadd(R->acc, M(3), B(f[17], 2)); STQ(vi[7] + 2, f[18]);
                f[28] = vmadd(R->acc, M(4), B(vf0, 3)); k = (short)vi[13] > 0;
                f[8] = vmax(f[29], B(vf0, 0)); vi[7] = (vi[7] + 3) & 0xffff;
                if (!k) {                                                  /* SECOND_CHECK */
                    vi[9] = (vi[9] + vi[10]) & 0xffff;
                    vi[9] = (vi[9] + vi[11]) & 0xffff;
                    vi[13] = fbits(f[30][1]) & 0xffff;
                    k = (short)vi[9] > 0;
                    vi[2] = fbits(f[18][3]) & 0xffff;
                    if (k) {                                               /* SECOND_XYZ3 */
                        u32 c = R->clip;
                        int only = (c & 0x010410u) || ((c | 0xfdf7dfu) & 0xffffffu) == 0xffffffu ||
                                   ((c | 0xff7df7u) & 0xffffffu) == 0xffffffu || ((c | 0xffbefbu) & 0xffffffu) == 0xffffffu ||
                                   ((c | 0xffdf7du) & 0xffffffu) == 0xffffffu;
                        if (!only) {
                            int last = ((c | 0xffefbeu) & 0xffffffu) == 0xffffffu;
                            QWU(vi[8])[3] = vi[14];                        /* isw.w vi14, 0(vi08) */
                            if (!last) {
                                if (!sm_loaded) {
                                    sm_ready();
                                    sm_loaded = 1;
                                }
                                vi[14] = 0x64;
                                push_regs(R);
                                if (!scissor(R, in_mem, out))
                                    return 0;
                                pop_regs(R);
                                vi[14] = QWU(vi[8])[3] & 0xffff;
                            }
                        }
                        vi[1] = (vi[2] + 0x7fff) & 0xffff;                 /* SECOND_XYZ3_ONLY */
                        vi[1] = (vi[1] + 1) & 0xffff;
                        OUT(vi[7] - 1)[3] = vi[1];
                    }
                }
                vi[12] = (vi[12] - 1) & 0xffff;                            /* SECOND_XYZ2 */
                k = vi[12] != 0;
                vi[1] = QWU(vi[8])[0] & 0xffff;
                if (!k)
                    break;
            }
            vi[3] = top;
            vi[4] = QWU(vi[3])[0] & 0xffff;
            vi[1] = (vi[1] - 1) & 0xffff;
            QWU(vi[8])[0] = vi[1];
            k = (short)vi[1] > 0;
            vi[4] = (vi[4] - 1) & 0xffff;
            if (!k)
                break;
        }
        vi[2] = vi[7];
        vi[8] = vi[6];
        QWU(vi[3])[0] = vi[4];
        k = (short)vi[4] > 0;
        vi[1] = 0x106;
        if (!k)
            break;
    }
#undef IQ
#undef OUT
#undef STQ
#undef M
    *clipp = R->clip;
    return vi[7] - 0x106;
}

/* the shape SECOND, FIRST and FOURTH read: per group a set count and three header quadwords, per set a GIF tag and
   four arrays of the vertex count (positions, normals, colours, texture coordinates); the data below the output */
static int shape4(void)
{
    u32 groups = QWU(0)[0] & 0xffffu, base = 1, g;
    if (!groups || groups > 0x7fff)
        return 0;
    for (g = 0; g < groups; g++) {
        u32 sets, s, t = base + 4;
        if (base + 4 > IN_QW)
            return 0;
        sets = QWU(base)[0] & 0xffffu;
        if (!sets || sets > 0x7fff)
            return 0;
        for (s = 0; s < sets; s++) {
            u32 nv;
            if (t >= IN_QW)
                return 0;
            nv = ((const dw2_run *)QWU(t))->count;            /* (a run: dw2_native.h) */
            if (!nv)
                return 0;
            t += 1 + 4 * nv;
        }
        base = t;
    }
    return base <= 0x106;
}

/* Stage_base_code1 (FIRST): pre-lit (the vertex colour as it is, the alpha vf30.x), textured, fogged, with the
   clipper of SECOND. As second(). */
static u32 first(u32 *out, u32 room, u32 *clipp)
{
    static vregs RR;
    vregs *R = &RR;
    v4 *f = R->f;
    u32 *vi = R->vi, top = 0, k;
    if (!shape4())
        return 0;
    stage_regs(R, *clipp);
#define IQ(a) (*(const v4u *)(in_mem + ((a) & 0xffff) * 4))
#define OUT(i) (out + ((i) - 0x106) * 4)
#define STQ(i, x) __builtin_memcpy(OUT(i), &(x), 16)
#define M(n) f[n]
    vi[1] = top;
    vi[2] = (vi[1] + 0x106) & 0xffff;
    vi[8] = (vi[1] + 1) & 0xffff;
    for (;;) {                                                         /* FIRST_GROUP_LOOP */
        f[25] = IQ(vi[8] + 1); f[26] = IQ(vi[8] + 2); f[27] = IQ(vi[8] + 3);
        vi[3] = 3;
        if (vi[2] + 4 > 0x106 + room)
            return 0;
        STQ(vi[2], f[25]); STQ(vi[2] + 1, f[26]); STQ(vi[2] + 2, f[27]);
        vi[7] = (vi[2] + vi[3]) & 0xffff;
        vi[3] = (vi[3] + 1) & 0xffff;
        vi[6] = (vi[3] + vi[8]) & 0xffff;
        for (;;) {                                                     /* FIRST_SETDATA_LOOP */
            f[22] = vmul(f[22], B(vf0, 0)); vi[12] = QWU(vi[6])[0] & 0xffff;
            f[23] = vmul(f[23], B(vf0, 0)); vi[14] = QWU(vi[6])[3] & 0xffff;
            f[24] = vmul(f[24], B(vf0, 0)); vi[11] = 0x7fff;
            vi[3] = (vi[6] + 1) & 0xffff;
            f[22] = lanes(f[22], vadd(f[22], vf0), 1); vi[2] = 2;
            f[23] = lanes(f[23], vadd(f[23], vf0), 1); vi[2] = vi[14] & vi[2];
            f[24] = lanes(f[24], vadd(f[24], vf0), 1); vi[12] = vi[12] & vi[11];
            vi[13] = 0xffff;
            if (vi[2])
                vi[13] = 3;
            vi[4] = (vi[3] + vi[12]) & 0xffff;                             /* FIRST_STRIP */
            f[17] = IQ(vi[3]); vi[3] = (vi[3] + 1) & 0xffff;
            vi[5] = (vi[4] + vi[12]) & 0xffff;
            f[29] = IQ(vi[6]);
            vi[11] = 0xfffe;
            R->acc = vmul(M(1), B(f[17], 0)); vi[9] = 0xfffe;
            R->acc = vmadd(R->acc, M(2), B(f[17], 1)); f[30][1] = bitsf((u32)(int)(short)vi[13]);
            R->acc = vmadd(R->acc, M(3), B(f[17], 2));
            if (vi[7] + 1 > 0x106 + room)
                return 0;
            STQ(vi[7], f[29]); vi[7] = (vi[7] + 1) & 0xffff;
            f[28] = vmadd(R->acc, M(4), B(vf0, 3)); vi[10] = 0xfffe;
            vi[6] = (vi[5] + vi[12]) & 0xffff;
            R->clip = 0;
            R->q = vu_div(1.0f, f[28][3]);
            for (;;) {                                                     /* FIRST_LOOP */
                R->acc = vmul(M(13), B(f[17], 0)); f[22] = f[23];
                R->acc = vmadd(R->acc, M(14), B(f[17], 1)); f[23] = f[24];
                R->acc = vmadd(R->acc, M(15), B(f[17], 2)); f[21][2] = vf0[3];
                f[24] = vmadd(R->acc, M(16), B(vf0, 3)); f[21] = lanes(f[21], IQ(vi[6]), 12); vi[6] = (vi[6] + 1) & 0xffff;
                R->acc = lanes(R->acc, vmul(vf0, B(f[30], 2)), 1); f[17] = IQ(vi[3]); vi[3] = (vi[3] + 1) & 0xffff;
                f[28] = lanes(f[28], vmadd(R->acc, f[30], BQ(R)), 1); f[20][3] = f[30][0];
                f[31] = lanes(f[31], vmul(f[28], BQ(R)), 14); f[20] = lanes(f[20], IQ(vi[5]), 14); vi[5] = (vi[5] + 1) & 0xffff;
                f[21] = lanes(f[21], vmul(f[21], BQ(R)), 14);
                R->acc = vmul(M(1), B(f[17], 0));
                f[31] = lanes(f[31], vmin(f[28], BI(R)), 1);
                CLIPW(R, f[22]); f[8] = IQ(vi[4]); vi[4] = (vi[4] + 1) & 0xffff;
                CLIPW(R, f[23]); vi[7] = (vi[7] + 3) & 0xffff;
                if (vi[7] > 0x106 + room)
                    return 0;
                CLIPW(R, f[24]); STQ(vi[7] - 3, f[21]);
                f[31] = lanes(f[31], vmax(f[31], B(vf0, 0)), 1); vi[12] = (vi[12] - 1) & 0xffff;
                f[20] = ftoi_lanes(f[20], 1.0); vi[9] = vi[10];
                R->acc = vmadd(R->acc, M(2), B(f[17], 1)); vi[10] = vi[11];
                R->acc = vmadd(R->acc, M(3), B(f[17], 2)); vi[1] = (R->clip & 0x3f) != 0;
                f[18] = ftoi_lanes(f[31], 16.0); vi[11] = vi[1];
                f[28] = vmadd(R->acc, M(4), B(vf0, 3)); vi[13] = (vi[13] - 1) & 0xffff;
                STQ(vi[7] - 2, f[20]);
                k = (short)vi[13] > 0;
                STQ(vi[7] - 1, f[18]);
                if (!k) {                                                  /* FIRST_CHECK */
                    vi[9] = (vi[9] + vi[10]) & 0xffff;
                    vi[9] = (vi[9] + vi[11]) & 0xffff;
                    vi[13] = fbits(f[30][1]) & 0xffff;
                    k = (short)vi[9] > 0;
                    vi[2] = fbits(f[18][3]) & 0xffff;
                    if (k) {                                               /* FIRST_XYZ3 */
                        u32 c = R->clip;
                        int only = (c & 0x010410u) || ((c | 0xfdf7dfu) & 0xffffffu) == 0xffffffu ||
                                   ((c | 0xff7df7u) & 0xffffffu) == 0xffffffu || ((c | 0xffbefbu) & 0xffffffu) == 0xffffffu ||
                                   ((c | 0xffdf7du) & 0xffffffu) == 0xffffffu;
                        if (!only) {
                            int last = ((c | 0xffefbeu) & 0xffffffu) == 0xffffffu;
                            QWU(vi[8])[3] = vi[14];
                            if (!last) {
                                if (!sm_loaded) {
                                    sm_ready();
                                    sm_loaded = 1;
                                }
                                vi[14] = 0x64;
                                push_regs(R);
                                if (!scissor(R, in_mem, out))
                                    return 0;
                                pop_regs(R);
                                vi[14] = QWU(vi[8])[3] & 0xffff;
                            }
                        }
                        vi[1] = (vi[2] + 0x7fff) & 0xffff;                 /* FIRST_XYZ3_ONLY */
                        vi[1] = (vi[1] + 1) & 0xffff;
                        OUT(vi[7] - 1)[3] = vi[1];
                    }
                }
                R->q = vu_div(1.0f, f[28][3]);                             /* FIRST_XYZ2 */
                k = vi[12] != 0;
                vi[1] = QWU(vi[8])[0] & 0xffff;
                if (!k)
                    break;
            }
            vi[3] = top;
            vi[4] = QWU(vi[3])[0] & 0xffff;
            vi[1] = (vi[1] - 1) & 0xffff;
            QWU(vi[8])[0] = vi[1];
            k = (short)vi[1] > 0;
            vi[4] = (vi[4] - 1) & 0xffff;
            if (!k)
                break;
        }
        vi[2] = vi[7];
        vi[8] = vi[6];
        QWU(vi[3])[0] = vi[4];
        if (!((short)vi[4] > 0))
            break;
    }
    *clipp = R->clip;
    return vi[7] - 0x106;
}

/* Stage_base_code4 (FOURTH): pre-lit, textured, fogged, no clipper (the ADC bit when any of the last three vertices
   is outside) */
static u32 fourth(u32 *out, u32 room, u32 *clipp)
{
    static vregs RR;
    vregs *R = &RR;
    v4 *f = R->f;
    u32 *vi = R->vi, top = 0, k;
    if (!shape4())
        return 0;
    stage_regs(R, *clipp);
    vi[1] = top;
    vi[2] = (vi[1] + 0x106) & 0xffff;
    vi[8] = (vi[1] + 1) & 0xffff;
    vi[11] = 0x7fff;
    for (;;) {                                                         /* FOURTH_GROUP_LOOP */
        f[25] = IQ(vi[8] + 1); f[26] = IQ(vi[8] + 2); f[27] = IQ(vi[8] + 3);
        vi[3] = 3;
        if (vi[2] + 4 > 0x106 + room)
            return 0;
        STQ(vi[2], f[25]); STQ(vi[2] + 1, f[26]); STQ(vi[2] + 2, f[27]);
        vi[7] = (vi[2] + vi[3]) & 0xffff;
        vi[3] = (vi[3] + 1) & 0xffff;
        vi[6] = (vi[3] + vi[8]) & 0xffff;
        for (;;) {                                                     /* FOURTH_SETDATA_LOOP */
            f[21] = lanes(f[21], vmul(vf0, B(f[30], 0)), 1); vi[3] = (vi[6] + 1) & 0xffff;
            f[17] = IQ(vi[3]);
            vi[10] = QWU(vi[6])[0] & 0xffff;
            vi[14] = QWU(vi[6])[3] & 0xffff;
            f[20] = IQ(vi[6]);
            R->acc = vmul(M(1), B(f[17], 0)); vi[13] = (vi[11] + 1) & 0xffff;
            R->acc = vmadd(R->acc, M(2), B(f[17], 1)); vi[12] = vi[10] & vi[11];
            R->acc = vmadd(R->acc, M(3), B(f[17], 2)); vi[4] = (vi[3] + vi[12]) & 0xffff;
            f[24] = vmadd(R->acc, M(4), B(vf0, 3)); vi[5] = (vi[4] + vi[12]) & 0xffff;
            f[18] = IQ(vi[4]); vi[4] = (vi[4] + 1) & 0xffff;
            if (vi[7] + 1 > 0x106 + room)
                return 0;
            STQ(vi[7], f[20]); vi[7] = (vi[7] + 1) & 0xffff;
            vi[6] = (vi[5] + vi[12]) & 0xffff;
            R->q = vu_div(1.0f, f[24][3]);
            f[21] = lanes(f[21], IQ(vi[5]), 14); vi[5] = (vi[5] + 1) & 0xffff;
            R->clip = 0;
            vi[3] = (vi[3] + 1) & 0xffff;
            for (;;) {                                                     /* FOURTH_LOOP */
                f[28] = f[17];
                f[22] = ftoi_lanes(f[21], 1.0);
                R->acc = lanes(R->acc, vmul(vf0, B(f[30], 2)), 1);
                f[20] = lanes(f[20], vmadd(R->acc, f[30], BQ(R)), 1);
                f[19] = vmul(f[24], BQ(R)); f[31][2] = vf0[3];
                R->acc = vmul(M(13), B(f[28], 0)); f[31] = lanes(f[31], IQ(vi[6]), 12); vi[6] = (vi[6] + 1) & 0xffff;
                R->acc = vmadd(R->acc, M(14), B(f[28], 1)); f[23] = IQ(vi[4]); vi[4] = (vi[4] + 1) & 0xffff;
                R->acc = vmadd(R->acc, M(15), B(f[28], 2)); f[17] = IQ(vi[3]); vi[3] = (vi[3] + 1) & 0xffff;
                f[19] = lanes(f[19], vmin(f[20], BI(R)), 1);
                f[25] = vmadd(R->acc, M(16), B(vf0, 3));
                R->acc = vmul(M(1), B(f[17], 0)); vi[12] = (vi[12] - 1) & 0xffff;
                f[19] = lanes(f[19], vmax(f[19], B(vf0, 0)), 1); f[21] = lanes(f[21], IQ(vi[5]), 14); vi[5] = (vi[5] + 1) & 0xffff;
                CLIPW(R, f[25]); vi[7] = (vi[7] + 3) & 0xffff;
                if (vi[7] > 0x106 + room)
                    return 0;
                f[31] = lanes(f[31], vmul(f[31], BQ(R)), 14);
                R->acc = vmadd(R->acc, M(2), B(f[17], 1)); STQ(vi[7] - 2, f[22]);
                f[18] = ftoi_lanes(f[19], 16.0);
                R->acc = vmadd(R->acc, M(3), B(f[17], 2)); vi[1] = (R->clip & 0x3ffff) != 0;
                f[24] = vmadd(R->acc, M(4), B(vf0, 3)); STQ(vi[7] - 3, f[31]);
                vi[2] = fbits(f[18][3]) & 0xffff;
                STQ(vi[7] - 1, f[18]);
                R->q = vu_div(1.0f, f[24][3]);
                if (vi[1]) {
                    vi[9] = (vi[2] + vi[13]) & 0xffff;
                    OUT(vi[7] - 1)[3] = vi[9];
                }
                k = vi[12] != 0;                                           /* FOURTH_NEXT_VERTEX */
                vi[1] = QWU(vi[8])[0] & 0xffff;
                if (!k)
                    break;
            }
            vi[3] = top;
            vi[4] = QWU(vi[3])[0] & 0xffff;
            vi[1] = (vi[1] - 1) & 0xffff;
            QWU(vi[8])[0] = vi[1];
            k = (short)vi[1] > 0;
            vi[4] = (vi[4] - 1) & 0xffff;
            if (!k)
                break;
        }
        vi[2] = vi[7];
        vi[8] = vi[6];
        QWU(vi[3])[0] = vi[4];
        if (!((short)vi[4] > 0))
            break;
    }
#undef IQ
#undef OUT
#undef STQ
#undef M
    *clipp = R->clip;
    return vi[7] - 0x106;
}

/* a stage program on the batch laid out in in_mem: 1 Stage_base_code, 2 SECOND, 3 THIRD, 4 FIRST, 5 FOURTH */
static u32 run_stage(int prog, u32 *out, u32 room, u32 *clipp)
{
    switch (prog) {
    case 1: return base_code(out, room, clipp);
    case 2: return second(out, room, clipp);
    case 3: return third(out, room, clipp);
    case 4: return first(out, room, clipp);
    case 5: return fourth(out, room, clipp);
    }
    return 0;
}

static void buffers(void)
{
    if (!in_mem) {
        in_mem = dw2_big_alloc(IN_QW * 16);
        out_mem = dw2_big_alloc(OUT_QW * 16);
    }
    if (!kick_mem) {
        bcopy_mem = dw2_big_alloc(OUT_QW * 16);
        sm_mem = dw2_big_alloc(128 * 16);
        kick_mem = dw2_big_alloc(KICK_QW * 16);
    }
}

/* the program a batch runs: the one init_env_packet's set-up left at its START; 0 if none (logged: not drawn) */
static int batch_program(void)
{
    static u32 none;
    if (!st_prog)
        never(&none, "a batch with no stage program set up", 0, frames);
    return st_prog;
}

static unsigned int stats[2];          /* batches and blocks drawn here */
static void count(void)
{
    if (++stats[0] == 1 || stats[0] % 50000 == 0) {
        char line[120];
        snprintf(line, sizeof line, "%u batches and blocks drawn; registers as the game's VU0 code left them %u; most jobs a frame %d",
                 stats[0], vu1_reads, jobs_most);
        dw2_log("native stage: ", line);
    }
}

/* the VIF reached the MARK of a block of the stage's file: each MSCNT segment laid out as the program sees it at
   TOP and run */
static void brief_mark(unsigned int imm)
{
#if __SIZEOF_POINTER__ == 8 && !defined(DW2_TEST_THIRD)
    /* Stage files contain up to 64 segments per block. Defer all emission
       until the complete block has passed validation, just like runs_draw.
       THIRD has one kick per segment, so either layout can occupy a slot. */
    static gpu_cell cells[64];
    static int use_cells = -1;
    if (use_cells < 0) {
        const char *opt = getenv("DW2_GPUCELLS");
        use_cells = !opt || *opt != '0';
    }
#endif
    static u32 shape, lost;
    int s = (int)((imm >> 12) & (SLOTS - 1)), i = BJOB_INDEX(imm);
    const bjob *j;
    u32 nw, at = 0, used = 0, clip, nseg = 0;
    int r, prog;
    if (!bjobs || i >= nbjobs[s]) {
        never(&lost, "a block's MARK without its block", imm, frames);
        return;
    }
    j = &bjobs[s][i];
    nw = j->qwc * 4;
    buffers();
    prog = batch_program();
    if (!prog)
        return;
    clip = prog == 1 ? rd_clip() : 0;               /* (only Stage_base_code carries the flags across batches) */
    nkicks = 0;
    kick_used = 0;
    sm_loaded = 0;
    while (at < nw) {
        u32 n;
        r = lay_segment(j->data, nw, &at);
        if (r == 2)
            break;
        if (!r || nseg >= 64 || !file_runs(prog))
            goto bad;
#if __SIZEOF_POINTER__ == 8 && !defined(DW2_TEST_THIRD)
        if (prog == 3 && use_cells && nkicks < KICKS && prepare_cell(&cells[nseg], &clip)) {
            kick_at[nkicks++] = 0;
            nseg++;
            continue;
        }
#endif
        n = run_stage(prog, out_mem + used * 4, OUT_QW - used, &clip);
        if (!n || nkicks >= KICKS)
            goto bad;
        kick_at[nkicks] = out_mem + used * 4;
        kick_len[nkicks++] = n;
        used += n;
        nseg++;
    }
    if (!nseg)
        goto bad;
    count();
    for (r = 0; r < (int)nkicks; r++) {
#if __SIZEOF_POINTER__ == 8 && !defined(DW2_TEST_THIRD)
        if (prog == 3 && !kick_at[r]) {
            draw_cell(&cells[r], j->data, j->qwc);
            continue;
        }
#endif
        runs_draw(kick_at[r], kick_len[r], (__UINTPTR_TYPE__)j->data, j->qwc, 1);
    }
    wr_clip(clip);
    return;
bad:
    never(&shape, "a block of another shape", (u32)(__UINTPTR_TYPE__)j->data, j->qwc);
}

/* ---------------------------------------------------------------- at the MARK */

/* set_stage_draw_env's draw environment, then its Stage_initialize_code */
static void drawenv_mark(const u32 *q)
{
    __builtin_memcpy(&denv.fog, q, 16);
    __builtin_memcpy(&denv.gif, q + 4, 16);
    __builtin_memcpy(denv.ws, q + 8, 64);
    __builtin_memcpy(denv.scrnclip, q + 24, 64);
    if (!depth_projection(q + 8, &denv.cz, &denv.az))
        denv.cz = denv.az = 0;
    denv.set = 1;
    stage_initialize();
}

/* drawing-state words in order with the stage's geometry (Stage_Giftag_trans: the n - 1 (value, address) pairs after the
   first quadword, which the program kicked as they were) */
static void gs_mark(const u32 *q, u32 n)
{
    r_object((__UINTPTR_TYPE__)q, n);
    r_state_pairs((const unsigned long long *)(q + 4), n - 1);
}

void dw2_native_cells_mark(unsigned int imm)
{
    static u32 lost, shape;
    int s = (int)((imm >> 12) & (SLOTS - 1)), i = (int)(imm & 0xfff);
    const sjob *j;
    u32 n, clip;
    int prog;
    if (imm & 0x800) {
        brief_mark(imm);
        return;
    }
    if (!jobs || i >= njobs[s]) {
        never(&lost, "a MARK without its job", imm, frames);
        return;
    }
    j = &jobs[s][i];
    switch (j->kind) {
    case JOB_ENV: env_mark(j->batch); return;
    case JOB_DRAWENV: drawenv_mark(j->batch); return;
    case JOB_GS: gs_mark(j->batch, j->qwc); return;
    case JOB_CAMERA: initialize(j->batch, j->qwc); return;
    case JOB_ARROWS: arrows_mark(j); return;
    case JOB_PARTICLES: particles_mark(j); return;
    }
    buffers();
    prog = batch_program();
    if (!prog)
        return;
    clip = prog == 1 ? rd_clip() : 0;
    nkicks = 0;
    kick_used = 0;
    sm_loaded = 0;
    int laid_out = lay_out(j->batch, j->qwc * 4);
#if __SIZEOF_POINTER__ == 8 && !defined(DW2_TEST_THIRD)
    if (laid_out && prog == 3 && gpu_third(j->batch, j->qwc, &clip)) {
        count();
        wr_clip(clip);
        return;
    }
#endif
    if (laid_out && (n = run_stage(prog, out_mem, OUT_QW, &clip)) != 0 && nkicks < KICKS) {
        u32 k;
        kick_at[nkicks] = out_mem;
        kick_len[nkicks++] = n;
        count();
        for (k = 0; k < nkicks; k++)
            runs_draw(kick_at[k], kick_len[k], (__UINTPTR_TYPE__)j->batch, j->qwc, 1);
        wr_clip(clip);
        return;
    }
    never(&shape, "a cells batch of another shape", (u32)(__UINTPTR_TYPE__)j->batch, j->qwc);
}

/* ---------------------------------------------------------------- the arrows: MPG_Start's DRAW_ARROW (MSCAL 0x04)

   DrawArrow sends the arrow model (gArrowModel: UNPACK to qw 0x1a8) and this frame's list (gArrowLW: the arrow
   count at qw 13, per arrow four rows of its matrix from qw 14 with the visibility in row 3 .w, per arrow a colour
   from qw 0xd6) and starts DRAW_ARROW. Per visible arrow (the MAC zero flag of 0 + visibility): the screen matrix
   (the camera vf04-07 times the arrow's rows), the model's runs copied (InitArrow writes them where the PS2 had GIF tags: dw2_run) and its vertices projected (STQ data,
   RGBA vf24, XYZF2 with fog 255), then the locus (the trail): the arrow's colour quadword, its vertices projected
   with the alpha (1 - data.x) * 128; one kick per arrow from qw 0x270 or 0x338 by turns, drawn by its runs' names (runs_draw).

   Step 6: DrawArrow (PC guard) hands both over as a job (dw2_native_arrows_job) in place of its two references;
   at the MARK they are laid out where the program reads them (the model at qw 0x1a8, the list from qw 13) in this
   program's own memory, which nothing else writes, and the program reads its only register input, the camera
   vf04-07 that INITIALIZE (InitDrawVU1) or a stage set-up left, from the named state; the vf lanes it writes go back
   there for the programs after it (vf30.w, which the models' fog reads, among them). */

static u32 *arrow_vm;                  /* the memory of the program running here (each family has its own) */
static u32 *mem_arrows, *mem_particles, *mem_engines;
#define AVM(a) (*(v4u *)(arrow_vm + ((a) & 1023) * 4))

static void mem_use(u32 **mem)
{
    if (!*mem)
        *mem = dw2_big_alloc(1024 * 16);
    arrow_vm = *mem;
    if (!kick_mem) {
        bcopy_mem = dw2_big_alloc(OUT_QW * 16);
        sm_mem = dw2_big_alloc(128 * 16);
        kick_mem = dw2_big_alloc(KICK_QW * 16);
    }
}

/* ---- runs (port/include/dw2_native.h): a program's output by name

   Where a program copies runs (dw2_run) from its input into its output, in place of GIF tags, its output is read by
   their names: a run of pairs gives drawing-state words (r_state_pairs), a run of vertices one draw of its vertices
   (with its primitive when it gives one), each vertex three quadwords as the program wrote them for the drawing chip
   (S, T, Q; the colour, a byte a lane; x and y in sixteenths of a pixel, the depth and the fog four bits up, the ADC
   bit 15 of the fourth word: no triangle ends there). The draws are those the drawing chip's reading of the PS2's tags
   made (port/src/render.c had it read so until lane native-byname), draw for draw. */
static u32 run_len(const dw2_run *h)
{
    return 1 + (h->kind == DW2_RUN_PAIRS ? h->count : h->kind == DW2_RUN_QUADS ? 9 * h->count :
                h->kind >= DW2_RUN_COLOURED ? 2 * h->count : 3 * h->count);
}

/* The projected depth in XYZF is truncated to sixteenths. Textured world
   geometry still has 1/W. Use it to recover the fraction inside that bin,
   only when this is the same projection. A different Q or an intentional
   depth offset keeps the supplied depth. Negative depth cannot wrap. */
static float stage_depth(u32 word, float q)
{
    float packed = (int)word > 0 ? (float)word * (1.0f/16) : 0;
    if (q > 0 && q < 1 && denv.az > 0) {
        float z = denv.cz + denv.az * q;
        if (z >= packed && z < packed + 1.0f/16) return z;
    }
    return packed;
}

/* a vertex as the program wrote it for the drawing chip: its S, T, Q (st), colour (c: a byte a lane) and position
   (p: XYZF2) */
static void run_vertex(r_vertex *v, const u32 *st, const u32 *c, const u32 *p, int stage)
{
    __builtin_memcpy(&v->u, st, 4);
    __builtin_memcpy(&v->v, st + 1, 4);
    __builtin_memcpy(&v->q, st + 2, 4);
    v->rgba = (c[0] & 0xff) | (c[1] & 0xff) << 8 | (c[2] & 0xff) << 16 | (c[3] & 0xff) << 24;
    v->x = (float)(p[0] & 0xffff) / 16.0f;
    v->y = (float)(p[1] & 0xffff) / 16.0f;
    v->z = stage ? stage_depth(p[2], v->q) : (float)(p[2] >> 4 & 0xffffff);
    v->fog = (unsigned char)(p[3] >> 4 & 0xff);
    v->skip = p[3] >> 15 & 1;
    v->stage = stage;
    v->pad = 0;
}

/* the runs from VU-memory qw a (the program's memory, 1024 quadwords) up to the last onto the kick list; 0 if full or
   another kind */
static int vm_runs(u32 a)
{
    u32 n = 0, guard = 0, k;
    for (;;) {
        const dw2_run *h = (const dw2_run *)(arrow_vm + ((a + n) & 1023) * 4);
        if (h->kind < DW2_RUN_PAIRS || h->kind > DW2_RUN_COLOURED_PRIM)
            return 0;
        n += run_len(h);
        if ((h->flags & DW2_RUN_LAST) || ++guard > 64 || n > 1024)
            break;
    }
    if (n > 1024 || kick_used + n > KICK_QW || nkicks >= KICKS)
        return 0;
    for (k = 0; k < n; k++)
        __builtin_memcpy(kick_mem + (kick_used + k) * 4, arrow_vm + ((a + k) & 1023) * 4, 16);
    kick_at[nkicks] = kick_mem + kick_used * 4;
    kick_len[nkicks++] = n;
    kick_used += n;
    return 1;
}

/* n quadwords of runs drawn, named (r_object) as what they are of: `name` and its `size` in quadwords */
static r_vertex *run_vs;
static void runs_draw(const u32 *q, u32 n, __UINTPTR_TYPE__ name, u32 size, int stage)
{
    static const u32 stq1[4] = { 0, 0, 0x3f800000u, 0 };      /* (a coloured vertex: S, T 0 and Q 1, as a tag left them) */
    u32 at = 0;
    static u32 drawn;
#if __SIZEOF_POINTER__ == 8
    stage = stage && __atomic_load_n(&dw2_scene_enabled, __ATOMIC_ACQUIRE);
#else
    stage = 0;
#endif
    if (!run_vs)
        run_vs = dw2_big_alloc(1024 * sizeof *run_vs);
    if (++drawn == 1 || drawn % 100000 == 0) {
        char line[64];
        snprintf(line, sizeof line, "%u outputs drawn by their runs", drawn);
        dw2_log("native stage: ", line);
    }
    r_object(name, size);
    while (at < n) {
        const dw2_run *h = (const dw2_run *)(q + at * 4);
        const u32 *w = q + at * 4 + 4;
        u32 count = h->count, j;
        r_material m;
        at += run_len(h);
        if (h->kind == DW2_RUN_PAIRS) {
            r_state_pairs((const unsigned long long *)w, count);
            continue;
        }
        __builtin_memset(&m, 0, sizeof m);
        if (h->kind != DW2_RUN_VERTICES && h->kind != DW2_RUN_COLOURED)
            r_material_word(&m, 0, h->prim);
        if (h->kind == DW2_RUN_QUADS) {        /* a colour, then four corners of S, T, Q and the position */
            for (j = 0; j < count && j < 256; j++, w += 36) {
                u32 c;
                for (c = 0; c < 4; c++)
                    run_vertex(&run_vs[j * 4 + c], w + 4 + c * 8, w, w + 8 + c * 8, stage);
            }
            j *= 4;
        } else if (h->kind >= DW2_RUN_COLOURED)    /* the colour and the position */
            for (j = 0; j < count && j < 1024; j++, w += 8)
                run_vertex(&run_vs[j], stq1, w, w + 4, 0);
        else
            for (j = 0; j < count && j < 1024; j++, w += 12)
                run_vertex(&run_vs[j], w, w + 4, w + 8, stage);
        if (m.set || j)
            r_draw(&m, run_vs, (int)j);
    }
}

/* the arrows' model (132 quadwords after its VIF quadword) and list (251 after its own) */
static int draw_arrow(const u32 *model, const u32 *list)
{
    static vregs RR;
    vregs *R = &RR;
    v4 *f = R->f;
    u32 *vi = R->vi, k;
    int seen = 0;
    mem_use(&mem_arrows);
    __builtin_memcpy(arrow_vm + 0xd * 4, list + 4, 251 * 16);
    __builtin_memcpy(arrow_vm + 0x1a8 * 4, model + 4, 132 * 16);
    {
        u32 n = arrow_vm[13 * 4] & 0xffff;
        if (!n || n > 60)                              /* (the list's shape: 50 arrows) */
            return 0;
    }
    for (k = 4; k <= 7; k++)                           /* the camera; the program writes the others before reading */
        f[k] = rd((int)k);
    f[0] = vf0;
    nkicks = 0;
    kick_used = 0;
    vi[10] = 1;                                                         /* DRAW_ARROW */
    R->I = 255.0f; f[30] = lanes(f[30], vmul(vf0, BI(R)), 1);
    R->I = 2048.0f; f[27] = lanes(f[27], vadd(vf0, BI(R)), 8);
    R->I = 65500.0f; f[26] = lanes(f[26], vmul(vf0, BI(R)), 1);
    R->I = 2368.0f; f[25] = lanes(f[25], vmul(vf0, BI(R)), 1);
    R->I = 1728.0f; f[27] = lanes(f[27], vmul(vf0, BI(R)), 1);
    f[24] = vsub(f[24], f[24]); vi[8] = 0x7fff;
    R->I = 1.0f; f[22] = lanes(f[22], vmul(vf0, BI(R)), 1); vi[14] = 0;
    R->I = 128.0f; f[24] = vadd(f[24], BI(R)); vi[9] = 0xd;
    vi[4] = arrow_vm[(vi[9] & 1023) * 4] & 0xffff;
    vi[9] = (vi[9] + 1) & 0xffff;
    vi[15] = (vi[9] + 0xc8) & 0xffff;
    f[24] = ftoi_lanes(f[24], 1.0);
    for (;;) {                                                          /* ARROW_LOOP */
        int visible;
        f[19] = AVM(vi[9] + 3); f[16] = AVM(vi[9]); f[17] = AVM(vi[9] + 1); f[18] = AVM(vi[9] + 2);
        f[20] = lanes(f[20], vadd(vf0, B(f[19], 3)), 8); vi[3] = 8;
        visible = (fbits(f[20][0]) & 0x7fffffffu) != 0;               /* (fmand of the MAC zero flag of x) */
        R->acc = vmul(f[4], B(f[16], 0));
        R->acc = vmadd(R->acc, f[5], B(f[16], 1));
        R->acc = vmadd(R->acc, f[6], B(f[16], 2));
        f[16] = vmadd(R->acc, f[7], B(f[16], 3)); vi[1] = visible ? 0 : 8;
        R->acc = vmul(f[4], B(f[17], 0));
        R->acc = vmadd(R->acc, f[5], B(f[17], 1));                    /* (the branch's delay slot) */
        if (visible) {
            u32 n;
            seen = 1;
            R->acc = vmadd(R->acc, f[6], B(f[17], 2));
            f[17] = vmadd(R->acc, f[7], B(f[17], 3));
            R->acc = vmul(f[4], B(f[18], 0));
            R->acc = vmadd(R->acc, f[5], B(f[18], 1));
            R->acc = vmadd(R->acc, f[6], B(f[18], 2));
            f[18] = vmadd(R->acc, f[7], B(f[18], 3));
            R->acc = vmul(f[4], B(f[19], 0));
            R->acc = vmadd(R->acc, f[5], B(f[19], 1)); vi[5] = 0x1a8;
            R->acc = vmadd(R->acc, f[6], B(f[19], 2)); k = vi[14] == 0;
            f[19] = vmadd(R->acc, f[7], B(f[19], 3)); vi[13] = 0x270;
            if (!k)
                vi[13] = 0x338;
            f[1] = AVM(vi[5] + 4); f[23] = AVM(vi[5] + 2); f[3] = AVM(vi[5]); f[21] = AVM(vi[5] + 1);   /* START00 */
            vi[12] = vi[13];
            vi[2] = fbits(f[23][0]) & 0xffff;
            AVM(vi[13]) = f[3]; vi[13] = (vi[13] + 1) & 0xffff;
            R->acc = vmul(f[16], B(f[1], 0)); AVM(vi[13]) = f[21]; vi[13] = (vi[13] + 1) & 0xffff;
            R->acc = vmadd(R->acc, f[17], B(f[1], 1)); AVM(vi[13]) = f[23]; vi[13] = (vi[13] + 1) & 0xffff;
            R->acc = vmadd(R->acc, f[18], B(f[1], 2)); vi[11] = vi[2] & vi[8];
            f[3] = vmadd(R->acc, f[19], B(vf0, 3)); vi[5] = (vi[5] + 3) & 0xffff;
            for (n = 0; ; n++) {                                        /* MODEL_LOOP */
                if (n > 1024)
                    return 0;
                R->q = vu_div(1.0f, f[3][3]);
                vi[11] = (vi[11] - 1) & 0xffff;
                f[1] = AVM(vi[5] + 3);
                f[21] = lanes(f[21], vmul(f[30], vf0), 1);
                f[21] = lanes(f[21], vmul(f[3], BQ(R)), 14);
                R->acc = vmul(f[16], B(f[1], 0)); f[2] = AVM(vi[5]);
                R->acc = vmadd(R->acc, f[17], B(f[1], 1)); vi[5] = (vi[5] + 2) & 0xffff;
                R->acc = vmadd(R->acc, f[18], B(f[1], 2));
                f[21] = ftoi_lanes(f[21], 16.0);
                f[3] = vmadd(R->acc, f[19], B(vf0, 3)); AVM(vi[13]) = f[2]; vi[13] = (vi[13] + 1) & 0xffff;
                AVM(vi[13]) = f[24]; vi[13] = (vi[13] + 1) & 0xffff;
                AVM(vi[13]) = f[21]; vi[13] = (vi[13] + 1) & 0xffff;
                if (!vi[11])
                    break;
            }
            f[1] = AVM(vi[5] + 4); f[23] = AVM(vi[5] + 2);
            {
                v4 old3 = AVM(vi[5]);
                f[3] = old3;
                R->acc = vmul(f[16], B(f[1], 0)); f[21] = AVM(vi[15]);
                R->acc = vmadd(R->acc, f[17], B(f[1], 1)); vi[5] = (vi[5] + 3) & 0xffff;
                R->acc = vmadd(R->acc, f[18], B(f[1], 2)); vi[2] = fbits(f[23][0]) & 0xffff;
                f[3] = vmadd(R->acc, f[19], B(vf0, 3)); AVM(vi[13]) = old3; vi[13] = (vi[13] + 1) & 0xffff;
            }
            AVM(vi[13]) = f[21]; vi[13] = (vi[13] + 1) & 0xffff;
            AVM(vi[13]) = f[23]; vi[13] = (vi[13] + 1) & 0xffff;
            vi[11] = vi[2] & vi[8];
            for (n = 0; ; n++) {                                        /* LOCUS_LOOP */
                if (n > 1024)
                    return 0;
                R->q = vu_div(1.0f, f[3][3]);
                f[2] = AVM(vi[5]);
                f[1] = AVM(vi[5] + 3);
                vi[11] = (vi[11] - 1) & 0xffff;
                f[24] = lanes(f[24], vsub(f[22], B(f[2], 0)), 1);
                f[21] = lanes(f[21], vmul(f[30], vf0), 1);
                f[21] = lanes(f[21], vmul(f[3], BQ(R)), 14);
                R->acc = vmul(f[16], B(f[1], 0)); R->I = 128.0f;
                f[24] = lanes(f[24], vmul(f[24], BI(R)), 1);
                R->acc = vmadd(R->acc, f[17], B(f[1], 1)); vi[5] = (vi[5] + 2) & 0xffff;
                f[24] = lanes(f[24], ftoi_lanes(f[24], 1.0), 1);
                R->acc = vmadd(R->acc, f[18], B(f[1], 2));
                f[21] = ftoi_lanes(f[21], 16.0);
                f[3] = vmadd(R->acc, f[19], B(vf0, 3)); AVM(vi[13]) = f[2]; vi[13] = (vi[13] + 1) & 0xffff;
                AVM(vi[13]) = f[24]; vi[13] = (vi[13] + 1) & 0xffff;
                AVM(vi[13]) = f[21]; vi[13] = (vi[13] + 1) & 0xffff;
                if (!vi[11])
                    break;
            }
            if (!vm_runs(vi[12]))
                return 0;
            vi[14] = (vi[10] - vi[14]) & 0xffff;
        }
        vi[4] = (vi[4] - 1) & 0xffff;                                   /* ARROW_LOOP_CONTINUE */
        vi[9] = (vi[9] + 4) & 0xffff;
        k = vi[4] != 0;
        vi[15] = (vi[15] + 1) & 0xffff;
        if (!k)
            break;
    }
    for (k = 0; k < nkicks; k++)
        runs_draw(kick_at[k], kick_len[k], 0x41520000u, kick_len[k], 0);
    /* the vf lanes DRAW_ARROW wrote, for the programs after it (ACC, Q and the integer registers: no program after
       it reads them before writing them) */
    for (k = 16; k <= 19; k++)
        st_set((int)k, f[k], 15);
    st_set(20, f[20], 8);
    st_set(22, f[22], 1);
    st_set(24, f[24], 15);
    st_set(25, f[25], 1);
    st_set(26, f[26], 1);
    st_set(27, f[27], 9);
    st_set(30, f[30], 1);
    if (seen) {
        st_set(1, f[1], 15);
        st_set(2, f[2], 15);
        st_set(3, f[3], 15);
        st_set(21, f[21], 15);
        st_set(23, f[23], 15);
    }
    st_I = R->I;
    st_own_I = 1;
    return 1;
}

/* ---------------------------------------------------------------- the particles: ParticleMpgStart (MSCAL 0x300)

   set_vu1_part_data's batches (035_particle): per batch an UNPACK of 12 quadwords to TOP + 1 (per particle its
   position, its step and its colour, the alpha step in .w) and MSCAL 0x300 for the first (the program loads the
   camera vf01-04, the offsets vf05-08, the clip matrix vf09-12, the four texture coordinates vf13-16 and the GIF
   tag vf17 from qw 0-16) or MSCNT for the rest. Per particle ten steps of its trail, each a quad: the colour with
   the alpha falling by the step, then per corner STQ and XYZF2 (the step's two positions projected, the quad's
   corners from them), the ADC bit on both lower corners when the step's clip flags are set; one kick from TOP + 13.

   Step 6: particle_matrix_send and send_myself_vu1 (PC guard) hand their data over as jobs in place of the
   quadwords they copied into the packet (copied now, as the PS2 copied them): the set-up's 17 quadwords into the
   named `part_env`, which the first batch's MSCAL loaded; the batches' 12 quadwords each, laid out at TOP + 1 of this
   program's own memory. The program reads no register another program left; the vf lanes it writes, I and the clip
   flags go to the named state for the programs after it. */

static struct {
    v4 ws[4];        /* qw 0-3: world to screen (GsWSMATRIX) */
    v4 billboard[4]; /* qw 4-7: the corners' offsets (CreateViewingMatrix) */
    v4 wc[4];        /* qw 8-11: world to clip (GsWCMATRIX) */
    v4 st[4];        /* qw 12-15: the four corners' texture coordinates */
    v4 gif;          /* qw 16: the quads' run (set_vu1_part_obj: dw2_run, where the PS2 had a GIF tag) */
} part_env;

static int particle_run(int from_start, const u32 *batch)
{
    static vregs RR;
    vregs *R = &RR;
    v4 *f = R->f;
    u32 *vi = R->vi, k, loops;
    mem_use(&mem_particles);
    __builtin_memcpy(arrow_vm + (0x14 + 1) * 4, batch, 12 * 16);   /* (TOP: the first buffer's) */
    R->clip = rd_clip();
    f[0] = vf0;
    nkicks = 0;
    kick_used = 0;
    if (from_start) {
        for (k = 0; k < 4; k++) {
            f[1 + k] = part_env.ws[k];
            f[5 + k] = part_env.billboard[k];
            f[9 + k] = part_env.wc[k];
            f[13 + k] = part_env.st[k];
        }
        f[17] = part_env.gif;
        vi[1] = 4; vi[2] = 8; vi[3] = 0xc; vi[5] = 0x10;
        vi[4] = 0x7fff;
        vi[2] = (vi[4] + 1) & 0xffff;
    }
    vi[3] = 0x14;                                                         /* START0 */
    vi[4] = 4;
    vi[8] = (vi[4] + vi[4]) & 0xffff;
    vi[8] = (vi[8] + vi[4]) & 0xffff;
    vi[6] = (vi[3] + 1) & 0xffff;
    vi[10] = (vi[6] + vi[8]) & 0xffff;
    f[18] = AVM(vi[6]); vi[6] = (vi[6] + 1) & 0xffff;
    vi[11] = (vi[10] + 1) & 0xffff;
    vi[12] = (vi[10] + 2) & 0xffff;
    vi[13] = (vi[10] - 6) & 0xffff;
    AVM(vi[10]) = f[17];
    for (loops = 0; ; loops++) {                                          /* LOOPA */
        if (loops > 64)
            return 0;
        f[22] = vadd(f[5], f[18]); f[19] = AVM(vi[6]); vi[6] = (vi[6] + 1) & 0xffff;
        f[21] = vadd(f[8], f[18]); f[20] = AVM(vi[6]); vi[6] = (vi[6] + 1) & 0xffff;
        vi[8] = 0xa;
        vi[15] = 0;
        R->acc = vmul(f[1], B(f[22], 0)); vi[5] = 0xa;
        R->acc = vmadd(R->acc, f[2], B(f[22], 1)); vi[14] = fbits(f[20][3]) & 0xffff;
        R->acc = vmadd(R->acc, f[3], B(f[22], 2));
        f[23] = vmadd(R->acc, f[4], B(f[22], 3));
        do {                                                              /* FORALPHA */
            vi[8] = (vi[8] - 1) & 0xffff;
            vi[15] = (vi[15] + vi[14]) & 0xffff;
        } while (vi[8]);
        for (;;) {                                                        /* LOOP */
            float q2;
            R->q = vu_div(1.0f, f[23][3]);
            vi[5] = (vi[5] - 1) & 0xffff;
            vi[13] = (vi[13] + 9) & 0xffff;
            R->acc = vmul(f[1], B(f[21], 0)); f[20][3] = bitsf((u32)(int)(short)vi[15]);
            R->acc = vmadd(R->acc, f[2], B(f[21], 1));
            R->acc = vmadd(R->acc, f[3], B(f[21], 2));
            f[26] = vmadd(R->acc, f[4], B(f[21], 3));
            f[23] = vmul(f[23], BQ(R)); q2 = vu_div(1.0f, f[26][3]);
            R->acc = vmul(f[9], B(f[21], 0));
            R->acc = vmadd(R->acc, f[10], B(f[21], 1)); AVM(vi[11]) = f[20];
            R->acc = vmadd(R->acc, f[11], B(f[21], 2)); vi[15] = (vi[15] - vi[14]) & 0xffff;
            f[31] = vmadd(R->acc, f[12], B(f[21], 3));
            f[18] = vsub(f[18], f[19]);
            f[24] = vadd(f[23], B(vf0, 0)); vi[11] = (vi[11] + 9) & 0xffff;
            R->q = q2;
            f[26] = vmul(f[26], BQ(R));
            CLIPW(R, f[31]);
            f[25] = vadd(f[23], B(vf0, 0)); R->I = -1.0f;
            f[22] = vadd(f[5], f[18]);
            f[21] = vsub(f[26], f[23]);
            f[30] = ftoi_lanes(f[26], 16.0); vi[1] = (R->clip & 0x3f) != 0;
            f[23] = lanes(f[23], vmul(f[23], BI(R)), 1); AVM(vi[12]) = f[13];
            f[24] = lanes(f[24], vmul(f[24], BI(R)), 1); AVM(vi[12] + 2) = f[14];
            f[24] = lanes(f[24], vadd(f[24], B(f[21], 0)), 8); AVM(vi[12] + 4) = f[15];
            f[25] = lanes(f[25], vadd(f[25], B(f[21], 1)), 4); AVM(vi[12] + 6) = f[16];
            R->acc = vmul(f[1], B(f[22], 0)); AVM(vi[13] + 6) = f[30];
            f[27] = ftoi_lanes(f[23], 16.0);
            f[28] = ftoi_lanes(f[24], 16.0);
            f[29] = ftoi_lanes(f[25], 16.0); vi[12] = (vi[12] + 9) & 0xffff;
            R->acc = vmadd(R->acc, f[2], B(f[22], 1)); AVM(vi[13]) = f[27];
            R->acc = vmadd(R->acc, f[3], B(f[22], 2)); AVM(vi[13] + 2) = f[28];
            f[23] = vmadd(R->acc, f[4], B(f[22], 3)); AVM(vi[13] + 4) = f[29];
            if (vi[1]) {                                                  /* XYZ3 */
                arrow_vm[((vi[13] + 4) & 1023) * 4 + 3] = vi[2];
                arrow_vm[((vi[13] + 6) & 1023) * 4 + 3] = vi[2];
            }
            f[21] = vadd(f[8], f[18]);                                    /* XYZRET */
            if (!vi[5])
                break;
        }
        f[18] = AVM(vi[6]); vi[6] = (vi[6] + 1) & 0xffff;
        vi[4] = (vi[4] - 1) & 0xffff;
        if (!vi[4])
            break;
    }
    if (!vm_runs(vi[10]))
        return 0;
    for (k = 0; k < nkicks; k++)
        runs_draw(kick_at[k], kick_len[k], 0x50410000u, kick_len[k], 0);
    for (k = from_start ? 1 : 18; k < 32; k++)       /* (f1-17: what the MSCAL loaded) */
        st_set((int)k, f[k], 15);
    st_I = R->I;
    st_own_I = 1;
    wr_clip(R->clip);
    return 1;
}

/* a job at the place the frame's packet pk is written up to */
static void mark_add(void *pk, u32 s, int k)
{
    r_list_job(pk, 0x4000u | s << 12 | (u32)k);
}

/* particle_matrix_send (PC guard), after its DIRECT block: in place of the 7 + 5 + 5 + 5 quadwords it copied (the
   texture coordinates and GIF tag with BASE and OFFSET, then world to screen, the billboard and world to clip, each
   an UNPACK to VU qw 12, 0, 4, 8): `draw` the 7 quadwords from the texture coordinates' VIF quadword, `ws`,
   `billboard`, `wc` the matrices. 1 (handed over).*/
int dw2_native_particle_env(void *pk, const void *draw, const void *ws, const void *billboard, const void *wc)
{
    u32 s, q[17 * 4], *c;
    int k;
    __builtin_memcpy(q, ws, 64);
    __builtin_memcpy(q + 16, billboard, 64);
    __builtin_memcpy(q + 32, wc, 64);
    __builtin_memcpy(q + 48, (const u32 *)draw + 4, 5 * 16);       /* the texture coordinates and the run (dw2_run) */
    s = (u32)slot_now();
    c = snap_reserve(s, 17);
    if (c) __builtin_memcpy(c, q, sizeof q);
    k = c ? job_new(c, 17, JOB_PARTICLES, &s) : -1;
    if (k < 0) {
        static u32 full;
        never(&full, "particles' set-up: a frame too full", 0, frames);
        return 1;
    }
    mark_add(pk, s, k);
    return 1;
}

/* send_myself_vu1 (PC guard): in place of the `count` blocks it copied (each an UNPACK of 12 quadwords to TOP + 1, the
   first started with MSCAL 0x300, the others with MSCNT), the 12 quadwords of each block from `first` on, `stride`
   bytes apart. 1 if handed over, 0 if the caller is to copy the blocks. */
int dw2_native_particle_blocks(void *pk, const void *first, int count, int stride)
{
    u32 s, *c;
    int k, i;
    if (count <= 0)
        return 1;
    s = (u32)slot_now();
    /* The consumer walks all blocks as one contiguous job. */
    c = (u32)count <= SNAP_BYTES / (12 * 16) ? snap_reserve(s, (u32)count * 12) : 0;
    for (i = 0; c && i < count; i++)
        __builtin_memcpy(c + i * 48, (const char *)first + i * stride, 12 * 16);
    k = c ? job_new(c, (u32)count * 12, JOB_PARTICLES, &s) : -1;
    if (k < 0) {
        static u32 full;
        never(&full, "particles: a frame too full", (u32)count, frames);
        return 1;
    }
    mark_add(pk, s, k);
    return 1;
}

/* particle_matrix_send (PC guard): the particle's drawing state (set_vu1_part_obj's Part: after its VIF and GIF tag
   words, nine (value, address) pairs: PRIM, TEX0, TEX1, TEST, CLAMP and SetAlphaEnv's four), recorded now as the
   PS2 copied it into the packet, played where the frame's packet is written up to */
void dw2_native_particle_direct(void *pk, const unsigned int *initial)
{
    d2_open_inline();
    d2_tag(0, 0);
    d2_ads((const d2_u64 *)(initial + 8), 9);
    d2_tag_end();
    d2_close(pk);
}

static void particles_mark(const sjob *j)
{
    static u32 noenv, shape;
    static int env_set;
    u32 i;
    if (j->qwc == 17) {                        /* the set-up */
        __builtin_memcpy(part_env.ws, j->batch, 17 * 16);
        env_set = 1;
        return;
    }
    if (!env_set)
        never(&noenv, "particles before their set-up (drawn with zero matrices)", 0, frames);
    for (i = 0; i * 12 < j->qwc; i++)
        if (!particle_run(i == 0, j->batch + i * 12 * 4))
            never(&shape, "a particle batch whose packet is not the program's", (u32)(__UINTPTR_TYPE__)j->batch, i);
        else
            family_count(1);
}

/* ---------------------------------------------------------------- the C++ scenes: the engines and ParticleVu1

   The attract opening's scenes draw with five programs the PS2 uploaded to VU1 address 0 by a DMA call before each
   use (NoLightEngine and FixEngine for the stage, ParallelEngine or PointEngine for the models, ShadowEngine for the
   shadows) and with ParticleVu1 at 0x2000 (CEffect3D's particles, uploaded by CBaseScene::Create). The builders
   hand their data over as scene jobs (port/include/dw2_native.h; below: the scene's jobs), which run here when the
   stream reaches their MARK: the camera and lights, the engine, an object's matrix, each batch's state and its prim
   packet as decoded at load. The programs keep their own memory (`mem_engines`, laid out as they read it: the
   scene's block at qw 0-19 and the batches at TOP in the double buffer from qw 20 and 522, which the jobs fill as the
   VIF's unpacks did) and their own register file (ER): nothing else reads or writes either, and no VU register or
   memory is read or written. */

static vregs ER;                       /* the scenes' programs' registers (vf, vi, I, Q, ACC, the clip flags) */
static u32 sc_top;                     /* TOP of the batch being run */
static u32 sc_pc;                      /* where the last program stopped: an MSCNT resumes there */

/* DW2_SCENEHASH=FILE: a check for comparing two builds whose openings show different steps at the same tick (the
   opening's pictures follow the machine's time: its loading screen and the steps that go without their picture).
   For one program run in 64, picked by its inputs, a line "inputs outputs": a hash of what the program reads (its
   entry, the scene block qw 0-19, the batch at TOP, the batch's state at TOP + 273-285, the clip flags it carries
   on) and of the GS packets it kicks. Two builds must give the same outputs for the same inputs. */
static int sh_fd = -2;
static u32 sh_in, sh_at;
static u32 sh_fnv(u32 h, const u32 *w, u32 n)
{
    while (n--) {
        h ^= *w++;
        h *= 16777619u;
    }
    return h;
}
static void sh_begin(u32 top)
{
    u32 h = 2166136261u, n, k, c;
    if (sh_fd == -2) {
        int open(const char *path, int flags, ...);
        const char *e = getenv("DW2_SCENEHASH");
        sh_fd = e ? open(e, 0x241, 0644) : -1;
    }
    if (sh_fd < 0)
        return;
    top &= 1023;
    h = sh_fnv(h, &sh_at, 1);
    h = sh_fnv(h, arrow_vm, 20 * 4);
    n = (sh_at & 0xffff) >= 0x2000 ? 5 : 4 * ((const dw2_run *)(arrow_vm + top * 4))->count + 2;
    if (n > 273)
        n = 273;
    for (k = 0; k < n; k++)
        h = sh_fnv(h, arrow_vm + ((top + k) & 1023) * 4, 4);
    for (k = 273; k < 286; k++)
        h = sh_fnv(h, arrow_vm + ((top + k) & 1023) * 4, 4);
    c = ER.clip & 0x3ffff;
    sh_in = sh_fnv(h, &c, 1);
}
static void sh_end(u32 pc)
{
    u32 h = 2166136261u, k;
    char line[32];
    long write(int fd, const void *buf, __SIZE_TYPE__ n);
    if (sh_fd < 0 || ((sh_in & 63) && (sh_at & 0xffff) < 0x2000))     /* (ParticleVu1: every run) */
        return;
    for (k = 0; k < nkicks; k++)               /* (the runs the program kicked: every word) */
        h = sh_fnv(h, kick_at[k], kick_len[k] * 4);
    h = sh_fnv(h, &pc, 1);
    k = (u32)snprintf(line, sizeof line, "%08x %08x\n", sh_in, h);
    write(sh_fd, line, k);
}

static int eng_begin(void)
{
    mem_use(&mem_engines);
    ER.f[0] = vf0;
    ER.acc = vf0;                      /* (as the natives always began: no program reads ACC or Q before writing) */
    ER.q = 0;
    nkicks = 0;
    kick_used = 0;
    sh_begin(sc_top);
    return 1;
}

static int eng_end(u32 pc)
{
    u32 k;
    sh_end(pc);
    for (k = 0; k < nkicks; k++)
        runs_draw(kick_at[k], kick_len[k], 0x454e0000u, kick_len[k], 0);
    sc_pc = pc;
    return 1;
}

#define EF ER.f
#define EV ER.vi
#define EQ(a) AVM(a)
#define INC(r) (EV[r] = (EV[r] + 1) & 0xffff)
#define MAT4(d, a0, a1, a2, a3, v, w) do { ER.acc = vmul(a0, B(v, 0)); ER.acc = vmadd(ER.acc, a1, B(v, 1)); \
        ER.acc = vmadd(ER.acc, a2, B(v, 2)); d = vmadd(ER.acc, a3, w); } while (0)

/* the primitives FixEngine and ShadowEngine give their output runs (the PS2's programs wrote a GIF tag's upper word with
   them, from their LOI 0x301e4000 and 0x30224000): a textured, fogged, shaded strip; a blended strip */
#define FIX_PRIM 0x3cu
#define SHADOW_PRIM 0x44u

/* NoLightEngine: unlit, textured; the vertex colour as it is */
static int nolight(int from_start)
{
    v4 *f = EF;
    u32 *vi = EV, n;
    eng_begin();
    if (from_start) {
        f[16] = EQ(15); f[9] = EQ(0); f[10] = EQ(1); f[11] = EQ(2); f[12] = EQ(3);
        f[17] = EQ(16); f[18] = EQ(17); f[19] = EQ(18);
        f[5] = EQ(4); f[6] = EQ(5); f[7] = EQ(6); f[8] = EQ(7);
        f[13] = EQ(14);
        MAT4(f[1], f[9], f[10], f[11], f[12], f[16], B(f[16], 3));
        MAT4(f[2], f[9], f[10], f[11], f[12], f[17], B(f[17], 3));
        MAT4(f[3], f[9], f[10], f[11], f[12], f[18], B(f[18], 3));
        MAT4(f[4], f[9], f[10], f[11], f[12], f[19], B(f[19], 3));
        return eng_end(0xb8);
    }
    vi[8] = sc_top & 0xffff;                                       /* SETUP */
    vi[7] = arrow_vm[(vi[8] & 1023) * 4] & 0xffff;
    vi[3] = (vi[8] + 1) & 0xffff;
    vi[4] = (vi[3] + vi[7]) & 0xffff;
    vi[5] = (vi[4] + vi[7]) & 0xffff;
    f[14] = EQ(vi[5]); INC(5);
    f[20] = EQ(vi[8]);
    vi[9] = 0x7fff;
    vi[2] = (vi[8] + 0x11d) & 0xffff;
    ER.acc = vmul(f[1], B(f[14], 0)); vi[7] &= vi[9];
    ER.acc = vmadd(ER.acc, f[2], B(f[14], 1)); vi[9] = 0x8000;
    ER.acc = vmadd(ER.acc, f[3], B(f[14], 2)); EQ(vi[2]) = f[20];
    f[18] = vmadd(ER.acc, f[4], B(vf0, 3)); f[14] = EQ(vi[5]); INC(5);
    vi[10] = (vi[2] + 1) & 0xffff;
    if (!vi[7])
        return 0;
    for (n = 0; ; n++) {                                                  /* LOOP */
        u32 a;
        CLIPW(&ER, f[18]); ER.q = vu_div(1.0f, f[18][3]);
        ER.acc = vmul(f[1], B(f[14], 0)); f[16] = EQ(vi[3]); INC(3);
        ER.acc = vmadd(ER.acc, f[2], B(f[14], 1)); f[15] = EQ(vi[4]); INC(4);
        ER.acc = vmadd(ER.acc, f[3], B(f[14], 2));
        f[19] = vmadd(ER.acc, f[4], B(vf0, 3)); f[14] = EQ(vi[5]); INC(5);
        f[16][2] = vf0[3];
        f[15] = itof0(f[15]);
        f[20] = vmul(f[18], B(((v4){ ER.q, 0, 0, 0 }), 0)); vi[10] = (vi[10] + 3) & 0xffff;
        f[18] = f[19];
        f[23] = lanes(f[23], vmul(f[16], B(((v4){ ER.q, 0, 0, 0 }), 0)), 14);
        a = ((vi[10] - 1) & 1023) * 4;
        arrow_vm[a + 3] = 0;
        ER.acc = vmul(f[5], B(f[20], 0));
        ER.acc = vmadd(ER.acc, f[6], B(f[20], 1));
        ER.acc = vmadd(ER.acc, f[7], B(f[20], 2));
        __builtin_memcpy(arrow_vm + ((vi[10] - 3) & 1023) * 4, &f[23], 12);
        f[20] = vmadd(ER.acc, f[8], B(f[20], 3)); vi[1] = (ER.clip & 0x3ffff) != 0;
        f[15] = ftoi_lanes(f[15], 1.0);
        if (vi[1])
            arrow_vm[a + 3] = vi[9];
        vi[7] = (vi[7] - 1) & 0xffff;                                     /* NO_CLIP */
        f[20] = ftoi_lanes(f[20], 16.0);
        EQ(vi[10] - 2) = f[15];
        __builtin_memcpy(arrow_vm + a, &f[20], 12);
        if (!vi[7])
            break;
        if (n > 4096)
            return 0;
    }
    if (!vm_runs(vi[2]))
        return 0;
    return eng_end(0x210);
}

/* FixEngine: pre-lit with the light matrix's tint; fog from the screen z */
static int fixengine(int from_start)
{
    v4 *f = EF;
    u32 *vi = EV, n;
    eng_begin();
    if (from_start) {
        f[16] = EQ(15); f[5] = EQ(0); f[6] = EQ(1); f[7] = EQ(2); f[8] = EQ(3);
        ER.acc = vmul(f[5], B(f[16], 0)); f[17] = EQ(16);
        ER.acc = vmadd(ER.acc, f[6], B(f[16], 1)); f[18] = EQ(17);
        ER.acc = vmadd(ER.acc, f[7], B(f[16], 2)); f[19] = EQ(18);
        f[1] = vmadd(ER.acc, f[8], B(f[16], 3)); f[13] = EQ(8);
        ER.acc = vmul(f[5], B(f[17], 0)); f[14] = EQ(9);
        ER.acc = vmadd(ER.acc, f[6], B(f[17], 1)); f[15] = EQ(10);
        ER.acc = vmadd(ER.acc, f[7], B(f[17], 2)); f[9] = EQ(11);
        f[2] = vmadd(ER.acc, f[8], B(f[17], 3)); f[10] = EQ(12);
        ER.acc = vmul(f[5], B(f[18], 0)); f[11] = EQ(13);
        ER.acc = vmadd(ER.acc, f[6], B(f[18], 1)); f[12] = EQ(14);
        ER.acc = vmadd(ER.acc, f[7], B(f[18], 2)); f[28] = EQ(19);
        f[3] = vmadd(ER.acc, f[8], B(f[18], 3));
        ER.acc = vmul(f[5], B(f[19], 0));
        ER.acc = vmadd(ER.acc, f[6], B(f[19], 1));
        ER.acc = vmadd(ER.acc, f[7], B(f[19], 2)); f[26][2] = f[28][3];
        f[4] = vmadd(ER.acc, f[8], B(f[19], 3));
        ER.acc = lanes(ER.acc, vmul(f[13], B(f[16], 0)), 14); f[5] = EQ(4);
        ER.acc = lanes(ER.acc, vmadd(ER.acc, f[14], B(f[16], 1)), 14); f[6] = EQ(5);
        f[29] = lanes(f[29], vmadd(ER.acc, f[15], B(f[16], 2)), 14); f[7] = EQ(6);
        ER.acc = lanes(ER.acc, vmul(f[13], B(f[17], 0)), 14); f[8] = EQ(7);
        ER.acc = lanes(ER.acc, vmadd(ER.acc, f[14], B(f[17], 1)), 14);
        f[30] = lanes(f[30], vmadd(ER.acc, f[15], B(f[17], 2)), 14);
        ER.acc = lanes(ER.acc, vmul(f[13], B(f[18], 0)), 14);
        ER.acc = lanes(ER.acc, vmadd(ER.acc, f[14], B(f[18], 1)), 14);
        f[31] = lanes(f[31], vmadd(ER.acc, f[15], B(f[18], 2)), 14);
        return eng_end(0x100);
    }
    vi[8] = sc_top & 0xffff;                                       /* SETUP */
    vi[7] = arrow_vm[(vi[8] & 1023) * 4] & 0xffff;
    ER.I = bitsf(0x301e4000u);                                            /* loi 5.757101462222636e-10 */
    f[21] = lanes(f[21], vadd(vf0, BI(&ER)), 4); f[20] = EQ(vi[8]);
    vi[9] = 0x7fff;
    vi[3] = (vi[8] + 1) & 0xffff;
    vi[7] &= vi[9];
    vi[4] = (vi[3] + vi[7]) & 0xffff;
    vi[5] = (vi[4] + vi[7]) & 0xffff;
    vi[6] = (vi[5] + vi[7]) & 0xffff;
    vi[2] = (vi[8] + 0x11d) & 0xffff;
    vi[9] = 0x8000;
    {
        u32 a = (vi[2] & 1023) * 4, w[4];
        __builtin_memcpy(w, &f[20], 16);
        arrow_vm[a] = w[0]; arrow_vm[a + 2] = FIX_PRIM; arrow_vm[a + 3] = w[3];
        arrow_vm[a + 1] = DW2_RUN_VERTICES_PRIM;          /* (the PS2 wrote the LOI above as the tag's upper word) */
    }
    vi[10] = (vi[2] + 1) & 0xffff;
    ER.clip = 0;
    if (!vi[7])
        return 0;
    f[13] = EQ(vi[6]); INC(6);                                            /* START */
    f[14] = EQ(vi[5]); INC(5);
    f[15] = EQ(vi[4]); INC(4);
    f[16] = EQ(vi[3]); INC(3);
    ER.acc = lanes(ER.acc, vmul(f[29], B(f[13], 0)), 14);
    ER.acc = lanes(ER.acc, vmadd(ER.acc, f[30], B(f[13], 1)), 14);
    f[17] = lanes(f[17], vmadd(ER.acc, f[31], B(f[13], 2)), 14);
    MAT4(f[18], f[1], f[2], f[3], f[4], f[14], B(vf0, 3));
    f[17] = lanes(f[17], vmax(f[17], B(vf0, 0)), 14);
    f[21] = itof0(f[15]);
    for (n = 0; ; n++) {                                                  /* LOOP */
        u32 a;
        v4 q;
        CLIPW(&ER, f[18]); ER.q = vu_div(1.0f, f[18][3]);
        q = B(((v4){ ER.q, 0, 0, 0 }), 0);
        ER.acc = vmul(f[9], B(f[17], 0)); f[13] = EQ(vi[6]); INC(6);
        ER.acc = vmadd(ER.acc, f[10], B(f[17], 1)); f[14] = EQ(vi[5]); INC(5);
        ER.acc = vmadd(ER.acc, f[11], B(f[17], 2)); vi[7] = (vi[7] - 1) & 0xffff;
        f[19] = vmadd(ER.acc, f[12], B(vf0, 3)); f[15] = EQ(vi[4]); INC(4);
        ER.acc = lanes(ER.acc, vmul(f[29], B(f[13], 0)), 14); vi[10] = (vi[10] + 3) & 0xffff;
        ER.acc = lanes(ER.acc, vmadd(ER.acc, f[30], B(f[13], 1)), 14); f[16][2] = vf0[3];
        a = ((vi[10] - 1) & 1023) * 4;
        f[20] = vmul(f[18], q); arrow_vm[a + 3] = 0;
        f[19] = vmin(f[19], B(vf0, 3));
        f[17] = lanes(f[17], vmadd(ER.acc, f[31], B(f[13], 2)), 14);
        f[23] = lanes(f[23], vmul(f[16], q), 14);
        f[27] = lanes(f[27], vsub(f[20], f[28]), 2);
        f[19] = vmul(f[21], f[19]); ER.I = 255.0f;
        ER.acc = lanes(ER.acc, vadd(vf0, BI(&ER)), 2);
        f[19] = ftoi_lanes(f[19], 1.0);
        f[27] = lanes(f[27], vfix(vfix(ER.acc) - vfix(vfix(f[26]) * vfix(B(f[27], 2)))), 2);
        ER.acc = vmul(f[5], B(f[20], 0)); f[16] = EQ(vi[3]); INC(3);
        ER.acc = vmadd(ER.acc, f[6], B(f[20], 1));
        ER.acc = vmadd(ER.acc, f[7], B(f[20], 2)); __builtin_memcpy(arrow_vm + ((vi[10] - 3) & 1023) * 4, &f[23], 12);
        f[27] = lanes(f[27], vmax(f[27], B(vf0, 2)), 2);
        f[22] = vmadd(ER.acc, f[8], B(f[20], 3));
        ER.acc = vmul(f[1], B(f[14], 0));
        ER.acc = vmadd(ER.acc, f[2], B(f[14], 1));
        f[27] = lanes(f[27], vmin(f[27], BI(&ER)), 2);
        f[22] = ftoi_lanes(f[22], 16.0);
        ER.acc = vmadd(ER.acc, f[3], B(f[14], 2)); EQ(vi[10] - 2) = f[19];
        f[18] = vmadd(ER.acc, f[4], B(vf0, 3));
        f[27] = lanes(f[27], ftoi_lanes(f[27], 16.0), 2);
        f[17] = lanes(f[17], vmax(f[17], B(vf0, 0)), 14);
        __builtin_memcpy(arrow_vm + a, &f[22], 12);
        vi[12] = fbits(f[27][2]) & 0xffff;
        vi[1] = (ER.clip & 0x3ffff) != 0;
        if (vi[1])
            vi[12] |= vi[9];
        arrow_vm[a + 3] = vi[12];                                         /* NO_CLIP */
        f[21] = itof0(f[15]);
        if (!vi[7])
            break;
        if (n > 4096)
            return 0;
    }
    if (!vm_runs(vi[2]))
        return 0;
    return eng_end(0x358);
}

#define LX 8
#define LY 4
#define LZ 2
#define LW 1
#define LXYZ 14
#define BQE B(((v4){ ER.q, 0, 0, 0 }), 0)
#define LD(r, a) (f[r] = EQ(a))
#define LDI(r, i) (f[r] = EQ(vi[i]), INC(i))
#define STXYZ(a, x) __builtin_memcpy(arrow_vm + ((a) & 1023) * 4, &(x), 12)
#define STW(a, val) (arrow_vm[((a) & 1023) * 4 + 3] = (val))
#define MADDA(m, v, k) (ER.acc = vmadd(ER.acc, m, B(v, k)))
#define MULA(m, v, k) (ER.acc = vmul(m, B(v, k)))

static __inline__ float vu_rsqrt(float a, float b)
{
    double av = vu_in(a), bv = vu_in(b), r;
    int neg = ((fbits(a) ^ fbits(b)) & 0x80000000u) != 0;
    if (bv == 0)
        r = av == 0 ? (neg ? -0.0 : 0.0) : (neg ? -3.4028234663852886e38 : 3.4028234663852886e38);
    else
        r = av / (double)__builtin_sqrtf((float)(bv < 0 ? -bv : bv));
    return vu_out(r);
}

/* the SETUP the shadow, parallel and point engines share: the batch at TOP (the vertex count and GIF tag in qw 0,
   the envelope flag at 273), the packet at TOP + 0x125 */
static void eng_setup(int shadow)
{
    v4 *f = EF;
    u32 *vi = EV;
    vi[8] = sc_top & 0xffff;
    vi[13] = arrow_vm[((vi[8] + 273) & 1023) * 4] & 0xffff;
    vi[7] = arrow_vm[(vi[8] & 1023) * 4] & 0xffff;
    if (shadow) {
        ER.I = bitsf(0x30224000u);                                        /* loi 5.902620614506304e-10 */
        f[31] = lanes(f[31], vadd(vf0, BI(&ER)), LY); LD(30, vi[8]);
        ER.clip = 0;
        return;
    }
    LD(20, vi[8]);
    vi[3] = (vi[8] + 1) & 0xffff;
    vi[9] = 0x7fff;
    vi[7] &= vi[9];
    vi[4] = (vi[3] + vi[7]) & 0xffff;
    vi[5] = (vi[4] + vi[7]) & 0xffff;
    vi[6] = (vi[5] + vi[7]) & 0xffff;
    vi[2] = (vi[8] + 0x125) & 0xffff;
    vi[9] = 0x8000;
    vi[10] = (vi[2] + 1) & 0xffff;
    EQ(vi[2]) = f[20];
    vi[12] = arrow_vm[19 * 4] & 0xffff;
    ER.clip = 0;
}

/* ShadowEngine: the model flattened by the shadow matrix (qw 274-277, or the envelope's two at 274/278 blended by
   the weight in .w), one colour (0, 0, 0, qw 15 .x) */
static int shadow_engine(void)
{
    v4 *f = EF;
    u32 *vi = EV, n;
    eng_begin();
    eng_setup(1);
    if (!vi[13]) {
        LD(13, vi[8] + 274); LD(9, 0); LD(10, 1); LD(11, 2); LD(12, 3);   /* START */
        MULA(f[9], f[13], 0); LD(14, vi[8] + 275);
        MADDA(f[10], f[13], 1); LD(15, vi[8] + 276);
        MADDA(f[11], f[13], 2); LD(16, vi[8] + 277);
        f[1] = vmadd(ER.acc, f[12], B(f[13], 3)); LD(5, 4);
        MULA(f[9], f[14], 0); LD(6, 5);
        MADDA(f[10], f[14], 1); LD(7, 6);
        MADDA(f[11], f[14], 2); LD(8, 7);
        f[2] = vmadd(ER.acc, f[12], B(f[14], 3)); vi[3] = (vi[8] + 1) & 0xffff;
        MULA(f[9], f[15], 0); vi[9] = 0x7fff;
        MADDA(f[10], f[15], 1); vi[7] &= vi[9];
        MADDA(f[11], f[15], 2); vi[4] = (vi[3] + vi[7]) & 0xffff;
        f[3] = vmadd(ER.acc, f[12], B(f[15], 3)); vi[5] = (vi[4] + vi[7]) & 0xffff;
        MULA(f[9], f[16], 0); LDI(17, 5);
        MADDA(f[10], f[16], 1); vi[2] = (vi[8] + 0x125) & 0xffff;
        MADDA(f[11], f[16], 2); vi[9] = 0x8000;
        f[4] = vmadd(ER.acc, f[12], B(f[16], 3));
        {
            u32 a = (vi[2] & 1023) * 4, w[4];
            __builtin_memcpy(w, &f[30], 16);
            arrow_vm[a] = w[0]; arrow_vm[a + 2] = SHADOW_PRIM; arrow_vm[a + 3] = w[3];
        }
        MULA(f[1], f[17], 0); vi[10] = (vi[2] + 1) & 0xffff;
        MADDA(f[2], f[17], 1); vi[11] = arrow_vm[15 * 4] & 0xffff;
        MADDA(f[3], f[17], 2); arrow_vm[(vi[2] & 1023) * 4 + 1] = DW2_RUN_VERTICES_PRIM;
        f[18] = vmadd(ER.acc, f[4], B(vf0, 3));
        if (!vi[7])
            return 0;
        for (n = 0; ; n++) {                                              /* LOOP */
            CLIPW(&ER, f[18]); ER.q = vu_div(1.0f, f[18][3]);
            LDI(19, 3);
            LDI(17, 5);
            vi[7] = (vi[7] - 1) & 0xffff;
            vi[10] = (vi[10] + 3) & 0xffff;
            f[19][2] = vf0[3];
            f[20] = vmul(f[18], BQE); STW(vi[10] - 1, 0);
            STW(vi[10] - 2, vi[11]);
            f[19] = lanes(f[19], vmul(f[19], BQE), LXYZ);
            MULA(f[5], f[20], 0);
            MADDA(f[6], f[20], 1);
            MADDA(f[7], f[20], 2);
            {
                u32 z[3] = { 0, 0, 0 };
                __builtin_memcpy(arrow_vm + ((vi[10] - 2) & 1023) * 4, z, 12);
            }
            f[20] = vmadd(ER.acc, f[8], B(vf0, 3)); STXYZ(vi[10] - 3, f[19]);
            MULA(f[1], f[17], 0);
            MADDA(f[2], f[17], 1); vi[1] = (ER.clip & 0x3ffff) != 0;
            MADDA(f[3], f[17], 2);
            f[20] = ftoi_lanes(f[20], 16.0);
            if (vi[1])
                STW(vi[10] - 1, vi[9]);
            f[18] = vmadd(ER.acc, f[4], B(vf0, 3));                       /* NO_CLIP */
            STXYZ(vi[10] - 1, f[20]);
            if (!vi[7])
                break;
            if (n > 4096)
                return 0;
        }
    } else {
        vi[3] = (vi[8] + 1) & 0xffff;                                     /* ENVELOPE_START */
        vi[9] = 0x7fff;
        vi[7] &= vi[9];
        vi[4] = (vi[3] + vi[7]) & 0xffff;
        vi[5] = (vi[4] + vi[7]) & 0xffff;
        LD(17, vi[8] + 282); LD(13, 0); LD(14, 1); LD(15, 2); LD(16, 3);
        MULA(f[13], f[17], 0); LD(18, vi[8] + 283);
        MADDA(f[14], f[17], 1); LD(19, vi[8] + 284);
        MADDA(f[15], f[17], 2); LD(20, vi[8] + 285);
        f[1] = vmadd(ER.acc, f[16], B(f[17], 3)); LD(5, 4);
        MULA(f[13], f[18], 0); LD(6, 5);
        MADDA(f[14], f[18], 1); LD(7, 6);
        MADDA(f[15], f[18], 2); LD(8, 7);
        f[2] = vmadd(ER.acc, f[16], B(f[18], 3)); LD(9, vi[8] + 274);
        MULA(f[13], f[19], 0); LD(10, vi[8] + 275);
        MADDA(f[14], f[19], 1); LD(11, vi[8] + 276);
        MADDA(f[15], f[19], 2); LD(12, vi[8] + 277);
        f[3] = vmadd(ER.acc, f[16], B(f[19], 3)); LDI(21, 5);
        MULA(f[13], f[20], 0); vi[2] = (vi[8] + 0x125) & 0xffff;
        MADDA(f[14], f[20], 1); vi[9] = 0x8000;
        MADDA(f[15], f[20], 2);
        {
            u32 a = (vi[2] & 1023) * 4, w[4];
            __builtin_memcpy(w, &f[30], 16);
            arrow_vm[a] = w[0]; arrow_vm[a + 2] = SHADOW_PRIM; arrow_vm[a + 3] = w[3];
        }
        f[4] = vmadd(ER.acc, f[16], B(f[20], 3)); vi[10] = (vi[2] + 1) & 0xffff;
        f[22] = lanes(f[22], vsub(vf0, B(f[21], 3)), LW); vi[11] = arrow_vm[15 * 4] & 0xffff;
        MULA(f[9], f[21], 0); LD(13, vi[8] + 278);
        MADDA(f[10], f[21], 1); LD(14, vi[8] + 279);
        MADDA(f[11], f[21], 2); LD(15, vi[8] + 280);
        f[23] = vmadd(ER.acc, f[12], B(vf0, 3)); LD(16, vi[8] + 281);
        MULA(f[13], f[21], 0); arrow_vm[(vi[2] & 1023) * 4 + 1] = DW2_RUN_VERTICES_PRIM;
        MADDA(f[14], f[21], 1);
        MADDA(f[15], f[21], 2);
        f[24] = vmadd(ER.acc, f[16], B(vf0, 3));
        f[23] = vmul(f[23], B(f[21], 3));
        f[24] = vmul(f[24], B(f[22], 3));
        f[25] = vadd(f[23], f[24]);
        MULA(f[1], f[25], 0); LDI(21, 5);
        MADDA(f[2], f[25], 1);
        MADDA(f[3], f[25], 2);
        f[25] = vmadd(ER.acc, f[4], B(f[25], 3));
        if (!vi[7])
            return 0;
        for (n = 0; ; n++) {                                              /* ENVELOPE_LOOP */
            f[22] = lanes(f[22], vsub(vf0, B(f[21], 3)), LW);
            MULA(f[9], f[21], 0);
            MADDA(f[10], f[21], 1);
            CLIPW(&ER, f[25]); ER.q = vu_div(1.0f, f[25][3]);
            MADDA(f[11], f[21], 2); LDI(26, 3);
            f[23] = vmadd(ER.acc, f[12], B(vf0, 3));
            MULA(f[13], f[21], 0);
            MADDA(f[14], f[21], 1); vi[10] = (vi[10] + 3) & 0xffff;
            MADDA(f[15], f[21], 2); f[26][2] = vf0[3];
            f[24] = vmadd(ER.acc, f[16], B(vf0, 3)); STW(vi[10] - 2, vi[11]);
            f[25] = vmul(f[25], BQE); STW(vi[10] - 1, 0);
            f[23] = vmul(f[23], B(f[21], 3)); vi[7] = (vi[7] - 1) & 0xffff;
            f[26] = vmul(f[26], BQE);
            f[24] = vmul(f[24], B(f[22], 3));
            MULA(f[5], f[25], 0);
            {
                u32 z[3] = { 0, 0, 0 };
                __builtin_memcpy(arrow_vm + ((vi[10] - 2) & 1023) * 4, z, 12);
            }
            MADDA(f[6], f[25], 1);
            MADDA(f[7], f[25], 2); STXYZ(vi[10] - 3, f[26]);
            f[27] = vmadd(ER.acc, f[8], B(f[25], 3));
            f[25] = vadd(f[23], f[24]);
            vi[1] = (ER.clip & 0x3ffff) != 0;
            if (vi[1])
                STW(vi[10] - 1, vi[9]);
            f[27] = ftoi_lanes(f[27], 16.0); LDI(21, 5);                  /* ENVELOPE_NO_CLIP */
            MULA(f[1], f[25], 0);
            MADDA(f[2], f[25], 1);
            MADDA(f[3], f[25], 2);
            f[25] = vmadd(ER.acc, f[4], B(f[25], 3)); STXYZ(vi[10] - 1, f[27]);
            if (!vi[7])
                break;
            if (n > 4096)
                return 0;
        }
    }
    if (!vm_runs(vi[2]))                                                  /* KICK */
        return 0;
    return eng_end(0x208);
}

/* ParallelEngine: three directional lights (qw 8-10 by the inverse rotation), the light colours (11-14), the model
   matrix (274-277, or the envelope's two blended) */
static int parallel_engine(void)
{
    v4 *f = EF;
    u32 *vi = EV, n;
    eng_begin();
    eng_setup(0);
    if (!vi[7])
        return 0;
    if (!vi[13]) {
        LD(20, vi[8] + 274); LD(5, 0); LD(6, 1); LD(7, 2); LD(8, 3);      /* PARALLEL_START */
        MULA(f[5], f[20], 0); LD(21, vi[8] + 275);
        MADDA(f[6], f[20], 1); LD(22, vi[8] + 276);
        MADDA(f[7], f[20], 2); LD(23, vi[8] + 277);
        f[1] = vmadd(ER.acc, f[8], B(f[20], 3)); LD(9, 8);
        MULA(f[5], f[21], 0); LD(10, 9);
        MADDA(f[6], f[21], 1); LD(11, 10);
        MADDA(f[7], f[21], 2);
        f[2] = vmadd(ER.acc, f[8], B(f[21], 3));
        ER.acc = lanes(ER.acc, vmul(f[9], B(f[20], 0)), LXYZ);
        ER.acc = lanes(ER.acc, vmadd(ER.acc, f[10], B(f[20], 1)), LXYZ);
        f[29] = lanes(f[29], vmadd(ER.acc, f[11], B(f[20], 2)), LXYZ);
        ER.acc = lanes(ER.acc, vmul(f[9], B(f[21], 0)), LXYZ);
        ER.acc = lanes(ER.acc, vmadd(ER.acc, f[10], B(f[21], 1)), LXYZ);
        f[30] = lanes(f[30], vmadd(ER.acc, f[11], B(f[21], 2)), LXYZ);
        ER.acc = lanes(ER.acc, vmul(f[9], B(f[22], 0)), LXYZ);
        ER.acc = lanes(ER.acc, vmadd(ER.acc, f[10], B(f[22], 1)), LXYZ);
        f[31] = lanes(f[31], vmadd(ER.acc, f[11], B(f[22], 2)), LXYZ);
        MULA(f[5], f[22], 0); LDI(20, 5);
        MADDA(f[6], f[22], 1); LDI(16, 6);
        MADDA(f[7], f[22], 2);
        f[3] = vmadd(ER.acc, f[8], B(f[22], 3));
        MULA(f[5], f[23], 0);
        MADDA(f[6], f[23], 1);
        MADDA(f[7], f[23], 2);
        f[4] = vmadd(ER.acc, f[8], B(f[23], 3));
        ER.acc = lanes(ER.acc, vmul(f[29], B(f[16], 0)), LXYZ); LDI(22, 3);
        ER.acc = lanes(ER.acc, vmadd(ER.acc, f[30], B(f[16], 1)), LXYZ); LDI(23, 4);
        f[10] = lanes(f[10], vmadd(ER.acc, f[31], B(f[16], 2)), LXYZ);
        MULA(f[1], f[20], 0); LD(12, 11);
        MADDA(f[2], f[20], 1); LD(13, 12);
        MADDA(f[3], f[20], 2); LD(14, 13);
        f[9] = vmadd(ER.acc, f[4], B(vf0, 3)); LD(15, 14);
        f[10] = lanes(f[10], vmax(f[10], B(vf0, 0)), LXYZ); LDI(20, 5);
        f[23] = itof0(f[23]);
        for (n = 0; ; n++) {                                              /* PARALLEL_LOOP */
            CLIPW(&ER, f[9]); ER.q = vu_div(1.0f, f[9][3]);
            MULA(f[1], f[20], 0); LDI(21, 6);
            MADDA(f[2], f[20], 1); f[22][2] = vf0[3];
            MADDA(f[3], f[20], 2);
            f[11] = vmadd(ER.acc, f[4], B(vf0, 3)); LD(5, 4);
            MULA(f[12], f[10], 0); LD(6, 5);
            MADDA(f[13], f[10], 1); LD(7, 6);
            f[27] = vmul(f[9], BQE); LD(8, 7);
            MADDA(f[14], f[10], 2); vi[10] = (vi[10] + 3) & 0xffff;
            f[28] = vmadd(ER.acc, f[15], B(vf0, 3)); vi[11] = vi[12];
            f[22] = lanes(f[22], vmul(f[22], BQE), LXYZ); LDI(20, 5);
            MULA(f[5], f[27], 0); f[9] = f[11];
            MADDA(f[6], f[27], 1); vi[7] = (vi[7] - 1) & 0xffff;
            f[28] = vmin(f[28], B(vf0, 3)); vi[1] = (ER.clip & 0x3ffff) != 0;
            MADDA(f[7], f[27], 2);
            f[26] = vmadd(ER.acc, f[8], B(f[27], 3)); STXYZ(vi[10] - 3, f[22]);
            if (vi[1])
                vi[11] = vi[12] | vi[9];
            ER.acc = lanes(ER.acc, vmul(f[29], B(f[21], 0)), LXYZ);       /* PARALLEL_NO_CLIP */
            f[28] = vmul(f[23], f[28]);
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[30], B(f[21], 1)), LXYZ); LDI(23, 4);
            f[26] = ftoi_lanes(f[26], 16.0); LDI(22, 3);
            f[10] = lanes(f[10], vmadd(ER.acc, f[31], B(f[21], 2)), LXYZ); STW(vi[10] - 1, vi[11]);
            f[28] = ftoi_lanes(f[28], 1.0);
            f[23] = itof0(f[23]);
            STXYZ(vi[10] - 1, f[26]);
            f[10] = lanes(f[10], vmax(f[10], B(vf0, 0)), LXYZ);
            EQ(vi[10] - 2) = f[28];
            if (!vi[7])
                break;
            if (n > 4096)
                return 0;
        }
    } else {
        LD(16, vi[8] + 282); LD(5, 0); LD(6, 1); LD(7, 2); LD(8, 3);      /* PARALLEL_ENVELOPE_START */
        MULA(f[5], f[16], 0); LD(17, vi[8] + 283);
        MADDA(f[6], f[16], 1); LD(18, vi[8] + 284);
        MADDA(f[7], f[16], 2); LD(19, vi[8] + 285);
        f[1] = vmadd(ER.acc, f[8], B(f[16], 3));
        MULA(f[5], f[17], 0);
        MADDA(f[6], f[17], 1);
        MADDA(f[7], f[17], 2);
        f[2] = vmadd(ER.acc, f[8], B(f[17], 3)); LDI(30, 5);
        MULA(f[5], f[18], 0); LD(24, vi[8] + 278);
        MADDA(f[6], f[18], 1); LD(25, vi[8] + 279);
        MADDA(f[7], f[18], 2); LD(26, vi[8] + 280);
        f[3] = vmadd(ER.acc, f[8], B(f[18], 3)); LD(27, vi[8] + 281);
        MULA(f[5], f[19], 0); LDI(31, 6);
        MADDA(f[6], f[19], 1);
        MADDA(f[7], f[19], 2);
        f[4] = vmadd(ER.acc, f[8], B(f[19], 3));
        for (n = 0; ; n++) {                                              /* PARALLEL_ENVELOPE_LOOP */
            f[9] = lanes(f[9], vsub(vf0, B(f[30], 3)), LW); LD(20, vi[8] + 274);
            ER.acc = lanes(ER.acc, vmul(f[24], B(f[31], 0)), LXYZ); LD(21, vi[8] + 275);
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[25], B(f[31], 1)), LXYZ); LD(22, vi[8] + 276);
            f[10] = lanes(f[10], vmadd(ER.acc, f[26], B(f[31], 2)), LXYZ); LD(23, vi[8] + 277);
            ER.acc = lanes(ER.acc, vmul(f[20], B(f[31], 0)), LXYZ); LD(16, vi[8] + 282);
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[21], B(f[31], 1)), LXYZ); LD(17, vi[8] + 283);
            f[11] = lanes(f[11], vmadd(ER.acc, f[22], B(f[31], 2)), LXYZ); LD(18, vi[8] + 284);
            f[10] = lanes(f[10], vmul(f[10], B(f[9], 3)), LXYZ); LD(19, vi[8] + 285);
            MULA(f[24], f[30], 0); LD(6, 8);
            MADDA(f[25], f[30], 1); LD(7, 9);
            f[11] = lanes(f[11], vmul(f[11], B(f[30], 3)), LXYZ);
            MADDA(f[26], f[30], 2); LD(8, 10);
            f[28] = vmadd(ER.acc, f[27], B(vf0, 3));
            MULA(f[20], f[30], 0); LD(12, 11);
            f[5] = lanes(f[5], vadd(f[10], f[11]), LXYZ); LD(14, 13);
            MADDA(f[21], f[30], 1); LD(13, 12);
            MADDA(f[22], f[30], 2); LD(15, 14);
            f[29] = vmadd(ER.acc, f[23], B(vf0, 3));
            ER.acc = lanes(ER.acc, vmul(f[16], B(f[5], 0)), LXYZ);
            f[28] = vmul(f[28], B(f[9], 3));
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[17], B(f[5], 1)), LXYZ);
            f[29] = vmul(f[29], B(f[30], 3)); LDI(31, 6);
            f[5] = lanes(f[5], vmadd(ER.acc, f[18], B(f[5], 2)), LXYZ); LDI(30, 5);
            LDI(17, 3);
            f[27] = vadd(f[28], f[29]);
            ER.acc = lanes(ER.acc, vmul(f[6], B(f[5], 0)), LXYZ);
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[7], B(f[5], 1)), LXYZ); f[17][2] = vf0[3];
            f[5] = lanes(f[5], vmadd(ER.acc, f[8], B(f[5], 2)), LXYZ);
            MULA(f[1], f[27], 0);
            MADDA(f[2], f[27], 1);
            MADDA(f[3], f[27], 2);
            f[29] = vmadd(ER.acc, f[4], B(f[27], 3));
            f[28] = lanes(f[28], vmax(f[5], B(vf0, 0)), LXYZ);
            CLIPW(&ER, f[29]); ER.q = vu_div(1.0f, f[29][3]);
            MULA(f[12], f[28], 0); LDI(16, 4);
            MADDA(f[13], f[28], 1);
            MADDA(f[14], f[28], 2); vi[10] = (vi[10] + 3) & 0xffff;
            f[28] = vmadd(ER.acc, f[15], B(vf0, 3));
            LD(21, 4);
            f[16] = itof0(f[16]); LD(22, 5);
            f[29] = vmul(f[29], BQE); LD(23, 6);
            f[28] = vmin(f[28], B(vf0, 3)); LD(24, 7);
            f[17] = lanes(f[17], vmul(f[17], BQE), LXYZ); vi[11] = vi[12];
            vi[7] = (vi[7] - 1) & 0xffff;
            MULA(f[21], f[29], 0); vi[1] = (ER.clip & 0x3ffff) != 0;
            f[16] = vmul(f[28], f[16]);
            MADDA(f[22], f[29], 1); STXYZ(vi[10] - 3, f[17]);
            MADDA(f[23], f[29], 2); LD(25, vi[8] + 279);
            f[29] = vmadd(ER.acc, f[24], B(f[29], 3)); LD(26, vi[8] + 280);
            f[16] = ftoi_lanes(f[16], 1.0); LD(27, vi[8] + 281);
            f[29] = lanes(f[29], ftoi_lanes(f[29], 16.0), LXYZ); EQ(vi[10] - 2) = f[16];
            if (vi[1])
                vi[11] = vi[12] | vi[9];
            LD(24, vi[8] + 278);                                          /* PARALLEL_ENVELOPE_NO_CLIP */
            STW(vi[10] - 1, vi[11]);
            STXYZ(vi[10] - 1, f[29]);
            if (!vi[7])
                break;
            if (n > 4096)
                return 0;
        }
    }
    if (!vm_runs(vi[2]))                                                  /* KICK */
        return 0;
    return eng_end(0x2d0);
}

/* PointEngine: three point lights (qw 8-10, moved into the model's space by the inverse of its matrix), each lit
   by the normal against the normalised direction to the light, the light colours (11-14) */
static int point_engine(void)
{
    v4 *f = EF;
    u32 *vi = EV, n;
    eng_begin();
    eng_setup(0);
    if (!vi[7])
        return 0;
    if (!vi[13]) {
        f[30] = lanes(f[30], vsub(vf0, B(vf0, 3)), LXYZ); LD(9, vi[8] + 274);    /* POINT_START */
        f[31] = lanes(f[31], vadd(vf0, B(vf0, 3)), LXYZ); LD(5, 0);
        LD(6, 1); LD(7, 2); LD(8, 3);
        MULA(f[5], f[9], 0); LD(10, vi[8] + 275);
        MADDA(f[6], f[9], 1); LD(11, vi[8] + 276);
        MADDA(f[7], f[9], 2); LD(12, vi[8] + 277);
        f[1] = vmadd(ER.acc, f[8], B(f[9], 3)); f[30][3] = vf0[3];
        MULA(f[5], f[10], 0); f[31][3] = vf0[3];
        MADDA(f[6], f[10], 1);
        MADDA(f[7], f[10], 2);
        f[2] = vmadd(ER.acc, f[8], B(f[10], 3));
        MULA(f[5], f[11], 0);
        MADDA(f[6], f[11], 1);
        MADDA(f[7], f[11], 2);
        f[3] = vmadd(ER.acc, f[8], B(f[11], 3));
        MULA(f[5], f[12], 0);
        MADDA(f[6], f[12], 1);
        MADDA(f[7], f[12], 2);
        f[4] = vmadd(ER.acc, f[8], B(f[12], 3));
        f[16] = vmul(f[30], f[12]);
        f[13] = lanes(f[13], vmul(f[31], B(f[9], 0)), LX); f[13][3] = vf0[0];
        f[14] = lanes(f[14], vmul(f[31], B(f[9], 1)), LX); f[14][3] = vf0[0];
        f[15] = lanes(f[15], vmul(f[31], B(f[9], 2)), LX); f[15][3] = vf0[0];
        f[13] = lanes(f[13], vmul(f[31], B(f[10], 0)), LY); LD(17, 8);
        f[14] = lanes(f[14], vmul(f[31], B(f[10], 1)), LY); LD(18, 9);
        f[15] = lanes(f[15], vmul(f[31], B(f[10], 2)), LY); LD(19, 10);
        f[13] = lanes(f[13], vmul(f[31], B(f[11], 0)), LZ);
        f[14] = lanes(f[14], vmul(f[31], B(f[11], 1)), LZ);
        f[15] = lanes(f[15], vmul(f[31], B(f[11], 2)), LZ);
        MULA(vf0, f[16], 3);
        MADDA(f[13], f[16], 0);
        MADDA(f[14], f[16], 1);
        f[16] = vmadd(ER.acc, f[15], B(f[16], 2));
        MULA(f[13], f[17], 0); MADDA(f[14], f[17], 1); MADDA(f[15], f[17], 2);
        f[28] = vmadd(ER.acc, f[16], B(f[17], 3));
        MULA(f[13], f[18], 0); MADDA(f[14], f[18], 1); MADDA(f[15], f[18], 2);
        f[29] = vmadd(ER.acc, f[16], B(f[18], 3));
        MULA(f[13], f[19], 0); LDI(27, 5);
        MADDA(f[14], f[19], 1); MADDA(f[15], f[19], 2);
        f[30] = vmadd(ER.acc, f[16], B(f[19], 3));
        f[5] = lanes(f[5], vsub(f[28], f[27]), LXYZ);
        f[6] = lanes(f[6], vsub(f[29], f[27]), LXYZ);
        f[7] = lanes(f[7], vsub(f[30], f[27]), LXYZ);
        f[8] = lanes(f[8], vmul(f[5], f[5]), LXYZ);
        f[9] = lanes(f[9], vmul(f[6], f[6]), LXYZ);
        ER.acc = lanes(ER.acc, vmul(f[5], B(f[5], 0)), LX);
        f[10] = lanes(f[10], vmul(f[7], f[7]), LXYZ);
        ER.acc = lanes(ER.acc, vmadd(ER.acc, f[31], B(f[8], 1)), LX);
        f[8] = lanes(f[8], vmadd(ER.acc, f[31], B(f[8], 2)), LX);
        ER.acc = lanes(ER.acc, vmul(f[6], B(f[6], 0)), LX);
        ER.acc = lanes(ER.acc, vmadd(ER.acc, f[31], B(f[9], 1)), LX);
        f[9] = lanes(f[9], vmadd(ER.acc, f[31], B(f[9], 2)), LX);
        for (n = 0; ; n++) {                                              /* POINT_LOOP */
            ER.acc = lanes(ER.acc, vmul(f[7], B(f[7], 0)), LX); ER.q = vu_rsqrt(1.0f, f[8][0]);
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[31], B(f[10], 1)), LX); vi[7] = (vi[7] - 1) & 0xffff;
            f[10] = lanes(f[10], vmadd(ER.acc, f[31], B(f[10], 2)), LX);
            MULA(f[1], f[27], 0);
            MADDA(f[2], f[27], 1); vi[10] = (vi[10] + 3) & 0xffff;
            MADDA(f[3], f[27], 2);
            f[26] = vmadd(ER.acc, f[4], B(vf0, 3)); LDI(27, 5);
            vi[11] = vi[12];
            f[5] = lanes(f[5], vmul(f[5], BQE), LXYZ); ER.q = vu_rsqrt(1.0f, f[9][0]);
            f[11] = lanes(f[11], vmul(f[31], B(f[5], 0)), LX);
            f[12] = lanes(f[12], vmul(f[31], B(f[5], 1)), LX);
            f[13] = lanes(f[13], vmul(f[31], B(f[5], 2)), LX);
            f[5] = lanes(f[5], vsub(f[28], f[27]), LXYZ);
            f[8] = lanes(f[8], vmul(f[5], f[5]), LXYZ);
            f[6] = lanes(f[6], vmul(f[6], BQE), LXYZ); ER.q = vu_rsqrt(1.0f, f[10][0]);
            f[11] = lanes(f[11], vmul(f[31], B(f[6], 0)), LY);
            f[12] = lanes(f[12], vmul(f[31], B(f[6], 1)), LY);
            f[13] = lanes(f[13], vmul(f[31], B(f[6], 2)), LY);
            f[6] = lanes(f[6], vsub(f[29], f[27]), LXYZ);
            f[9] = lanes(f[9], vmul(f[6], f[6]), LXYZ);
            LDI(22, 3);
            f[7] = lanes(f[7], vmul(f[7], BQE), LXYZ); ER.q = vu_div(1.0f, f[26][3]);
            CLIPW(&ER, f[26]);
            f[22][2] = vf0[3];
            f[11] = lanes(f[11], vmul(f[31], B(f[7], 0)), LZ); LDI(24, 6);
            f[12] = lanes(f[12], vmul(f[31], B(f[7], 1)), LZ); LD(16, 11);
            f[13] = lanes(f[13], vmul(f[31], B(f[7], 2)), LZ); LD(17, 12);
            f[7] = lanes(f[7], vsub(f[30], f[27]), LXYZ); LD(18, 13);
            ER.acc = lanes(ER.acc, vmul(f[11], B(f[24], 0)), LXYZ); LD(19, 14);
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[12], B(f[24], 1)), LXYZ); LDI(15, 4);
            f[24] = lanes(f[24], vmadd(ER.acc, f[13], B(f[24], 2)), LXYZ);
            f[22] = lanes(f[22], vmul(f[22], BQE), LXYZ);
            f[26] = vmul(f[26], BQE);
            f[10] = lanes(f[10], vmul(f[7], f[7]), LXYZ); vi[1] = (ER.clip & 0x3ffff) != 0;
            f[24] = lanes(f[24], vmax(f[24], B(vf0, 0)), LXYZ);
            f[15] = itof0(f[15]); STXYZ(vi[10] - 3, f[22]);
            if (vi[1])
                vi[11] = vi[12] | vi[9];
            MULA(f[16], f[24], 0); LD(20, 4);                             /* POINT_NO_CLIP */
            MADDA(f[17], f[24], 1); LD(21, 5);
            MADDA(f[18], f[24], 2); LD(22, 6);
            f[24] = vmadd(ER.acc, f[19], B(vf0, 3)); LD(23, 7);
            MULA(f[20], f[26], 0); STW(vi[10] - 1, vi[11]);
            MADDA(f[21], f[26], 1);
            MADDA(f[22], f[26], 2);
            f[24] = vmin(f[24], B(vf0, 3));
            f[23] = vmadd(ER.acc, f[23], B(f[26], 3));
            ER.acc = lanes(ER.acc, vmul(f[5], B(f[5], 0)), LX);
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[31], B(f[8], 1)), LX);
            f[24] = vmul(f[24], f[15]);
            f[23] = ftoi_lanes(f[23], 16.0);
            f[8] = lanes(f[8], vmadd(ER.acc, f[31], B(f[8], 2)), LX);
            ER.acc = lanes(ER.acc, vmul(f[6], B(f[6], 0)), LX);
            f[24] = ftoi_lanes(f[24], 1.0);
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[31], B(f[9], 1)), LX); STXYZ(vi[10] - 1, f[23]);
            f[9] = lanes(f[9], vmadd(ER.acc, f[31], B(f[9], 2)), LX);
            EQ(vi[10] - 2) = f[24];
            if (!vi[7])
                break;
            if (n > 4096)
                return 0;
        }
    } else {
        f[30] = lanes(f[30], vsub(vf0, B(vf0, 3)), LXYZ); LD(9, vi[8] + 282);    /* POINT_ENVELOPE_START */
        f[31] = lanes(f[31], vadd(vf0, B(vf0, 3)), LXYZ); LD(5, 0);
        LD(6, 1); LD(7, 2); LD(8, 3);
        MULA(f[5], f[9], 0); LD(10, vi[8] + 283);
        MADDA(f[6], f[9], 1); LD(11, vi[8] + 284);
        MADDA(f[7], f[9], 2); LD(12, vi[8] + 285);
        f[1] = vmadd(ER.acc, f[8], B(f[9], 3)); LD(13, vi[8] + 278);
        MULA(f[5], f[10], 0); LD(14, vi[8] + 279);
        MADDA(f[6], f[10], 1); LD(15, vi[8] + 280);
        MADDA(f[7], f[10], 2); LD(16, vi[8] + 281);
        f[2] = vmadd(ER.acc, f[8], B(f[10], 3)); f[30][3] = vf0[3];
        MULA(f[5], f[11], 0); f[31][3] = vf0[3];
        MADDA(f[6], f[11], 1); LD(17, vi[8] + 274);
        MADDA(f[7], f[11], 2); LD(18, vi[8] + 275);
        f[3] = vmadd(ER.acc, f[8], B(f[11], 3)); LD(19, vi[8] + 276);
        MULA(f[5], f[12], 0); LD(20, vi[8] + 277);
        MADDA(f[6], f[12], 1);
        MADDA(f[7], f[12], 2);
        f[4] = vmadd(ER.acc, f[8], B(f[12], 3));
        f[24] = vmul(f[30], f[12]);
        f[21] = lanes(f[21], vmul(f[31], B(f[9], 0)), LX); f[21][3] = vf0[0];
        f[22] = lanes(f[22], vmul(f[31], B(f[9], 1)), LX); f[22][3] = vf0[0];
        f[23] = lanes(f[23], vmul(f[31], B(f[9], 2)), LX); f[23][3] = vf0[0];
        f[21] = lanes(f[21], vmul(f[31], B(f[10], 0)), LY); LD(28, 8);
        f[22] = lanes(f[22], vmul(f[31], B(f[10], 1)), LY); LD(29, 9);
        f[23] = lanes(f[23], vmul(f[31], B(f[10], 2)), LY); LD(30, 10);
        f[21] = lanes(f[21], vmul(f[31], B(f[11], 0)), LZ);
        f[22] = lanes(f[22], vmul(f[31], B(f[11], 1)), LZ);
        f[23] = lanes(f[23], vmul(f[31], B(f[11], 2)), LZ);
        MULA(vf0, f[24], 3);
        MADDA(f[21], f[24], 0);
        MADDA(f[22], f[24], 1);
        f[24] = vmadd(ER.acc, f[23], B(f[24], 2));
        MULA(f[21], f[28], 0); MADDA(f[22], f[28], 1); MADDA(f[23], f[28], 2);
        f[28] = vmadd(ER.acc, f[24], B(f[28], 3));
        MULA(f[21], f[29], 0); MADDA(f[22], f[29], 1); MADDA(f[23], f[29], 2);
        f[29] = vmadd(ER.acc, f[24], B(f[29], 3));
        MULA(f[21], f[30], 0); LDI(27, 5);
        MADDA(f[22], f[30], 1); MADDA(f[23], f[30], 2);
        f[30] = vmadd(ER.acc, f[24], B(f[30], 3));
        for (n = 0; ; n++) {                                              /* POINT_ENVELOPE_LOOP */
            f[11] = lanes(f[11], vsub(vf0, B(f[27], 3)), LW); f[12] = f[27];
            MULA(f[17], f[27], 0); MADDA(f[18], f[27], 1); MADDA(f[19], f[27], 2);
            f[21] = vmadd(ER.acc, f[20], B(vf0, 3));
            MULA(f[13], f[27], 0); MADDA(f[14], f[27], 1); MADDA(f[15], f[27], 2);
            f[22] = vmadd(ER.acc, f[16], B(vf0, 3));
            f[21] = vmul(f[21], B(f[27], 3));
            f[22] = vmul(f[22], B(f[11], 3));
            f[21] = vadd(f[21], f[22]);
            f[5] = lanes(f[5], vsub(f[28], f[21]), LXYZ);
            f[6] = lanes(f[6], vsub(f[29], f[21]), LXYZ);
            f[7] = lanes(f[7], vsub(f[30], f[21]), LXYZ);
            f[8] = lanes(f[8], vmul(f[5], f[5]), LXYZ);
            f[9] = lanes(f[9], vmul(f[6], f[6]), LXYZ);
            f[10] = lanes(f[10], vmul(f[7], f[7]), LXYZ);
            ER.acc = lanes(ER.acc, vmul(f[5], B(f[5], 0)), LX);
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[31], B(f[8], 1)), LX);
            f[25] = lanes(f[25], vmadd(ER.acc, f[31], B(f[8], 2)), LX);
            ER.acc = lanes(ER.acc, vmul(f[6], B(f[6], 0)), LX);
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[31], B(f[9], 1)), LX);
            f[26] = lanes(f[26], vmadd(ER.acc, f[31], B(f[9], 2)), LX);
            ER.acc = lanes(ER.acc, vmul(f[7], B(f[7], 0)), LX); ER.q = vu_rsqrt(1.0f, f[25][0]);
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[31], B(f[10], 1)), LX); vi[7] = (vi[7] - 1) & 0xffff;
            f[27] = lanes(f[27], vmadd(ER.acc, f[31], B(f[10], 2)), LX);
            MULA(f[1], f[21], 0); LDI(24, 6);
            MADDA(f[2], f[21], 1); vi[10] = (vi[10] + 3) & 0xffff;
            MADDA(f[3], f[21], 2);
            f[21] = vmadd(ER.acc, f[4], B(f[21], 3));
            ER.acc = lanes(ER.acc, vmul(f[17], B(f[24], 0)), LXYZ); vi[11] = vi[12];
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[18], B(f[24], 1)), LXYZ);
            f[23] = lanes(f[23], vmadd(ER.acc, f[19], B(f[24], 2)), LXYZ);
            ER.acc = lanes(ER.acc, vmul(f[13], B(f[24], 0)), LXYZ);
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[14], B(f[24], 1)), LXYZ);
            f[24] = lanes(f[24], vmadd(ER.acc, f[15], B(f[24], 2)), LXYZ);
            f[5] = lanes(f[5], vmul(f[5], BQE), LXYZ); ER.q = vu_rsqrt(1.0f, f[26][0]);
            f[23] = lanes(f[23], vmul(f[23], B(f[12], 3)), LXYZ);
            f[24] = lanes(f[24], vmul(f[24], B(f[11], 3)), LXYZ);
            f[8] = lanes(f[8], vmul(f[31], B(f[5], 0)), LX);
            f[9] = lanes(f[9], vmul(f[31], B(f[5], 1)), LX);
            f[10] = lanes(f[10], vmul(f[31], B(f[5], 2)), LX);
            f[24] = lanes(f[24], vadd(f[23], f[24]), LXYZ);
            f[6] = lanes(f[6], vmul(f[6], BQE), LXYZ); ER.q = vu_rsqrt(1.0f, f[27][0]);
            LDI(22, 3);
            f[8] = lanes(f[8], vmul(f[31], B(f[6], 0)), LY);
            f[9] = lanes(f[9], vmul(f[31], B(f[6], 1)), LY); f[22][2] = vf0[3];
            f[10] = lanes(f[10], vmul(f[31], B(f[6], 2)), LY);
            f[7] = lanes(f[7], vmul(f[7], BQE), LXYZ); ER.q = vu_div(1.0f, f[21][3]);
            CLIPW(&ER, f[21]); LDI(27, 5);
            LD(16, 11);
            LD(17, 12);
            f[8] = lanes(f[8], vmul(f[31], B(f[7], 0)), LZ); LD(18, 13);
            f[9] = lanes(f[9], vmul(f[31], B(f[7], 1)), LZ); LD(19, 14);
            f[10] = lanes(f[10], vmul(f[31], B(f[7], 2)), LZ);
            f[21] = vmul(f[21], BQE);
            ER.acc = lanes(ER.acc, vmul(f[8], B(f[24], 0)), LXYZ);
            ER.acc = lanes(ER.acc, vmadd(ER.acc, f[9], B(f[24], 1)), LXYZ); LDI(15, 4);
            f[24] = lanes(f[24], vmadd(ER.acc, f[10], B(f[24], 2)), LXYZ);
            f[22] = lanes(f[22], vmul(f[22], BQE), LXYZ); vi[1] = (ER.clip & 0x3ffff) != 0;
            f[15] = itof0(f[15]);
            if (vi[1])
                vi[11] = vi[12] | vi[9];
            f[24] = lanes(f[24], vmax(f[24], B(vf0, 0)), LXYZ);           /* POINT_ENVELOPE_NO_CLIP */
            STXYZ(vi[10] - 3, f[22]);
            STW(vi[10] - 1, vi[11]);
            MULA(f[16], f[24], 0); LD(11, 4);
            MADDA(f[17], f[24], 1); LD(12, 5);
            MADDA(f[18], f[24], 2); LD(13, 6);
            f[24] = vmadd(ER.acc, f[19], B(vf0, 3)); LD(14, 7);
            MULA(f[11], f[21], 0); LD(17, vi[8] + 274);
            MADDA(f[12], f[21], 1); LD(18, vi[8] + 275);
            MADDA(f[13], f[21], 2); LD(19, vi[8] + 276);
            f[24] = vmin(f[24], B(vf0, 3)); LD(20, vi[8] + 277);
            f[21] = vmadd(ER.acc, f[14], B(f[21], 3));
            LD(13, vi[8] + 278);
            f[24] = vmul(f[24], f[15]); LD(14, vi[8] + 279);
            f[21] = ftoi_lanes(f[21], 16.0); LD(15, vi[8] + 280);
            LD(16, vi[8] + 281);
            f[24] = ftoi_lanes(f[24], 1.0);
            STXYZ(vi[10] - 1, f[21]);
            EQ(vi[10] - 2) = f[24];
            if (!vi[7])
                break;
            if (n > 4096)
                return 0;
        }
    }
    if (!vm_runs(vi[2]))                                                  /* KICK */
        return 0;
    return eng_end(0x510);
}

/* ParticleVu1 (the C++ scenes' particles, uploaded by CBaseScene::Create to 0x2000): per batch a quad, its four
   corners (TOP + 0-3) through the model matrix (qw 0-3) and the camera (4-7), each with its texture coordinate
   (8-11) and colour (TOP + 4, the run qw 16 copied before them: dw2_run); kicked from TOP + 10 unless a corner is outside
   the clip volume. */
static int particle_vu1(void)
{
    v4 *f = EF;
    u32 *vi = EV;
    eng_begin();
    vi[8] = sc_top & 0xffff;                                       /* PARTICLE */
    LD(1, vi[8]); LD(5, 0); LD(6, 1); LD(7, 2); LD(8, 3);
    MULA(f[5], f[1], 0); LD(2, vi[8] + 1);
    MADDA(f[6], f[1], 1); MADDA(f[7], f[1], 2);
    f[9] = vmadd(ER.acc, f[8], B(f[1], 3));
    MULA(f[5], f[2], 0); LD(3, vi[8] + 2);
    MADDA(f[6], f[2], 1); MADDA(f[7], f[2], 2);
    f[10] = vmadd(ER.acc, f[8], B(f[2], 3)); ER.clip = 0;
    MULA(f[5], f[3], 0); LD(4, vi[8] + 3);
    MADDA(f[6], f[3], 1); LD(20, 16);
    MADDA(f[7], f[3], 2); LD(21, vi[8] + 4);
    f[11] = vmadd(ER.acc, f[8], B(f[3], 3)); vi[2] = 8;
    MULA(f[5], f[4], 0); vi[3] = (vi[8] + 0xa) & 0xffff;
    MADDA(f[6], f[4], 1);
    MADDA(f[7], f[4], 2); EQ(vi[3]) = f[20]; INC(3);
    f[12] = vmadd(ER.acc, f[8], B(f[4], 3)); EQ(vi[3]) = f[21]; INC(3);
    LD(14, vi[2] + 4);
    LDI(13, 2);
    LD(18, vi[2] + 4);
    LDI(17, 2);
    MULA(f[9], f[14], 0); LD(5, 4);
    MADDA(f[10], f[14], 1); LD(6, 5);
    MADDA(f[11], f[14], 2); LD(7, 6);
    f[15] = vmadd(ER.acc, f[12], B(f[14], 3)); LD(8, 7);
    MULA(f[9], f[18], 0); LD(22, vi[2] + 4);
    MADDA(f[10], f[18], 1); LDI(21, 2);
    MADDA(f[11], f[18], 2); LD(26, vi[2] + 4);
    CLIPW(&ER, f[15]); ER.q = vu_div(1.0f, f[15][3]);
    f[19] = vmadd(ER.acc, f[12], B(f[18], 3)); LDI(25, 2);
    MULA(f[9], f[22], 0); MADDA(f[10], f[22], 1); MADDA(f[11], f[22], 2);
    f[23] = vmadd(ER.acc, f[12], B(f[22], 3));
    f[15] = vmul(f[15], BQE);
    CLIPW(&ER, f[19]); ER.q = vu_div(1.0f, f[19][3]);
    MULA(f[5], f[15], 0); MADDA(f[6], f[15], 1); MADDA(f[7], f[15], 2);
    f[16] = vmadd(ER.acc, f[8], B(f[15], 3));
    MULA(f[9], f[26], 0); MADDA(f[10], f[26], 1); MADDA(f[11], f[26], 2);
    f[27] = vmadd(ER.acc, f[12], B(f[26], 3));
    f[19] = vmul(f[19], BQE);
    CLIPW(&ER, f[23]); ER.q = vu_div(1.0f, f[23][3]);
    f[16] = ftoi_lanes(f[16], 16.0); EQ(vi[3]) = f[13]; INC(3);
    MULA(f[5], f[19], 0); MADDA(f[6], f[19], 1); MADDA(f[7], f[19], 2);
    f[20] = vmadd(ER.acc, f[8], B(f[19], 3)); EQ(vi[3]) = f[16]; INC(3);
    f[23] = vmul(f[23], BQE);
    CLIPW(&ER, f[27]); ER.q = vu_div(1.0f, f[27][3]);
    MULA(f[5], f[23], 0);
    f[20] = ftoi_lanes(f[20], 16.0); EQ(vi[3]) = f[17]; INC(3);
    MADDA(f[6], f[23], 1); MADDA(f[7], f[23], 2);
    f[24] = vmadd(ER.acc, f[8], B(f[23], 3));
    f[27] = vmul(f[27], BQE); EQ(vi[3]) = f[20]; INC(3);
    f[24] = ftoi_lanes(f[24], 16.0); EQ(vi[3]) = f[21]; INC(3);
    MULA(f[5], f[27], 0); MADDA(f[6], f[27], 1); MADDA(f[7], f[27], 2);
    f[28] = vmadd(ER.acc, f[8], B(f[27], 3)); EQ(vi[3]) = f[24]; INC(3);
    f[28] = ftoi_lanes(f[28], 16.0); EQ(vi[3]) = f[25]; INC(3);
    EQ(vi[3]) = f[28]; INC(3);
    vi[2] = (vi[2] + 1) & 0xffff;
    vi[1] = (ER.clip & 0xffffff) != 0;
    vi[6] = (vi[8] + 0xa) & 0xffff;
    if (vi[1])
        return eng_end(0x22e0);
    if (!vm_runs(vi[6]))                                                  /* KICK (MakeParticleDataPS2's run) */
        return 0;
    return eng_end(0x2310);
}

/* ---------------------------------------------------------------- the scenes' jobs

   What the C++ scenes' builders hand over (port/include/dw2_native.h), recorded on the game thread as a frame's
   list of operations, each naming what the PS2 sent and where its program reads it: the camera and lights and an
   object's matrix in the scene's block (qw 0-19), a batch's vertex mode and matrices and the batch itself at TOP,
   the engine (which starts the double buffer again, as its upload's BASE 0x14 and OFFSET 0x1f6 did), a program's
   start (MSCAL) and continuation (MSCNT). A job is a run of them, announced in the packet by one DMA tag (cnt, no
   data) whose upper words are two VIF MARKs: 0x4c00 | slot << 12, then 0x8000 | the job's index. Calls that follow
   each other with nothing else written in the packet in between join the same job. A frame begins with the scene
   manager's set-up (dw2_scene_setup), in the slot of the display list it is built in.

   A model's prim packets (CModelData::SPrimData::packet: a GIF tag, texture coordinates, colours, positions and
   normals, each in the form the program reads, and the MSCNT that runs it) are decoded once, when the model is
   created (dw2_scene_load), into the streams' places and forms (`sdec`); a cloth's texture packets (the cloth file's)
   likewise, the first time they are met. A frame's own vertices (an envelope's, a cloth's) are streams the game
   names (dw2_scene_stream: their place, count, form and the continue), and so is a flag's strip (dw2_stream in its
   first quadword, CreateFlagData). The data is read where it lies when the stream reaches the MARK, as the DMA read
   it: models' vertices changed after loading are drawn as changed. */

enum { SC_MEM, SC_WORD, SC_TMEM, SC_TWORD, SC_BATCH, SC_ENGINE, SC_START, SC_CONT };
typedef struct { u16 kind, n; u32 at, val; const void *src; } sop;
typedef struct { u32 first, count; } srun;
enum { SF_V4, SF_V3, SF_V2, SF_V4B, SF_S };    /* V4-32, V3-32, V2-32, V4-8 (unsigned), S-32 */
typedef struct { u8 fmt, usn; u16 at; u16 num; u16 off; u32 code; } sseg;
typedef struct { const u32 *pk; u32 qwc; u8 nseg, cont, ok, pad; sseg seg[6]; } sdec;

#define SC_OPS 65536
#define SC_JOBS 32768
#define SC_DATA (2u << 20)
#define SC_DECS 16384
static sop (*sc_ops)[SC_OPS];
static srun (*sc_jobs)[SC_JOBS];
static unsigned char *sc_data[SLOTS];
static u32 sc_nops[SLOTS], sc_njobs[SLOTS], sc_ndata[SLOTS];
static u32 sc_frame;                   /* (game thread) the scene frames begun */
static u32 sc_s;                       /* their slot */
static int sc_full;                    /* this frame's table is full: the rest is dropped (logged) */
static sdec *sc_decs;                  /* the decoded packets, by address */

static void sc_alloc(void)
{
    if (!sc_ops) {
        int k;
        sc_ops = dw2_big_alloc(SLOTS * sizeof *sc_ops);
        sc_jobs = dw2_big_alloc(SLOTS * sizeof *sc_jobs);
        for (k = 0; k < SLOTS; k++)
            sc_data[k] = dw2_big_alloc(SC_DATA);
        sc_decs = dw2_big_alloc(SC_DECS * sizeof *sc_decs);
    }
}

/* a named stream (dw2_stream's form, place, count and continue) as the one segment of d, its data at d->pk + off;
   0 if out of the program's input */
typedef char sc_stream_forms[SF_V4 == DW2_STREAM_V4 - 1 && SF_V3 == DW2_STREAM_V3 - 1 && SF_V2 == DW2_STREAM_V2 - 1 &&
                             SF_V4B == DW2_STREAM_V4_U8 - 1 && SF_S == DW2_STREAM_S - 1 ? 1 : -1];
static int sc_named(sdec *d, u32 off, u32 form, u32 at, u32 count, u32 cont)
{
    sseg *g = &d->seg[0];
    d->nseg = 0;
    d->cont = 0;
    d->ok = 0;
    if (form < DW2_STREAM_V4 || form > DW2_STREAM_S || !count || count > 256 || at > 1023 || cont > 1)
        return 0;
    g->fmt = (u8)(form - DW2_STREAM_V4);
    g->usn = form == DW2_STREAM_V4_U8;
    g->at = (u16)at;
    g->num = (u16)count;
    g->off = (u16)off;
    g->code = off ? d->pk[off - 1] : 0;                 /* (what sc_find compares: the record's last word) */
    d->nseg = 1;
    d->cont = (u8)cont;
    d->ok = 1;
    return 1;
}

/* a packet's streams: a stream named in its first quadword (dw2_stream: a flag's strip; its form where a file's
   packet has a VIF code, UNPACK, or a NOP 0), its data after it; else (the files' packets) each UNPACK to TOPS
   (V4-32, V3-32, V2-32, V4-8, S-32, unmasked) and where its data lies, then the MSCNT that ends it (and nothing but
   padding after); 0 if it holds anything else */
static int sc_decode(sdec *d, const u32 *pk, u32 qwc)
{
    static const u8 form_words[] = { 4, 3, 2, 1, 1 };
    u32 nw = qwc * 4, i = 0;
    d->pk = pk;
    d->qwc = qwc;
    d->nseg = 0;
    d->cont = 0;
    d->ok = 0;
    if (qwc && pk[0] >= DW2_STREAM_V4 && pk[0] <= DW2_STREAM_S) {
        const dw2_stream *s = (const dw2_stream *)pk;
        if (!sc_named(d, 4, s->form, s->at, s->count, s->cont) || s->count * form_words[s->form - 1] > nw - 4)
            return d->ok = 0;
        return 1;
    }
    while (i < nw) {
        u32 c = pk[i], cmd = (c >> 24) & 0x7f, num = (c >> 16) & 0xff, words;
        sseg *g;
        if (cmd == 0) {
            i++;
            continue;
        }
        if (cmd == 0x17) {
            for (i++; i < nw; i++)
                if (pk[i])
                    return 0;
            d->cont = 1;
            break;
        }
        if ((cmd & 0x70) != 0x60 || !(c & 0x8000) || d->nseg >= 6)
            return 0;
        if (!num)
            num = 256;
        g = &d->seg[d->nseg];
        switch (cmd & 0x0f) {
        case 0x0c: g->fmt = SF_V4; words = num * 4; break;
        case 0x08: g->fmt = SF_V3; words = num * 3; break;
        case 0x04: g->fmt = SF_V2; words = num * 2; break;
        case 0x0e: g->fmt = SF_V4B; words = num; break;
        case 0x00: g->fmt = SF_S; words = num; break;
        default: return 0;
        }
        g->usn = (c >> 14) & 1;
        g->at = (u16)(c & 0x3ff);
        g->num = (u16)num;
        g->off = (u16)(i + 1);
        g->code = c;
        if (i + 1 + words > nw)
            return 0;
        i += 1 + words;
        d->nseg++;
    }
    d->ok = 1;
    return 1;
}

static u32 sc_hash(const u32 *pk)
{
    u32 a = (u32)(__UINTPTR_TYPE__)pk >> 4;
    return (a ^ (a >> 13) ^ (a >> 21)) & (SC_DECS - 1);
}

/* the table's entry for a packet: its own, else a free one, else one of the 8 it may use, by turns (game thread) */
static sdec *sc_entry(const u32 *pk)
{
    static u32 turn;
    u32 h = sc_hash(pk), k;
    sdec *free_one = 0;
    for (k = 0; k < 8; k++) {
        sdec *d = &sc_decs[(h + k) & (SC_DECS - 1)];
        if (d->pk == pk)
            return d;
        if (!d->pk && !free_one)
            free_one = d;
    }
    return free_one ? free_one : &sc_decs[(h + (turn++ & 7)) & (SC_DECS - 1)];
}

/* the decoded packet (game thread): from the table when it still describes these words, else decoded again */
static const sdec *sc_find(const u32 *pk, u32 qwc)
{
    static u32 late;
    sdec *d = sc_entry(pk);
    if (d->pk == pk && d->qwc == qwc && d->ok) {
        u32 k;
        for (k = 0; k < d->nseg; k++)
            if (pk[d->seg[k].off - 1] != d->seg[k].code)
                break;
        if (k == d->nseg)
            return d;
    }
    if (d->pk == pk && ++late % 1000 == 1) {
        char line[96];
        snprintf(line, sizeof line, "packets decoded again (changed since): %u", late);
        dw2_log("native scenes: ", line);
    }
    sc_decode(d, pk, qwc);
    return d;
}

/* CModelData::Create (PC guard): each prim's packet decoded now */
void dw2_scene_load(const void *prims, int count)
{
    /* the prims as CModelData::SPrimData has them (include/177_ModelObj.h): the packet's address, its quadwords */
#if __SIZEOF_POINTER__ == 8
    /* x86-64: the record keeps its 16 bytes; its packet word keeps the packet's offset from the word itself */
    const struct { int packet; u32 qwc, key; unsigned short material, texture; } *p = prims;
#define DW2_SCENE_PACKET(p) ((p)->packet ? (const u32 *)((const char *)&(p)->packet + (p)->packet) : (const u32 *)0)
#else
    const struct { const u32 *packet; u32 qwc, key; unsigned short material, texture; } *p = prims;
#define DW2_SCENE_PACKET(p) ((p)->packet)
#endif
    int k;
    sc_alloc();
    for (k = 0; k < count; k++, p++)
        if (p->packet)
            sc_decode(sc_entry(DW2_SCENE_PACKET(p)), DW2_SCENE_PACKET(p), p->qwc);
#undef DW2_SCENE_PACKET
}

/* the job the next operations join: a new one at the place p of the scene's list, unless the list's last entry is the
   last one's at p (nothing was recorded or written since) */
static u32 *sc_tag(u32 *p)
{
    static u32 full;
    u32 s = sc_s, k;
    sc_alloc();
    if (sc_njobs[s] && !sc_full && r_list_scene_last(p, s, sc_njobs[s] - 1))
        return p;
    if (sc_full || sc_njobs[s] >= SC_JOBS) {
        if (!sc_full)
            never(&full, "a scene frame with too many jobs", sc_njobs[s], sc_frame);
        sc_full = 1;
        return p;
    }
    k = sc_njobs[s]++;
    sc_jobs[s][k].first = sc_nops[s];
    sc_jobs[s][k].count = 0;
    r_list_scene(p, s, k);
    return p;
}

static void sc_op(u32 kind, u32 n, u32 at, const void *src, u32 val)
{
    static u32 full;
    u32 s = sc_s;
    sop *o;
    if (sc_full)
        return;
    if (sc_nops[s] >= SC_OPS) {
        never(&full, "a scene frame with too many operations", sc_nops[s], sc_frame);
        sc_full = 1;
        return;
    }
    o = &sc_ops[s][sc_nops[s]++];
    o->kind = (u16)kind;
    o->n = (u16)n;
    o->at = at;
    o->src = src;
    o->val = val;
    sc_jobs[s][sc_njobs[s] - 1].count++;
}

/* room for n bytes of this frame's copies (16-aligned); 0 if full (logged) */
static void *sc_room(u32 n)
{
    static u32 full;
    u32 s = sc_s;
    void *r;
    n = (n + 15) & ~15u;
    if (sc_ndata[s] + n > SC_DATA) {
        never(&full, "a scene frame with too much data", sc_ndata[s], sc_frame);
        sc_full = 1;
        return 0;
    }
    r = sc_data[s] + sc_ndata[s];
    sc_ndata[s] += n;
    return r;
}

static const void *sc_copy(const void *data, u32 n)
{
    void *r = sc_room(n * 16);
    if (r)
        __builtin_memcpy(r, data, n * 16);
    return r;
}

/* A frame's slot follows the display list it is built in (the list's start): a step the opening makes without its
   picture builds its list again in the same buffer, never sent, while the DMA still reads the other buffer's list;
   so a list's jobs are kept until that buffer is built again, however many steps go without their picture. */
unsigned int *dw2_scene_setup(unsigned int *p, const void *data)
{
    static u32 *starts[SLOTS], used[SLOTS];
    const void *c;
    u32 k, s = 0;
    sc_alloc();
    sc_frame++;
    for (k = 1; k < SLOTS; k++)          /* (the least lately used) */
        if (used[k] < used[s])
            s = k;
    for (k = 0; k < SLOTS; k++)          /* (this list's own) */
        if (starts[k] == p)
            s = k;
    starts[s] = p;
    used[s] = sc_frame;
    sc_s = s;
    sc_nops[sc_s] = sc_njobs[sc_s] = sc_ndata[sc_s] = 0;
    sc_full = 0;
    c = sc_copy(data, 15);
    p = sc_tag(p);
    if (c)
        sc_op(SC_MEM, 15, 0, c, 0);
    return p;
}

unsigned int *dw2_scene_engine(unsigned int *p, int engine, int start)
{
    p = sc_tag(p);
    sc_op(SC_ENGINE, 0, (u32)engine, 0, 0);
    if (start)
        sc_op(SC_START, 0, 0, 0, 0);
    return p;
}

unsigned int *dw2_scene_start(unsigned int *p, unsigned int addr)
{
    p = sc_tag(p);
    sc_op(SC_START, 0, addr, 0, 0);
    return p;
}

unsigned int *dw2_scene_depth(unsigned int *p, float fnear, float ffar)
{
    float q[4] = { 0, 0, fnear, ffar };
    return dw2_scene_block(p, 19, q, 1, 1);
}

unsigned int *dw2_scene_word(unsigned int *p, unsigned int at, unsigned int value)
{
    p = sc_tag(p);
    sc_op(SC_WORD, 1, at, 0, value);
    return p;
}

unsigned int *dw2_scene_block(unsigned int *p, unsigned int at, const void *data, unsigned int n, int copy)
{
    const void *c = copy ? sc_copy(data, n) : data;
    p = sc_tag(p);
    if (c)
        sc_op(SC_MEM, n, at, c, 0);
    return p;
}

unsigned int *dw2_scene_object(unsigned int *p, const void *matrix)
{
    p = dw2_scene_block(p, 15, matrix, 4, 0);
    sc_op(SC_START, 0, 0, 0, 0);
    return p;
}

unsigned int *dw2_scene_mode(unsigned int *p, unsigned int mode)
{
    p = sc_tag(p);
    sc_op(SC_TWORD, 1, 0x111, 0, mode);
    return p;
}

unsigned int *dw2_scene_matrix(unsigned int *p, unsigned int at, const void *data, unsigned int n, int copy)
{
    const void *c = copy ? sc_copy(data, n) : data;
    p = sc_tag(p);
    if (c)
        sc_op(SC_TMEM, n, at, c, 0);
    return p;
}

unsigned int *dw2_scene_batch(unsigned int *p, const void *packet, unsigned int qwc)
{
    static u32 shape;
    const sdec *d;
    void *c;
    sc_alloc();
    d = sc_find((const u32 *)packet, qwc);
    if (!d->ok) {
        never(&shape, "a scene batch of another shape", (u32)(__UINTPTR_TYPE__)packet, qwc);
        return p;
    }
    c = sc_room(sizeof *d);
    p = sc_tag(p);
    if (c) {
        __builtin_memcpy(c, d, sizeof *d);
        sc_op(SC_BATCH, 0, 0, c, 0);
    }
    return p;
}

unsigned int *dw2_scene_stream(unsigned int *p, const void *data, unsigned int at, unsigned int count, int form,
                               int cont)
{
    static u32 shape;
    sdec d;
    void *c;
    sc_alloc();
    d.pk = (const u32 *)data;
    d.qwc = 0;
    if (!sc_named(&d, 0, (u32)form, at, count, (u32)cont)) {
        never(&shape, "a scene stream of another shape", (u32)form << 16 | at, count);
        return p;
    }
    c = sc_room(sizeof d);
    p = sc_tag(p);
    if (c) {
        __builtin_memcpy(c, &d, sizeof d);
        sc_op(SC_BATCH, 0, 0, c, 0);
    }
    return p;
}

void *dw2_scene_room(unsigned int n)
{
    sc_alloc();
    return sc_room(n * 16);
}

unsigned int *dw2_scene_image(unsigned int *p, const void *image, unsigned int n)
{
    const unsigned char *b = (const unsigned char *)image;     /* (built in the frame's room: not copied again) */
    p = dw2_scene_matrix(p, 0, image, n, !(b >= sc_data[sc_s] && b < sc_data[sc_s] + SC_DATA));
    sc_op(SC_CONT, 0, 0, 0, 0);
    return p;
}

unsigned int *dw2_scene_particle(unsigned int *p, const void *matrix, const unsigned char *color)
{
    u32 q[5 * 4], k;
    __builtin_memcpy(q, matrix, 64);
    for (k = 0; k < 4; k++)
        q[16 + k] = color[k];
    return dw2_scene_image(p, q, 5);
}

/* ---- at the MARK (DMA thread) */

static struct {
    int engine;                        /* the engine at VU1 address 0 (DW2_*_ENGINE), 0 none yet */
    int particle;                      /* the program stopped (or to resume) is ParticleVu1, not the engine */
    u32 base, offset, tops;            /* the double buffer, as the VIF kept it */
    int dbf;
} sc;

/* a batch's streams at TOP, each vector as the VIF's unpack writes it (V3: w 0; V2: x y x y; S: all four); for an
   engine, the batch's GIF tag at TOP (the model file's, a flag's strip) read into its run (file_run) */
static void sc_lay(const sdec *d, u32 top)
{
    static u32 odd;
    u32 g, k;
    for (g = 0; g < d->nseg; g++) {
        const sseg *e = &d->seg[g];
        const u32 *src = d->pk + e->off;
        for (k = 0; k < e->num; k++) {
            u32 *q = arrow_vm + ((top + e->at + k) & 1023) * 4;
            switch (e->fmt) {
            case SF_V4: q[0] = src[k * 4]; q[1] = src[k * 4 + 1]; q[2] = src[k * 4 + 2]; q[3] = src[k * 4 + 3]; break;
            case SF_V3: q[0] = src[k * 3]; q[1] = src[k * 3 + 1]; q[2] = src[k * 3 + 2]; q[3] = 0; break;
            case SF_V2: q[0] = q[2] = src[k * 2]; q[1] = q[3] = src[k * 2 + 1]; break;
            case SF_S: q[0] = q[1] = q[2] = q[3] = src[k]; break;
            default: {
                const unsigned char *b = (const unsigned char *)src + k * 4;
                int i;
                for (i = 0; i < 4; i++)
                    q[i] = e->usn ? b[i] : (u32)(int)(signed char)b[i];
            }
            }
        }
        if (e->fmt == SF_V4 && e->at == 0 && !sc.particle && !file_run(arrow_vm + (top & 1023) * 4))
            never(&odd, "a scene batch whose tag has no run", (u32)(__UINTPTR_TYPE__)d->pk, arrow_vm[(top & 1023) * 4 + 1]);
    }
}

/* a program start (MSCAL: from at) or continuation (MSCNT): TOP and the double buffer as the VIF moves them */
static void sc_run(int start, u32 at)
{
    static u32 bad;
    int ok = 1;
    sc_top = sc.tops;
    sc.tops = sc.base + (sc.dbf ? sc.offset : 0);
    sc.dbf ^= 1;
    sh_at = start ? at : (sc_pc | 0x10000u);
    if (start) {
        if (at == 0x2000) {                            /* ParticleVu1: "nop E", it stops at PARTICLE */
            sc.particle = 1;
            sc_pc = 0x2010;
            return;
        }
        sc.particle = 0;
        switch (sc.engine) {
        case DW2_NO_LIGHT_ENGINE: ok = at == 0 && nolight(1); break;
        case DW2_FIX_ENGINE: ok = at == 0 && fixengine(1); break;
        case DW2_SHADOW_ENGINE: case DW2_PARALLEL_ENGINE: case DW2_POINT_ENGINE:
            ok = at == 0;
            sc_pc = 0x10;                              /* "nop E": they stop at SETUP */
            break;
        default: ok = 0;
        }
    } else if (sc.particle)
        ok = (sc_pc == 0x2010 || sc_pc == 0x22e0 || sc_pc == 0x2310) && particle_vu1();
    else switch (sc.engine) {
        case DW2_NO_LIGHT_ENGINE: ok = (sc_pc == 0xb8 || sc_pc == 0x210) && nolight(0); break;
        case DW2_FIX_ENGINE: ok = (sc_pc == 0x100 || sc_pc == 0x358) && fixengine(0); break;
        case DW2_SHADOW_ENGINE: ok = (sc_pc == 0x10 || sc_pc == 0x208) && shadow_engine(); break;
        case DW2_PARALLEL_ENGINE: ok = (sc_pc == 0x10 || sc_pc == 0x2d0) && parallel_engine(); break;
        case DW2_POINT_ENGINE: ok = (sc_pc == 0x10 || sc_pc == 0x510) && point_engine(); break;
        default: ok = 0;
    }
    if (!ok)
        never(&bad, "a scene batch its program could not run", (u32)sc.engine << 16 | (u32)start, sc_pc);
    else
        family_count(2);
}

void dw2_native_scene_job(unsigned int s, unsigned int k)   /* (render.c: the list reached the scene's job) */
{
    static u32 lost;
    u32 i;
    if (!sc_jobs || k >= sc_njobs[s]) {
        never(&lost, "a scene MARK without its job", s, k);
        return;
    }
    mem_use(&mem_engines);
    for (i = 0; i < sc_jobs[s][k].count; i++) {
        const sop *o = &sc_ops[s][sc_jobs[s][k].first + i];
        u32 j, *q;
        switch (o->kind) {
        case SC_MEM: case SC_TMEM:
            for (j = 0; j < o->n; j++)
                __builtin_memcpy(arrow_vm + ((o->at + (o->kind == SC_TMEM ? sc.tops : 0) + j) & 1023) * 4,
                                 (const u32 *)o->src + j * 4, 16);
            break;
        case SC_WORD: case SC_TWORD:
            q = arrow_vm + ((o->at + (o->kind == SC_TWORD ? sc.tops : 0)) & 1023) * 4;
            q[0] = q[1] = q[2] = q[3] = o->val;
            break;
        case SC_BATCH:
            sc_lay((const sdec *)o->src, sc.tops);
            if (((const sdec *)o->src)->cont)
                sc_run(0, 0);
            break;
        case SC_ENGINE:                                /* (its upload: BASE 0x14, OFFSET 0x1f6) */
            sc.engine = (int)o->at;
            sc.base = 0x14;
            sc.offset = 0x1f6;
            sc.dbf = 0;
            sc.tops = sc.base;
            break;
        case SC_START: sc_run(1, o->at); break;
        case SC_CONT: sc_run(0, 0); break;
        }
    }
}


/* DrawArrow (PC guard): in place of sceVif1PkRef(pk, model, 0x85) and sceVif1PkRef(pk, list, 0xfd), which uploaded the
   arrow model and this frame's list and started DRAW_ARROW (the list's last quadword, MSCAL 0x04); read when the
   stream reaches the MARK, as the DMA read them. 1 if handed over, 0 if the caller is to make the references (the
   arrows not drawn here: never since the `native=` switch went) */
int dw2_native_arrows_job(void *pk, const void *model, const void *list)
{
    u32 s;
    int k;
    k = job_new((const u32 *)list, 0xfd, JOB_ARROWS, &s);
    if (k < 0)
        return 1;                                  /* (logged: a frame with too many jobs) */
    jobs[s][k].aux = (const u32 *)model;
    r_list_job(pk, 0x4000u | s << 12 | (u32)k);
    return 1;
}

/* the arrows' lists and the particles' batches drawn here, the scenes' programs run (logged at the first and every
   20,000th, the scenes' every millionth) */
static void family_count(int k)
{
    static u32 n[3];
    static const char *const what[3] = { "arrow lists drawn", "particle batches drawn",
                                         "C++ scene programs run (the attract opening)" };
    if (++n[k] == 1 || n[k] % (k == 2 ? 1000000 : 20000) == 0) {
        char line[96];
        snprintf(line, sizeof line, "%u %s", n[k], what[k]);
        dw2_log("native stage: ", line);
    }
}

static void arrows_mark(const sjob *j)
{
    static u32 shape;
    if (!draw_arrow(j->aux, j->batch))
        never(&shape, "arrows of another shape", (u32)(__UINTPTR_TYPE__)j->batch, 0);
    else
        family_count(0);
}
