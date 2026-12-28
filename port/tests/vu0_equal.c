/* port/tests/vu0_equal.c: every native EE/VU0 form against the replay the PC port ran until native plan Step 7.2,
   bit for bit (docs/pc_port/NATIVE_PLAN.md Step 7.2; lane native-vu0b).

   The native side: port/include/ee_macros_native.h (the primitives, the cloth's and the core shader's sequences)
   and port/src/native_vu0.c (the resident VU0 program's routines as functions of their arguments, init_vu0_regs's
   constants as a table). The reference: port/tests/ref/ (the generated replay of include/ee_macros.h on the VU0
   register file, ee_macros_pc.h with dw2_vu0.h, and the VU0 interpreter, vu0_interp.c, running the game's own
   resident program, VU0_MPG_Start, read from the release's executable named on the command line), and the PC
   branches the four whole-function VU0 units had (here as ref_*).

   Build and run on the Linux build guest (tools/pc_port/vu0_equal.sh does both):
       sh tools/pc_port/vu0_equal.sh [N] [ELF]     (ELF default inputs/extracted/SLUS_200.79)

   Inputs are random floats drawn from a mix: any bit pattern, signed zeros, denormals, the all-ones exponent
   (Inf and NaN patterns), values next to the largest, ordinary magnitudes, small integers and repeats of earlier
   values (so sums cancel). The thread runs with the game's MXCSR (round toward zero, FTZ, DAZ; runtime.c
   dw2_fpu_mode). Before each replay the VU0 register file is filled at random every so often (bar the constants
   VF21-VF31, which init_vu0_regs sets and nothing else in the game changes before a routine reads them), to show
   the native result does not depend on it. Every output byte, every return value and the lanes the cloth carries
   (dw2n_cloth) are compared. Exit status 0 when all agree. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ee_macros_pc.h"
#define DW2_EE_NATIVE_IMPL_ONLY
#include "ee_macros_native.h"

dw2_vu0_state dw2_vu0;
void dw2_vu0_code_load(const char *pk);        /* ref/vu0_interp.c */
int dw2_ee_syscall(int number) { (void)number; return 0; }
unsigned int dw2_ee_status(void) { return 0x10000; }
void dw2_ee_di(void) {}
void dw2_ee_ei(void) {}
void dw2_log(const char *a, const char *b) { printf("log: %s%s\n", a, b ? b : ""); }

/* VU1's registers as port/src/native_stage.c keeps what VU0 code stores there: one copy for the replay
   (dw2_vu1_reg_word, its name then), one for the native store (dw2_stage_vu1_store) */
static unsigned int put_vf[2][32][4], put_vi[2][32], none_word[2];
static unsigned int *vu1_word(int side, unsigned int offset)
{
    offset &= 0x3ffu;
    if (offset < 0x200u)
        return &put_vf[side][offset >> 4][(offset >> 2) & 3];
    if (!(offset & 0xcu))
        return &put_vi[side][(offset - 0x200u) >> 4];
    none_word[side] = 0;
    return &none_word[side];
}
unsigned int *dw2_vu1_reg_word(unsigned int offset) { return vu1_word(0, offset); }
void dw2_stage_vu1_store(unsigned int offset, unsigned int word) { *vu1_word(1, offset) = word; }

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


/* ------------------------------------------------------------------ the resident program (native_vu0.c) */

/* init_vu0_regs's rows (src/game_c/031_vu0lib/init_vu0_regs.c), loaded by the replay's EE_VU0_INIT_REGS */
static const float init_sc[4] __attribute__((aligned(16))) = { 1.0f, -0.1666666716337204f, 0.008333333767950535f, -0.00019841270113829523f };
static const float init_cc[4] __attribute__((aligned(16))) = { -0.5f, 0.0416666679084301f, -0.0013888889225199819f, 2.4801587642286904e-05f };
static const float init_m1[4] __attribute__((aligned(16))) = { -1.0f, -1.0f, -1.0f, -1.0f };
static const float init_at[12] __attribute__((aligned(16))) = {
    0.9999993443489075f, -0.33329856395721436f, 0.19946536421775818f, -0.1390853375196457f,
    0.0964200422167778f, -0.055909886956214905f, 0.021861229091882706f, -0.004054057877510786f,
    0.7853981852531433f, 0.0f, 0.0f, 0.0f };
