/* port/src/native_stage.c: the battle stage's cells drawn without the vector unit (PC build only;
   docs/pc_port/NATIVE_PLAN.md, Step 2).

   draw_one_cell (020_stage) builds each visible cell of the battle's ground on the CPU every frame, straight into the
   packet: per cell an UNPACK of a 5-quadword header (a set count, a GIF tag with two A+D writes: the cell's TEX0 and
   the texture's own, and the vertices' GIF tag), then UNPACK V3 of 4 positions and 4 normals, V3 of 4 colours and V2
   of 4 texture coordinates, all relative to TOPS; FlushCells (and close_stage_base_data at the end) closes a batch
   with a data tag of its length, STCYCL 4,4, an UNPACK of the cell count and MSCNT. The program the MSCNT resumes is
   the one init_env_packet started (Stage_base_code3, THIRD_*, in the battle: lit, textured, fogged, no clipper).

   Here the batch's data tag becomes a `next` tag that sends only a VIF MARK and goes on after the batch; the batch
   stays where it is. When the stream reaches the MARK (vu.c, DMA thread), the batch is laid out as the program sees
   it and Stage_base_code3's arithmetic runs in C, the vector unit's rules throughout (an operand's Inf/NaN pattern
   read as the largest finite value, products and sums rounded toward zero one at a time in the program's order), and
   the finished GS packet goes to the GS where the kick was. The matrices MulMatrix made from init_env_packet's upload
   (vf01-16), the fog constants (vf30) and I are read from the vector unit's registers at the MARK, in the stream's
   order, until those set-ups are native too. A batch that another program would draw (the clipping ones,
   Stage_base_code1/2, or the pre-lit Stage_base_code4) goes into the VIF as it was.

   DW2_NATIVE=stage turns it on (this and the briefing map below). */
typedef unsigned int u32;
typedef unsigned short u16;
typedef float v4 __attribute__((vector_size(16), may_alias));
typedef int v4i __attribute__((vector_size(16), may_alias));
typedef float v4u __attribute__((vector_size(16), aligned(4), may_alias));

char *getenv(const char *name);
void *dw2_big_alloc(unsigned int size);
void dw2_log(const char *a, const char *b);
int snprintf(char *out, unsigned int size, const char *format, ...);
void dw2_gs_native(const u32 *qw, unsigned int n, unsigned int name, unsigned int size);
void dw2_vif1_data(const void *qw, unsigned int count, int tte);
void dw2_vu1_vf_get(int r, unsigned int out[4]);
unsigned int dw2_vu1_pc(void);
unsigned int dw2_vu1_i(void);
unsigned int dw2_vu1_clip(void);
void dw2_vu1_clip_set(unsigned int c);
void dw2_vif1_flip_tops(void);
void dw2_vu1_mem_get(unsigned int qw, unsigned int n, unsigned int *out);
void dw2_vu1_mem_set(unsigned int qw, unsigned int n, const unsigned int *in);
int dw2_native_on(const char *family);

/* ---------------------------------------------------------------- the vector unit's arithmetic */

static __inline__ u32 fbits(float f) { u32 u; __builtin_memcpy(&u, &f, 4); return u; }
static __inline__ float bitsf(u32 u) { float f; __builtin_memcpy(&f, &u, 4); return f; }

/* an Inf/NaN pattern read or written as the largest finite value of its sign (denormals are flushed by MXCSR) */
static __inline__ v4 vfix(v4 r)
{
    v4i u = (v4i)r, ex = { 0x7f800000, 0x7f800000, 0x7f800000, 0x7f800000 };
    v4i bad = (v4i)((u & ex) == ex);
    if (__builtin_ia32_movmskps((v4)bad)) {
        v4i fix = (u & (v4i){ (int)0x80000000u, (int)0x80000000u, (int)0x80000000u, (int)0x80000000u }) |
                  (v4i){ 0x7f7fffff, 0x7f7fffff, 0x7f7fffff, 0x7f7fffff };
        return (v4)((bad & fix) | (~bad & u));
    }
    return r;
}
static __inline__ v4 vmul(v4 a, v4 b) { return vfix(vfix(a) * vfix(b)); }
static __inline__ v4 vmadd(v4 acc, v4 a, v4 b) { return vfix(vfix(acc) + vfix(vfix(a) * vfix(b))); }
static __inline__ v4 vmax(v4 a, v4 b) { return vfix(__builtin_ia32_maxps(vfix(a), vfix(b))); }
static __inline__ v4 vmin(v4 a, v4 b) { return vfix(__builtin_ia32_minps(vfix(a), vfix(b))); }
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

/* ---------------------------------------------------------------- jobs */

#define SLOTS 4
#define JOBS 2048
typedef struct { const u32 *batch; u32 qwc; } sjob;     /* the batch: its data tag's quadword onward */
static sjob (*jobs)[JOBS];
static int njobs[SLOTS], nbjobs[SLOTS];
#define SNAP_BYTES (8u << 20)
static unsigned char *snap[SLOTS];           /* the stage's blocks as the game queued them (dw2_native_ref) */
static u32 snap_used[SLOTS];
static int last_parity = -1;
static u32 frames;

static int slot_now(void)
{
    int p = *(volatile int *)0x70003ffc & 1;
    if (!jobs)
        jobs = dw2_big_alloc(SLOTS * sizeof *jobs);
    if (p != last_parity) {
        last_parity = p;
        frames++;
        njobs[frames & (SLOTS - 1)] = 0;
        nbjobs[frames & (SLOTS - 1)] = 0;
        snap_used[frames & (SLOTS - 1)] = 0;
    }
    return (int)(frames & (SLOTS - 1));
}

/* FlushCells / close_stage_base_data (PC guard): `start` is the batch's data tag, `end` the quadword with its MSCNT.
   The tag becomes a `next` tag sending one quadword (a MARK) and going on after `end`. */
void dw2_native_cells(void *start, void *end)
{
    u32 *t = (u32 *)start;
    u32 qwc = (u32)((char *)end - (char *)start) / 16 + 1, s, k;
    if (!dw2_native_on("stage"))
        return;
    s = (u32)slot_now();
    if (njobs[s] >= 0x7ff)                          /* (a MARK with 0x800 is the briefing's) */
        return;
    k = (u32)njobs[s]++;
    jobs[s][k].batch = t;
    jobs[s][k].qwc = qwc;
    /* (the batch's own words are needed at the MARK: the tag quadword's VIF word and the UNPACK quadword after it
       are fixed, 0x01000404 and 0x6c018000, and are written back there) */
    t[0] = 1u | 0x20000000u;                         /* next: one quadword of data, then the tag at ADDR */
    t[1] = ((u32)((char *)end + 16)) & 0x7fffffffu;
    t[2] = 0;
    t[3] = 0;
    t[4] = 0x07000000u | 0x4000u | s << 12 | k;    /* MARK */
    t[5] = 0;
    t[6] = 0;
    t[7] = 0;
}

/* init_env_packet (PC guard): a stage block's set-up packet, 19 quadwords: a cnt tag of 18, an UNPACK of 16 quadwords
   to VU qw 0 (the world, light, clip and colour matrices), the 16, and a quadword of VIF codes (the block program's
   MSCAL, then MSCNT). Callers may still change the matrices and the MSCAL after this (draw_briefing_stage does): they
   are read at the MARK. The tag becomes a `next` tag sending one quadword (a MARK) and going on after the packet; at
   the MARK the matrices go where the UNPACK put them and the program starts are made as the VIF makes them
   (dw2_vif1_program), so the VIF reads none of it (native plan, Step 6: the stage's inputs without the VIF). */
