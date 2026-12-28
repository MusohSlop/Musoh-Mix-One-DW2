/* port/src/native_vu0.c: the resident VU0 program's routines as C functions of their inputs (PC build only;
   docs/pc_port/NATIVE_PLAN.md, Step 7).

   On the PS2, InitVU uploads VU0_MPG_Start and init_vu0_regs loads its constants into VF21-VF31; the game then
   starts nine routines with VCALLMS through the primitives of include/ee_macros.h: SIN (0x00), COS (0x10), SIN_COS
   (0x20), ATAN2 (0x30), ROTZYX (0x40), ROTZYX_TRANS (0x50), ROT_MATRIX_X/Y/Z (0x60/0x70/0x80). Here each is a
   function of its arguments (the angle, the y and x of atan2, the angles and translation, the matrix to turn), with
   the constants a C table (`vk`, init_vu0_regs's values). The primitives' PC forms (port/include/
   ee_macros_native.h) call these.

   Each routine is written out in the program's order with the VU's arithmetic (port/src/native_stage.c's rules:
   Inf/NaN operands as the largest finite value, products and sums rounded toward zero one at a time)
   as the VU0 interpreter ran it (port/tests/vu0_equal.c holds every routine against a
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

static const v4 vf0 = { 0.0f, 0.0f, 0.0f, 1.0f };

/* Each lane runs the same angle reduction as SIN, COS and SIN_COS. The turns past 2*pi
   and the last step past pi both subtract a signed 2*pi. Keep each step separate: a
   quotient or remainder would lose the VU's rounding at every turn. */
static __inline__ v4 choose(v4i mask, v4 yes, v4 no)
{
    return (v4)((mask & (v4i)yes) | (~mask & (v4i)no));
}

static __inline__ void sin_cos(v4 angle, v4 *sine, v4 *cosine)
{
    const v4i sign = (v4i)(v4){ -0.0f, -0.0f, -0.0f, -0.0f };
    v4 a = vfix(angle), x, x2, x3, x4, x5, x6, x7, x8;
    v4i neg, fold, flip;
    for (;;) {
        v4i outside = (v4)((v4i)a & ~sign) > vk[1];
        neg = (v4i)a & sign;
        if (!__builtin_ia32_movmskps((v4)outside))
            break;
        a = choose(outside, a - (v4)((v4i)vk[0] | neg), a);
    }
    fold = (v4)((v4i)a & ~sign) > vk[3];
    x = choose(fold, (v4)((v4i)vk[1] | neg) - a, a);

    /* |x| <= pi/2. No intermediate can overflow, and no flags are read. Respect the
       original powers (in particular x^7 = x^4*x^3) and accumulator order. The cosine's
       sign is applied to the coefficients before summing, including on cancellation. */
    x2 = x * x;
    x3 = x2 * x;
    x4 = x2 * x2;
    x5 = x4 * x;
    x6 = x4 * x2;
    x7 = x4 * x3;
    x8 = x4 * x4;
    *sine = x * B(vk[7], 0) + x3 * B(vk[7], 1) + x5 * B(vk[7], 2) + x7 * B(vk[7], 3);
    flip = fold & sign;
    *cosine = (v4)((v4i)vk[10] ^ flip) +
              x2 * (v4)((v4i)B(vk[8], 0) ^ flip) + x4 * (v4)((v4i)B(vk[8], 1) ^ flip) +
              x6 * (v4)((v4i)B(vk[8], 2) ^ flip) + x8 * (v4)((v4i)B(vk[8], 3) ^ flip);
}

/* ATAN2 checks the sign bit of Y - 0, X - 0 and X - Y (including negative zero).
   Start with the finite VU operands. The first two tests only affect signs. */
static __inline__ float atan2_routine(v4 input)
{
    v4 a = vfix(input);
    float y = a[0], x = a[1], sign = 1.0f, offset = 0.0f;
    float q, q2, q3, q5, q7, q9, q10, q11, q13, q15, constant;
    v4 p, r;
    double denominator;
    if (fb(y) >> 31) {
        y = -y;
        sign = -sign;
    }
    if (fb(x) >> 31) {
        x = -x;
        offset = sign * vk[1][0];
        sign = -sign;
    }
    if (fb(x - y) >> 31) {
        float t = x;
        offset += sign * vk[3][0];
        sign = -sign;
        x = y;
        y = t;
    }

    /* x and y are nonnegative. Only the sum can overflow. DIV with a zero
       denominator sets I or D, which makes the routine return positive zero. */
    denominator = vu_in(x + y);
    if (denominator == 0.0)
        return 0.0f;
    q = vu_out(vu_in(y - x) / denominator);
    constant = vk[6][0] * sign + offset;
    p = vk[4] * sign;
    r = vk[5] * sign;

    /* |q| <= 1. Compute the original powers, including q^13 before q^11 in the sum. */
    q2 = q * q;
    q3 = q * q2;
    q5 = q3 * q2;
    q7 = q5 * q2;
    q9 = q7 * q2;
    q10 = q5 * q5;
    q11 = q10 * q;
    q13 = q10 * q3;
    q15 = q10 * q5;
    return q * p[0] + q3 * p[1] + q5 * p[2] + q7 * p[3] +
           q9 * r[0] + q13 * r[2] + q11 * r[1] + q15 * r[3] + constant;
}