static const float init_pi2[4] __attribute__((aligned(16))) = { 6.2831854820251465f, 6.2831854820251465f, 6.2831854820251465f, 6.2831854820251465f };
static const float init_pi[4] __attribute__((aligned(16))) = { 3.1415927410125732f, 3.1415927410125732f, 3.1415927410125732f, 3.1415927410125732f };
static const float init_mpi[4] __attribute__((aligned(16))) = { -3.1415927410125732f, -3.1415927410125732f, -3.1415927410125732f, -3.1415927410125732f };
static const float init_hpi[4] __attribute__((aligned(16))) = { 1.5707963705062866f, 1.5707963705062866f, 1.5707963705062866f, 1.5707963705062866f };
static void init_regs(void)
{
    EE_VU0_INIT_REGS(init_sc, init_cc, init_m1, init_at, init_pi2, init_pi, init_mpi, init_hpi);
}
/* the register file at random (every fourth case), then the constants as init_vu0_regs leaves them */
static void scramble_keep_constants(void)
{
    if ((rnd() & 3) == 0) {
        rbytes(&dw2_vu0.vf, sizeof dw2_vu0.vf);
        rbytes(&dw2_vu0.acc, sizeof dw2_vu0.acc);
        rbytes(&dw2_vu0.gpr, sizeof dw2_vu0.gpr);
        rbytes(&dw2_vu0.vi, 16 * 4);
        dw2_vu0.vi[16] = rnd();
        dw2_vu0.vi[17] = rnd();
        dw2_vu0.vi[18] = rnd() & 0xffffff;
        dw2_vu0.vi[22] = rnd();
    }
    init_regs();
}
/* an angle: the range the routines reduce in a bounded number of turns (|x| < 2^14; the interpreter stops a
   program after 500000 pairs, and an Inf, NaN or huge angle never ends either way), with the edges: zeros,
   denormals, multiples of pi/2 and a step either side, the smallest normals */
static float ra(void)
{
    unsigned int s = rnd() & 0x80000000u, m = rnd() & 0x7fffffu;
    switch (rnd() % 8) {
    case 0: return dw2n_float(s);
    case 1: return dw2n_float(s | (m ? m : 1));
    case 2: return dw2n_float(s | (1 + rnd() % 3) << 23 | m);
    case 3: {
        int i = (int)(rnd() % 40) - 20;
        float k = (float)(i >= 0 ? i + 1 : i) * 1.5707963705062866f;          /* +-1 .. +-20 times pi/2 */
        return dw2n_float(dw2n_bits(k) + (unsigned int)(rnd() % 5) - 2u);
    }
    case 4: return dw2n_float(s | (127 + rnd() % 14) << 23 | m);                  /* 1 .. 2^14 */
    default: return dw2n_float(s | (100 + rnd() % 30) << 23 | m);                 /* 2^-27 .. 2^2 */
    }
}