#define ENV_JOB 0x80000000u
void dw2_native_env(void *env)
{
    u32 *t = (u32 *)env, s, k;
    if (!dw2_native_on("stage"))
        return;
    s = (u32)slot_now();
    if (njobs[s] >= 0x7ff)                          /* (a MARK with 0x800 is the briefing's) */
        return;
    if (t[0] != 0x10000012u || t[7] != 0x6c100000u)
        return;                                      /* (not the shape described above: left to the VIF) */
    k = (u32)njobs[s]++;
    jobs[s][k].batch = t;
    jobs[s][k].qwc = ENV_JOB | 19;
    t[0] = 1u | 0x20000000u;                         /* next: one quadword of data, then the tag at ADDR */
    t[1] = ((u32)(t + 19 * 4)) & 0x7fffffffu;
    t[2] = 0;
    t[3] = 0;
    t[4] = 0x07000000u | 0x4000u | s << 12 | k;    /* MARK (the UNPACK's quadword) */
    t[5] = 0;
    t[6] = 0;
    t[7] = 0;
}

void dw2_vif1_program(unsigned int start, int cont);
int dw2_vif1_unpack_plain(void);
static u32 env_stats[2];                             /* set-ups done here, replayed to the VIF */
static void env_mark(const u32 *t)
{
    const u32 *codes = t + 18 * 4;
    int k;
    for (k = 0; k < 4; k++) {
        u32 c = codes[k] >> 24 & 0x7f;
        if (c != 0 && c != 0x14 && c != 0x15 && c != 0x17)
            break;
    }
    if (k < 4 || !dw2_vif1_unpack_plain()) {
        /* the VIF after all: the UNPACK quadword as it was, the matrices and the codes */
        static u32 head[4] __attribute__((aligned(16))) = { 0, 0, 0, 0x6c100000u };
        env_stats[1]++;
        dw2_vif1_data(head, 1, 0);
        dw2_vif1_data(t + 2 * 4, 17, 0);
        return;
    }
    env_stats[0]++;
    dw2_vu1_mem_set(0, 16, t + 2 * 4);
    for (k = 0; k < 4; k++) {
        u32 c = codes[k] >> 24 & 0x7f;
        if (c == 0x14 || c == 0x15)
            dw2_vif1_program(codes[k] & 0xffff, 0);
        else if (c == 0x17)
            dw2_vif1_program(0, 1);
    }
    if ((env_stats[0] + env_stats[1]) % 20000 == 1) {
        char line[64];
        snprintf(line, sizeof line, "%u set-ups here, %u through the VIF", env_stats[0], env_stats[1]);
        dw2_log("native stage env: ", line);
    }
}

/* ---------------------------------------------------------------- Stage_base_code3 */

#define IN_QW 1024
#define OUT_QW 4096
static u32 *in_mem, *out_mem;
#define QWU(i) (in_mem + (i) * 4)
#define LDQ(i) (*(const v4u *)(in_mem + (i) * 4))

/* the batch as the program sees it at TOP (0 here): the VIF's UNPACKs of its words; 0 if another shape */
static int lay_out(const u32 *w, u32 nw)
{
    u32 i = 8;                                       /* (tag and UNPACK quadwords: rewritten above) */
    __builtin_memset(in_mem, 0, IN_QW * 16);
    in_mem[0] = w[8];                                /* the cell count: UNPACK V4-32 1 to TOPS + 0 */
    in_mem[1] = w[9];
    in_mem[2] = w[10];
    in_mem[3] = w[11];
    i = 12;
    while (i < nw) {
        u32 code = w[i], cmd = (code >> 24) & 0x7f, n = (code >> 16) & 0xff, at = code & 0x3ff, k;
        if (code == 0) {
            i++;
            continue;
        }
        if (cmd == 0x17)                             /* MSCNT: the end */
            return 1;
        if (!(code & 0x8000) || !n)
            return 0;
        if (cmd == 0x6c) {                           /* V4-32 */
            if (at + n > IN_QW || i + 1 + n * 4 > nw)
                return 0;
            __builtin_memcpy(in_mem + at * 4, w + i + 1, n * 16);
            i += 1 + n * 4;
        } else if (cmd == 0x68) {                    /* V3-32: x y z, w untouched */
            if (at + n > IN_QW || i + 1 + n * 3 > nw)
                return 0;
            for (k = 0; k < n; k++)
                __builtin_memcpy(in_mem + (at + k) * 4, w + i + 1 + k * 3, 12);
            i += 1 + n * 3;
        } else if (cmd == 0x64) {                    /* V2-32: x y */
            if (at + n > IN_QW || i + 1 + n * 2 > nw)
                return 0;
            for (k = 0; k < n; k++)
                __builtin_memcpy(in_mem + (at + k) * 4, w + i + 1 + k * 2, 8);
            i += 1 + n * 2;
        } else
            return 0;
    }
    return 0;
}

/* run THIRD on in_mem, its GS packet into out (room quadwords); the quadwords written, 0 if it cannot be done here;
   *clipp: the clip flags, in and out */
static u32 third(u32 *out, u32 room, u32 *clipp)
{
    const v4 f0 = { 0.0f, 0.0f, 0.0f, 1.0f };
    v4 m1, m2, m3, m4, m5, m6, m7, m9, m10, m11, m12, m13, m14, m15, m16, f30, iv, qv;
    v4 f8 = f0, f17 = f0, f18 = f0, f20 = f0, f21 = f0, f24 = f0, f25, f26, f27, f28 = f0, f29 = f0, f31 = f0, acc = f0;
    u32 vi1, vi2, vi3, vi4, vi5, vi6, vi7, vi8, vi9, vi10, vi12, vi13, clip = *clipp, top = 0, k, outn = 0;
    float q = 0;
    u32 r[4];
    {   /* every set has vertices (with none the program would count 65535 down) */
        u32 groups = QWU(top)[0] & 0xffffu, base = top + 1, g;
        if (!groups || groups > 64)
            return 0;
        for (g = 0; g < groups; g++) {
            u32 sets = QWU(base)[0] & 0xffffu, s, t = base + 4;
            if (!sets || sets > 256)
                return 0;
            for (s = 0; s < sets; s++) {
                u32 nv = QWU(t)[0] & 0x7fffu;
                if (!nv)
                    return 0;
                t += 1 + 4 * nv;
            }
            base = t;
        }
        if (base > 0x106)
            return 0;
    }
#define REG(k, d) do { dw2_vu1_vf_get(k, r); __builtin_memcpy(&(d), r, 16); } while (0)
    REG(1, m1); REG(2, m2); REG(3, m3); REG(4, m4); REG(5, m5); REG(6, m6); REG(7, m7);
    REG(9, m9); REG(10, m10); REG(11, m11); REG(12, m12); REG(13, m13); REG(14, m14); REG(15, m15); REG(16, m16);
    REG(30, f30);
#undef REG
    iv = B(((v4){ bitsf(dw2_vu1_i()), 0, 0, 0 }), 0);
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
            vi12 = vi10 & 0x7fff;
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

#define BJOBS 1024
typedef struct { const u32 *data; u32 qwc; } bjob;
static bjob (*bjobs)[BJOBS];

/* draw_briefing_stage, draw_briefing_object, draw_general_object_one and the other stage drawers (PC guard): in
   place of sceVif1PkRef(pk, data, qwc, 0, 0, 0) of a block of the stage's file; 1 if the MARK went into the packet,
   0 if the reference should be made as before */
int dw2_native_ref(void *pk, const void *data, unsigned int qwc)
{
    void sceVif1PkCnt(void *pk, unsigned int flag);
    void sceVif1PkAddCode(void *pk, unsigned int code);
    void *sceVif1PkTerminate(void *pk);
    void sceVif1PkAlign(void *pk, int bit, int pos);
    int s, k;
    if (!dw2_native_on("stage") || !qwc || qwc > OUT_QW)
        return 0;
    s = slot_now();
    if (!bjobs)
        bjobs = dw2_big_alloc(SLOTS * sizeof *bjobs);
    if (nbjobs[s] >= BJOBS)
        return 0;
    k = nbjobs[s]++;
    bjobs[s][k].data = data;
    bjobs[s][k].qwc = qwc;
    /* the block as the game leaves it now: some (water, animated objects) are rewritten by the game while the
       DMA thread is still behind; the PS2's transfer was always over by then */
    if (!snap[s])
        snap[s] = dw2_big_alloc(SNAP_BYTES);
    if (snap[s] && snap_used[s] + qwc * 16 <= SNAP_BYTES) {
        u32 *copy = (u32 *)(snap[s] + snap_used[s]);
        __builtin_memcpy(copy, data, qwc * 16);
        snap_used[s] += qwc * 16;
        bjobs[s][k].data = copy;
    }
    sceVif1PkCnt(pk, 0);
    sceVif1PkAlign(pk, 2, 0);
    sceVif1PkAddCode(pk, 0x07000000u | 0x4800u | (u32)s << 12 | (u32)k);
    sceVif1PkTerminate(pk);
    return 1;
}

/* one MSCNT segment (the seg-th) of a block from word *at: the image at TOP in in_mem; 1 at an MSCNT (*at after it), 2 at the
   block's end without one, 0 another shape */
static int lay_segment(const u32 *w, u32 nw, u32 *at, u32 seg)
{
    u32 i = *at;
    int any = 0;
    unsigned int dw2_vif1_tops_at(int k);
    dw2_vu1_mem_get(dw2_vif1_tops_at((int)seg), IN_QW, in_mem);  /* (what the unpacks leave: the buffer as it is) */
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
        any = 1;
    }
    *at = i;
    return 2;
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
    u32 r[4];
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
                nv = QWU(t)[0] & 0x7fffu;
                if (!nv)
                    return 0;
                t += 1 + 3 * nv;
            }
            base = t;
        }
        if (base > 0x106)
            return 0;
    }
