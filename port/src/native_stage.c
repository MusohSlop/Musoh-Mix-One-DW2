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

   DW2_NATIVE=stage turns it on. */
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
static int njobs[SLOTS];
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
    if (njobs[s] >= JOBS)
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

/* run THIRD on in_mem, its GS packet into out_mem; the quadwords written, 0 if it cannot be done here */
static u32 third(void)
{
    const v4 f0 = { 0.0f, 0.0f, 0.0f, 1.0f };
    v4 m1, m2, m3, m4, m5, m6, m7, m9, m10, m11, m12, m13, m14, m15, m16, f30, iv, qv;
    v4 f8 = f0, f17 = f0, f18 = f0, f20 = f0, f21 = f0, f24 = f0, f25, f26, f27, f28 = f0, f29 = f0, f31 = f0, acc = f0;
    u32 vi1, vi2, vi3, vi4, vi5, vi6, vi7, vi8, vi9, vi10, vi12, vi13, clip, top = 0, k, outn = 0;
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
#define OUT(i) (out_mem + ((i) - 0x106) * 4)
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
                if (vi7 >= 0x106 + OUT_QW - 8)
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
#undef OUT
#undef STQ
#undef DIVQ
    return outn;
}

/* ---------------------------------------------------------------- at the MARK */

static unsigned int stats[3];                /* drawn here; to the vector unit: another program, another shape */

void dw2_native_cells_mark(unsigned int imm)
{
    int s = (int)((imm >> 12) & (SLOTS - 1)), i = (int)(imm & 0xfff);
    const sjob *j;
    u32 n;
    if (!jobs || i >= njobs[s])
        return;
    j = &jobs[s][i];
    if (!in_mem) {
        in_mem = dw2_big_alloc(IN_QW * 16);
        out_mem = dw2_big_alloc(OUT_QW * 16);
    }
    if (dw2_vu1_pc() == 0x3ae8 && lay_out(j->batch, j->qwc * 4) && (n = third()) != 0) {
        static u32 head[8] __attribute__((aligned(16)));
        void dw2_vif1_flip_tops(void);
        stats[0]++;
        dw2_gs_native(out_mem, n, (u32)j->batch, j->qwc * 16);
        /* (VU memory and its double buffer as the stream would leave them: a later MSCNT of init_env_packet runs
           the program again on what lies at TOP) */
        head[0] = 0; head[1] = 0; head[2] = 0; head[3] = 0x01000404u;
        head[4] = 0; head[5] = 0; head[6] = 0; head[7] = 0x6c018000u;
        dw2_vif1_data(head, 2, 0);
        dw2_vif1_data(j->batch + 8, j->qwc - 3, 0);
        dw2_vif1_flip_tops();
        return;
    }
    stats[dw2_vu1_pc() == 0x3ae8 ? 2 : 1]++;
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
