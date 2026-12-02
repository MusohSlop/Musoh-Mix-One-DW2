/* port/tests/vu0_equal.c: each native EE/VU0 primitive (port/include/ee_macros_native.h) against its replay
   (port/include/ee_macros_pc.h), bit for bit (docs/pc_port/NATIVE_PLAN.md Step 7.2, item 5).

   Build and run on the Linux build guest (tools/pc_port/vu0_equal.sh does both):
       gcc -m32 -O2 -msse2 -mfpmath=sse -DTI=V4SI -Iport/include port/tests/vu0_equal.c -o $OUT/vu0_equal && $OUT/vu0_equal [N]

   Inputs are random floats drawn from a mix: any bit pattern, signed zeros, denormals, the all-ones exponent
   (Inf and NaN patterns), values next to the largest, ordinary magnitudes, small integers and repeats of earlier
   values (so sums cancel). The thread runs with the game's MXCSR (round toward zero, FTZ, DAZ; runtime.c
   dw2_fpu_mode). Before each replay the VU0 register file is filled at random every so often, to show the
   native result does not depend on it. Every output byte and every return value is compared. Exit status 0 when
   all agree. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ee_macros_pc.h"
#define DW2_EE_NATIVE_IMPL_ONLY
#include "ee_macros_native.h"

dw2_vu0_state dw2_vu0;
static unsigned int vu1_regs[0x100];
unsigned int *dw2_vu1_reg_word(unsigned int offset) { return &vu1_regs[(offset / 4) & 0xff]; }
void dw2_vu0_callms(unsigned int address) { (void)address; abort(); }
int dw2_ee_syscall(int number) { (void)number; return 0; }
unsigned int dw2_ee_status(void) { return 0x10000; }
void dw2_ee_di(void) {}
void dw2_ee_ei(void) {}

static unsigned long long seed = 0x9e3779b97f4a7c15ull;
static unsigned int rnd(void)
{
    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    return (unsigned int)((seed * 0x2545f4914f6cdd1dull) >> 32);
}
static float pool[64];
static float rf(void)
{
    unsigned int s = rnd() & 0x80000000u, m = rnd() & 0x7fffffu;
    float f;
    switch (rnd() % 10) {
    case 0: return dw2n_float(rnd());
    case 1: return dw2n_float(s);
    case 2: return dw2n_float(s | (m ? m : 1));                                  /* denormal */
    case 3: return dw2n_float(s | 0x7f800000u | (rnd() & 1 ? m : 0));             /* Inf / NaN */
    case 4: return dw2n_float(s | (0xfc + rnd() % 3) << 23 | m);                  /* near the largest */
    case 5: return dw2n_float(s | (1 + rnd() % 3) << 23 | m);                     /* near the smallest */
    case 6: return (float)((int)(rnd() % 9) - 4);
    case 7: return pool[rnd() & 63];
    case 8: f = pool[rnd() & 63]; return dw2n_float(dw2n_bits(f) ^ 0x80000000u); /* minus an earlier value */
    default:
        f = dw2n_float(s | (100 + rnd() % 55) << 23 | m);                         /* ordinary */
        pool[rnd() & 63] = f;
        return f;
    }
}
typedef struct { unsigned char b[16]; } __attribute__((aligned(16))) qw;
static void rq(void *p) { int k; for (k = 0; k < 4; k++) { float f = rf(); memcpy((char *)p + 4 * k, &f, 4); } }
static void rbytes(void *p, int n) { int k; for (k = 0; k < n; k += 4) { unsigned int u = rnd(); memcpy((char *)p + k, &u, 4); } }
static void scramble(void)
{
    if ((rnd() & 255) == 0) {
        rbytes(&dw2_vu0.vf, sizeof dw2_vu0.vf);
        rbytes(&dw2_vu0.acc, sizeof dw2_vu0.acc);
        rbytes(&dw2_vu0.gpr, sizeof dw2_vu0.gpr);
    }
}

static long fails, cases;
static int report(const char *name, const void *a, const void *b, int n)
{
    cases++;
    if (!memcmp(a, b, n))
        return 0;
    if (++fails <= 30) {
        int k;
        printf("%s differs:", name);
        for (k = 0; k < n; k += 4) {
            unsigned int x, y;
            memcpy(&x, (const char *)a + k, 4);
            memcpy(&y, (const char *)b + k, 4);
            printf(" %08x/%08x", x, y);
        }
        printf("\n");
    }
    return 1;
}