#define REG(k, d) do { dw2_vu1_vf_get(k, r); __builtin_memcpy(&(d), r, 16); } while (0)
    REG(1, m1); REG(2, m2); REG(3, m3); REG(4, m4); REG(5, m5); REG(6, m6); REG(7, m7);
    REG(9, m9); REG(10, m10); REG(11, m11); REG(12, m12); REG(13, m13); REG(14, m14); REG(15, m15); REG(16, m16);
    REG(30, f30);
#undef REG
    iv = B(((v4){ bitsf(dw2_vu1_i()), 0, 0, 0 }), 0);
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
            vi10 &= 0x7fff;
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
   0x5c-0x63 saving registers around it); that memory is read from the vector unit before the first clipped
   triangle of a block and written back after, so even its overflows behave as the vector unit's. */

typedef struct { v4 f[32]; v4 acc; float q, I; u32 vi[16]; u32 clip; } vregs;
static u32 *sm_mem;                                  /* VU memory qw 0-127, for the clipper */
static int sm_loaded;
static u32 *kick_mem;                                /* the clipper's packets */
static u32 kick_used;
#define KICK_QW 16384
#define KICKS 4096
static const u32 *kick_at[KICKS];
static u32 kick_len[KICKS], nkicks;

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
    double wv = vu_in(p[3]), ww = wv < 0 ? -wv : wv;
    double x = vu_in(p[0]), y = vu_in(p[1]), z = vu_in(p[2]);
    u32 c = 0;
    if (x > ww) c |= 1; if (x < -ww) c |= 2;
    if (y > ww) c |= 4; if (y < -ww) c |= 8;
    if (z > ww) c |= 16; if (z < -ww) c |= 32;
    return c;
}
#define CLIPW(R, p) ((R)->clip = (((R)->clip << 6) & 0xffffffu) | clip_bits(p))
static const v4 vf0 = { 0.0f, 0.0f, 0.0f, 1.0f };
#define BI(R) B(((v4){ (R)->I, 0, 0, 0 }), 0)
#define BQ(R) B(((v4){ (R)->q, 0, 0, 0 }), 0)

/* a packet in VU memory from qw a, as XGKICK reads it (tags up to EOP), onto the clipper's list; 0 if full */
static int sm_kick(u32 a)
{
    u32 n = 0, guard = 0, k;
    for (;;) {
        const u32 *tag = sm_mem + ((a + n) & 127) * 4;
        u32 nloop = tag[0] & 0x7fff, eop = (tag[0] >> 15) & 1, flg = (tag[1] >> 26) & 3, nreg = tag[1] >> 28;
        if (!nreg) nreg = 16;
        n += 1 + (flg == 0 ? nloop * nreg : flg == 1 ? (nloop * nreg + 1) / 2 : nloop);
        if (eop || ++guard > 64 || n > 120)
            break;
    }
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
    u32 *vi = R->vi;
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
        vi[11] = 0x8000;
        SMQ(64) = f[26];
        sm_mem[64 * 4] = vi[11];
        f[17] = SMQ(104); f[18] = SMQ(105); f[19] = SMQ(106);
        if (!sm_kick(0x40))
            return 0;
        f[20] = SMQ(107);
        vi[3] = vi[8];
        f[21] = SMQ(vi[3]);
        vi[7] = vi[2] + 5;
        f[27] = INQ(vi[4] + 2);
        R->acc = vmul(f[17], B(f[21], 0)); f[28] = INQ(vi[4] + 3);
        R->acc = vmadd(R->acc, f[18], B(f[21], 1)); vi[11] = (vi[10] + 0x7fff) & 0xffff;
        R->acc = vmadd(R->acc, f[19], B(f[21], 2)); vi[11] = (vi[11] + 1) & 0xffff;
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
        if (!sm_kick(0x40))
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
    u32 r[4];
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
                nv = QWU(t)[0] & 0x7fffu;
                if (!nv)
                    return 0;
                t += 1 + 4 * nv;
            }
            base = t;
        }
        if (base > 0x106)
            return 0;
    }
    for (k = 1; k < 32; k++) {
        dw2_vu1_vf_get((int)k, r);
        __builtin_memcpy(&f[k], r, 16);
    }
    f[0] = vf0;
    R->acc = vf0;
    R->I = bitsf(dw2_vu1_i());
    R->q = 0;
    R->clip = *clipp;
    for (k = 0; k < 16; k++)
        vi[k] = 0;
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
                                    dw2_vu1_mem_get(0, 128, sm_mem);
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
            nv = QWU(t)[0] & 0x7fffu;
            if (!nv)
                return 0;
            t += 1 + 4 * nv;
        }
        base = t;
    }
    return base <= 0x106;
}

