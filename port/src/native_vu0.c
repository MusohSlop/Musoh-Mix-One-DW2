/* port/src/native_vu0.c: the resident VU0 program's routines in C (PC build only; docs/pc_port/NATIVE_PLAN.md,
   Step 7).

   VU0_MPG_Start (uploaded by InitVU) holds nine routines the game calls with VCALLMS through the primitives of
   include/ee_macros.h: SIN (0x00), COS (0x10), SIN_COS (0x20), ATAN2 (0x30), ROTZYX (0x40), ROTZYX_TRANS (0x50),
   ROT_MATRIX_X/Y/Z (0x60/0x70/0x80). The argument arrives in vf01 (and vf02), the constants in vf21-vf31
   (init_vu0_regs: 2 pi, pi, -pi, pi/2 in their .w and .x, the series' coefficients in vf28 and vf29, the sign
   vector vf30, ones vf31), the result in vf01/vf02 or vf16-vf19.

   Each is written out here in the program's order with the VU's arithmetic (port/src/native_stage.c's rules:
   Inf/NaN operands as the largest finite value, products and sums rounded toward zero one at a time), on the
   shared VU0 state of dw2_vu0.h, and leaves it as the program does: every register it writes, ACC, Q, the clip
   flags, VI01-15, and the MAC and status flags (every FMAC result's flags land, the status sticky bits gather;
   the divide's I/D bits come from the divide). ATAN2 branches on the sign flag of a difference (FMAND 0x80, the
   result four pairs back) and on the divide's I/D bits (FSAND 0x30).

   DW2_NATIVE=vu0 turns it on; DW2_VU0CHECK=1 runs each call both ways and compares the whole state. */
#include "dw2_vu0.h"

typedef unsigned int u32;
typedef float v4 __attribute__((vector_size(16), may_alias));
typedef int v4i __attribute__((vector_size(16), may_alias));
typedef float v4u __attribute__((vector_size(16), aligned(4), may_alias));

char *getenv(const char *name);
void dw2_log(const char *a, const char *b);
int snprintf(char *out, unsigned int size, const char *format, ...);
int dw2_native_on(const char *family);

static __inline__ u32 fb(float f) { u32 u; __builtin_memcpy(&u, &f, 4); return u; }
static __inline__ float bf(u32 u) { float f; __builtin_memcpy(&f, &u, 4); return f; }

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
enum { X = 8, Y = 4, Z = 2, W = 1, XYZW = 15 };

static __inline__ double vu_in(float f)
{
    u32 u = fb(f), e = (u >> 23) & 0xff;
    if (e == 0)
        return (u & 0x80000000u) ? -0.0 : 0.0;
    if (e == 0xff)
        return (double)bf((u & 0x80000000u) | 0x7f7fffffu);
    return (double)f;
}
static __inline__ float vu_out(double r)
{
    float f;
    u32 u, e;
    if (r != r)
        return bf(0x7f7fffffu);
    if (r > 3.4028234663852886e38)
        return bf(0x7f7fffffu);
    if (r < -3.4028234663852886e38)
        return bf(0xff7fffffu);
    f = (float)r;
    u = fb(f);
    e = (u >> 23) & 0xff;
    if (e == 0)
        return bf(u & 0x80000000u);
    return f;
}

/* ---------------------------------------------------------------- the state while a routine runs */

static v4 f[32], acc;
static u32 vi[16], st, mac, clip, q;
static const v4 vf0 = { 0.0f, 0.0f, 0.0f, 1.0f };

/* an FMAC result's MAC and status flags (the routine reads them only four pairs later, past no other FMAC) */
static __inline__ void note(v4 r, int mask)
{
    u32 m = 0, s = st & 0xff0u;
    int lane;
    for (lane = 0; lane < 4; lane++) {
        int bit = 3 - lane;
        u32 u = fb(r[lane]);
        if (!(mask & (8 >> lane)))
            continue;
        if (!(u & 0x7fffffffu)) m |= 1u << bit;
        if (u & 0x80000000u) m |= 1u << (bit + 4);
        if ((u & 0x7fffffffu) == 0x7f7fffffu) m |= 1u << (bit + 12);
    }
    if (m & 0x000f) s |= 0x41;
    if (m & 0x00f0) s |= 0x82;
    if (m & 0x0f00) s |= 0x104;
    if (m & 0xf000) s |= 0x208;
    mac = m;
    st = s;
}