static void t_sin(void)
{
    float a = ra(), r1, r2;
    scramble_keep_constants();
    if (rnd() & 1) r1 = ee_vu0_sin(a); else r1 = ee_vu0_sin_nomem(a);
    r2 = dw2m_sin(a);
    if (report("sin", &r1, &r2, 4) && fails <= 30)
        printf("  (angle %08x)\n", dw2n_bits(a));
}
static void t_cos(void)
{
    float a = ra(), r1, r2;
    scramble_keep_constants();
    r1 = ee_vu0_cos(a);
    r2 = dw2m_cos(a);
    report("cos", &r1, &r2, 4);
}
static void t_sincos(void)
{
    float a = ra(), r1[2], r2[2];
    unsigned int clean, after;
    scramble_keep_constants();
    if (rnd() & 1) ee_vu0_sincos(a, &r1[0], &r1[1]); else ee_vu0_sincos_nomem(a, &r1[0], &r1[1]);
    /* Both results must be complete before restoring the caller's mode with flags clear. */
    clean = __builtin_ia32_stmxcsr() & ~0x3fu;
    __builtin_ia32_ldmxcsr(clean | 0x3fu);
    dw2m_sincos(a, &r2[0], &r2[1]);
    after = __builtin_ia32_stmxcsr();
    report("sincos MXCSR", &clean, &after, 4);
    report("sincos", r1, r2, 8);
}
static void t_atan2(void)
{
    float y = rf(), x = rf(), r1, r2;
    if ((rnd() & 7) == 0) y = dw2n_float(rnd() & 0x80000000u);
    if ((rnd() & 7) == 0) x = dw2n_float(rnd() & 0x80000000u);
    if ((rnd() & 15) == 0) x = y;
    if ((rnd() & 15) == 0) x = dw2n_float(dw2n_bits(y) ^ 0x80000000u);
    scramble_keep_constants();
    r1 = ee_vu0_atan2(y, x);
    r2 = dw2m_atan2(y, x);
    report("atan2", &r1, &r2, 4);
}
static void t_rotzyx(void)
{
    qw ang, tr, m1[4], m2[4];
    float a[4];
    unsigned int clean, after;
    a[0] = ra(); a[1] = ra(); a[2] = ra(); a[3] = rf();
    memcpy(&ang, a, 16);
    rq(&tr);
    rbytes(m1, 64); memcpy(m2, m1, 64);
    scramble_keep_constants();
    if (rnd() & 1) {
        ee_vu0_rotzyx(m1, &ang);
        dw2m_rotzyx(m2, &ang);
        report("rotzyx", m1, m2, 64);
        m2[0] = ang;
        dw2m_rotzyx(m2, m2);
        report("rotzyx in place", m1, m2, 64);
    } else {
        ee_vu0_rotzyx_trans(m1, &ang, &tr);
        dw2m_rotzyx_trans(m2, &ang, &tr);
        report("rotzyx_trans", m1, m2, 64);
        /* Both inputs overlap rows written before the translation row. */
        m2[0] = ang;
        m2[1] = tr;
        clean = __builtin_ia32_stmxcsr() & ~0x3fu;
        __builtin_ia32_ldmxcsr(clean | 0x3fu);
        dw2m_rotzyx_trans(m2, m2, m2 + 1);
        after = __builtin_ia32_stmxcsr();
        report("rotzyx_trans MXCSR", &clean, &after, 4);
        report("rotzyx_trans in place", m1, m2, 64);
    }
}
static void t_rot_axis(void)
{
    qw src[4], m1[4], m2[4];
    float a = ra();
    int axis = rnd() % 3, k, how = rnd() % 2;
    for (k = 0; k < 4; k++) rq(&src[k]);
    rbytes(m1, 64); memcpy(m2, m1, 64);
    scramble_keep_constants();
    if (how) {                                   /* in place, as most callers do */
        memcpy(m1, src, 64); memcpy(m2, src, 64);
        if (axis == 0) ee_vu0_rot_matrix_x(m1, m1, a); else if (axis == 1) ee_vu0_rot_matrix_y(m1, m1, a); else ee_vu0_rot_matrix_z(m1, m1, a);
        dw2m_rot_axis(axis, m2, m2, a);
    } else {
        if (axis == 0) ee_vu0_rot_matrix_x(m1, src, a); else if (axis == 1) ee_vu0_rot_matrix_y(m1, src, a); else ee_vu0_rot_matrix_z(m1, src, a);
        dw2m_rot_axis(axis, m2, src, a);
    }
    report(axis == 0 ? "rot_matrix_x" : axis == 1 ? "rot_matrix_y" : "rot_matrix_z", m1, m2, 64);
}