static void load_regs(vregs *R, u32 clip)
{
    u32 r[4], k;
    for (k = 1; k < 32; k++) {
        dw2_vu1_vf_get((int)k, r);
        __builtin_memcpy(&R->f[k], r, 16);
    }
    R->f[0] = vf0;
    R->acc = vf0;
    R->I = bitsf(dw2_vu1_i());
    R->q = 0;
    R->clip = clip;
    for (k = 0; k < 16; k++)
        R->vi[k] = 0;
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
    load_regs(R, *clipp);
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
                                    dw2_vu1_mem_get(0, 128, sm_mem);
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
    load_regs(R, *clipp);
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

/* the stage program the vector unit would run at an MSCNT from where it stopped: 1 Stage_base_code, 2 SECOND,
   3 THIRD, 4 FIRST, 5 FOURTH; 0 another */
static int code_ok(u32 mask);
static int stage_program(u32 pc)
{
    switch (pc) {
    case 0x1c30: case 0x1f00: return code_ok(1u << 3) ? 1 : 0;
    case 0x2838: case 0x2b20: return dw2_native_on("clipped") && code_ok(1u << 5 | 1u << 6) ? 2 : 0;
    case 0x3838: case 0x3ae8: return code_ok(1u << 7) ? 3 : 0;
    case 0x2278: case 0x2518: return dw2_native_on("clipped") && code_ok(1u << 4 | 1u << 5 | 1u << 6) ? 4 : 0;
    case 0x3bb8: case 0x3e20: return code_ok(1u << 8) ? 5 : 0;
    }
    return 0;
}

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

/* DW2_STAGECHECK=1: a block computed here is drawn by the vector unit too, its kicks compared word for word with the
   kicks computed here (port/src/gs.c calls dw2_stage_check at each kick while a block is checked) */
int dw2_stage_checking;
static u32 chk_n, chk_k, chk_block;
static unsigned int chk_blocks, chk_bad;
void dw2_stage_check(const unsigned char *mem, unsigned int addr, unsigned int size)
{
    u32 n, j;
    if (!chk_n)
        return;
    if (chk_k >= chk_n) {
        if (++chk_bad <= 30) {
            char line[96];
            snprintf(line, sizeof line, "block %08x: a kick more than the %u computed here", chk_block, chk_n);
            dw2_log("stage check: ", line);
        }
        return;
    }
    n = kick_len[chk_k];
    for (j = 0; j < n * 4; j++) {
        u32 vu = *(const u32 *)(mem + ((addr * 16 + j * 4) & (size - 1))), mine = kick_at[chk_k][j];
        if (vu != mine) {
            if (++chk_bad <= 30) {
                char line[200];
                snprintf(line, sizeof line, "block %08x kick %u of %u (pc %04x): quadword %u of %u word %u: the vector unit %08x, here %08x",
                         chk_block, chk_k, chk_n, dw2_vu1_pc(), j / 4, n, j % 4, vu, mine);
                dw2_log("stage check: ", line);
            }
            break;
        }
    }
    chk_k++;
}

/* the VIF reached the MARK of a block of the stage's file */
static void brief_mark(unsigned int imm)
{
    static unsigned int bstats[3];
    int s = (int)((imm >> 12) & (SLOTS - 1)), i = (int)(imm & 0x7ff);
    const bjob *j;
    u32 nw, at = 0, used = 0, clip, nseg = 0, pc = dw2_vu1_pc(), k;
    int r, prog;
    if (!bjobs || i >= nbjobs[s])
        return;
    j = &bjobs[s][i];
    nw = j->qwc * 4;
    if (!in_mem) {
        in_mem = dw2_big_alloc(IN_QW * 16);
        out_mem = dw2_big_alloc(OUT_QW * 16);
    }
    if (!kick_mem) {
        bcopy_mem = dw2_big_alloc(OUT_QW * 16);
        sm_mem = dw2_big_alloc(128 * 16);
        kick_mem = dw2_big_alloc(KICK_QW * 16);
    }
    clip = dw2_vu1_clip();
    prog = stage_program(pc);
    if (!prog)
        goto vu;
    nkicks = 0;
    kick_used = 0;
    sm_loaded = 0;
    while (at < nw) {
        u32 n;
        r = lay_segment(j->data, nw, &at, nseg);
        if (r == 2)
            break;
        if (!r || nseg >= 64)
            goto vu;
        n = run_stage(prog, out_mem + used * 4, OUT_QW - used, &clip);
        if (!n || nkicks >= KICKS)
            goto vu;
        kick_at[nkicks] = out_mem + used * 4;
        kick_len[nkicks++] = n;
        used += n;
        nseg++;
    }
    if (!nseg)
        goto vu;
    if (dw2_stage_checking == 0)
        dw2_stage_checking = getenv("DW2_STAGECHECK") ? 1 : -1;
    if (dw2_stage_checking > 0) {
        chk_n = nkicks;
        chk_k = 0;
        chk_block = (u32)j->data;
        dw2_vif1_data(j->data, j->qwc, 0);
        if (chk_k != nkicks && ++chk_bad <= 30) {
            char line[96];
            snprintf(line, sizeof line, "block %08x: %u kicks, %u here", chk_block, chk_k, nkicks);
            dw2_log("stage check: ", line);
        }
        chk_n = 0;
        if (++chk_blocks % 20000 == 0) {
            char line[96];
            snprintf(line, sizeof line, "%u blocks checked, %u reports", chk_blocks, chk_bad);
            dw2_log("stage check: ", line);
        }
        return;
    }
    if (++bstats[0] == 1 || bstats[0] % 20000 == 0) {
        char line[96];
        snprintf(line, sizeof line, "%u blocks here; to the vector unit %u (program), %u (shape)", bstats[0],
                 bstats[1], bstats[2]);
        dw2_log("native stage: ", line);
    }
    for (k = 0; k < nkicks; k++)
        dw2_gs_native(kick_at[k], kick_len[k], (u32)j->data, j->qwc * 16);
    dw2_vu1_clip_set(clip);
    if (sm_loaded)
        dw2_vu1_mem_set(0, 128, sm_mem);
    {   /* the block into the vector unit's memory, each MSCNT a MARK 0x7fff (a flip of the double buffer) */
        const u32 *w = j->data;
        u32 x = 0;
        __builtin_memcpy(bcopy_mem, w, j->qwc * 16);
        while (x < nw) {
            u32 code = w[x], cmd = (code >> 24) & 0x7f, n = (code >> 16) & 0xff;
            if (!n)
                n = 256;
            if (cmd == 0x17) {
                bcopy_mem[x] = 0x07007fffu;
                x++;
            } else if (cmd == 0x6c)
                x += 1 + n * 4;
            else if (cmd == 0x68)
                x += 1 + n * 3;
            else if (cmd == 0x64)
                x += 1 + n * 2;
            else
                x++;
        }
        dw2_vif1_data(bcopy_mem, j->qwc, 0);
    }
    return;
vu:
    bstats[prog ? 2 : 1]++;
    if ((bstats[1] + bstats[2]) % 5000 == 1) {
        char line[96];
        snprintf(line, sizeof line, "%u blocks here; to the vector unit %u (program %04x), %u (shape)", bstats[0],
                 bstats[1], pc, bstats[2]);
        dw2_log("native stage: ", line);
    }
    dw2_vif1_data(j->data, j->qwc, 0);
}

/* ---------------------------------------------------------------- at the MARK */

static unsigned int stats[3];                /* drawn here; to the vector unit: another program, another shape */

void dw2_native_cells_mark(unsigned int imm)
{
    int s = (int)((imm >> 12) & (SLOTS - 1)), i = (int)(imm & 0xfff);
    const sjob *j;
    u32 n, clip;
    int prog;
    if (imm == 0x7fff) {                         /* a map block's MSCNT, drawn here: the double buffer flips */
        dw2_vif1_flip_tops();
        return;
    }
    if (imm & 0x800) {
        brief_mark(imm);
        return;
    }
    if (!jobs || i >= njobs[s])
        return;
    j = &jobs[s][i];
    if (j->qwc & ENV_JOB) {
        env_mark(j->batch);
        return;
    }
    if (!in_mem) {
        in_mem = dw2_big_alloc(IN_QW * 16);
        out_mem = dw2_big_alloc(OUT_QW * 16);
    }
    if (!kick_mem) {
        bcopy_mem = dw2_big_alloc(OUT_QW * 16);
        sm_mem = dw2_big_alloc(128 * 16);
        kick_mem = dw2_big_alloc(KICK_QW * 16);
    }
    clip = dw2_vu1_clip();
    prog = stage_program(dw2_vu1_pc());
    nkicks = 0;
    kick_used = 0;
    sm_loaded = 0;
    if (prog && lay_out(j->batch, j->qwc * 4) && (n = run_stage(prog, out_mem, OUT_QW, &clip)) != 0 && nkicks < KICKS) {
        static u32 head[8] __attribute__((aligned(16)));
        u32 k;
        kick_at[nkicks] = out_mem;
        kick_len[nkicks++] = n;
        head[0] = 0; head[1] = 0; head[2] = 0; head[3] = 0x01000404u;
        head[4] = 0; head[5] = 0; head[6] = 0; head[7] = 0x6c018000u;
        if (dw2_stage_checking == 0)
            dw2_stage_checking = getenv("DW2_STAGECHECK") ? 1 : -1;
        if (dw2_stage_checking > 0) {            /* the vector unit draws it too, compared kick by kick */
            chk_n = nkicks;
            chk_k = 0;
            chk_block = (u32)j->batch;
            dw2_vif1_data(head, 2, 0);
            dw2_vif1_data(j->batch + 8, j->qwc - 2, 0);
            if (chk_k != nkicks && ++chk_bad <= 30) {
                char line[96];
                snprintf(line, sizeof line, "batch %08x: %u kicks, %u here", chk_block, chk_k, nkicks);
                dw2_log("stage check: ", line);
            }
            chk_n = 0;
            return;
        }
        stats[0]++;
        dw2_vu1_clip_set(clip);
        for (k = 0; k < nkicks; k++)
            dw2_gs_native(kick_at[k], kick_len[k], (u32)j->batch, j->qwc * 16);
        if (sm_loaded)
            dw2_vu1_mem_set(0, 128, sm_mem);
        /* (VU memory and its double buffer as the stream would leave them: a later MSCNT of init_env_packet runs
           the program again on what lies at TOP) */
        dw2_vif1_data(head, 2, 0);
        dw2_vif1_data(j->batch + 8, j->qwc - 3, 0);
        dw2_vif1_flip_tops();
        return;
    }
    stats[prog ? 2 : 1]++;
    if ((stats[1] + stats[2]) % 5000 == 1) {
        char line[96];
        snprintf(line, sizeof line, "%u batches here; to the vector unit %u (program %04x), %u (shape)", stats[0], stats[1],
                 dw2_vu1_pc(), stats[2]);
        dw2_log("native stage: ", line);
    }
    {   /* the vector unit: the batch as it was (its two rewritten quadwords restored), here in the stream */
        static u32 head[8] __attribute__((aligned(16)));
        head[0] = 0; head[1] = 0; head[2] = 0; head[3] = 0x01000404u;
        head[4] = 0; head[5] = 0; head[6] = 0; head[7] = 0x6c018000u;
        dw2_vif1_data(head, 2, 0);
        dw2_vif1_data(j->batch + 8, j->qwc - 2, 0);
    }
}

/* ---------------------------------------------------------------- the stage's set-up programs

   init_env_packet's MSCAL (0x380, 0x448, 0x500, 0x700, 0x770: MulMatrix, then the program stops before its START)
   and MSCNT (it stops at START), set_stage_draw_env's Stage_initialize (MSCAL 0x400) and the GS register writes
   sent through Stage_Giftag_trans (MSCAL 0x408), done here when the stream starts them: the registers, the memory
   and the stopping point are left as the program leaves them, for the programs that still run on the vector unit.
   Only while the stage's code is what VU1 micro memory holds (the particles upload over 0x2000). */

unsigned int dw2_vu1_micro_gen(void);
int dw2_vu1_micro_is(unsigned int addr, const void *code, unsigned int bytes);
void dw2_vu1_vf_set(int r, const unsigned int in[4]);
void dw2_vu1_acc_set(const unsigned int in[4]);
void dw2_vu1_vi_set(int r, unsigned int val);
void dw2_vu1_pc_set(unsigned int pc);
unsigned int dw2_vu1_top(void);
void dw2_vu1_kick(unsigned int qw);

/* the stage's programs, as stage_mpg_send uploads them: VU address, which upload packet (Stage_initialize_code,
   Stage_Giftag_trans, Stage_initialize_matrix, Stage_base_code, 1, 2, 3, 4), where its code starts in it,
   instructions. stage_mpg_send says where the packets are (they come from the disc's VU sections). */
static const struct { u32 vu, pk, off, n; } stage_code[9] = {
    { 0x2000, 0, 0x18, 5 }, { 0x2040, 1, 0x18, 16 }, { 0x20e8, 2, 0x18, 39 }, { 0x1c00, 3, 0x18, 98 },
    { 0x2240, 4, 0x18, 123 }, { 0x2800, 5, 0x18, 256 }, { 0x3000, 5, 0x820, 219 }, { 0x3800, 6, 0x18, 95 },
    { 0x3b80, 7, 0x18, 86 } };
static const unsigned char *volatile stage_pk[8];
static volatile unsigned int stage_pk_gen;
void dw2_native_stage_code(const unsigned char *const *code)
{
    int k;
    for (k = 0; k < 8; k++)
        stage_pk[k] = code[k];
    stage_pk_gen++;
}
static int code_ok(u32 mask)
{
    static unsigned int gen, pk_gen;
    static u32 ok;
    u32 k;
    if (gen != dw2_vu1_micro_gen() || pk_gen != stage_pk_gen) {
        gen = dw2_vu1_micro_gen();
        pk_gen = stage_pk_gen;
        ok = 0;
        for (k = 0; k < 9; k++)
            if (stage_pk[stage_code[k].pk] &&
                dw2_vu1_micro_is(stage_code[k].vu, stage_pk[stage_code[k].pk] + stage_code[k].off, stage_code[k].n * 8))
                ok |= 1u << k;
    }
    return (ok & mask) == mask;
}

static void set_vf(int r, v4 x)
{
    u32 w[4];
    __builtin_memcpy(w, &x, 16);
    dw2_vu1_vf_set(r, w);
}

/* MulMatrix: VU qw 0-15 (the world matrix, the light directions, the clip matrix, the light colours) and 100-103
   (the world-to-screen matrix of set_stage_draw_env) */
static void mul_matrix(u32 ret)
{
    u32 m[16 * 4], ws[4 * 4], acc_w[4];
    v4 w0, w1, w2, w3, s0, s1, s2, s3, c0, c1, c2, c3, acc, r;
    dw2_vu1_mem_get(0, 16, m);
    dw2_vu1_mem_get(100, 4, ws);
#define Q(a, i) (*(const v4u *)((a) + (i) * 4))
    w0 = Q(m, 0); w1 = Q(m, 1); w2 = Q(m, 2); w3 = Q(m, 3);
    s0 = Q(ws, 0); s1 = Q(ws, 1); s2 = Q(ws, 2); s3 = Q(ws, 3);
    c0 = Q(m, 8); c1 = Q(m, 9); c2 = Q(m, 10); c3 = Q(m, 11);
#define ROW(d, a0, a1, a2, a3, v) do { \
        acc = vmul(a0, B(v, 0)); acc = vmadd(acc, a1, B(v, 1)); acc = vmadd(acc, a2, B(v, 2)); \
        r = vmadd(acc, a3, B(v, 3)); set_vf(d, r); } while (0)
    ROW(1, s0, s1, s2, s3, w0);
    ROW(2, s0, s1, s2, s3, w1);
    ROW(3, s0, s1, s2, s3, w2);
    ROW(4, s0, s1, s2, s3, w3);
    ROW(13, c0, c1, c2, c3, w0);
    ROW(14, c0, c1, c2, c3, w1);
    ROW(15, c0, c1, c2, c3, w2);
    ROW(16, c0, c1, c2, c3, w3);
#undef ROW
    __builtin_memcpy(acc_w, &acc, 16);                 /* (ACC as the last MADDA left it) */
    dw2_vu1_acc_set(acc_w);
    set_vf(5, Q(m, 4)); set_vf(6, Q(m, 5)); set_vf(7, Q(m, 6)); set_vf(8, Q(m, 7));
    set_vf(9, Q(m, 12)); set_vf(10, Q(m, 13)); set_vf(11, Q(m, 14)); set_vf(12, Q(m, 15));
    set_vf(17, w0); set_vf(18, w1); set_vf(19, w2); set_vf(20, w3);
    set_vf(25, c0); set_vf(26, c1); set_vf(27, c2); set_vf(28, c3);
    {
        u32 f30[4];
        dw2_vu1_vf_get(30, f30);
        f30[0] = m[7 * 4];                             /* lq.x vf30, 7(vi00) */
        dw2_vu1_vf_set(30, f30);
    }
#undef Q
    dw2_vu1_vi_set(1, 0x68);
    dw2_vu1_vi_set(2, 0x10);
    dw2_vu1_vi_set(15, ret / 8);
}