/* FMAC operations: d = the destination's old value, mask its lanes; the result's flags noted */
static __inline__ v4 op(v4 d, v4 r, int mask) { note(r, mask); return lanes(d, r, mask); }
#define ADD(d, a, b, m) (f[d] = op(f[d], vfix(vfix(a) + vfix(b)), m))
#define SUB(d, a, b, m) (f[d] = op(f[d], vfix(vfix(a) - vfix(b)), m))
#define MUL(d, a, b, m) (f[d] = op(f[d], vfix(vfix(a) * vfix(b)), m))
#define MADD(d, a, b, m) (f[d] = op(f[d], vfix(vfix(acc) + vfix(vfix(a) * vfix(b))), m))
#define MULA(a, b, m) (acc = op(acc, vfix(vfix(a) * vfix(b)), m))
#define MADDA(a, b, m) (acc = op(acc, vfix(vfix(acc) + vfix(vfix(a) * vfix(b))), m))
#define ADDA(a, b, m) (acc = op(acc, vfix(vfix(a) + vfix(b)), m))
#define MR32(v) ((v4){ (v)[1], (v)[2], (v)[3], (v)[0] })

static __inline__ void clipw(v4 p, float w)
{
    double wv = vu_in(w), ww = wv < 0 ? -wv : wv;
    double x = vu_in(p[0]), y = vu_in(p[1]), z = vu_in(p[2]);
    u32 c = (clip << 6) & 0xffffffu;
    if (x > ww) c |= 1; if (x < -ww) c |= 2;
    if (y > ww) c |= 4; if (y < -ww) c |= 8;
    if (z > ww) c |= 16; if (z < -ww) c |= 32;
    clip = c;
}

/* the reduction into -pi/2..pi/2 that SIN, COS and SIN_COS share (their three copies are alike). cs: COS and
   SIN_COS, which turn the cosine's coefficients (vf10) and constant (vf11.x) by vf30 past +-pi/2 */
static void reduce(int cs)
{
    for (;;) {                                                     /* 2PI_LOOP */
        clipw(f[1], f[21][3]);
        vi[1] = (clip & 1) != 0;
        if (vi[1]) {
            vi[1] = (clip & 2) != 0;
            SUB(1, f[1], B(f[21], 3), X);
            continue;
        }
        vi[1] = (clip & 2) != 0;
        if (vi[1]) {
            ADD(1, f[1], B(f[21], 3), X);
            continue;
        }
        break;
    }
    clipw(f[1], f[22][3]);                                         /* CHECK_PI */
    vi[1] = (clip & 1) != 0;
    if (vi[1]) {
        vi[1] = (clip & 2) != 0;
        SUB(1, f[1], f[21], X);
    } else {
        vi[1] = (clip & 2) != 0;
        if (vi[1])
            ADD(1, f[21], f[1], X);
    }
    clipw(f[1], f[24][3]);                                         /* CHECK_PID2 */
    vi[1] = (clip & 1) != 0;
    if (vi[1]) {
        vi[1] = (clip & 2) != 0;
        SUB(1, f[22], f[1], X);
        if (cs) {
            MUL(10, f[10], f[30], XYZW);
            f[11][0] = f[30][0];
        }
    } else {
        vi[1] = (clip & 2) != 0;
        if (vi[1]) {
            SUB(1, f[23], f[1], X);
            if (cs) {
                MUL(10, f[10], f[30], XYZW);
                f[11][0] = f[30][0];
            }
        }
    }
}

/* _SIN_COS_PROC: vf01.x the angle; vf01.x its sine, vf02.x its cosine */
static void sin_cos(void)
{
    f[10] = f[29];
    f[11][0] = f[31][0];
    reduce(1);
    MUL(3, f[1], B(f[1], 0), X);                                    /* CALC_SIN_COS */
    MUL(4, f[1], B(f[1], 0), X);
    MUL(5, f[1], B(f[1], 0), X);
    MUL(2, f[1], B(f[1], 0), X);
    MUL(3, f[3], B(f[1], 0), X);
    MUL(4, f[4], B(f[4], 0), X);
    MUL(5, f[5], B(f[5], 0), X);
    MUL(7, f[2], B(f[2], 0), X);
    MUL(8, f[7], B(f[2], 0), X);
    MUL(4, f[4], B(f[1], 0), X);
    MUL(5, f[5], B(f[3], 0), X);
    MULA(f[1], f[28], X);
    MADDA(f[3], B(f[28], 1), X);
    MADDA(f[4], B(f[28], 2), X);
    MADD(1, f[5], B(f[28], 3), X);
    MUL(9, f[7], B(f[7], 0), X);
    MULA(f[31], f[11], X);
    MADDA(f[2], B(f[10], 0), X);
    MADDA(f[7], B(f[10], 1), X);
    MADDA(f[8], B(f[10], 2), X);
    MADD(2, f[9], B(f[10], 3), X);
}