/* ee_vu0_store_vumem(_viadd) to VU1's registers (quadwords 0x400-0x43f and their mirrors; the game's is 1054) */
static void t_store_vumem(void)
{
    qw v;
    float addr;
    unsigned int k = rnd() % 4;
    rq(&v);
    addr = k == 0 ? 1054.0f : k == 1 ? (float)(0x400 + rnd() % 64) : k == 2 ? (float)(0x400 + rnd() % 64) + 0.75f
                                                                              : (float)(0x800 * (rnd() % 8) + 0x400 + rnd() % 64);
    scramble();
    if (rnd() & 1) ee_vu0_store_vumem(&v, addr); else ee_vu0_store_vumem_viadd(&v, addr);
    dw2m_vumem_store(&v, dw2n_vumem_qw(addr));
    report("store_vumem (VU1 registers)", put_vf[0], put_vf[1], sizeof put_vf[0]);
    report("store_vumem (VU1 integers)", put_vi[0], put_vi[1], sizeof put_vi[0]);
}

/* ------------------------------------------------------------------ the cloth */

static void carry_set(void)
{
    float w4 = rf(), w7 = rf();
    dw2_vu0.vf[4].f[3] = w4; dw2n_cloth.vf4w = w4;
    dw2_vu0.vf[7].f[3] = w7; dw2n_cloth.vf7w = w7;
}
static void carry_check(const char *name)
{
    float r1[2], r2[2];
    r1[0] = dw2_vu0.vf[4].f[3]; r1[1] = dw2_vu0.vf[7].f[3];
    r2[0] = dw2n_cloth.vf4w; r2[1] = dw2n_cloth.vf7w;
    report(name, r1, r2, 8);
}

static void t_global_force(void)
{
    /* The original replay increments these three pointers as 32-bit words.
       Keep them in the low, non-PIE image even in the x64 test. */
    static qw pos[9], vel[9], f1[9];
    qw f2[9], g, w, c;
    unsigned int n = 1 + rnd() % 8, k;
    for (k = 0; k < 9; k++) { rq(&pos[k]); rq(&vel[k]); }
    rq(&g); rq(&w); rq(&c);
    rbytes(f1, sizeof f1); memcpy(f2, f1, sizeof f1);
    scramble();
    carry_set();
    EE_VU0_EULER_GLOBAL_FORCE(f1, pos, vel, n, &g, &w, &c);
    dw2n_euler_global_force(f2, pos, vel, n, &g, &w, &c);
    report("EE_VU0_EULER_GLOBAL_FORCE", f1, f2, sizeof f1);
    carry_check("EE_VU0_EULER_GLOBAL_FORCE carry");
}

static void t_spring(void)
{
    qw p[2], v[2], c1, c2, fa[3], fb[3];
    int same = (rnd() & 15) == 0;
    rq(&p[0]); rq(&p[1]); rq(&v[0]); rq(&v[1]); rq(&c1); c2 = c1;
    rq(&fa[0]); rq(&fa[1]); memcpy(fb, fa, sizeof fa);
    scramble();
    carry_set();
    EE_VU0_EULER_SPRING(&p[0], &p[1], &v[0], &v[1], &c1, &fa[0], same ? &fa[0] : &fa[1], 1.0f);
    dw2n_euler_spring(&p[0], &p[1], &v[0], &v[1], &c2, &fb[0], same ? &fb[0] : &fb[1], 1.0f);
    report("EE_VU0_EULER_SPRING forces", fa, fb, 32);
    report("EE_VU0_EULER_SPRING coef", &c1, &c2, 16);
    carry_check("EE_VU0_EULER_SPRING carry");
}

