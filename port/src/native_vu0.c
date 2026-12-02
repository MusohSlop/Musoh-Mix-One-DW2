/* port/src/native_vu0.c: the resident VU0 program's routines as C functions of their inputs (PC build only;
   docs/pc_port/NATIVE_PLAN.md, Step 7).

   On the PS2, InitVU uploads VU0_MPG_Start and init_vu0_regs loads its constants into VF21-VF31; the game then
   starts nine routines with VCALLMS through the primitives of include/ee_macros.h: SIN (0x00), COS (0x10), SIN_COS
   (0x20), ATAN2 (0x30), ROTZYX (0x40), ROTZYX_TRANS (0x50), ROT_MATRIX_X/Y/Z (0x60/0x70/0x80). Here each is a
   function of its arguments (the angle, the y and x of atan2, the angles and translation, the matrix to turn), with
   the constants a C table (`vk`, init_vu0_regs's values). The primitives' PC forms (port/include/
   ee_macros_native.h) call these.

   Each routine is written out in the program's order with the VU's arithmetic (port/src/native_stage.c's rules:
   Inf/NaN operands as the largest finite value, products and sums rounded toward zero one at a time) on a set of
   registers local to the call, as the VU0 interpreter ran it (port/tests/vu0_equal.c holds every routine against a
   frozen copy of that interpreter, bit for bit, with random and edge inputs and the rest of the register file at
   random). ATAN2 branches on the sign flag of a difference (FMAND 0x80, the result four pairs back) and on the
   divide's I/D bits (FSAND 0x30).

   The float operations round as the thread's MXCSR says: the game's thread runs round toward zero with denormals
   flushed in and out (runtime.c dw2_fpu_mode), which is the VU's rounding. Each entry point keeps that MXCSR with
   its exceptions masked while it runs (the routine makes its results in every lane, used or not; the float survey's
   traps, DW2_FPESITES, stay off) and puts the caller's back, as the VCALLMS of the interpreter did. */
#define DW2_EE_NATIVE_IMPL_ONLY
#include "ee_macros_native.h"