static void sin_routine(void)
{
    reduce(0);
    MUL(3, f[1], B(f[1], 0), X);                                    /* CALC_SIN */
    MUL(4, f[1], B(f[1], 0), X);
    MUL(5, f[1], B(f[1], 0), X);
    MUL(3, f[3], B(f[1], 0), X);
    MUL(4, f[4], B(f[4], 0), X);
    MUL(5, f[5], B(f[5], 0), X);
    MUL(4, f[4], B(f[1], 0), X);
    MUL(5, f[5], B(f[3], 0), X);
    MULA(f[1], f[28], X);
    MADDA(f[3], B(f[28], 1), X);
    MADDA(f[4], B(f[28], 2), X);
    MADD(1, f[5], B(f[28], 3), X);
}

static void cos_routine(void)
{
    f[10] = f[29];
    f[11][0] = f[31][0];
    reduce(1);
    MUL(1, f[1], B(f[1], 0), X);                                    /* CALC_COS */
    MUL(3, f[1], B(f[1], 0), X);
    MUL(4, f[3], B(f[1], 0), X);
    MUL(5, f[3], B(f[3], 0), X);
    ADDA(vf0, f[11], X);
    MADDA(f[1], B(f[10], 0), X);
    MADDA(f[3], B(f[10], 1), X);
    MADDA(f[4], B(f[10], 2), X);
    MADD(1, f[5], B(f[10], 3), X);
}

/* the divide unit (DIV): Q and the I/D status bits */
static void divide(float a, float b)
{
    double av = vu_in(a), bv = vu_in(b), r;
    int neg = ((fb(a) ^ fb(b)) & 0x80000000u) != 0;
    u32 qs = 0;
    if (bv == 0) {
        qs = av == 0 ? 0x410 : 0x820;
        r = neg ? -3.4028234663852886e38 : 3.4028234663852886e38;
    } else
        r = av / bv;
    q = fb(vu_out(r));
    st = (st & ~0x30u) | qs;
}

static void atan2_routine(void)
{
    MUL(5, f[31], f[31], XYZW);
    SUB(6, f[6], f[6], X);
    SUB(3, f[1], vf0, X);                                            /* ATAN2_CHECK_SIGN_Y */
    vi[2] = 0x80;
    vi[1] = mac & vi[2];
    if (vi[1]) {
        MUL(1, f[1], f[30], X);
        MUL(5, f[5], f[30], XYZW);
    }
    SUB(3, f[2], vf0, X);                                            /* ATAN2_CHECK_SIGN_X */
    vi[2] = 0x80;
    vi[1] = mac & vi[2];
    if (vi[1]) {
        MUL(2, f[2], f[30], X);
        MUL(6, f[5], f[22], X);
        MUL(5, f[5], f[30], XYZW);
    }
    SUB(3, f[2], f[1], X);                                           /* ATAN2_CHECK_XY */
    vi[2] = 0x80;
    vi[1] = mac & vi[2];
    if (vi[1]) {
        MUL(7, f[5], f[24], X);
        MUL(5, f[5], f[30], XYZW);
        MULA(f[31], f[1], X);
        MUL(1, f[31], f[2], XYZW);
        ADD(6, f[6], f[7], X);
        MADD(2, vf0, vf0, X);
    }
    ADD(3, f[2], f[1], XYZW);                                        /* CALC_ATAN2 */
    SUB(4, f[1], f[2], XYZW);
    MULA(f[27], f[5], X);
    MUL(11, f[25], f[5], XYZW);
    MUL(12, f[26], f[5], XYZW);
    MADD(13, f[31], f[6], X);
    divide(f[4][0], f[3][0]);
    vi[3] = st & 0x30;
    f[1][0] = vf0[0];
    if (vi[3])
        return;                                                      /* END_OF_ATAN2 */
    MUL(1, f[31], B(((v4){ bf(q), 0, 0, 0 }), 0), X);
    MUL(10, f[1], f[1], X);
    MULA(f[1], B(f[11], 0), X);
    MUL(2, f[1], f[10], X);
    MUL(3, f[2], f[10], X);
    MADDA(f[2], B(f[11], 1), X);
    MUL(4, f[3], f[10], X);
    MUL(6, f[3], f[3], X);
    MADDA(f[3], B(f[11], 2), X);
    MUL(5, f[4], f[10], X);
    MUL(7, f[6], f[2], X);
    MUL(8, f[6], f[3], X);
    MUL(6, f[6], f[1], X);
    MADDA(f[4], B(f[11], 3), X);
    MADDA(f[5], B(f[12], 0), X);
    MADDA(f[7], B(f[12], 2), X);
    MADDA(f[6], B(f[12], 1), X);
    MADDA(f[8], B(f[12], 3), X);
    MADD(1, f[31], B(f[13], 0), X);
}