/* CCylinderCollisionObject::CollideWithParticle's blocks in each of its orders, after vu0LoadMatrix's */
static void t_collision(void)
{
    qw m[5][4], pos1, vel1, pos2, vel2, nor1, nor2, prv1, cur1, del1, prv2, cur2, del2, con1, con2;
    dw2n_cyl s;
    unsigned int pf1, cf1, pf2, cf2;
    float t, damp = rf();
    int k, path = rnd() % 6;
    for (k = 0; k < 20; k++) rq(&m[k >> 2][k & 3]);
    rq(&pos1); rq(&vel1); rq(&nor1); pos2 = pos1; vel2 = vel1; nor2 = nor1;
    rbytes(&con1, 16); con2 = con1;
    scramble();
    carry_set();
    EE_VU0_LOAD_MATRIX_BLOCK19(m[0], m[1], m[2], m[3], m[4]);
    dw2n_load_matrix_block19(m[0], m[1], m[2], m[3], m[4]);
    EE_VU0_COLLISION_PROJECT_FLAGS(pf1, cf1, &pos1, &vel1, &prv1, &cur1, &del1);
    dw2n_collision_project_flags(&s, &pf2, &cf2, &pos2, &vel2, &prv2, &cur2, &del2);
    report("COLLISION_PROJECT_FLAGS previous", &prv1, &prv2, 16);
    report("COLLISION_PROJECT_FLAGS current", &cur1, &cur2, 16);
    report("COLLISION_PROJECT_FLAGS delta", &del1, &del2, 16);
    report("COLLISION_PROJECT_FLAGS prev flags", &pf1, &pf2, 4);
    report("COLLISION_PROJECT_FLAGS cur flags", &cf1, &cf2, 4);
    t = rf();
    switch (path) {
    case 0: {                                  /* radial: project, then the radial normal */
        float sc = rf(), sc2 = rf();
        EE_VU0_CYLINDER_RADIAL_PROJECT(&con1, sc); dw2n_cylinder_radial_project(&s, &con2, sc);
        EE_VU0_CYLINDER_RADIAL_NORMAL(sc2); dw2n_cylinder_radial_normal(&s, sc2);
        break;
    }
    case 1: EE_VU0_CYLINDER_NEGATIVE_CAP(); dw2n_cylinder_negative_cap(&s); break;
    case 2: EE_VU0_CYLINDER_POSITIVE_CAP(&nor1); dw2n_cylinder_positive_cap(&s, &nor2); break;
    default: {                                 /* the lerp, the candidate, then a cap's lerp and normal or the radial normal */
        float sc = rf(), t2 = rf();
        EE_VU0_COLLISION_LERP(t, 1.0f - t); dw2n_collision_lerp(&s, t, 1.0f - t);
        EE_VU0_CYLINDER_RADIAL_CANDIDATE(&con1); dw2n_cylinder_radial_candidate(&s, &con2);
        if (path == 3) {
            EE_VU0_COLLISION_LERP(t2, 1.0f - t2); dw2n_collision_lerp(&s, t2, 1.0f - t2);
            EE_VU0_COLLISION_LOAD_NORMAL(&nor1); dw2n_collision_load_normal(&s, &nor2);
        } else {
            EE_VU0_CYLINDER_RADIAL_NORMAL(sc); dw2n_cylinder_radial_normal(&s, sc);
        }
        break;
    }
    }
    report("cylinder contact", &con1, &con2, 16);
    EE_VU0_COLLISION_RESPONSE(&pos1, &vel1, &nor1, damp);
    dw2n_collision_response(&s, &pos2, &vel2, &nor2, damp);
    report("COLLISION_RESPONSE position", &pos1, &pos2, 16);
    report("COLLISION_RESPONSE velocity", &vel1, &vel2, 16);
    report("COLLISION_RESPONSE normal", &nor1, &nor2, 16);
    carry_check("collision carry");
}

/* ------------------------------------------------------------------ the core shader and CVector3N::MulAdd
   (the PC branches these units had, on the replay's register file) */