/* MPG_Start's INITIALIZE (InitDrawVU1's MSCALF 0x0c, 0x0e or 0x10): the depth range I into vf01.w and qw 383.w,
   vf29 255, the camera and light quadwords 0-11 into vf04-15; it stops at INIT_POLY. InitVU says where MPG_Start's
   upload packet is (its code from 0x38). */
static const char *volatile model_pk;
static volatile unsigned int model_pk_gen;
void dw2_native_model_code(const char *pk)
{
    model_pk = pk;
    model_pk_gen++;
}
static int initialize(unsigned int at)
{
    static unsigned int gen, pk_gen;
    static int ok;
    u32 q[12 * 4], k, depth;
    if (gen != dw2_vu1_micro_gen() || pk_gen != model_pk_gen) {
        gen = dw2_vu1_micro_gen();
        pk_gen = model_pk_gen;
        ok = model_pk && dw2_vu1_micro_is(0x60, model_pk + 0x38 + 0x60, 0xc0);
    }
    if (!ok)
        return 0;
    depth = at == 0x60 ? 0x4a7f7800u : at == 0x70 ? 0x4a7fdc00u : 0x4a7e4c00u;  /* 4185600, 4192000, 4166400 */
    {
        u32 f[4];
        dw2_vu1_vf_get(1, f);
        f[3] = depth;                                  /* mul.w vf01, vf00, I */
        dw2_vu1_vf_set(1, f);
        dw2_vu1_mem_get(383, 1, f);
        f[3] = depth;                                  /* sq.w vf01, 383(vi00) */
        dw2_vu1_mem_set(383, 1, f);
        f[0] = f[1] = f[2] = f[3] = 0x437f0000u;       /* vf00 - vf00 + 255 */
        dw2_vu1_vf_set(29, f);
    }
    dw2_vu1_mem_get(0, 12, q);
    for (k = 0; k < 12; k++)
        dw2_vu1_vf_set(4 + (int)k, q + k * 4);
    dw2_vu1_vi_set(21, 0x437f0000u);                   /* loi 255.0 */
    dw2_vu1_vi_set(2, 12);
    dw2_vu1_vi_set(14, 0);
    dw2_vu1_pc_set(0x120);
    return 1;
}