/* _ROTZYX_MATRIX: vf01 the angles (x, y, z); the rotation z, then y, then x, into vf16-vf18, vf19 (0, 0, 0, 1) */
static void rotzyx(void)
{
    f[12] = MR32(f[1]);
    vi[15] = (0x990 + 16) / 8;
    sin_cos();
    MUL(13, f[31], B(f[1], 0), Y);
    MUL(13, f[31], B(f[2], 0), Z); f[1][0] = f[12][0];
    SUB(13, f[13], f[13], X | W);
    f[12] = MR32(f[12]);
    vi[15] = (0x9b0 + 16) / 8;
    sin_cos();
    MUL(14, f[31], B(f[1], 0), Z);
    MUL(14, f[31], B(f[2], 0), X); f[1][0] = f[12][0];
    SUB(14, f[14], f[14], Y | W);
    vi[15] = (0x9d0 + 16) / 8;
    sin_cos();
    MUL(1, f[31], B(f[2], 0), Y); vi[6] = 2;
    SUB(1, f[1], f[1], Z | W); f[3] = f[13];
    f[2] = f[14];
    f[15] = MR32(vf0);
    MUL(13, f[31], B(f[1], 1), X);
    {
        v4 s1 = f[1];
        MUL(13, f[31], B(f[1], 0), Y); f[14] = lanes(f[14], s1, Y | Z | W);
    }
    {
        v4 s2 = f[2];
        SUB(13, f[13], f[13], Z | W); f[9] = lanes(f[9], s2, X | Y | W);
    }
    {
        v4 s15 = f[15];
        MUL(14, f[1], B(f[30], 3), X); f[10] = MR32(s15);
    }
    {
        v4 s3 = f[3];
        MUL(9, f[2], B(f[30], 3), Z); f[7] = lanes(f[7], s3, X | Z | W);
    }
    MUL(11, f[31], B(f[2], 2), X);
    MUL(11, f[31], B(f[2], 0), Z);
    {
        v4 s10 = f[10];
        SUB(11, f[11], f[11], Y | W); f[5] = MR32(s10);
    }
    MUL(6, f[31], B(f[3], 2), Y);
    MUL(6, f[31], B(f[3], 1), Z);
    SUB(6, f[6], f[6], X | W);
    MUL(7, f[3], B(f[30], 3), Y);
    MULA(f[13], B(f[9], 0), XYZW); MADDA(f[14], B(f[9], 1), XYZW); MADD(9, f[15], B(f[9], 2), XYZW);
    MULA(f[13], B(f[10], 0), XYZW); MADDA(f[14], B(f[10], 1), XYZW); MADD(10, f[15], B(f[10], 2), XYZW);
    MULA(f[13], B(f[11], 0), XYZW); MADDA(f[14], B(f[11], 1), XYZW); MADD(11, f[15], B(f[11], 2), XYZW);
    MULA(f[9], B(f[5], 0), XYZW); MADDA(f[10], B(f[5], 1), XYZW); MADD(16, f[11], B(f[5], 2), XYZW);
    MULA(f[9], B(f[6], 0), XYZW); MADDA(f[10], B(f[6], 1), XYZW); MADD(17, f[11], B(f[6], 2), XYZW);
    f[19] = vf0;
    MULA(f[9], B(f[7], 0), XYZW); MADDA(f[10], B(f[7], 1), XYZW); MADD(18, f[11], B(f[7], 2), XYZW);
}