static int ref_clip_check(const void *a, const void *b)
{
    dw2_vf_load(10, (const char *)a + 32);
    dw2_vf_load(11, (const char *)b + 32);
    dw2_vu_clipw(10, 10);
    dw2_vu_clipw(11, 11);
    return (int)dw2_cfc2(18);
}
static int ref_view_volume_clip(float *out, float m[][4], float *v)
{
    dw2_vf_load(4, m[0]); dw2_vf_load(5, m[1]); dw2_vf_load(6, m[2]); dw2_vf_load(7, m[3]);
    dw2_vf_load(8, v);
    dw2_vu_fmac(DW2_VU_MUL, 15, DW2_ACC, 4, 8, DW2_BC_X);
    dw2_vu_fmac(DW2_VU_MADD, 15, DW2_ACC, 5, 8, DW2_BC_Y);
    dw2_vu_fmac(DW2_VU_MADD, 15, DW2_ACC, 6, 8, DW2_BC_Z);
    dw2_vu_fmac(DW2_VU_MADD, 15, 12, 7, 8, DW2_BC_W);
    dw2_vu_clipw(12, 12);
    dw2_vf_store(12, out);
    return (int)dw2_cfc2(18);
}
static void ref_interpolate_node(void *out, void *a, void *b, float t, int rot)
{
    char *pa = (char *)a, *pb = (char *)b, *po = (char *)out;
    dw2_vf_load(10, pa + 32); dw2_vf_load(11, pb + 32);
    dw2_vf_load(23, pa + 0); dw2_vf_load(24, pa + 16);
    dw2_vf_load(27, pb + 0); dw2_vf_load(28, pb + 16);
    dw2_vu_fmac(DW2_VU_SUB, 15, 15, 11, 10, DW2_BC_VEC);
    dw2_vu_fmac(DW2_VU_SUB, 15, 27, 27, 23, DW2_BC_VEC);
    dw2_vu_fmac(DW2_VU_SUB, 15, 28, 28, 24, DW2_BC_VEC);
    dw2_gpr_set32(8, dw2_fbits(t));
    dw2_qmtc2(9, &dw2_vu0.gpr[8]);
    dw2_vu_fmac(DW2_VU_MUL, DW2_MASK_W, 12, 10, 9, DW2_BC_X);
    dw2_vu_fmac(DW2_VU_MUL, DW2_MASK_W, 13, 11, 9, DW2_BC_X);
    dw2_vu_fmac(DW2_VU_SUB, 15, 16, 10, 12, DW2_BC_W);
    dw2_vu_fmac(DW2_VU_SUB, 15, 17, 11, 13, DW2_BC_W);
    dw2_vu_abs(15, 16, 16);
    dw2_vu_abs(15, 17, 17);
    dw2_vu0.gpr[9] = dw2_qmfc2(16);
    dw2_vu0.gpr[10] = dw2_qmfc2(17);
    while (rot != 0) {
        dw2_vu0.gpr[9] = dw2_prot3w(dw2_vu0.gpr[9]);
        dw2_vu0.gpr[10] = dw2_prot3w(dw2_vu0.gpr[10]);
        rot--;
    }
    dw2_qmtc2(16, &dw2_vu0.gpr[9]);
    dw2_qmtc2(17, &dw2_vu0.gpr[10]);
    dw2_vu_fmac(DW2_VU_ADD, 14, 18, 17, 16, DW2_BC_VEC);
    dw2_vu_div(16, 0, 18, 0);
    dw2_vu_fmac(DW2_VU_ADD, 15, 20, 0, 0, DW2_BC_Q);
    dw2_vu_abs(DW2_MASK_X, 20, 20);
    dw2_vu_fmac(DW2_VU_MUL, 15, 15, 15, 20, DW2_BC_X);
    dw2_vu_fmac(DW2_VU_MUL, 15, 27, 27, 20, DW2_BC_X);
    dw2_vu_fmac(DW2_VU_MUL, 15, 28, 28, 20, DW2_BC_X);
    dw2_vu_fmac(DW2_VU_ADD, 15, 19, 10, 15, DW2_BC_VEC);
    dw2_vu_fmac(DW2_VU_ADD, 15, 27, 27, 23, DW2_BC_VEC);
    dw2_vu_fmac(DW2_VU_ADD, 15, 28, 28, 24, DW2_BC_VEC);
    dw2_vf_store(27, po + 0);
    dw2_vf_store(28, po + 16);
    dw2_vf_store(19, po + 32);
}
static void ref_muladd(void *self, float scale, const void *other)
{
    unsigned int count = *(unsigned int *)((char *)self + 2 * sizeof(void *));
    char *p = *(char **)self;
    char *q = *(char *const *)other;
    dw2_ctc2(21, dw2_fbits(scale));
    if (count < 2) {
        dw2_vf_load(1, p);
        dw2_vf_load(2, q);
        dw2_vu_fmac(DW2_VU_ADD, 14, DW2_ACC, 1, 0, DW2_BC_VEC);
        dw2_vu_fmac(DW2_VU_MADD, 14, 1, 2, 0, DW2_BC_I);
        dw2_vf_store(1, p);
        return;
    }
    dw2_vu_move(15, 3, 0, 0);
    count--;
    dw2_vf_load(1, p); p += 16;
    dw2_vf_load(2, q); q += 16;
    dw2_vu_fmac(DW2_VU_ADD, 14, DW2_ACC, 1, 0, DW2_BC_VEC);
    dw2_vu_fmac(DW2_VU_MADD, 14, 3, 2, 0, DW2_BC_I);
    for (;;) {
        int taken;
        count--;
        dw2_vf_load(1, p); p += 16;
        dw2_vf_load(2, q); q += 16;
        dw2_vu_fmac(DW2_VU_ADD, 14, DW2_ACC, 1, 0, DW2_BC_VEC);
        dw2_vf_store(3, p - 32);
        taken = count != 0;
        dw2_vu_fmac(DW2_VU_MADD, 14, 3, 2, 0, DW2_BC_I);
        if (!taken)
            break;
    }
    dw2_vf_store(3, p - 16);
}