int dw2_native_setup(unsigned int at, int cont)
{
    static int on = -1, models = -1;
    if (on < 0) {
        on = dw2_native_on("stage") && !getenv("DW2_VUSETUP");    /* (DW2_VUSETUP=1: on the vector unit, to compare) */
        models = dw2_native_on("models") && !getenv("DW2_VUSETUP");
    }
    if (!cont && models > 0 && (at == 0x60 || at == 0x70 || at == 0x80))
        return initialize(at);
    if (!cont && at == 0x20 && dw2_native_on("effects") && !getenv("DW2_VUSETUP")) {
        int dw2_native_arrows(void);
        return dw2_native_arrows();
    }
    if (at >= 0x2000 && at < 0x2320 && dw2_native_on("effects") && !getenv("DW2_VUSETUP")) {
        int dw2_native_particle_vu1(unsigned int at, int cont);
        int r = dw2_native_particle_vu1(at, cont);
        if (r >= 0)
            return r;
    }
    if (at < 0x800) {                              /* the C++ scenes' engines, when one is there */
        int dw2_native_engines(unsigned int at, int cont);
        if (dw2_native_engines(at, cont))
            return 1;
    }
    if (((!cont && at == 0x1800) || (cont && at == 0x1ad0)) && dw2_native_on("effects") && !getenv("DW2_VUSETUP")) {
        int dw2_native_particles(unsigned int at, int cont);
        return dw2_native_particles(at, cont);
    }
    if (!on)
        return 0;
    if (cont) {                                        /* init_env_packet's MSCNT: "nop E" up to START */
        switch (at) {
        case 0x1c20: if (!code_ok(1u << 3)) return 0; break;
        case 0x2268: if (!code_ok(1u << 4)) return 0; break;
        case 0x2828: if (!code_ok(1u << 5)) return 0; break;
        case 0x3828: if (!code_ok(1u << 7)) return 0; break;
        case 0x3ba8: if (!code_ok(1u << 8)) return 0; break;
        default: return 0;
        }
        dw2_vu1_pc_set(at + 0x10);
        return 1;
    }
    switch (at) {
    case 0x2000: {                                     /* Stage_initialize_code */
        u32 q[8];
        if (!code_ok(1u << 0))
            return 0;
        dw2_vu1_mem_get(98, 2, q);
        dw2_vu1_vf_set(31, q + 4);
        dw2_vu1_vf_set(30, q);
        dw2_vu1_vi_set(21, 0x437f0000u);               /* loi 255.0 */
        dw2_vu1_mem_set(67, 1, q + 4);
        dw2_vu1_pc_set(0x2028);
        return 1;
    }
    case 0x2040: {                                     /* Stage_Giftag_trans */
        u32 q[16], top = dw2_vu1_top() & 0xffff;
        if (!code_ok(1u << 1))
            return 0;
        dw2_vu1_mem_get(top, 4, q);
        dw2_vu1_vf_set(25, q); dw2_vu1_vf_set(26, q + 4); dw2_vu1_vf_set(27, q + 8); dw2_vu1_vf_set(28, q + 12);
        dw2_vu1_mem_set(top + 0x106, 4, q);
        dw2_vu1_vi_set(3, top);
        dw2_vu1_vi_set(2, top + 0x106);
        dw2_vu1_kick(top + 0x106);
        dw2_vu1_pc_set(0x20c0);
        return 1;
    }
    case 0x1c00: if (!code_ok(1u << 3 | 1u << 2)) return 0; mul_matrix(0x1c10); dw2_vu1_pc_set(0x1c20); return 1;
    case 0x2240: if (!code_ok(1u << 4 | 1u << 2)) return 0; mul_matrix(0x2250); dw2_vu1_pc_set(0x2268); return 1;
    case 0x2800: if (!code_ok(1u << 5 | 1u << 2)) return 0; mul_matrix(0x2810); dw2_vu1_pc_set(0x2828); return 1;
    case 0x3800: if (!code_ok(1u << 7 | 1u << 2)) return 0; mul_matrix(0x3810); dw2_vu1_pc_set(0x3828); return 1;
    case 0x3b80: if (!code_ok(1u << 8 | 1u << 2)) return 0; mul_matrix(0x3b90); dw2_vu1_pc_set(0x3ba8); return 1;
    }
    return 0;
}

/* ---------------------------------------------------------------- the arrows: MPG_Start's DRAW_ARROW (MSCAL 0x04)

   DrawArrow sends the arrow model (gArrowModel: UNPACK to qw 0x1a8) and this frame's list (gArrowLW: the arrow
   count at qw 13, per arrow four rows of its matrix from qw 14 with the visibility in row 3 .w, per arrow a colour
   from qw 0xd6) and starts DRAW_ARROW. Per visible arrow (the MAC zero flag of 0 + visibility): the screen matrix
   (the camera vf04-07 times the arrow's rows), the model's GIF tags copied and its vertices projected (STQ data,
   RGBA vf24, XYZF2 with fog 255), then the locus (the trail): the arrow's colour quadword, its vertices projected
   with the alpha (1 - data.x) * 128; one kick per arrow from qw 0x270 or 0x338 by turns. Done here from VU memory
   as the VIF left it, the registers and the two output buffers written back as the program leaves them.
   DW2_NATIVE=effects. */

static u32 *arrow_vm;
#define AVM(a) (*(v4u *)(arrow_vm + ((a) & 1023) * 4))

static int arrows_code_ok(void)
{
    static unsigned int gen, pk_gen;
    static int ok;
    if (gen != dw2_vu1_micro_gen() || pk_gen != model_pk_gen) {
        gen = dw2_vu1_micro_gen();
        pk_gen = model_pk_gen;
        ok = model_pk && dw2_vu1_micro_is(0x20, model_pk + 0x38 + 0x20, 0x10) &&
             dw2_vu1_micro_is(0x720, model_pk + 0x38 + 0x720, 0xe0) &&
             dw2_vu1_micro_is(0x800, model_pk + 0x840, 0x290);
    }
    return ok;
}