typedef unsigned int u32;
typedef float v4 __attribute__((vector_size(16), may_alias));
typedef int v4i __attribute__((vector_size(16), may_alias));
typedef float v4u __attribute__((vector_size(16), aligned(4), may_alias));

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
static const u32 lane_mask[16][4] __attribute__((aligned(16))) = {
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

/* ---------------------------------------------------------------- the constants (init_vu0_regs) */

/* VF21-VF31 as init_vu0_regs leaves them (src/game_c/031_vu0lib/init_vu0_regs.c, EE_VU0_INIT_REGS): 2 pi, pi, -pi,
   pi/2 in every lane; the arctangent's eight coefficients and pi/4 (vf25-vf27); the sine's (vf28) and cosine's (vf29)
   coefficients; -1 (vf30); and vf31 = vf0 - vf0 + vf0.w, (1, 1, 1, 1). */
static const v4 vk[11] = {
    { 6.2831854820251465f, 6.2831854820251465f, 6.2831854820251465f, 6.2831854820251465f },
    { 3.1415927410125732f, 3.1415927410125732f, 3.1415927410125732f, 3.1415927410125732f },
    { -3.1415927410125732f, -3.1415927410125732f, -3.1415927410125732f, -3.1415927410125732f },
    { 1.5707963705062866f, 1.5707963705062866f, 1.5707963705062866f, 1.5707963705062866f },
    { 0.9999993443489075f, -0.33329856395721436f, 0.19946536421775818f, -0.1390853375196457f },
    { 0.0964200422167778f, -0.055909886956214905f, 0.021861229091882706f, -0.004054057877510786f },
    { 0.7853981852531433f, 0.0f, 0.0f, 0.0f },
    { 1.0f, -0.1666666716337204f, 0.008333333767950535f, -0.00019841270113829523f },
    { -0.5f, 0.0416666679084301f, -0.0013888889225199819f, 2.4801587642286904e-05f },
    { -1.0f, -1.0f, -1.0f, -1.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f } };

/* ---------------------------------------------------------------- one call's registers */

typedef struct ctx {
    v4 f[32], acc;
    u32 vi1, vi2, vi3, st, mac, clip, q;
} ctx;
static const v4 vf0 = { 0.0f, 0.0f, 0.0f, 1.0f };

/* a call's registers: vf0, the constants, every other register zero (no routine reads one it has not written:
   port/tests/vu0_equal.c runs the interpreter on a register file at random beside these) */
static __inline__ void ctx_init(ctx *c)
{
    int k;
    __builtin_memset(c, 0, sizeof *c);
    c->f[0] = vf0;
    for (k = 0; k < 11; k++)
        c->f[21 + k] = vk[k];
}

/* an FMAC result's MAC and status flags (the routine reads them only four pairs later, past no other FMAC) */
static __inline__ void note(ctx *c, v4 r, int mask)
{
    u32 m = 0, s = c->st & 0xff0u;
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
    c->mac = m;
    c->st = s;
}

/* FMAC operations: d = the destination's old value, mask its lanes; the result's flags noted */
static __inline__ v4 op(ctx *c, v4 d, v4 r, int mask) { note(c, r, mask); return lanes(d, r, mask); }
#define f (c->f)
#define ADD(d, a, b, m) (f[d] = op(c, f[d], vfix(vfix(a) + vfix(b)), m))
#define SUB(d, a, b, m) (f[d] = op(c, f[d], vfix(vfix(a) - vfix(b)), m))
#define MUL(d, a, b, m) (f[d] = op(c, f[d], vfix(vfix(a) * vfix(b)), m))
#define MADD(d, a, b, m) (f[d] = op(c, f[d], vfix(vfix(c->acc) + vfix(vfix(a) * vfix(b))), m))
#define MULA(a, b, m) (c->acc = op(c, c->acc, vfix(vfix(a) * vfix(b)), m))
#define MADDA(a, b, m) (c->acc = op(c, c->acc, vfix(vfix(c->acc) + vfix(vfix(a) * vfix(b))), m))
#define ADDA(a, b, m) (c->acc = op(c, c->acc, vfix(vfix(a) + vfix(b)), m))
#define MR32(v) ((v4){ (v)[1], (v)[2], (v)[3], (v)[0] })

static __inline__ void clipw(ctx *c, v4 p, float w)
{
    double wv = vu_in(w), ww = wv < 0 ? -wv : wv;
    double x = vu_in(p[0]), y = vu_in(p[1]), z = vu_in(p[2]);
    u32 r = (c->clip << 6) & 0xffffffu;
    if (x > ww) r |= 1; if (x < -ww) r |= 2;
    if (y > ww) r |= 4; if (y < -ww) r |= 8;
    if (z > ww) r |= 16; if (z < -ww) r |= 32;
    c->clip = r;
}

/* the reduction into -pi/2..pi/2 that SIN, COS and SIN_COS share (their three copies are alike). cs: COS and
   SIN_COS, which turn the cosine's coefficients (vf10) and constant (vf11.x) by vf30 past +-pi/2 */
static void reduce(ctx *c, int cs)
{
    for (;;) {                                                     /* 2PI_LOOP */
        clipw(c, f[1], f[21][3]);
        c->vi1 = (c->clip & 1) != 0;
        if (c->vi1) {
            c->vi1 = (c->clip & 2) != 0;
            SUB(1, f[1], B(f[21], 3), X);
            continue;
        }
        c->vi1 = (c->clip & 2) != 0;
        if (c->vi1) {
            ADD(1, f[1], B(f[21], 3), X);
            continue;
        }
        break;
    }
    clipw(c, f[1], f[22][3]);                                      /* CHECK_PI */
    c->vi1 = (c->clip & 1) != 0;
    if (c->vi1) {
        c->vi1 = (c->clip & 2) != 0;
        SUB(1, f[1], f[21], X);
    } else {
        c->vi1 = (c->clip & 2) != 0;
        if (c->vi1)
            ADD(1, f[21], f[1], X);
    }
    clipw(c, f[1], f[24][3]);                                      /* CHECK_PID2 */
    c->vi1 = (c->clip & 1) != 0;
    if (c->vi1) {
        c->vi1 = (c->clip & 2) != 0;
        SUB(1, f[22], f[1], X);
        if (cs) {
            MUL(10, f[10], f[30], XYZW);
            f[11][0] = f[30][0];
        }
    } else {
        c->vi1 = (c->clip & 2) != 0;
        if (c->vi1) {
            SUB(1, f[23], f[1], X);
            if (cs) {
                MUL(10, f[10], f[30], XYZW);
                f[11][0] = f[30][0];
            }
        }
    }
}

/* _SIN_COS_PROC: vf01.x the angle; vf01.x its sine, vf02.x its cosine */
static void sin_cos(ctx *c)
{
    f[10] = f[29];
    f[11][0] = f[31][0];
    reduce(c, 1);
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

static void sin_routine(ctx *c)
{
    reduce(c, 0);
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

static void cos_routine(ctx *c)
{
    f[10] = f[29];
    f[11][0] = f[31][0];
    reduce(c, 1);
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
static void divide(ctx *c, float a, float b)
{
    double av = vu_in(a), bv = vu_in(b), r;
    int neg = ((fb(a) ^ fb(b)) & 0x80000000u) != 0;
    u32 qs = 0;
    if (bv == 0) {
        qs = av == 0 ? 0x410 : 0x820;
        r = neg ? -3.4028234663852886e38 : 3.4028234663852886e38;
    } else
        r = av / bv;
    c->q = fb(vu_out(r));
    c->st = (c->st & ~0x30u) | qs;
}

static void atan2_routine(ctx *c)
{
    MUL(5, f[31], f[31], XYZW);
    SUB(6, f[6], f[6], X);
    SUB(3, f[1], vf0, X);                                            /* ATAN2_CHECK_SIGN_Y */
    c->vi2 = 0x80;
    c->vi1 = c->mac & c->vi2;
    if (c->vi1) {
        MUL(1, f[1], f[30], X);
        MUL(5, f[5], f[30], XYZW);
    }
    SUB(3, f[2], vf0, X);                                            /* ATAN2_CHECK_SIGN_X */
    c->vi2 = 0x80;
    c->vi1 = c->mac & c->vi2;
    if (c->vi1) {
        MUL(2, f[2], f[30], X);
        MUL(6, f[5], f[22], X);
        MUL(5, f[5], f[30], XYZW);
    }
    SUB(3, f[2], f[1], X);                                           /* ATAN2_CHECK_XY */
    c->vi2 = 0x80;
    c->vi1 = c->mac & c->vi2;
    if (c->vi1) {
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
    divide(c, f[4][0], f[3][0]);
    c->vi3 = c->st & 0x30;
    f[1][0] = vf0[0];
    if (c->vi3)
        return;                                                      /* END_OF_ATAN2 */
    MUL(1, f[31], B(((v4){ bf(c->q), 0, 0, 0 }), 0), X);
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
static void rotzyx(ctx *c)
{
    f[12] = MR32(f[1]);
    sin_cos(c);
    MUL(13, f[31], B(f[1], 0), Y);
    MUL(13, f[31], B(f[2], 0), Z); f[1][0] = f[12][0];
    SUB(13, f[13], f[13], X | W);
    f[12] = MR32(f[12]);
    sin_cos(c);
    MUL(14, f[31], B(f[1], 0), Z);
    MUL(14, f[31], B(f[2], 0), X); f[1][0] = f[12][0];
    SUB(14, f[14], f[14], Y | W);
    sin_cos(c);
    MUL(1, f[31], B(f[2], 0), Y);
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

/* ROT_MATRIX_X/Y/Z: vf01.x the angle; vf16-vf19 turned about the axis */
static void rot_axis(ctx *c, int axis)
{
    sin_cos(c);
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
#undef f

/* ---------------------------------------------------------------- the entry points */

/* the caller's MXCSR with its exceptions masked and its flags cleared while a routine runs (as the interpreter's
   VCALLMS had it); its own back afterwards, flags cleared */
static __inline__ u32 mx_enter(void)
{
    u32 saved, masked;
    __asm__ volatile("stmxcsr %0" : "=m"(saved));
    masked = (saved | 0x1f80u) & ~0x3fu;
    __asm__ volatile("ldmxcsr %0" : : "m"(masked));
    return saved;
}
static __inline__ void mx_leave(u32 saved)
{
    saved &= ~0x3fu;
    __asm__ volatile("ldmxcsr %0" : : "m"(saved));
}

static __inline__ v4 ld(const void *p) { return *(const v4u *)p; }
static __inline__ void stq(void *p, v4 x) { *(v4u *)p = x; }

float dw2m_sin(float angle)
{
    ctx c;
    u32 m = mx_enter();
    ctx_init(&c);
    c.f[1][0] = angle;
    sin_routine(&c);
    mx_leave(m);
    return c.f[1][0];
}

float dw2m_cos(float angle)
{
    ctx c;
    u32 m = mx_enter();
    ctx_init(&c);
    c.f[1][0] = angle;
    cos_routine(&c);
    mx_leave(m);
    return c.f[1][0];
}

void dw2m_sincos(float angle, float *sine, float *cosine)
{
    ctx c;
    u32 m = mx_enter();
    ctx_init(&c);
    c.f[1][0] = angle;
    sin_cos(&c);
    mx_leave(m);
    *sine = c.f[1][0];
    *cosine = c.f[2][0];
}

float dw2m_atan2(float y, float x)
{
    ctx c;
    u32 m = mx_enter();
    ctx_init(&c);
    c.f[1][0] = y;
    c.f[2][0] = x;
    atan2_routine(&c);
    mx_leave(m);
    return c.f[1][0];
}

static void rot_store(void *matrix, const ctx *c)
{
    int k;
    for (k = 0; k < 4; k++)
        stq((char *)matrix + 16 * k, c->f[16 + k]);
}

/* matrix = Rx Ry Rz (angles .x .y .z): row 3 (0, 0, 0, 1) */
void dw2m_rotzyx(void *matrix, const void *angles)
{
    ctx c;
    u32 m = mx_enter();
    ctx_init(&c);
    c.f[1] = ld(angles);
    rotzyx(&c);
    mx_leave(m);
    rot_store(matrix, &c);
}

/* the same, row 3 the translation's xyz and w 1 (ROTZYX_TRANS parks the translation in VU0 memory and puts it back
   over vf19.xyz) */
void dw2m_rotzyx_trans(void *matrix, const void *angles, const void *translation)
{
    ctx c;
    v4 t = ld(translation);
    u32 m = mx_enter();
    ctx_init(&c);
    c.f[1] = ld(angles);
    c.f[2] = t;
    rotzyx(&c);
    c.f[19] = lanes(c.f[19], t, X | Y | Z);
    mx_leave(m);
    rot_store(matrix, &c);
}

/* dst = the rotation about axis 0 (x), 1 (y) or 2 (z) by angle, times src */
void dw2m_rot_axis(int axis, void *dst, const void *src, float angle)
{
    ctx c;
    int k;
    u32 m = mx_enter();
    ctx_init(&c);
    for (k = 0; k < 4; k++)
        c.f[16 + k] = ld((const char *)src + 16 * k);
    c.f[1][0] = angle;
    rot_axis(&c, axis);
    mx_leave(m);
    rot_store(dst, &c);
}

/* ---------------------------------------------------------------- the constants' rows, VU0 data memory, the device */

void dw2_log(const char *a, const char *b);

/* EE_VU0_INIT_REGS: init_vu0_regs's rows are this file's table (vk); a release whose rows differ is logged */
void dw2m_init_regs(const void *sc, const void *cc, const void *m1, const void *at, const void *pi2, const void *pi,
                    const void *mpi, const void *hpi)
{
    const void *row[11] = { pi2, pi, mpi, hpi, at, (const char *)at + 16, (const char *)at + 32, sc, cc, m1, 0 };
    static int said;
    int k;
    for (k = 0; k < 10; k++)
        if (__builtin_memcmp(row[k], &vk[k], 16) && !said++)
            dw2_log("vu0: init_vu0_regs's constants differ from port/src/native_vu0.c's table; ", "the table is used");
}

/* ee_vu0_store_vumem(_viadd): VSQI.xyzw of the quadword at `qw`, word by word as VU0 addresses it: 0x4000-0x43ff
   (quadwords 0x400-0x43f) are VU1's registers, kept by port/src/native_stage.c for its drawing programs (the game
   stores the models' fog switch at quadword 1054, VF30). Nothing reads VU0's own data memory on the PC (the
   resident routines keep their scratch in C): a store there is logged and dropped. */
unsigned int *dw2_stage_vu1_word(unsigned int offset);
void dw2m_vumem_store(const void *vec, unsigned int qw)
{
    int lane;
    for (lane = 0; lane < 4; lane++) {
        unsigned int byte = qw * 16u + 4u * (unsigned int)lane;
        if (byte & 0x4000u) {
            __builtin_memcpy(dw2_stage_vu1_word(byte & 0x3ffu), (const char *)vec + 4 * lane, 4);
        } else {
            static int said;
            if (!said++)
                dw2_log("vu0: a store to VU0 data memory (nothing reads it on the PC), dropped", 0);
        }
    }
}

/* the SDK's VU0 device code (EE_CFC2_VI and the other raw register macros): no VU0 here */
unsigned int dw2m_cop2_gone(const char *what)
{
    static int said;
    if (said++ < 8)
        dw2_log("vu0: no VU0 on the PC, a device access ignored: ", what);
    return 0;
}

/* ---------------------------------------------------------------- what VU0 sequences pass on (ee_macros_native.h) */

dw2n_clip_state dw2n_clip;                  /* the stage clip's matrices and box corners */
dw2n_collision_state dw2n_collision;        /* the cloth collision's matrices (EE_VU0_LOAD_MATRIX_BLOCK19) */
dw2n_cloth_carry dw2n_cloth;                /* VF4.w and VF7.w as the cloth's blocks leave them */