static void t_clip_check(void)
{
    qw a[3], b[3];
    int r1, r2;
    rq(&a[2]); rq(&b[2]);
    scramble();
    r1 = ref_clip_check(a, b) & 0xfff;
    r2 = dw2n_clip_check(a, b);
    report("CS::ClipCheck (12 bits)", &r1, &r2, 4);
}
static void t_view_volume_clip(void)
{
    qw m[4], v, o1, o2;
    int k, r1, r2;
    for (k = 0; k < 4; k++) rq(&m[k]);
    rq(&v); rbytes(&o1, 16); o2 = o1;
    scramble();
    r1 = ref_view_volume_clip((float *)&o1, (float (*)[4])m, (float *)&v) & 0x3f;
    r2 = dw2n_view_volume_clip((float *)&o2, (const float (*)[4])m, (const float *)&v);
    report("CS::sceVu0ViewVolumeClip out", &o1, &o2, 16);
    report("CS::sceVu0ViewVolumeClip flags", &r1, &r2, 4);
}
static void t_interpolate_node(void)
{
    qw a[3], b[3], o1[3], o2[3];
    float t = rf();
    int k, rot = rnd() % 4;
    for (k = 0; k < 3; k++) { rq(&a[k]); rq(&b[k]); }
    rbytes(o1, 48); memcpy(o2, o1, 48);
    scramble();
    ref_interpolate_node(o1, a, b, t, rot);
    dw2n_interpolate_node(o2, a, b, t, rot);
    report("CS::InterpolateNode", o1, o2, 48);
}
static void t_muladd(void)
{
    qw p1[6], p2[6], q[6];
    struct { void *data, *end; unsigned int count; } s1, s2, o;
    unsigned int n = rnd() % 6, k;
    int alias = (rnd() & 7) == 0;
    float sc = rf();
    for (k = 0; k < 6; k++) { rq(&p1[k]); rq(&q[k]); }
    memcpy(p2, p1, sizeof p1);
    s1.data = p1; s1.count = n; s2.data = p2; s2.count = n; o.data = q; o.count = n;
    scramble();
    ref_muladd(&s1, sc, alias ? (void *)&s1 : (void *)&o);
    dw2n_vector3n_muladd(&s2, sc, alias ? (void *)&s2 : (void *)&o);
    report("CVector3N::MulAdd", p1, p2, sizeof p1);
}

/* ------------------------------------------------------------------ the game's resident program */