/* out = f(a, b) through both; in place too (out the same as a, or b) */
#define T3(NAME, REPLAY, NATIVE)                                                                    \
    static void NAME(void)                                                                         \
    {                                                                                               \
        qw a, b, o1, o2, a2, b2;                                                                    \
        int how = rnd() % 3;                                                                        \
        rq(&a); rq(&b); rbytes(&o1, 16); o2 = o1; a2 = a; b2 = b;                                   \
        scramble();                                                                                 \
        if (how == 0) { REPLAY(&o1, &a, &b); NATIVE(&o2, &a2, &b2); report(#NATIVE, &o1, &o2, 16); } \
        else if (how == 1) { REPLAY(&a, &a, &b); NATIVE(&a2, &a2, &b2); report(#NATIVE " (out = left)", &a, &a2, 16); } \
        else { REPLAY(&b, &a, &b); NATIVE(&b2, &a2, &b2); report(#NATIVE " (out = right)", &b, &b2, 16); } \
    }
#define EE_VSUB_F(o, l, r) EE_VSUB_XYZW(o, l, r)
#define EE_VADD_F(o, l, r) EE_VADD_XYZW(o, l, r)
T3(t_vsub, ee_vsub_xyzw, dw2n_vsub_xyzw)
T3(t_vadd, ee_vadd_xyzw, dw2n_vadd_xyzw)
T3(t_vadd_nomem, ee_vadd_xyzw_nomem, dw2n_vadd_xyzw)
T3(t_vsub_m, EE_VSUB_F, dw2n_vsub_xyzw)
T3(t_vadd_m, EE_VADD_F, dw2n_vadd_xyzw)
T3(t_vadd_clamp02, ee_vadd_clamp02, dw2n_vadd_clamp02)

static void t_vadd_inplace_wait(void)
{
    qw a, b, a2;
    rq(&a); rq(&b); a2 = a;
    scramble();
    ee_vadd_inplace_xyzw_wait(&a, &b);
    dw2n_vadd_xyzw(&a2, &a2, &b);
    report("ee_vadd_inplace_xyzw_wait", &a, &a2, 16);
}

#define TCOPY(NAME, REPLAY)                                                                         \
    static void NAME(void)                                                                         \
    {                                                                                               \
        qw a, o1, o2;                                                                               \
        rbytes(&a, 16); rbytes(&o1, 16); o2 = o1;                                                   \
        scramble();                                                                                 \
        REPLAY(&o1, &a); dw2n_copy16(&o2, &a);                                                      \
        report(#REPLAY, &o1, &o2, 16);                                                              \
    }
#define EE_COPY16_F(d, s) EE_COPY16(d, s)
TCOPY(t_copy16, ee_copy16)
TCOPY(t_copy16_nomem, ee_copy16_nomem)
TCOPY(t_copy16_split, ee_copy16_split)
TCOPY(t_copy16_m, EE_COPY16_F)

#define TSCALE(NAME, REPLAY, NATIVE)                                                                \
    static void NAME(void)                                                                         \
    {                                                                                               \
        qw a, o1, o2;                                                                               \
        float f = rf();                                                                             \
        rq(&a); rbytes(&o1, 16); o2 = o1;                                                           \
        scramble();                                                                                 \
        if (rnd() & 1) { REPLAY(&o1, &a, f); NATIVE(&o2, &a, f); report(#REPLAY, &o1, &o2, 16); }   \
        else { qw a2 = a; REPLAY(&a, &a, f); NATIVE(&a2, &a2, f); report(#REPLAY " in place", &a, &a2, 16); } \
    }
TSCALE(t_vscale_xyz, ee_vscale_xyz, dw2n_vscale_xyz)
TSCALE(t_vscale_xyzw, ee_vscale_xyzw, dw2n_vscale_xyzw)

#define TDOT(NAME, REPLAY)                                                                          \
    static void NAME(void)                                                                         \
    {                                                                                               \
        qw a, b;                                                                                    \
        float r1, r2;                                                                               \
        rq(&a); rq(&b);                                                                             \
        scramble();                                                                                 \
        r1 = REPLAY(&a, &b); r2 = dw2n_vdot3(&a, &b);                                               \
        report(#REPLAY, &r1, &r2, 4);                                                               \
    }
TDOT(t_vdot3, ee_vdot3)
TDOT(t_vdot3_readonly, ee_vdot3_readonly)

static void t_unit_matrix(void)
{
    qw m1[4], m2[4];
    rbytes(m1, 64); memcpy(m2, m1, 64);
    scramble();
    if (rnd() & 1) ee_unit_matrix(m1); else ee_unit_matrix_nomem(m1);
    dw2n_unit_matrix(m2);
    report("ee_unit_matrix", m1, m2, 64);
}

#define TF1(NAME, REPLAY, NATIVE)                                                                   \
    static void NAME(void)                                                                         \
    {                                                                                               \
        float x = rf(), r1, r2;                                                                     \
        scramble();                                                                                 \
        r1 = REPLAY(x); r2 = NATIVE(x);                                                             \
        report(#REPLAY, &r1, &r2, 4);                                                               \
    }
TF1(t_vu0_sqrt, ee_vu0_sqrt, dw2n_vu0_sqrt)
TF1(t_fabs_mask, ee_fabs_mask, dw2n_fabs_mask)

static void t_div_s(void)
{
    float a = rf(), b = rf(), r1, r2;
    if ((rnd() & 7) == 0)
        b = dw2n_float(rnd() & 0x80000000u);
    r1 = ee_div_s(a, b); r2 = dw2n_div_s(a, b);
    report("ee_div_s", &r1, &r2, 4);
}

#define TMAT(NAME, REPLAY, NATIVE, NB)                                                              \
    static void NAME(void)                                                                         \
    {                                                                                               \
        qw m[4], v[4], o1[4], o2[4];                                                                \
        int k;                                                                                      \
        for (k = 0; k < 4; k++) { rq(&m[k]); rq(&v[k]); }                                           \
        rbytes(o1, 64); memcpy(o2, o1, 64);                                                         \
        scramble();                                                                                 \
        REPLAY(o1, m, v); NATIVE(o2, m, v);                                                         \
        report(#REPLAY, o1, o2, NB);                                                                \
    }
TMAT(t_apply_matrix, ee_vu0_apply_matrix, dw2n_vu0_apply_matrix, 16)
TMAT(t_apply_matrix_trans, ee_vu0_apply_matrix_trans, dw2n_vu0_apply_matrix_trans, 16)
TMAT(t_mul_matrix, ee_vu0_mul_matrix, dw2n_vu0_mul_matrix, 64)

static void t_mul_matrix_inplace(void)
{
    qw a[4], b[4], a2[4], b2[4];
    int k, how = rnd() & 1;
    for (k = 0; k < 4; k++) { rq(&a[k]); rq(&b[k]); }
    memcpy(a2, a, 64); memcpy(b2, b, 64);
    scramble();
    if (how) { ee_vu0_mul_matrix(a, a, b); dw2n_vu0_mul_matrix(a2, a2, b2); report("ee_vu0_mul_matrix (out = left)", a, a2, 64); }
    else { ee_vu0_mul_matrix(b, a, b); dw2n_vu0_mul_matrix(b2, a2, b2); report("ee_vu0_mul_matrix (out = right)", b, b2, 64); }
}

#define TMCOPY(NAME, REPLAY, NATIVE)                                                                \
    static void NAME(void)                                                                         \
    {                                                                                               \
        qw s[6], s2[6];                                                                             \
        int off = (int)(rnd() % 3) - 1;     /* overlapping: dst one row before, at, or after src */ \
        rbytes(s, 96); memcpy(s2, s, 96);                                                           \
        scramble();                                                                                 \
        REPLAY(&s[1 + off], &s[1]); NATIVE(&s2[1 + off], &s2[1]);                                   \
        report(#REPLAY, s, s2, 96);                                                                 \
    }
#define EE_COPY_MATRIX_F(d, s) EE_COPY_MATRIX(d, s)
#define EE_COPY_MATRIX3_VF0ROW_F(d, s) EE_COPY_MATRIX3_VF0ROW(d, s)
TMCOPY(t_copy_matrix_v, ee_vu0_copy_matrix, dw2n_vu0_copy_matrix)
TMCOPY(t_copy_matrix, EE_COPY_MATRIX_F, dw2n_copy_matrix)
TMCOPY(t_copy_matrix3, EE_COPY_MATRIX3_VF0ROW_F, dw2n_copy_matrix3_vf0row)

static void t_normalize3(void)
{
    qw a, o1, o2;
    rq(&a); rbytes(&o1, 16); o2 = o1;
    scramble();
    if (rnd() & 1) { ee_vu0_normalize3(&o1, &a); dw2n_vu0_normalize3(&o2, &a); report("ee_vu0_normalize3", &o1, &o2, 16); }
    else { qw a2 = a; ee_vu0_normalize3(&a, &a); dw2n_vu0_normalize3(&a2, &a2); report("ee_vu0_normalize3 in place", &a, &a2, 16); }
}

static void t_xz_bounds5(void)
{
    qw p[5], o1, o2;
    int k;
    for (k = 0; k < 5; k++) rq(&p[k]);
    rbytes(&o1, 16); o2 = o1;
    scramble();
    EE_VU0_XZ_BOUNDS5(&o1, &p[0], &p[1], &p[2], &p[3], &p[4]);
    dw2n_xz_bounds5(&o2, &p[0], &p[1], &p[2], &p[3], &p[4]);
    report("EE_VU0_XZ_BOUNDS5", &o1, &o2, 16);
}

static void t_scale_clamp_ftoi0(void)
{
    qw a, k, o1, o2;
    rq(&a); rq(&k); rbytes(&o1, 16); o2 = o1;
    scramble();
    EE_VU0_SCALE_CLAMP_FTOI0(&o1, &a, &k);
    dw2n_scale_clamp_ftoi0(&o2, &a, &k);
    report("EE_VU0_SCALE_CLAMP_FTOI0", &o1, &o2, 16);
}

static void t_project_xyz(void)
{
    qw d, v1, v2;
    rq(&d); rq(&v1); v2 = v1;
    scramble();
    if (rnd() & 1) EE_VU0_PROJECT_XYZ(&d, &v1); else EE_VU0_PROJECT_XYZ_NM(&d, &v1);
    dw2n_project_xyz(&d, &v2);
    report("EE_VU0_PROJECT_XYZ", &v1, &v2, 16);
}

static void t_half_project_flag(void)
{
    qw d, v, p1, k1;
    dw2n_q p2, k2;
    unsigned int f1, f2;
    rq(&d); rq(&v);
    scramble();
    if (rnd() & 1) { EE_VU0_HALF_PROJECT_FLAG(f1, &d, &v); } else { EE_VU0_HALF_PROJECT_FLAG_NM(f1, &d, &v); }
    EE_SQC2_VF(5, &p1, 0);
    EE_SQC2_VF(2, &k1, 0);
    f2 = dw2n_half_project_flag(&p2, &k2, &d, &v);
    report("EE_VU0_HALF_PROJECT_FLAG flag", &f1, &f2, 4);
    report("EE_VU0_HALF_PROJECT_FLAG vf5", &p1, &p2, 16);
    report("EE_VU0_HALF_PROJECT_FLAG vf2", &k1, &k2, 16);
}

dw2n_clip_state dw2n_clip;

/* the clip matrices loaded both ways, then a pair test (low 12 bits: what the callers keep) or the box test */
static void t_clip(void)
{
    qw m1[4], m2[4], a, b, lo, hi;
    int k, which = rnd() & 1, r1, r2;
    for (k = 0; k < 4; k++) { rq(&m1[k]); rq(&m2[k]); }
    rq(&a); rq(&b); rq(&lo); rq(&hi);
    scramble();
    ee_vu0_load_wc_matrices(m1, m2);
    dw2n_load_wc_matrices(m1, m2);
    if (rnd() & 1) {
        r1 = (which ? ee_vu0_clip2_wcm2(&a, &b) : ee_vu0_clip2_wcm1(&a, &b)) & 0xfff;
        r2 = dw2n_clip2(which, &a, &b);
        report("ee_vu0_clip2_wcm", &r1, &r2, 4);
    } else {
        int f1[2], f2[2];
        ee_vu0_bbox_corners(&lo, &hi);
        dw2n_bbox_corners(&lo, &hi);
        if (which) ee_vu0_clip_bbox8_wcm2(&f1[0], &f1[1]); else ee_vu0_clip_bbox8_wcm1(&f1[0], &f1[1]);
        dw2n_clip_bbox8(which, &f2[0], &f2[1]);
        report("ee_vu0_clip_bbox8_wcm", f1, f2, 8);
    }
}

/* a run of pipeline steps and the drain; the first three stores (the caller's dummy) are not compared */
static void t_normal_pipe(void)
{
    dw2n_normal_pipe s;
    qw p[4], o1, o2;
    int k, j, n = 1 + rnd() % 12;
    scramble();
    EE_VU0_NORMAL_PIPE_INIT();
    dw2n_normal_pipe_init(&s);
    for (k = 0; k < n + 3; k++) {
        rbytes(&o1, 16); o2 = o1;
        if (k < n) {
            for (j = 0; j < 4; j++) rq(&p[j]);
            EE_VU0_NORMAL_PIPE_STEP(&o1, &p[0], &p[1], &p[2], &p[3]);
            dw2n_normal_pipe_step(&s, &o2, &p[0], &p[1], &p[2], &p[3]);
        } else {
            EE_VU0_NORMAL_PIPE_DRAIN(&o1);
            dw2n_normal_pipe_step(&s, &o2, 0, 0, 0, 0);
        }
        if (k >= 3)
            report("EE_VU0_NORMAL_PIPE", &o1, &o2, 16);
    }
}

/* with VF31 as EE_VU0_INIT_REGS leaves it (1, 1, 1, 1) */
static void t_dist(void)
{
    qw a, b;
    float r1, r2;
    int k;
    rq(&a); rq(&b);
    scramble();
    for (k = 0; k < 4; k++) dw2_vu0.vf[31].f[k] = 1.0f;
    if (rnd() & 1) { r1 = ee_vu0_dist3d(&a, &b); r2 = dw2n_dist3d(&a, &b); report("ee_vu0_dist3d", &r1, &r2, 4); }
    else { r1 = ee_vu0_dist2d(&a, &b); r2 = dw2n_dist2d(&a, &b); report("ee_vu0_dist2d", &r1, &r2, 4); }
}

static const struct { const char *name; void (*run)(void); } tests[] = {
    { "dist3d / dist2d", t_dist },
    { "EE_VU0_NORMAL_PIPE", t_normal_pipe },
    { "clip (wc matrices, pair, box)", t_clip },
    { "EE_VU0_HALF_PROJECT_FLAG", t_half_project_flag },
    { "copy16", t_copy16 }, { "copy16_nomem", t_copy16_nomem }, { "copy16_split", t_copy16_split },
    { "EE_COPY16", t_copy16_m }, { "vsub", t_vsub }, { "vadd", t_vadd }, { "vadd_nomem", t_vadd_nomem },
    { "EE_VSUB_XYZW", t_vsub_m }, { "EE_VADD_XYZW", t_vadd_m }, { "vadd_clamp02", t_vadd_clamp02 },
    { "vadd_inplace_wait", t_vadd_inplace_wait }, { "vscale_xyz", t_vscale_xyz }, { "vscale_xyzw", t_vscale_xyzw },
    { "vdot3", t_vdot3 }, { "vdot3_readonly", t_vdot3_readonly }, { "unit_matrix", t_unit_matrix },
    { "vu0_sqrt", t_vu0_sqrt }, { "fabs_mask", t_fabs_mask }, { "div_s", t_div_s },
    { "apply_matrix", t_apply_matrix }, { "apply_matrix_trans", t_apply_matrix_trans },
    { "mul_matrix", t_mul_matrix }, { "mul_matrix in place", t_mul_matrix_inplace },
    { "vu0_copy_matrix", t_copy_matrix_v }, { "EE_COPY_MATRIX", t_copy_matrix },
    { "EE_COPY_MATRIX3_VF0ROW", t_copy_matrix3 }, { "normalize3", t_normalize3 },
    { "EE_VU0_XZ_BOUNDS5", t_xz_bounds5 }, { "EE_VU0_SCALE_CLAMP_FTOI0", t_scale_clamp_ftoi0 },
    { "EE_VU0_PROJECT_XYZ", t_project_xyz },
};

int main(int argc, char **argv)
{
    long n = argc > 1 ? atol(argv[1]) : 1000000, i;
    unsigned int k, mx = 0x1f80u | (3u << 13) | (1u << 15) | (1u << 6);   /* runtime.c dw2_fpu_mode */
    __asm__ volatile("ldmxcsr %0" : : "m"(mx));
    setvbuf(stdout, 0, _IONBF, 0);
    for (k = 0; k < 64; k++)
        pool[k] = (float)k * 0.37f - 7.0f;
    for (k = 0; k < sizeof tests / sizeof tests[0]; k++) {
        long before = fails;
        for (i = 0; i < n; i++)
            tests[k].run();
        printf("%-26s %ld cases, %ld differ\n", tests[k].name, n, fails - before);
    }
    printf("%s: %ld cases, %ld differ\n", fails ? "FAIL" : "PASS", cases, fails);
    return fails != 0;
}