/* a packet in VU memory from qw a, as XGKICK reads it, onto the kick list; 0 if full */
static int vm_kick(u32 a)
{
    u32 n = 0, guard = 0, k;
    for (;;) {
        const u32 *tag = arrow_vm + ((a + n) & 1023) * 4;
        u32 nloop = tag[0] & 0x7fff, eop = (tag[0] >> 15) & 1, flg = (tag[1] >> 26) & 3, nreg = tag[1] >> 28;
        if (!nreg) nreg = 16;
        n += 1 + (flg == 0 ? nloop * nreg : flg == 1 ? (nloop * nreg + 1) / 2 : nloop);
        if (eop || ++guard > 64 || n > 1024)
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

static int draw_arrow(void)
{
    static vregs RR;
    vregs *R = &RR;
    v4 *f = R->f;
    u32 *vi = R->vi, k, r[4];
    if (!arrow_vm) {
        arrow_vm = dw2_big_alloc(1024 * 16);
        if (!kick_mem) {
            bcopy_mem = dw2_big_alloc(OUT_QW * 16);
            sm_mem = dw2_big_alloc(128 * 16);
            kick_mem = dw2_big_alloc(KICK_QW * 16);
        }
    }
    dw2_vu1_mem_get(0, 1024, arrow_vm);
    {
        u32 n = arrow_vm[13 * 4] & 0xffff;
        if (!n || n > 60)                              /* (the list's shape: 50 arrows) */
            return 0;
    }
    load_regs(R, dw2_vu1_clip());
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
            if (!vm_kick(vi[12]))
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
    if (dw2_stage_checking == 0)
        dw2_stage_checking = getenv("DW2_STAGECHECK") ? 1 : -1;
    if (dw2_stage_checking > 0) {      /* the vector unit runs it too; its kicks are compared (dw2_native_program_done) */
        chk_n = nkicks;
        chk_k = 0;
        chk_block = 0x41520000u;
        return 0;
    }
    for (k = 0; k < nkicks; k++)
        dw2_gs_native(kick_at[k], kick_len[k], 0x41520000u, kick_len[k] * 16);
    dw2_vu1_mem_set(0x270, 0x400 - 0x270, arrow_vm + 0x270 * 4);
    for (k = 1; k < 32; k++) {
        __builtin_memcpy(r, &f[k], 16);
        dw2_vu1_vf_set((int)k, r);
    }
    __builtin_memcpy(r, &R->acc, 16);
    dw2_vu1_acc_set(r);
    dw2_vu1_vi_set(21, fbits(R->I));
    for (k = 1; k < 16; k++)
        dw2_vu1_vi_set((int)k, vi[k]);
    dw2_vu1_pc_set(0xa90);
    return 1;
}

/* ---------------------------------------------------------------- the particles: ParticleMpgStart (MSCAL 0x300)

   set_vu1_part_data's batches (035_particle): per batch an UNPACK of 12 quadwords to TOP + 1 (per particle its
   position, its step and its colour, the alpha step in .w) and MSCAL 0x300 for the first (the program loads the
   camera vf01-04, the offsets vf05-08, the clip matrix vf09-12, the four texture coordinates vf13-16 and the GIF
   tag vf17 from qw 0-16) or MSCNT for the rest. Per particle ten steps of its trail, each a quad: the colour with
   the alpha falling by the step, then per corner STQ and XYZF2 (the step's two positions projected, the quad's
   corners from them), the ADC bit on both lower corners when the step's clip flags are set; one kick from TOP + 13.
   Done here from VU memory as the VIF left it; registers and memory written back as the program leaves them.
   DW2_NATIVE=effects. */

static const char *volatile part_pk;
static volatile unsigned int part_pk_gen;
void dw2_native_particle_code(const void *pk)
{
    part_pk = (const char *)pk;
    part_pk_gen++;
}
static int particle_code_ok(void)
{
    static unsigned int gen, pk_gen;
    static int ok;
    if (gen != dw2_vu1_micro_gen() || pk_gen != part_pk_gen) {
        gen = dw2_vu1_micro_gen();
        pk_gen = part_pk_gen;
        ok = part_pk && dw2_vu1_micro_is(0x1800, part_pk + 0x18, 96 * 8);
    }
    return ok;
}

static int particle_run(int from_start)
{
    static vregs RR;
    vregs *R = &RR;
    v4 *f = R->f;
    u32 *vi = R->vi, k, r[4], loops;
    if (!arrow_vm) {
        arrow_vm = dw2_big_alloc(1024 * 16);
        if (!kick_mem) {
            bcopy_mem = dw2_big_alloc(OUT_QW * 16);
            sm_mem = dw2_big_alloc(128 * 16);
            kick_mem = dw2_big_alloc(KICK_QW * 16);
        }
    }
    dw2_vu1_mem_get(0, 1024, arrow_vm);
    load_regs(R, dw2_vu1_clip());
    {
        unsigned int dw2_vu1_vi_get(int r);
        for (k = 1; k < 16; k++)
            vi[k] = dw2_vu1_vi_get((int)k) & 0xffff;
    }
    nkicks = 0;
    kick_used = 0;
    if (from_start) {
        vi[1] = 0; vi[2] = 4; vi[3] = 8; vi[4] = 0xc; vi[5] = 0x10;
        for (k = 0; k < 4; k++) {
            f[1 + k] = AVM(vi[1]); vi[1]++;
        }
        for (k = 0; k < 4; k++) {
            f[5 + k] = AVM(vi[2]); vi[2]++;
        }
        for (k = 0; k < 4; k++) {
            f[9 + k] = AVM(vi[3]); vi[3]++;
        }
        for (k = 0; k < 4; k++) {
            f[13 + k] = AVM(vi[4]); vi[4]++;
        }
        f[17] = AVM(vi[5]);
        vi[4] = 0x7fff;
        vi[2] = (vi[4] + 1) & 0xffff;
    }
    vi[3] = dw2_vu1_top() & 0xffff;                                       /* START0 */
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
    if (!vm_kick(vi[10]))
        return 0;
    if (dw2_stage_checking == 0)
        dw2_stage_checking = getenv("DW2_STAGECHECK") ? 1 : -1;
    if (dw2_stage_checking > 0) {
        chk_n = nkicks;
        chk_k = 0;
        chk_block = 0x41520000u;
        return 0;
    }
    for (k = 0; k < nkicks; k++)
        dw2_gs_native(kick_at[k], kick_len[k], 0x50410000u, kick_len[k] * 16);
    dw2_vu1_mem_set(0, 1024, arrow_vm);
    for (k = 1; k < 32; k++) {
        __builtin_memcpy(r, &f[k], 16);
        dw2_vu1_vf_set((int)k, r);
    }
    __builtin_memcpy(r, &R->acc, 16);
    dw2_vu1_acc_set(r);
    dw2_vu1_vi_set(21, fbits(R->I));
    dw2_vu1_clip_set(R->clip);
    for (k = 1; k < 16; k++)
        dw2_vu1_vi_set((int)k, vi[k]);
    dw2_vu1_pc_set(0x1ad0);
    return 1;
}

int dw2_native_particles(unsigned int at, int cont)
{
    if (!particle_code_ok())
        return 0;
    if (!cont && at == 0x1800)
        return particle_run(1);
    if (cont && at == 0x1ad0)
        return particle_run(0);
    return 0;
}

/* ---------------------------------------------------------------- the C++ scenes' engines

   The scene manager (082_BaseScene, 123_Scene07, 131_StageRender) uploads one of five programs to VU1 address 0 by
   a DMA call (NoLightEngine and FixEngine for the stage, ParallelEngine or PointEngine for the models, ShadowEngine
   for the shadows), starts it with MSCAL 0 (the first two build the screen matrix from qw 0-3 and 15-18 there; the
   others only stop at SETUP) and sends its batches, each with an MSCNT. Each is done here when the stream starts
   it, from VU memory as the VIF left it, while VU1 micro memory holds that program (the build's table of the
   disc's programs says); registers, memory, the clip flags and the stopping point are written back as the program
   leaves them. DW2_NATIVE=models. */

int dw2_vu1_program_is(const char *name);

static vregs ER;
static int eng_begin(void)
{
    u32 k;
    if (!arrow_vm) {
        arrow_vm = dw2_big_alloc(1024 * 16);
        if (!kick_mem) {
            bcopy_mem = dw2_big_alloc(OUT_QW * 16);
            sm_mem = dw2_big_alloc(128 * 16);
            kick_mem = dw2_big_alloc(KICK_QW * 16);
        }
    }
    dw2_vu1_mem_get(0, 1024, arrow_vm);
    load_regs(&ER, dw2_vu1_clip());
    {
        unsigned int dw2_vu1_vi_get(int r);
        for (k = 1; k < 16; k++)
            ER.vi[k] = dw2_vu1_vi_get((int)k) & 0xffff;
    }
    nkicks = 0;
    kick_used = 0;
    return 1;
}

static int eng_end(u32 pc)
{
    u32 k, r[4];
    if (dw2_stage_checking == 0)
        dw2_stage_checking = getenv("DW2_STAGECHECK") ? 1 : -1;
    if (dw2_stage_checking > 0) {
        chk_n = nkicks;
        chk_k = 0;
        chk_block = 0x41520000u;
        return 0;
    }
    for (k = 0; k < nkicks; k++)
        dw2_gs_native(kick_at[k], kick_len[k], 0x454e0000u, kick_len[k] * 16);
    dw2_vu1_mem_set(0, 1024, arrow_vm);
    for (k = 1; k < 32; k++) {
        __builtin_memcpy(r, &ER.f[k], 16);
        dw2_vu1_vf_set((int)k, r);
    }
    __builtin_memcpy(r, &ER.acc, 16);
    dw2_vu1_acc_set(r);
    dw2_vu1_vi_set(21, fbits(ER.I));
    dw2_vu1_clip_set(ER.clip);
    for (k = 1; k < 16; k++)
        dw2_vu1_vi_set((int)k, ER.vi[k]);
    dw2_vu1_pc_set(pc);
    return 1;
}

#define EF ER.f
#define EV ER.vi
#define EQ(a) AVM(a)
#define INC(r) (EV[r] = (EV[r] + 1) & 0xffff)
#define MAT4(d, a0, a1, a2, a3, v, w) do { ER.acc = vmul(a0, B(v, 0)); ER.acc = vmadd(ER.acc, a1, B(v, 1)); \
        ER.acc = vmadd(ER.acc, a2, B(v, 2)); d = vmadd(ER.acc, a3, w); } while (0)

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
    vi[8] = dw2_vu1_top() & 0xffff;                                       /* SETUP */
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
    if (!vm_kick(vi[2]))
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
    vi[8] = dw2_vu1_top() & 0xffff;                                       /* SETUP */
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
        arrow_vm[a] = w[0]; arrow_vm[a + 2] = w[2]; arrow_vm[a + 3] = w[3];
        arrow_vm[a + 1] = fbits(f[21][1]);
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
    if (!vm_kick(vi[2]))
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
    vi[8] = dw2_vu1_top() & 0xffff;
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
            arrow_vm[a] = w[0]; arrow_vm[a + 2] = w[2]; arrow_vm[a + 3] = w[3];
        }
        MULA(f[1], f[17], 0); vi[10] = (vi[2] + 1) & 0xffff;
        MADDA(f[2], f[17], 1); vi[11] = arrow_vm[15 * 4] & 0xffff;
        MADDA(f[3], f[17], 2); arrow_vm[(vi[2] & 1023) * 4 + 1] = fbits(f[31][1]);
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
            arrow_vm[a] = w[0]; arrow_vm[a + 2] = w[2]; arrow_vm[a + 3] = w[3];
        }
        f[4] = vmadd(ER.acc, f[16], B(f[20], 3)); vi[10] = (vi[2] + 1) & 0xffff;
        f[22] = lanes(f[22], vsub(vf0, B(f[21], 3)), LW); vi[11] = arrow_vm[15 * 4] & 0xffff;
        MULA(f[9], f[21], 0); LD(13, vi[8] + 278);
        MADDA(f[10], f[21], 1); LD(14, vi[8] + 279);
        MADDA(f[11], f[21], 2); LD(15, vi[8] + 280);
        f[23] = vmadd(ER.acc, f[12], B(vf0, 3)); LD(16, vi[8] + 281);
        MULA(f[13], f[21], 0); arrow_vm[(vi[2] & 1023) * 4 + 1] = fbits(f[31][1]);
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
    if (!vm_kick(vi[2]))                                                  /* KICK */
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
    if (!vm_kick(vi[2]))                                                  /* KICK */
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
    if (!vm_kick(vi[2]))                                                  /* KICK */
        return 0;
    return eng_end(0x510);
}