/* VU0_MPG_Start from the release's executable (an ELF with its symbol table) */
static int load_vu0_program(const char *path)
{
    FILE *fp = fopen(path, "rb");
    unsigned char *d;
    long n;
    unsigned int shoff, k, j, addr = 0, found = 0;
    unsigned short shnum, shentsize;
    if (!fp)
        return 0;
    fseek(fp, 0, SEEK_END);
    n = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    d = malloc((size_t)n);
    if (fread(d, 1, (size_t)n, fp) != (size_t)n)
        return 0;
    fclose(fp);
    memcpy(&shoff, d + 0x20, 4);
    memcpy(&shentsize, d + 0x2e, 2);
    memcpy(&shnum, d + 0x30, 2);
    for (k = 0; k < shnum && !found; k++) {
        const unsigned char *sh = d + shoff + k * shentsize, *strsh;
        unsigned int type, off, size, link, stroff;
        memcpy(&type, sh + 4, 4);
        if (type != 2)
            continue;
        memcpy(&off, sh + 16, 4); memcpy(&size, sh + 20, 4); memcpy(&link, sh + 24, 4);
        strsh = d + shoff + link * shentsize;
        memcpy(&stroff, strsh + 16, 4);
        for (j = 0; j < size / 16; j++) {
            unsigned int name, value;
            memcpy(&name, d + off + j * 16, 4);
            memcpy(&value, d + off + j * 16 + 4, 4);
            if (!strcmp((const char *)d + stroff + name, "VU0_MPG_Start")) {
                addr = value;
                found = 1;
                break;
            }
        }
    }
    if (!found)
        return 0;
    for (k = 0; k < shnum; k++) {
        const unsigned char *sh = d + shoff + k * shentsize;
        unsigned int saddr, off, size, type;
        memcpy(&type, sh + 4, 4); memcpy(&saddr, sh + 12, 4); memcpy(&off, sh + 16, 4); memcpy(&size, sh + 20, 4);
        if (type == 1 && saddr && addr >= saddr && addr + 0x840 + 0xa5 * 8 <= saddr + size) {
            dw2_vu0_code_load((const char *)d + off + (addr - saddr));
            return 1;
        }
    }
    return 0;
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
    { "sin", t_sin }, { "cos", t_cos }, { "sincos", t_sincos }, { "atan2", t_atan2 }, { "rotzyx(_trans)", t_rotzyx },
    { "rot_matrix_x/y/z", t_rot_axis }, { "store_vumem", t_store_vumem }, { "EULER_GLOBAL_FORCE", t_global_force },
    { "EULER_SPRING", t_spring }, { "cylinder collision", t_collision }, { "CS::ClipCheck", t_clip_check },
    { "CS::sceVu0ViewVolumeClip", t_view_volume_clip }, { "CS::InterpolateNode", t_interpolate_node },
    { "CVector3N::MulAdd", t_muladd },
};

int main(int argc, char **argv)
{
    long n = argc > 1 ? atol(argv[1]) : 1000000, i;
    const char *elf = argc > 2 ? argv[2] : "inputs/extracted/SLUS_200.79";
    const char *only = argc > 3 ? argv[3] : 0;            /* run only the tests whose name holds this */
    unsigned int k, mx = 0x1f80u | (3u << 13) | (1u << 15) | (1u << 6);   /* runtime.c dw2_fpu_mode */
    __asm__ volatile("ldmxcsr %0" : : "m"(mx));
    setvbuf(stdout, 0, _IONBF, 0);
    if (!load_vu0_program(elf)) {
        printf("no VU0_MPG_Start in %s\n", elf);
        return 2;
    }
    for (k = 0; k < 64; k++)
        pool[k] = (float)k * 0.37f - 7.0f;
    for (k = 0; k < sizeof tests / sizeof tests[0]; k++) {
        long before = fails;
        if (only && !strstr(tests[k].name, only))
            continue;
        for (i = 0; i < n; i++)
            tests[k].run();
        printf("%-26s %ld cases, %ld differ\n", tests[k].name, n, fails - before);
    }
    printf("%s: %ld cases, %ld differ\n", fails ? "FAIL" : "PASS", cases, fails);
    return fails != 0;
}