/* ROT_MATRIX_X/Y/Z: vf01.x the angle; vf16-vf19 turned about the axis. a, b: the two lanes it mixes (masks) and
   their indices; neg: which of vf03/vf04 takes vf30 */
static void rot_axis(int axis)
{
    sin_cos();
    if (axis == 0) {
        MUL(3, f[31], B(f[2], 0), Y);
        MUL(3, f[31], B(f[1], 0), Z);
        SUB(3, f[3], f[3], X | W);
        MUL(4, f[30], B(f[1], 0), Y);
        MUL(4, f[31], B(f[2], 0), Z);
        SUB(4, f[4], f[4], X | W);
        MULA(f[3], B(f[16], 1), Y | Z); MADD(16, f[4], B(f[16], 2), Y | Z);
        MULA(f[3], B(f[17], 1), Y | Z); MADD(17, f[4], B(f[17], 2), Y | Z);
        MULA(f[3], B(f[18], 1), Y | Z); MADD(18, f[4], B(f[18], 2), Y | Z);
        MULA(f[3], B(f[19], 1), Y | Z); MADD(19, f[4], B(f[19], 2), Y | Z);
    } else if (axis == 1) {
        MUL(3, f[31], B(f[2], 0), X);
        MUL(3, f[30], B(f[1], 0), Z);
        SUB(3, f[3], f[3], Y | W);
        MUL(4, f[31], B(f[1], 0), X);
        MUL(4, f[31], B(f[2], 0), Z);
        SUB(4, f[4], f[4], Y | W);
        MULA(f[3], B(f[16], 0), X | Z); MADD(16, f[4], B(f[16], 2), X | Z);
        MULA(f[3], B(f[17], 0), X | Z); MADD(17, f[4], B(f[17], 2), X | Z);
        MULA(f[3], B(f[18], 0), X | Z); MADD(18, f[4], B(f[18], 2), X | Z);
        MULA(f[3], B(f[19], 0), X | Z); MADD(19, f[4], B(f[19], 2), X | Z);
    } else {
        MUL(3, f[31], B(f[2], 0), X);
        MUL(3, f[31], B(f[1], 0), Y);
        SUB(3, f[3], f[3], Z | W);
        MUL(4, f[30], B(f[1], 0), X);
        MUL(4, f[31], B(f[2], 0), Y);
        SUB(4, f[4], f[4], Z | W);
        MULA(f[3], B(f[16], 0), X | Y); MADD(16, f[4], B(f[16], 1), X | Y);
        MULA(f[3], B(f[17], 0), X | Y); MADD(17, f[4], B(f[17], 1), X | Y);
        MULA(f[3], B(f[18], 0), X | Y); MADD(18, f[4], B(f[18], 1), X | Y);
        MULA(f[3], B(f[19], 0), X | Y); MADD(19, f[4], B(f[19], 1), X | Y);
    }
}

/* ---------------------------------------------------------------- the call */

static const char *volatile vu0_pk;
void dw2_native_vu0_code(const char *pk) { vu0_pk = pk; }
int dw2_vu0_micro_is(unsigned int addr, const void *code, unsigned int bytes);
unsigned int dw2_vu0_micro_gen(void);

static int code_ok(void)
{
    static unsigned int gen = ~0u;
    static const char *pk;
    static int ok;
    if (gen != dw2_vu0_micro_gen() || pk != vu0_pk) {
        gen = dw2_vu0_micro_gen();
        pk = vu0_pk;
        ok = pk && dw2_vu0_micro_is(0, pk + 0x38, 0x800) && dw2_vu0_micro_is(0x800, pk + 0x840, 0x528);
    }
    return ok;
}