/* ParticleVu1 (the C++ scenes' particles, uploaded by CBaseScene::Create to 0x2000): per batch a quad, its four
   corners (TOP + 0-3) through the model matrix (qw 0-3) and the camera (4-7), each with its texture coordinate
   (8-11) and colour (TOP + 4, the GIF tag qw 16 copied before them); kicked from TOP + 10 unless a corner is outside
   the clip volume. */
static int particle_vu1(void)
{
    v4 *f = EF;
    u32 *vi = EV;
    eng_begin();
    vi[8] = dw2_vu1_top() & 0xffff;                                       /* PARTICLE */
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
    if (!vm_kick(vi[6]))                                                  /* KICK */
        return 0;
    return eng_end(0x2310);
}

int dw2_native_engines(unsigned int at, int cont)
{
    static int on = -1;
    if (on < 0)
        on = dw2_native_on("models") && !getenv("DW2_VUSETUP");
    if (!on)
        return 0;
    if (dw2_vu1_program_is("NoLightEngine")) {
        if (!cont && at == 0)
            return nolight(1);
        if (cont && (at == 0xb8 || at == 0x210))
            return nolight(0);
        return 0;
    }
    if (dw2_vu1_program_is("FixEngine")) {
        if (!cont && at == 0)
            return fixengine(1);
        if (cont && (at == 0x100 || at == 0x358))
            return fixengine(0);
        return 0;
    }
    {
        static const struct { const char *name; u32 resume; int (*run)(void); } e[3] = {
            { "ShadowEngine", 0x208, shadow_engine }, { "ParallelEngine", 0x2d0, parallel_engine },
            { "PointEngine", 0x510, point_engine } };
        int k;
        for (k = 0; k < 3; k++) {
            if (!dw2_vu1_program_is(e[k].name))
                continue;
            if (!cont && at == 0) {                    /* "nop E": it stops at SETUP */
                if (dw2_stage_checking == 0)
                    dw2_stage_checking = getenv("DW2_STAGECHECK") ? 1 : -1;
                if (dw2_stage_checking > 0)
                    return 0;
                dw2_vu1_pc_set(0x10);
                return 1;
            }
            if (cont && (at == 0x10 || at == e[k].resume))
                return e[k].run();
            return 0;
        }
    }
    return 0;
}

/* (vu.c, after a VU1 program ran) a check of a program started here ends with it */
void dw2_native_program_done(void)
{
    if (chk_n && chk_block == 0x41520000u) {
        if (chk_k != chk_n && ++chk_bad <= 30) {
            char line[96];
            snprintf(line, sizeof line, "arrows: %u kicks, %u here", chk_k, chk_n);
            dw2_log("stage check: ", line);
        }
        if (++chk_blocks % 2000 == 0) {
            char line[96];
            snprintf(line, sizeof line, "%u checked, %u reports", chk_blocks, chk_bad);
            dw2_log("stage check: ", line);
        }
        chk_n = 0;
    }
}

int dw2_native_arrows(void)
{
    return arrows_code_ok() && draw_arrow();
}

/* ParticleVu1's program starts (-1: ParticleVu1 is not what VU1 micro memory holds) */
int dw2_native_particle_vu1(unsigned int at, int cont)
{
    if (!dw2_vu1_program_is("ParticleVu1"))
        return -1;
    if (!cont && at == 0x2000) {                       /* "nop E": it stops at PARTICLE */
        if (dw2_stage_checking == 0)
            dw2_stage_checking = getenv("DW2_STAGECHECK") ? 1 : -1;
        if (dw2_stage_checking > 0)
            return 0;
        dw2_vu1_pc_set(0x2010);
        return 1;
    }
    if (cont && (at == 0x2010 || at == 0x22e0 || at == 0x2310))
        return particle_vu1();
    return 0;
}