/* One column of the three-axis rotation. Keep the zero products and additions: their
   signs matter for a zero result. All the inputs are bounded by the sine/cosine series. */
static __inline__ v4 rot_column(v4 x, v4 y, v4 z, v4 weights)
{
    return x * B(weights, 0) + y * B(weights, 1) + z * B(weights, 2);
}

/* _ROTZYX_MATRIX: compute the three angles together. W is unrelated data and must not
   enter the reduction loop. First turn about Z and Y, then apply the X rotation. */
static __inline__ void rotzyx(v4 angles, v4 *out)
{
    v4 s, co, zx, zy, zz, x, y, z;
    sin_cos(lanes(vf0, angles, X | Y | Z), &s, &co);
    zx = (v4){ co[2], s[2], 0, 0 };
    zy = (v4){ -s[2], co[2], 0, 0 };
    zz = (v4){ 0, 0, 1, 0 };
    x = rot_column(zx, zy, zz, (v4){ co[1], 0, -s[1], 0 });
    y = rot_column(zx, zy, zz, (v4){ 0, 1, 0, 0 });
    z = rot_column(zx, zy, zz, (v4){ s[1], 0, co[1], 0 });
    out[0] = rot_column(x, y, z, (v4){ 1, 0, 0, 0 });
    out[1] = rot_column(x, y, z, (v4){ 0, co[0], s[0], 0 });
    out[2] = rot_column(x, y, z, (v4){ 0, -s[0], co[0], 0 });
}

/* ROT_MATRIX_X/Y/Z rotates two coordinates of each column, including the translation.
   The original matrix may contain arbitrary values. Saturate only the operands used
   for arithmetic, and keep the two untouched words exactly as received. */
static __inline__ v4 turn(v4 src, v4 first, v4 second, int i, int j, int mask)
{
    v4 a = vfix(src);
    v4 product = vfix(first * B(a, i));
    return lanes(src, vfix(product + vfix(second * B(a, j))), mask);
}

static __inline__ void rot_axis(int axis, v4 *rows, v4 angle)
{
    v4 s, co;
    int k;
    sin_cos(angle, &s, &co);
    if (axis == 0) {
        v4 y = { 0, co[0], s[0], 0 }, z = { 0, -s[0], co[0], 0 };
        for (k = 0; k < 4; k++)
            rows[k] = turn(rows[k], y, z, 1, 2, Y | Z);
    } else if (axis == 1) {
        v4 x = { co[0], 0, -s[0], 0 }, z = { s[0], 0, co[0], 0 };
        for (k = 0; k < 4; k++)
            rows[k] = turn(rows[k], x, z, 0, 2, X | Z);
    } else {
        v4 x = { co[0], s[0], 0, 0 }, y = { -s[0], co[0], 0, 0 };
        for (k = 0; k < 4; k++)
            rows[k] = turn(rows[k], x, y, 0, 1, X | Y);
    }
}

/* ---------------------------------------------------------------- the entry points */

/* Keep arithmetic between the two MXCSR writes even when the routines inline.
   Enter produces the input, leave consumes the scalar result or follows the
   stores of a vector result. As in the interpreter, restore with flags clear. */
static __inline__ u32 mx_enter(v4 *input)
{
    u32 saved, masked;
    __asm__ volatile("stmxcsr %0" : "=m"(saved));
    masked = (saved | 0x1f80u) & ~0x3fu;
    __asm__ volatile("ldmxcsr %1" : "+x"(*input) : "m"(masked) : "memory");
    return saved;
}
static __inline__ void mx_leave(u32 saved, float result)
{
    saved &= ~0x3fu;
    __asm__ volatile("ldmxcsr %0" : : "m"(saved), "x"(result) : "memory");
}

static __inline__ v4 ld(const void *p) { return *(const v4u *)p; }
static __inline__ void stq(void *p, v4 x) { *(v4u *)p = x; }

float dw2m_sin(float angle)
{
    v4 a = { angle, 0, 0, 0 }, s, co;
    u32 m = mx_enter(&a);
    sin_cos(a, &s, &co);
    mx_leave(m, s[0]);
    return s[0];
}