/* run the routine at `address` on dw2_vu0; 0 if it is not one of the nine (or the program is not there) */
static int run(unsigned int address)
{
    int k;
    for (k = 0; k < 32; k++)
        f[k] = *(const v4u *)dw2_vu0.vf[k].f;
    f[0] = vf0;
    acc = *(const v4u *)dw2_vu0.acc.f;
    for (k = 0; k < 16; k++)
        vi[k] = dw2_vu0.vi[k] & 0xffff;
    st = dw2_vu0.vi[16];
    mac = dw2_vu0.vi[17];
    clip = dw2_vu0.vi[18];
    q = dw2_vu0.vi[22];
    switch (address) {
    case 0x00: sin_routine(); break;
    case 0x10: cos_routine(); break;
    case 0x20: vi[15] = (0x90 + 16) / 8; sin_cos(); break;
    case 0x30: atan2_routine(); break;
    case 0x40: vi[14] = (0xb08 + 16) / 8; rotzyx(); break;
    case 0x50:
        __builtin_memcpy(dw2_vu0.mem, &f[2], 16);
        vi[14] = (0xb30 + 16) / 8;
        rotzyx();
        {
            v4 m = *(const v4u *)dw2_vu0.mem;
            f[19] = lanes(f[19], m, X | Y | Z);
        }
        break;
    case 0x60: vi[15] = (0xb60 + 16) / 8; rot_axis(0); break;
    case 0x70: vi[15] = (0xbf8 + 16) / 8; rot_axis(1); break;
    case 0x80: vi[15] = (0xc90 + 16) / 8; rot_axis(2); break;
    default: return 0;
    }
    for (k = 1; k < 32; k++)
        *(v4u *)dw2_vu0.vf[k].f = f[k];
    *(v4u *)dw2_vu0.acc.f = acc;
    for (k = 1; k < 16; k++)
        dw2_vu0.vi[k] = vi[k] & 0xffff;
    dw2_vu0.vi[16] = st;
    dw2_vu0.vi[17] = mac;
    dw2_vu0.vi[18] = clip;
    dw2_vu0.vi[22] = q;
    return 1;
}

/* vu.c dw2_vu0_callms: 1 if done here */
int dw2_native_vu0_call(unsigned int address, void (*interpret)(unsigned int))
{
    static int on = -1, check;
    if (on < 0) {
        check = getenv("DW2_VU0CHECK") != 0;
        on = dw2_native_on("vu0") || check;
    }
    if (!on || address > 0x80 || (address & 15) || !code_ok())
        return 0;
    if (!check)
        return run(address);
    {   /* both ways, the whole state compared; the interpreter's kept */
        static dw2_vu0_state before, mine;
        static unsigned int calls, bad;
        int k, diff = -1;
        before = dw2_vu0;
        if (!run(address))
            return 0;
        mine = dw2_vu0;
        dw2_vu0 = before;
        interpret(address);
        for (k = 1; k < 32 && diff < 0; k++)
            if (__builtin_memcmp(mine.vf[k].u, dw2_vu0.vf[k].u, 16))
                diff = k;
        if (diff < 0 && __builtin_memcmp(mine.acc.u, dw2_vu0.acc.u, 16))
            diff = 32;
        for (k = 1; k < 32 && diff < 0; k++)
            if ((k < 16 || k == 16 || k == 17 || k == 18 || k == 22) && mine.vi[k] != dw2_vu0.vi[k])
                diff = 100 + k;
        if (diff < 0 && __builtin_memcmp(mine.mem, dw2_vu0.mem, 16))
            diff = 200;
        calls++;
        if (diff >= 0 && ++bad <= 40) {
            char line[200];
            if (diff < 32)
                snprintf(line, sizeof line, "routine %02x: vf%02d here %08x %08x %08x %08x, interpreted %08x %08x %08x %08x",
                         address, diff, mine.vf[diff].u[0], mine.vf[diff].u[1], mine.vf[diff].u[2], mine.vf[diff].u[3],
                         dw2_vu0.vf[diff].u[0], dw2_vu0.vf[diff].u[1], dw2_vu0.vf[diff].u[2], dw2_vu0.vf[diff].u[3]);
            else if (diff == 32)
                snprintf(line, sizeof line, "routine %02x: ACC here %08x %08x %08x %08x, interpreted %08x %08x %08x %08x",
                         address, mine.acc.u[0], mine.acc.u[1], mine.acc.u[2], mine.acc.u[3],
                         dw2_vu0.acc.u[0], dw2_vu0.acc.u[1], dw2_vu0.acc.u[2], dw2_vu0.acc.u[3]);
            else if (diff < 200)
                snprintf(line, sizeof line, "routine %02x: vi%02d here %08x, interpreted %08x", address, diff - 100,
                         mine.vi[diff - 100], dw2_vu0.vi[diff - 100]);
            else
                snprintf(line, sizeof line, "routine %02x: memory qw 0", address);
            dw2_log("vu0 check: ", line);
        }
        if (calls % 100000 == 0) {
            char line[96];
            snprintf(line, sizeof line, "%u calls compared, %u differ", calls, bad);
            dw2_log("vu0 check: ", line);
        }
    }
    return 1;
}