float dw2m_cos(float angle)
{
    v4 a = { angle, 0, 0, 0 }, s, co;
    u32 m = mx_enter(&a);
    sin_cos(a, &s, &co);
    mx_leave(m, co[0]);
    return co[0];
}

void dw2m_sincos(float angle, float *sine, float *cosine)
{
    v4 a = { angle, 0, 0, 0 }, s, co;
    u32 m = mx_enter(&a);
    sin_cos(a, &s, &co);
    *sine = s[0];
    *cosine = co[0];
    mx_leave(m, 0);
}

float dw2m_atan2(float y, float x)
{
    v4 a = { y, x, 0, 0 };
    u32 m = mx_enter(&a);
    float r = atan2_routine(a);
    mx_leave(m, r);
    return r;
}

static void rot_store(void *matrix, const v4 *rows)
{
    int k;
    for (k = 0; k < 4; k++)
        stq((char *)matrix + 16 * k, rows[k]);
}

void dw2m_rotzyx(void *matrix, const void *angles)
{
    v4 rows[4], a = ld(angles);
    u32 m = mx_enter(&a);
    rotzyx(a, rows);
    rows[3] = vf0;
    rot_store(matrix, rows);
    mx_leave(m, 0);
}

/* The translation replaces xyz in row 3, keeping W at one. Load it before writing any
   output since the inputs can be in the destination matrix. */
void dw2m_rotzyx_trans(void *matrix, const void *angles, const void *translation)
{
    v4 rows[4], a = ld(angles), t = ld(translation);
    u32 m = mx_enter(&a);
    rotzyx(a, rows);
    rows[3] = lanes(vf0, t, X | Y | Z);
    rot_store(matrix, rows);
    mx_leave(m, 0);
}

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
#include "009_gsfunc.h"
#include "dw2_scene.h"
/* A unit's bone rotations have no intervening game calls. Use the same
   VU arithmetic as dw2m_rotzyx_trans, with one MXCSR save and restore
   for the whole batch. Preserve prebuilt matrices and their flag writes. */
void dw2m_pose_rows(void *coords, int count)
{
    GsCoord *bone = coords;
    v4 a = vf0, rows[4];
    int i = 0;
    u32 saved;
    while (i < count && bone[i].dirty)
        bone[i++].dirty = 0;
    if (i == count)
        return;
    saved = mx_enter(&a);
    for (; i < count; i++) {
        if (bone[i].dirty) {
            bone[i].dirty = 0;
            continue;
        }
        a = ld(bone[i].angles);
        rotzyx(a, rows);
        rows[3] = lanes(vf0, ld(bone[i].translation), X | Y | Z);
        rot_store(bone[i].matrix, rows);
    }
    mx_leave(saved, 0);
}

/* Scene scratch is packed as [angle, translation, unused, unused].
   Replace it in place. A fixed rotation can reuse the game's exact rows
   even when the translation channel is changing. */
void dw2m_scene_rows(float (*world)[4][4], const dw2_scene_joint *bone, int count, unsigned long long locked)
{
    v4 a = vf0, rows[4];
    u32 saved;
    int i;
    if (!count) return;
    saved = mx_enter(&a);
    for (i = 0; i < count; ++i) {
        if ((locked >> i) & 1) continue;
        a = ld(world[i][0]);
        rows[3] = lanes(vf0, ld(world[i][1]), X | Y | Z);
        if (!__builtin_memcmp(world[i][0], bone[i].angles, 12)) {
            __builtin_memcpy(world[i], bone[i].matrix, 48);
            stq(world[i][3], rows[3]);
        } else {
            rotzyx(a, rows);
            rot_store(world[i], rows);
        }
    }
    mx_leave(saved, 0);
}
#endif

void dw2m_rot_axis(int axis, void *dst, const void *src, float angle)
{
    v4 rows[4], a = { angle, 0, 0, 0 };
    u32 m = mx_enter(&a);
    int k;
    for (k = 0; k < 4; k++)
        rows[k] = ld((const char *)src + 16 * k);
    rot_axis(axis, rows, a);
    rot_store(dst, rows);
    mx_leave(m, 0);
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
void dw2_stage_vu1_store(unsigned int offset, unsigned int word);
void dw2m_vumem_store(const void *vec, unsigned int qw)
{
    int lane;
    for (lane = 0; lane < 4; lane++) {
        unsigned int byte = qw * 16u + 4u * (unsigned int)lane;
        if (byte & 0x4000u) {
            unsigned int word;
            __builtin_memcpy(&word, (const char *)vec + 4 * lane, 4);
            dw2_stage_vu1_store(byte & 0x3ffu, word);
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
