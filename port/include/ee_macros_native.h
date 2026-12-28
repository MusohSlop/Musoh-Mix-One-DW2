/* ee_macros_native.h: the EE/VU0 primitives of include/ee_macros.h as plain C, for the PC build only
   (docs/pc_port/NATIVE_PLAN.md Step 7.2; port/ is never compiled for the PS2).

   There is no VU0 register file on the PC. Each dw2n_* function computes what the primitive's instructions
   compute, on locals: the same operations in the same order with the VU's arithmetic (an operand that is
   denormal reads as signed zero and an Inf/NaN pattern as the largest finite value; each product and each sum is
   rounded toward zero, flushed and clamped on its own: MADD rounds the product before it adds). Lanes a primitive
   leaves alone keep the bits it loaded. The resident VU0 program's routines are C functions of their arguments
   (port/src/native_vu0.c, dw2m_*). port/tests/vu0_equal.c holds every form against the replay on a register file
   that the port ran until Step 7.2 (port/tests/ref/), bit for bit.

   What one primitive passes to another through registers has a name: the stage clip's matrices and box corners
   (dw2n_clip), the cloth's collision matrices and the lanes its blocks store without computing (dw2n_collision,
   dw2n_cloth), and, within one function, the locals of that function's PC branch (the cloth's normals, the half
   projection, the cylinder collision). DW2_VU0TRACE runs of the replay (Free Mode, the soak, the attract opening
   with its cloth) found no other value passed. With DW2_EE_NATIVE_IMPL_ONLY defined, only the dw2n_ forms and the
   declarations are given, not the primitives' names (the equality test includes the replay beside them). */
#ifndef DW2_EE_MACROS_NATIVE_H
#define DW2_EE_MACROS_NATIVE_H
#ifdef __cplusplus
extern "C" {
#endif

typedef union dw2n_q {
    float f[4];
    unsigned int u[4];
    int i[4];
} dw2n_q;

static __inline__ unsigned int dw2n_bits(float f) { unsigned int u; __builtin_memcpy(&u, &f, 4); return u; }
static __inline__ float dw2n_float(unsigned int u) { float f; __builtin_memcpy(&f, &u, 4); return f; }
static __inline__ dw2n_q dw2n_load(const void *p) { dw2n_q q; __builtin_memcpy(&q, p, 16); return q; }
static __inline__ void dw2n_store(void *p, const dw2n_q *q) { __builtin_memcpy(p, q, 16); }

/* a VU operand: denormal -> signed zero, Inf/NaN pattern -> the largest finite value of its sign */
static __inline__ double dw2n_in(float f)
{
    unsigned int u = dw2n_bits(f), e = (u >> 23) & 0xff;
    if (e == 0)
        return (u & 0x80000000u) ? -0.0 : 0.0;
    if (e == 0xff)
        return (double)dw2n_float((u & 0x80000000u) | 0x7f7fffffu);
    return (double)f;
}

/* a VU result: rounded toward zero, flushed to signed zero below the normal range, clamped */
static __inline__ float dw2n_out(double r)
{
    float f;
    unsigned int u, e;
    if (r != r)
        return dw2n_float(0x7f7fffffu);
    if (r > 3.4028234663852886e38)
        return dw2n_float(0x7f7fffffu);
    if (r < -3.4028234663852886e38)
        return dw2n_float(0xff7fffffu);
    f = (float)r;
    if ((double)f > r && f > 0.0f)
        f = dw2n_float(dw2n_bits(f) - 1);
    else if ((double)f < r && f < 0.0f)
        f = dw2n_float(dw2n_bits(f) - 1);
    else if (f == 0.0f && r != 0.0)
        f = r < 0.0 ? -0.0f : 0.0f;
    u = dw2n_bits(f);
    e = (u >> 23) & 0xff;
    if (e == 0)
        return (u & 0x80000000u) ? -0.0f : 0.0f;
    if (e == 0xff)
        return dw2n_float((u & 0x80000000u) | 0x7f7fffffu);
    return f;
}

static __inline__ float dw2n_add(float a, float b) { return dw2n_out(dw2n_in(a) + dw2n_in(b)); }
static __inline__ float dw2n_sub(float a, float b) { return dw2n_out(dw2n_in(a) - dw2n_in(b)); }
static __inline__ float dw2n_mul(float a, float b) { return dw2n_out(dw2n_in(a) * dw2n_in(b)); }
static __inline__ float dw2n_madd(float acc, float a, float b) { return dw2n_out(dw2n_in(acc) + (double)dw2n_mul(a, b)); }
static __inline__ float dw2n_max(float a, float b) { double x = dw2n_in(a), y = dw2n_in(b); return dw2n_out(x > y ? x : y); }
static __inline__ float dw2n_mini(float a, float b) { double x = dw2n_in(a), y = dw2n_in(b); return dw2n_out(x < y ? x : y); }

/* VSQRT: Q = sqrt |x| */
static __inline__ float dw2n_sqrt_q(float x)
{
    double t = dw2n_in(x);
    return dw2n_out(__builtin_sqrt(t < 0 ? -t : t));
}
/* VDIV: Q = s / t; x / 0 the largest value with the sign of the quotient */
static __inline__ float dw2n_div_q(float s, float t)
{
    double a = dw2n_in(s), b = dw2n_in(t);
    if (b == 0.0)
        return dw2n_float(((dw2n_bits((float)a) ^ dw2n_bits((float)b)) & 0x80000000u) | 0x7f7fffffu);
    return dw2n_out(a / b);
}

#if __SIZEOF_POINTER__ == 8
typedef float dw2n_vec __attribute__((vector_size(16)));
typedef int dw2n_ivec __attribute__((vector_size(16)));

/* The game thread's MXCSR flushes denormals and rounds toward zero. A product
   or sum of finite inputs thus saturates on overflow. Sanitize packed game
   data once on load, preserving signs, including those of NaN bit patterns. */
static __inline__ dw2n_vec dw2n_row(const dw2n_q *q)
{
    dw2n_ivec u, bad;
    __builtin_memcpy(&u, q, sizeof u);
    bad = (u & 0x7f800000) == 0x7f800000;
    return (dw2n_vec)(u ^ ((u ^ 0x7f7fffff) & bad & 0x7fffffff));
}
#endif

/* m x v (the ACC chain MULA x, MADDA y, MADDA z, MADD w) for the lanes of one output row */
static __inline__ dw2n_q dw2n_xform(const dw2n_q *m, const dw2n_q *v)
{
    dw2n_q r;
#if __SIZEOF_POINTER__ == 8
    dw2n_vec b = dw2n_row(v), acc = dw2n_row(m) * b[0];
    acc = acc + dw2n_row(m + 1) * b[1];
    acc = acc + dw2n_row(m + 2) * b[2];
    acc = acc + dw2n_row(m + 3) * b[3];
    __builtin_memcpy(&r, &acc, sizeof r);
#else
    int k;
    for (k = 0; k < 4; k++) {
        float acc = dw2n_mul(m[0].f[k], v->f[0]);
        acc = dw2n_madd(acc, m[1].f[k], v->f[1]);
        acc = dw2n_madd(acc, m[2].f[k], v->f[2]);
        r.f[k] = dw2n_madd(acc, m[3].f[k], v->f[3]);
    }
#endif
    return r;
}

/* ------------------------------------------------------------------ the primitives */

/* ee_copy16, ee_copy16_nomem, ee_copy16_split, EE_COPY16: 16 bytes */
static __inline__ void dw2n_copy16(void *destination, const void *source)
{
    dw2n_q q = dw2n_load(source);
    dw2n_store(destination, &q);
}

/* ee_vsub_xyzw / ee_vadd_xyzw (and _nomem, EE_VSUB_XYZW, EE_VADD_XYZW): four lanes */
static __inline__ void dw2n_vsub_xyzw(void *out, const void *left, const void *right)
{
    dw2n_q a = dw2n_load(left), b = dw2n_load(right), r;
#if __SIZEOF_POINTER__ == 8
    dw2n_vec diff = dw2n_row(&a) - dw2n_row(&b);
    __builtin_memcpy(&r, &diff, sizeof r);
#else
    int k;
    for (k = 0; k < 4; k++)
        r.f[k] = dw2n_sub(a.f[k], b.f[k]);
#endif
    dw2n_store(out, &r);
}
static __inline__ void dw2n_vadd_xyzw(void *out, const void *left, const void *right)
{
    dw2n_q a = dw2n_load(left), b = dw2n_load(right), r;
#if __SIZEOF_POINTER__ == 8
    dw2n_vec sum = dw2n_row(&a) + dw2n_row(&b);
    __builtin_memcpy(&r, &sum, sizeof r);
#else
    int k;
    for (k = 0; k < 4; k++)
        r.f[k] = dw2n_add(a.f[k], b.f[k]);
#endif
    dw2n_store(out, &r);
}

/* ee_vadd_clamp02: (left + right) clamped to 0..2 */
static __inline__ void dw2n_vadd_clamp02(void *out, const void *left, const void *right)
{
    dw2n_q a = dw2n_load(left), b = dw2n_load(right), r;
    int k;
    for (k = 0; k < 4; k++)
        r.f[k] = dw2n_mini(dw2n_max(dw2n_add(a.f[k], b.f[k]), 0.0f), 2.0f);
    dw2n_store(out, &r);
}

/* ee_vscale_xyz: xyz times factor, w as loaded; ee_vscale_xyzw: all four */
static __inline__ void dw2n_vscale_xyz(void *out, const void *source, float factor)
{
    dw2n_q a = dw2n_load(source);
#if __SIZEOF_POINTER__ == 8
    dw2n_q f = { { factor, factor, factor, 0 } };
    dw2n_vec scaled = dw2n_row(&a) * dw2n_row(&f);
    /* W can be a flag word. Preserve all its bits, even a NaN payload. */
    __builtin_memcpy(a.f, &scaled, 12);
#else
    int k;
    for (k = 0; k < 3; k++)
        a.f[k] = dw2n_mul(a.f[k], factor);
#endif
    dw2n_store(out, &a);
}
static __inline__ void dw2n_vscale_xyzw(void *out, const void *source, float factor)
{
    dw2n_q a = dw2n_load(source);
#if __SIZEOF_POINTER__ == 8
    dw2n_q f = { { factor, factor, factor, factor } };
    dw2n_vec scaled = dw2n_row(&a) * dw2n_row(&f);
    __builtin_memcpy(&a, &scaled, sizeof a);
#else
    int k;
    for (k = 0; k < 4; k++)
        a.f[k] = dw2n_mul(a.f[k], factor);
#endif
    dw2n_store(out, &a);
}

/* ee_vdot3 (_readonly): (x x' + y y') + z z', each step rounded */
static __inline__ float dw2n_vdot3(const void *left, const void *right)
{
    dw2n_q a = dw2n_load(left), b = dw2n_load(right);
#if __SIZEOF_POINTER__ == 8
    dw2n_vec p = dw2n_row(&a) * dw2n_row(&b);
    return (p[0] + p[1]) + p[2];
#else
    float x = dw2n_mul(a.f[0], b.f[0]), y = dw2n_mul(a.f[1], b.f[1]), z = dw2n_mul(a.f[2], b.f[2]);
    return dw2n_add(dw2n_add(x, y), z);
#endif
}

/* ee_unit_matrix (_nomem): the identity, row 3 stored first */
static __inline__ void dw2n_unit_matrix(void *matrix)
{
    static const dw2n_q rows[4] = { { { 1.0f, 0.0f, 0.0f, 0.0f } }, { { 0.0f, 1.0f, 0.0f, 0.0f } },
                                    { { 0.0f, 0.0f, 1.0f, 0.0f } }, { { 0.0f, 0.0f, 0.0f, 1.0f } } };
    int k;
    for (k = 3; k >= 0; k--)
        dw2n_store((char *)matrix + 16 * k, &rows[k]);
}

/* ee_vu0_sqrt: VSQRT */
static __inline__ float dw2n_vu0_sqrt(float value) { return dw2n_sqrt_q(value); }

/* ee_fabs_mask: the sign bit cleared */
static __inline__ float dw2n_fabs_mask(float value) { return dw2n_float(dw2n_bits(value) & 0x7fffffffu); }

/* ee_div_s: the EE FPU's DIV.S (round toward zero, no denormals, no Inf/NaN; x / 0 the largest value) */
static __inline__ float dw2n_div_s(float numerator, float denominator) { return dw2n_div_q(numerator, denominator); }

/* ee_vu0_apply_matrix: m x v */
static __inline__ void dw2n_vu0_apply_matrix(void *out, const void *m, const void *v)
{
    dw2n_q rows[4], x = dw2n_load(v), r;
    int k;
    for (k = 0; k < 4; k++)
        rows[k] = dw2n_load((const char *)m + 16 * k);
    r = dw2n_xform(rows, &x);
    dw2n_store(out, &r);
}

/* ee_vu0_apply_matrix_trans: m x (row 3 of n) */
static __inline__ void dw2n_vu0_apply_matrix_trans(void *out, const void *m, const void *n)
{
    dw2n_q rows[4], x = dw2n_load((const char *)n + 48), r;
    int k;
    for (k = 0; k < 4; k++)
        rows[k] = dw2n_load((const char *)m + 16 * k);
    r = dw2n_xform(rows, &x);
    dw2n_store(out, &r);
}

/* ee_vu0_mul_matrix: row j of out = left x (row j of right) */
static __inline__ void dw2n_vu0_mul_matrix(void *out, const void *left, const void *right)
{
    dw2n_q l[4], r[4], o[4];
    int k;
    for (k = 0; k < 4; k++) {
        l[k] = dw2n_load((const char *)left + 16 * k);
        r[k] = dw2n_load((const char *)right + 16 * k);
    }
    for (k = 0; k < 4; k++)
        o[k] = dw2n_xform(l, &r[k]);
    for (k = 0; k < 4; k++)
        dw2n_store((char *)out + 16 * k, &o[k]);
}

/* ee_vu0_copy_matrix: four rows, each read and written in turn */
static __inline__ void dw2n_vu0_copy_matrix(void *dst, const void *src)
{
    int k;
    for (k = 0; k < 4; k++)
        dw2n_copy16((char *)dst + 16 * k, (const char *)src + 16 * k);
}

/* EE_COPY_MATRIX: 64 bytes, all read first; EE_COPY_MATRIX3_VF0ROW: three rows and (0, 0, 0, 1) */
static __inline__ void dw2n_copy_matrix(void *dst, const void *src)
{
    dw2n_q q[4];
    int k;
    for (k = 0; k < 4; k++)
        q[k] = dw2n_load((const char *)src + 16 * k);
    for (k = 0; k < 4; k++)
        dw2n_store((char *)dst + 16 * k, &q[k]);
}
static __inline__ void dw2n_copy_matrix3_vf0row(void *dst, const void *src)
{
    dw2n_q q[4];
    int k;
    for (k = 0; k < 3; k++)
        q[k] = dw2n_load((const char *)src + 16 * k);
    q[3].f[0] = q[3].f[1] = q[3].f[2] = 0.0f;
    q[3].f[3] = 1.0f;
    for (k = 0; k < 4; k++)
        dw2n_store((char *)dst + 16 * k, &q[k]);
}

/* ee_vu0_normalize3: xyz / |xyz| (Q = sqrt of the rounded sum, then 1 / Q, then the product), w 0 */
static __inline__ void dw2n_vu0_normalize3(void *out, const void *in)
{
    dw2n_q a = dw2n_load(in), r;
    float s = dw2n_add(dw2n_add(dw2n_mul(a.f[0], a.f[0]), dw2n_mul(a.f[1], a.f[1])), dw2n_mul(a.f[2], a.f[2]));
    float q = dw2n_div_q(1.0f, dw2n_add(0.0f, dw2n_sqrt_q(s)));
    int k;
    for (k = 0; k < 3; k++)
        r.f[k] = dw2n_mul(a.f[k], q);
    r.f[3] = 0.0f;
    dw2n_store(out, &r);
}

/* EE_VU0_XZ_BOUNDS5: (max x, min z, max z, min x) of five points */
static __inline__ void dw2n_xz_bounds5(void *out, const void *p0, const void *p1, const void *p2, const void *p3,
                                       const void *p4)
{
    dw2n_q p[5], r;
    int k;
    p[0] = dw2n_load(p0); p[1] = dw2n_load(p1); p[2] = dw2n_load(p2); p[3] = dw2n_load(p3); p[4] = dw2n_load(p4);
    {
        float hx = dw2n_max(p[0].f[0], p[1].f[0]), hz = dw2n_max(p[0].f[2], p[1].f[2]);
        float lx = dw2n_mini(p[0].f[0], p[1].f[0]), lz = dw2n_mini(p[0].f[2], p[1].f[2]);
        for (k = 2; k < 5; k++) {
            hx = dw2n_max(hx, p[k].f[0]); hz = dw2n_max(hz, p[k].f[2]);
            lx = dw2n_mini(lx, p[k].f[0]); lz = dw2n_mini(lz, p[k].f[2]);
        }
        r.f[0] = hx; r.f[1] = lz; r.f[2] = hz; r.f[3] = lx;
    }
    dw2n_store(out, &r);
}

/* EE_VU0_SCALE_CLAMP_FTOI0: ftoi0(clamp(in * k.x, 0, k.y)) */
static __inline__ int dw2n_ftoi0(float f)
{
    double x = dw2n_in(f);
    return x >= 2147483647.0 ? 2147483647 : x <= -2147483648.0 ? (int)0x80000000u : (int)x;
}
static __inline__ void dw2n_scale_clamp_ftoi0(void *out, const void *in, const void *kk)
{
    dw2n_q a = dw2n_load(in), k2 = dw2n_load(kk), r;
    int k;
    for (k = 0; k < 4; k++)
        r.i[k] = dw2n_ftoi0(dw2n_mini(dw2n_max(dw2n_mul(a.f[k], k2.f[0]), 0.0f), k2.f[1]));
    dw2n_store(out, &r);
}

/* EE_VU0_PROJECT_XYZ (_NM): vec.xyz = dir.xyz * (dir . vec) as MULA x, MADDA y, MADD z of dir by dir*vec */
static __inline__ void dw2n_project_xyz(const void *dir, void *vec)
{
    dw2n_q d = dw2n_load(dir), v = dw2n_load(vec), p;
    int k;
    for (k = 0; k < 3; k++)
        p.f[k] = dw2n_mul(d.f[k], v.f[k]);
    for (k = 0; k < 3; k++)
        v.f[k] = dw2n_madd(dw2n_madd(dw2n_mul(d.f[k], p.f[0]), d.f[k], p.f[1]), d.f[k], p.f[2]);
    dw2n_store(vec, &v);
}

/* EE_VU0_HALF_PROJECT_FLAG (_NM) and the store after it: vec less dir * (dir . vec) to *proj (VF5), vec as loaded
   to *keep (VF2); the result is the MAC flags of the dot product's last sum (lane x: 8 zero, 0x80 negative) */
static __inline__ unsigned int dw2n_half_project_flag(dw2n_q *proj, dw2n_q *keep, const void *dir, const void *vec)
{
    dw2n_q d = dw2n_load(dir), v = dw2n_load(vec), p, r = v;
    float acc[3], dot;
    int k;
    for (k = 0; k < 3; k++)
        p.f[k] = dw2n_mul(d.f[k], v.f[k]);
    for (k = 0; k < 3; k++) {
        acc[k] = dw2n_add(v.f[k], 0.0f);
        acc[k] = dw2n_out(dw2n_in(acc[k]) - (double)dw2n_mul(d.f[k], p.f[0]));
        acc[k] = dw2n_out(dw2n_in(acc[k]) - (double)dw2n_mul(d.f[k], p.f[1]));
        r.f[k] = dw2n_out(dw2n_in(acc[k]) - (double)dw2n_mul(d.f[k], p.f[2]));
    }
    dot = dw2n_add(dw2n_add(p.f[0], p.f[2]), p.f[1]);
    *proj = r;
    *keep = v;
    return (dot == 0.0f ? 8u : 0u) | ((dw2n_bits(dot) & 0x80000000u) ? 0x80u : 0u);
}

/* ee_vu0_dist3d / ee_vu0_dist2d: |b - a| over xyz or xz. The replay moves lanes by multiplying with VF31.x, which
   only EE_VU0_INIT_REGS writes (1.0; the trace builds record no other writer before a read) */
static __inline__ float dw2n_dist3d(const void *a, const void *b)
{
    dw2n_q p = dw2n_load(a), q = dw2n_load(b);
    float dx = dw2n_sub(q.f[0], p.f[0]), dy = dw2n_sub(q.f[1], p.f[1]), dz = dw2n_sub(q.f[2], p.f[2]);
    float acc = dw2n_mul(dx, dx);
    acc = dw2n_madd(acc, dw2n_mul(1.0f, dy), dy);
    return dw2n_sqrt_q(dw2n_madd(acc, dw2n_mul(1.0f, dz), dz));
}
static __inline__ float dw2n_dist2d(const void *a, const void *b)
{
    dw2n_q p = dw2n_load(a), q = dw2n_load(b);
    float dx = dw2n_sub(q.f[0], p.f[0]), dz = dw2n_sub(q.f[2], p.f[2]);
    return dw2n_sqrt_q(dw2n_madd(dw2n_mul(dx, dx), dw2n_mul(1.0f, dz), dz));
}

/* ------------------------------------------------------------------ the cloth normals (CClothObj::CalcNormalVector)

   EE_VU0_NORMAL_PIPE_INIT / _STEP / _DRAIN: a software pipeline three steps deep. A step takes the edges of
   its quad (VF5, VF6), the cross product of the edges one step back (VF7, kept in VF10, then VF11), the
   squared length summed over two steps (VF8, VF9) and its reciprocal root (Q), and stores the normal of the
   quad three steps back (VF12, w 0). The first three stores land in the caller's dummy. */
typedef struct dw2n_normal_pipe {
    dw2n_q e5, e6, sq, n10, n11;
    float q;
} dw2n_normal_pipe;

static __inline__ void dw2n_normal_pipe_init(dw2n_normal_pipe *s)
{
    __builtin_memset(s, 0, sizeof *s);
}

/* VRSQRT Q, vf0.w, ft: 1 / sqrt |t|; 1 / 0 the largest value with the sign of t */
static __inline__ float dw2n_rsqrt_one(float t)
{
    double v = dw2n_in(t), r;
    if (v < 0)
        v = -v;
    r = __builtin_sqrt(v);
    if (r == 0.0)
        return dw2n_float((dw2n_bits(t) & 0x80000000u) | 0x7f7fffffu);
    return dw2n_out(1.0 / (double)dw2n_out(r));
}

/* one step; p0 null for a drain step (no new quad) */
static __inline__ void dw2n_normal_pipe_step(dw2n_normal_pipe *s, void *out, const void *p0, const void *p1,
                                             const void *p2, const void *p3)
{
    float acc[3], sum;
    dw2n_q n7, o;
    int k;
    acc[0] = dw2n_mul(s->e6.f[1], s->e5.f[2]);
    acc[1] = dw2n_mul(s->e6.f[2], s->e5.f[0]);
    acc[2] = dw2n_mul(s->e6.f[0], s->e5.f[1]);
    n7.f[0] = dw2n_out(dw2n_in(acc[0]) - (double)dw2n_mul(s->e5.f[1], s->e6.f[2]));
    n7.f[1] = dw2n_out(dw2n_in(acc[1]) - (double)dw2n_mul(s->e5.f[2], s->e6.f[0]));
    n7.f[2] = dw2n_out(dw2n_in(acc[2]) - (double)dw2n_mul(s->e5.f[0], s->e6.f[1]));
    sum = dw2n_add(s->sq.f[0], s->sq.f[2]);
    for (k = 0; k < 3; k++)
        o.f[k] = dw2n_mul(s->n11.f[k], s->q);
    o.f[3] = 0.0f;
    if (p0) {
        dw2n_q a = dw2n_load(p0), b = dw2n_load(p1);
        for (k = 0; k < 4; k++)
            s->e5.f[k] = dw2n_sub(b.f[k], a.f[k]);
    }
    for (k = 0; k < 3; k++)
        s->sq.f[k] = dw2n_mul(n7.f[k], n7.f[k]);
    s->q = dw2n_rsqrt_one(sum);
    for (k = 0; k < 3; k++)
        s->n11.f[k] = s->n10.f[k];
    if (p0) {
        dw2n_q c = dw2n_load(p2), d = dw2n_load(p3);
        for (k = 0; k < 4; k++)
            s->e6.f[k] = dw2n_sub(d.f[k], c.f[k]);
    }
    for (k = 0; k < 3; k++)
        s->n10.f[k] = n7.f[k];
    dw2n_store(out, &o);
    s->sq.f[0] = dw2n_add(s->sq.f[0], s->sq.f[1]);
}

/* ------------------------------------------------------------------ the stage clip (037_stageclp)

   set_mat2vu0reg loads GsWCMATRIX1/2 once a frame (VF1-VF4, VF5-VF8) for the clip tests that follow in other
   functions; vu0_getBoundingBoxVec's corners (VF9-VF16) feed the box test right after it. Those values are kept
   here in C (port/src/runtime.c defines the storage). */
typedef struct dw2n_clip_state {
    dw2n_q wc[8];          /* rows of GsWCMATRIX1, then GsWCMATRIX2 */
    dw2n_q corner[8];      /* the box's corners in the order the test reads them (VF9-VF16) */
} dw2n_clip_state;
extern dw2n_clip_state dw2n_clip;

/* VCLIPw.xyz: x > |w| 1, x < -|w| 2, y 4 and 8, z 16 and 32 */
static __inline__ unsigned int dw2n_clipw(const dw2n_q *p, float w)
{
#if __SIZEOF_POINTER__ == 8
    /* Expand the positive and negative XYZ masks into alternating VU bits.
       The input row and the separate W operand can contain packed data. */
    static const unsigned char spread[8] = { 0, 1, 4, 5, 16, 17, 20, 21 };
    unsigned int mag = dw2n_bits(w) & 0x7fffffffu;
    float limit = dw2n_float(mag < 0x7f800000u ? mag : 0x7f7fffffu);
    dw2n_vec v = dw2n_row(p), a = { limit, limit, limit, limit };
    int pos = __builtin_ia32_movmskps((dw2n_vec)(v > a));
    int neg = __builtin_ia32_movmskps((dw2n_vec)(v < -a));
    return spread[pos & 7] | (spread[neg & 7] << 1);
#else
    double ww = dw2n_in(w), x = dw2n_in(p->f[0]), y = dw2n_in(p->f[1]), z = dw2n_in(p->f[2]);
    unsigned int f = 0;
    if (ww < 0)
        ww = -ww;
    if (x > ww) f |= 1;
    if (x < -ww) f |= 2;
    if (y > ww) f |= 4;
    if (y < -ww) f |= 8;
    if (z > ww) f |= 16;
    if (z < -ww) f |= 32;
    return f;
#endif
}

/* ee_vu0_load_wc_matrices */
static __inline__ void dw2n_load_wc_matrices(const void *m1, const void *m2)
{
    int k;
    for (k = 0; k < 4; k++) {
        dw2n_clip.wc[k] = dw2n_load((const char *)m1 + 16 * k);
        dw2n_clip.wc[4 + k] = dw2n_load((const char *)m2 + 16 * k);
    }
}

/* ee_vu0_clip2_wcm1/2: the clip flags of a, then of b, against matrix 1 or 2 (12 bits: the callers keep only
   these; the replay's CLIP register also holds older tests above them) */
static __inline__ int dw2n_clip2(int which, const void *a, const void *b)
{
    dw2n_q pa = dw2n_load(a), pb = dw2n_load(b), ra, rb;
    ra = dw2n_xform(&dw2n_clip.wc[4 * which], &pa);
    rb = dw2n_xform(&dw2n_clip.wc[4 * which], &pb);
    return (int)(dw2n_clipw(&ra, ra.f[3]) << 6 | dw2n_clipw(&rb, rb.f[3]));
}

/* ee_vu0_bbox_corners: the eight corners of the box lo..hi */
static __inline__ void dw2n_bbox_corners(const void *lo, const void *hi)
{
    static const unsigned char pick[8] = { 0, 1, 5, 4, 2, 3, 7, 6 };   /* bit 0 x, 1 y, 2 z from hi */
    dw2n_q l = dw2n_load(lo), h = dw2n_load(hi);
    int k, lane;
    for (k = 0; k < 8; k++)
        for (lane = 0; lane < 3; lane++)
            dw2n_clip.corner[k].f[lane] = (pick[k] >> lane) & 1 ? h.f[lane] : l.f[lane];
}

/* ee_vu0_clip_bbox8_wcm1/2: the flags of corners 0-3, then of 4-7 (24 bits each) */
static __inline__ void dw2n_clip_bbox8(int which, int *first, int *second)
{
    const dw2n_q *m = &dw2n_clip.wc[4 * which];
    unsigned int f[2] = { 0, 0 };
    int k, lane;
    for (k = 0; k < 8; k++) {
        dw2n_q r;
        const dw2n_q *c = &dw2n_clip.corner[k];
#if __SIZEOF_POINTER__ == 8
        dw2n_q point = *c;
        point.f[3] = 1.0f;
        r = dw2n_xform(m, &point);
#else
        for (lane = 0; lane < 4; lane++) {
            float acc = dw2n_mul(m[0].f[lane], c->f[0]);
            acc = dw2n_madd(acc, m[1].f[lane], c->f[1]);
            acc = dw2n_madd(acc, m[2].f[lane], c->f[2]);
            r.f[lane] = dw2n_madd(acc, m[3].f[lane], 1.0f);
        }
#endif
        f[k >> 2] = f[k >> 2] << 6 | dw2n_clipw(&r, r.f[3]);
    }
    *first = (int)f[0];
    *second = (int)f[1];
}

/* ------------------------------------------------------------------ the resident VU0 program (port/src/native_vu0.c)

   SIN, COS, SIN_COS, ATAN2, ROTZYX(_TRANS) and ROT_MATRIX_X/Y/Z as functions of their arguments, with
   init_vu0_regs's constants as a table. */
float dw2m_sin(float angle);
float dw2m_cos(float angle);
void dw2m_sincos(float angle, float *sine, float *cosine);
float dw2m_atan2(float y, float x);
void dw2m_rotzyx(void *matrix, const void *angles);
void dw2m_rotzyx_trans(void *matrix, const void *angles, const void *translation);
void dw2m_rot_axis(int axis, void *dst, const void *src, float angle);
/* EE_VU0_INIT_REGS: the rows init_vu0_regs hands over, checked against the table (logged once if they differ) */
void dw2m_init_regs(const void *sc, const void *cc, const void *m1, const void *at, const void *pi2, const void *pi,
                    const void *mpi, const void *hpi);
/* ee_vu0_store_vumem(_viadd): a quadword into VU0 data memory at a quadword address; 0x400-0x43f are VU1's
   registers (VF00-VF31, then VI00-VI31), where the game turns the models' fog off (port/src/native_stage.c keeps
   what is stored there) */
void dw2m_vumem_store(const void *vec, unsigned int qw);
/* a VU0 control or register access of the SDK's device code (sceDevVu0*, sceVu0MemReadQ/WriteQ, sceGsSyncPath):
   there is no VU0 on the PC; logged, reads 0 */
unsigned int dw2m_cop2_gone(const char *what);

/* EE_VU0_STORE_VUMEM's address: VFTOI0 of the float, VMTIR's low 16 bits */
static __inline__ unsigned int dw2n_vumem_qw(float addr) { return (unsigned int)dw2n_ftoi0(addr) & 0xffffu; }

/* ------------------------------------------------------------------ the EE kernel (port/src/runtime.c)

   Not VU0: the interrupt and status operations of the SDK's kernel code, as the PC runtime has them. */
int dw2_ee_syscall(int number);
unsigned int dw2_ee_status(void);
void dw2_ee_di(void);
void dw2_ee_ei(void);

/* ------------------------------------------------------------------ the cloth (EulerClothObj.cpp, ClothObj.cpp)

   What the cloth's VU0 blocks pass to one another through registers, by name:
   - dw2n_collision: the matrices CCollisionObject::vu0LoadMatrix (EE_VU0_LOAD_MATRIX_BLOCK19) loads into
     VF10-VF28 for CCylinderCollisionObject::CollideWithParticle, which runs for every particle after it.
   - dw2n_cloth: lane w of VF4 and VF7, which the blocks leave and later blocks store without computing:
     EE_VU0_EULER_GLOBAL_FORCE stores VF4 whole (its w is the force's w) after computing only .xyz, and
     EE_VU0_EULER_SPRING stores VF7 whole into its scratch. A DW2_VU0TRACE run of the attract opening (the cloth)
     saw VF4.w written for GLOBAL_FORCE only by EE_VU0_EULER_SPRING (the second velocity's w) and
     EE_VU0_COLLISION_PROJECT_FLAGS (the previous projection's w), VF7.w for SPRING only by SPRING itself,
     EE_VU0_COLLISION_LERP and COLLISION_PROJECT_FLAGS: those are the writers here.
   Within CollideWithParticle the registers one block leaves for the next (VF2-VF5, VF7) are the members of the
   caller's local `dw2n_cyl_state` (PC branch of that unit). */
typedef struct dw2n_collision_state {
    dw2n_q m[19];          /* VF10-VF28: current inverse, current world, previous inverse, previous world, normal */
} dw2n_collision_state;
extern dw2n_collision_state dw2n_collision;
typedef struct dw2n_cloth_carry {
    float vf4w, vf7w;
} dw2n_cloth_carry;
extern dw2n_cloth_carry dw2n_cloth;
typedef struct dw2n_cyl {
    dw2n_q v2, v3, v4, v5, v7;
} dw2n_cyl;

static __inline__ float dw2n_msub(float acc, float a, float b) { return dw2n_out(dw2n_in(acc) - (double)dw2n_mul(a, b)); }

/* VRSQRT Q, s, t: s / sqrt |t|; s / 0 the largest value with the sign of s ^ t, 0 / 0 a zero of that sign */
static __inline__ float dw2n_rsqrt(float s, float t)
{
    double a = dw2n_in(s), b = dw2n_in(t), r;
    unsigned int sign = (dw2n_bits(s) ^ dw2n_bits(t)) & 0x80000000u;
    if (b < 0)
        b = -b;
    r = __builtin_sqrt(b);
    if (r == 0.0)
        return dw2n_float(a == 0.0 ? sign : (sign | 0x7f7fffffu));
    return dw2n_out(a / (double)dw2n_out(r));
}

/* acc chain rows[0] * v.x + rows[1] * v.y + rows[2] * v.z + rows[3] * w, lanes of mask (8 x .. 1 w) */
static __inline__ dw2n_q dw2n_chain(const dw2n_q *rows, float x, float y, float z, float w)
{
    dw2n_q r;
    int k;
    for (k = 0; k < 4; k++) {
        float acc = dw2n_mul(rows[0].f[k], x);
        acc = dw2n_madd(acc, rows[1].f[k], y);
        acc = dw2n_madd(acc, rows[2].f[k], z);
        r.f[k] = dw2n_madd(acc, rows[3].f[k], w);
    }
    return r;
}

/* EE_VU0_LOAD_MATRIX_BLOCK19 */
static __inline__ void dw2n_load_matrix_block19(const void *m0, const void *m1, const void *m2, const void *m3,
                                                const void *m4)
{
    const void *base[5] = { m0, m1, m2, m3, m4 };
    int k;
    for (k = 0; k < 19; k++)
        dw2n_collision.m[k] = dw2n_load((const char *)base[k >> 2] + 16 * (k & 3));
}

/* EE_VU0_COLLISION_PROJECT_FLAGS: position through the previous inverse (VF18-21) and position + velocity through
   the current one (VF10-13), both stored, their difference stored; the clip flags of the first (bits 6-11, as
   *prev) and of the second (bits 0-5, as *cur) against w 1 */
static __inline__ void dw2n_collision_project_flags(dw2n_cyl *s, unsigned int *prev, unsigned int *cur,
                                                    const void *position, const void *velocity, void *previous,
                                                    void *current, void *delta)
{
    const dw2n_q *m = dw2n_collision.m;
    dw2n_q v1 = dw2n_load(position), v8, v6;
    int k;
    s->v2 = dw2n_load(velocity);
    for (k = 0; k < 3; k++)
        v8.f[k] = dw2n_add(v1.f[k], s->v2.f[k]);
    s->v4 = dw2n_chain(&m[8], v1.f[0], v1.f[1], v1.f[2], 1.0f);
    s->v5 = dw2n_chain(&m[0], v8.f[0], v8.f[1], v8.f[2], 1.0f);
    dw2n_store(previous, &s->v4);
    for (k = 0; k < 4; k++)
        v6.f[k] = dw2n_sub(s->v4.f[k], s->v5.f[k]);
    dw2n_store(current, &s->v5);
    s->v7 = s->v5;
    dw2n_store(delta, &v6);
    *prev = dw2n_clipw(&s->v4, 1.0f) << 6;
    *cur = dw2n_clipw(&s->v5, 1.0f);
    dw2n_cloth.vf4w = s->v4.f[3];
    dw2n_cloth.vf7w = s->v7.f[3];
}

/* EE_VU0_CYLINDER_RADIAL_PROJECT: contact.yz = VF5.yz * scale (x, w as VF7 has them); the normal's x and w 0 */
static __inline__ void dw2n_cylinder_radial_project(dw2n_cyl *s, void *contact, float scale)
{
    s->v7.f[1] = dw2n_mul(s->v5.f[1], scale);
    s->v7.f[2] = dw2n_mul(s->v5.f[2], scale);
    s->v3.f[0] = 0.0f;
    s->v3.f[3] = 0.0f;
    dw2n_store(contact, &s->v7);
}
/* EE_VU0_CYLINDER_NEGATIVE_CAP: VF7.x = 0 - 1; the normal VF0 - VF0.w = (-1, -1, -1, 0) */
static __inline__ void dw2n_cylinder_negative_cap(dw2n_cyl *s)
{
    int k;
    s->v7.f[0] = dw2n_sub(0.0f, 1.0f);
    for (k = 0; k < 4; k++)
        s->v3.f[k] = dw2n_sub(k == 3 ? 1.0f : 0.0f, 1.0f);
}
/* EE_VU0_CYLINDER_POSITIVE_CAP: VF7.x = 0 + 1; the normal loaded */
static __inline__ void dw2n_cylinder_positive_cap(dw2n_cyl *s, const void *normal)
{
    s->v7.f[0] = dw2n_add(0.0f, 1.0f);
    s->v3 = dw2n_load(normal);
}
/* EE_VU0_COLLISION_LERP: VF7 = VF4 * t + VF5 * complement */
static __inline__ void dw2n_collision_lerp(dw2n_cyl *s, float t, float complement)
{
    int k;
    for (k = 0; k < 4; k++)
        s->v7.f[k] = dw2n_madd(dw2n_mul(s->v4.f[k], t), s->v5.f[k], complement);
    dw2n_cloth.vf7w = s->v7.f[3];
}
/* EE_VU0_CYLINDER_RADIAL_CANDIDATE: the normal's x and w 0; contact = VF7 */
static __inline__ void dw2n_cylinder_radial_candidate(dw2n_cyl *s, void *contact)
{
    s->v3.f[0] = 0.0f;
    s->v3.f[3] = 0.0f;
    dw2n_store(contact, &s->v7);
}
/* EE_VU0_COLLISION_LOAD_NORMAL */
static __inline__ void dw2n_collision_load_normal(dw2n_cyl *s, const void *normal) { s->v3 = dw2n_load(normal); }
/* EE_VU0_CYLINDER_RADIAL_NORMAL: the normal's yz = contact.yz * scale */
static __inline__ void dw2n_cylinder_radial_normal(dw2n_cyl *s, float scale)
{
    s->v3.f[1] = dw2n_mul(s->v7.f[1], scale);
    s->v3.f[2] = dw2n_mul(s->v7.f[2], scale);
}
/* EE_VU0_COLLISION_RESPONSE: the contact through the current and previous world matrices (their difference the
   collider's motion), the normal through VF26-28; position = the contact in the previous world, normal stored,
   velocity = motion + damping * (velocity - motion) less its component along the normal */
static __inline__ void dw2n_collision_response(dw2n_cyl *s, void *position, void *velocity, void *normal,
                                               float damping)
{
    const dw2n_q *m = dw2n_collision.m;
    dw2n_q v9 = dw2n_load(velocity), v8, v1, n;
    float acc[3];
    int k;
    v8 = dw2n_chain(&m[4], s->v7.f[0], s->v7.f[1], s->v7.f[2], 1.0f);
    v1 = dw2n_chain(&m[12], s->v7.f[0], s->v7.f[1], s->v7.f[2], 1.0f);
    for (k = 0; k < 3; k++)
        s->v2.f[k] = dw2n_sub(v8.f[k], v1.f[k]);
    n = s->v3;
    for (k = 0; k < 3; k++) {
        float a = dw2n_mul(m[16].f[k], n.f[0]);
        a = dw2n_madd(a, m[17].f[k], n.f[1]);
        s->v3.f[k] = dw2n_madd(a, m[18].f[k], n.f[2]);
    }
    for (k = 0; k < 3; k++)
        v9.f[k] = dw2n_sub(v9.f[k], s->v2.f[k]);
    dw2n_store(position, &v1);
    dw2n_store(normal, &s->v3);
    for (k = 0; k < 3; k++)
        v9.f[k] = dw2n_mul(v9.f[k], damping);
    for (k = 0; k < 3; k++)
        v8.f[k] = dw2n_mul(v9.f[k], s->v3.f[k]);
    for (k = 0; k < 3; k++) {
        acc[k] = dw2n_add(s->v2.f[k], v9.f[k]);
        acc[k] = dw2n_msub(acc[k], s->v3.f[k], v8.f[0]);
        acc[k] = dw2n_msub(acc[k], s->v3.f[k], v8.f[1]);
        s->v2.f[k] = dw2n_msub(acc[k], s->v3.f[k], v8.f[2]);
    }
    dw2n_store(velocity, &s->v2);
}

/* EE_VU0_EULER_GLOBAL_FORCE: force[i].xyz = gravity + coef.y (wind - position[i]) + velocity[i] coef.x
   (velocity[i] . (wind - position[i])), i < count (count 0 runs 2^32 times, as the block does); force[i].w is the VF4.w
   the cloth's blocks left (dw2n_cloth) */
static __inline__ void dw2n_euler_global_force(void *force, const void *position, const void *velocity,
                                               unsigned int count, const void *gravity, const void *wind,
                                               const void *coef)
{
    dw2n_q g = dw2n_load(gravity), w = dw2n_load(wind), c = dw2n_load(coef);
    char *fo = (char *)force;
    const char *po = (const char *)position, *ve = (const char *)velocity;
    do {
        dw2n_q p = dw2n_load(po), v = dw2n_load(ve), d, s7, s6, f4;
        int k;
        count--;
        for (k = 0; k < 3; k++) {
            d.f[k] = dw2n_sub(w.f[k], p.f[k]);
            s7.f[k] = dw2n_mul(v.f[k], c.f[0]);
        }
        for (k = 0; k < 3; k++)
            s6.f[k] = dw2n_mul(v.f[k], d.f[k]);
        for (k = 0; k < 3; k++) {
            float acc = dw2n_mul(g.f[k], 1.0f);
            acc = dw2n_madd(acc, d.f[k], c.f[1]);
            acc = dw2n_madd(acc, s7.f[k], s6.f[0]);
            acc = dw2n_madd(acc, s7.f[k], s6.f[1]);
            f4.f[k] = dw2n_madd(acc, s7.f[k], s6.f[2]);
        }
        f4.f[3] = dw2n_cloth.vf4w;
        dw2n_store(fo, &f4);
        po += 16;
        ve += 16;
        fo += 16;
    } while (count != 0);
}

/* EE_VU0_EULER_SPRING: d = pos1 - pos0, dv = vel1 - vel0, coef = (-rest length, stiffness, damping, -1);
   F.xyz = stiffness d + damping d (d . dv) / |d|^2 + d (d . d)... in the block's order: Q = coef.x / sqrt(d . d),
   1 / (d . d) by the EE's DIV.S through coef[0]; force0.xyz += F, force1.xyz -= F. coef is the scratch the block
   stores VF7 to (w the VF7.w the cloth's blocks left) */
static __inline__ void dw2n_euler_spring(const void *pos0, const void *pos1, const void *vel0, const void *vel1,
                                         void *coef, void *force0, void *force1, float one)
{
    dw2n_q p0 = dw2n_load(pos0), p1 = dw2n_load(pos1), u0 = dw2n_load(vel0), u1 = dw2n_load(vel1), c, d, dv;
    dw2n_q s7, s8, s10, s11, f0, f1;
    float acc[3], q;
    int k;
    for (k = 0; k < 4; k++)
        d.f[k] = dw2n_sub(p1.f[k], p0.f[k]);
    c = dw2n_load(coef);
    for (k = 0; k < 4; k++)
        dv.f[k] = dw2n_sub(u1.f[k], u0.f[k]);
    for (k = 0; k < 3; k++) {
        s7.f[k] = dw2n_mul(d.f[k], d.f[k]);
        s8.f[k] = dw2n_mul(d.f[k], dv.f[k]);
        s10.f[k] = dw2n_mul(d.f[k], c.f[2]);
    }
    s7.f[0] = dw2n_add(s7.f[0], s7.f[1]);
    for (k = 0; k < 3; k++) {
        float a = dw2n_mul(s10.f[k], s8.f[0]);
        a = dw2n_madd(a, s10.f[k], s8.f[1]);
        s10.f[k] = dw2n_madd(a, s10.f[k], s8.f[2]);
    }
    s7.f[0] = dw2n_add(s7.f[0], s7.f[2]);
    for (k = 0; k < 3; k++) {
        acc[k] = dw2n_mul(d.f[k], c.f[1]);
        s11.f[k] = dw2n_mul(d.f[k], c.f[1]);
    }
    q = dw2n_rsqrt(c.f[0], s7.f[0]);
    s7.f[3] = dw2n_cloth.vf7w;
    dw2n_store(coef, &s7);
    {
        float dd, qq;
        __builtin_memcpy(&dd, coef, 4);
        qq = dw2n_div_s(one, dd);
        __builtin_memcpy(coef, &qq, 4);
    }
    s7 = dw2n_load(coef);
    for (k = 0; k < 3; k++) {
        acc[k] = dw2n_madd(acc[k], s10.f[k], s7.f[0]);
        s11.f[k] = dw2n_madd(acc[k], s11.f[k], q);
    }
    f0 = dw2n_load(force0);
    f1 = dw2n_load(force1);
    for (k = 0; k < 3; k++) {
        f0.f[k] = dw2n_add(f0.f[k], s11.f[k]);
        f1.f[k] = dw2n_sub(f1.f[k], s11.f[k]);
    }
    dw2n_store(force0, &f0);
    dw2n_store(force1, &f1);
    dw2n_cloth.vf4w = u1.f[3];
    dw2n_cloth.vf7w = s7.f[3];
}

/* ------------------------------------------------------------------ the opening's core shader (166_CoreShader)

   The PC branches of CS::sceVu0ViewVolumeClip, CS::ClipCheck and CS::InterpolateNode and of CVector3N::MulAdd
   (165_NdimGeometry) were whole-function VU0 blocks; these are their PC forms. */

/* VCLIP of a node's position against its own w, then the other's: 12 bits (the first in bits 6-11). The CLIP
   register also kept older tests above them; ScissorTriangle, the one caller, masks with a plane's mask, and the
   planes (g_scissorPlane) are never set: its loop never runs. */
static __inline__ int dw2n_clip_check(const void *a, const void *b)
{
    dw2n_q pa = dw2n_load((const char *)a + 32), pb = dw2n_load((const char *)b + 32);
    return (int)(dw2n_clipw(&pa, pa.f[3]) << 6 | dw2n_clipw(&pb, pb.f[3]));
}

/* out = m v, its clip flags against its w (6 bits: RenderTriangleScissor, the caller, keeps 0x3f) */
static __inline__ int dw2n_view_volume_clip(float *out, const float (*m)[4], const float *v)
{
    dw2n_q rows[4], x = dw2n_load(v), r;
    int k;
    for (k = 0; k < 4; k++)
        rows[k] = dw2n_load(m[k]);
    r = dw2n_xform(rows, &x);
    dw2n_store(out, &r);
    return (int)dw2n_clipw(&r, r.f[3]);
}

/* the point between two nodes where the |difference| of their positions from their own w (rotated left `rot`
   words) puts the edge: out = a + (b - a) |d_a.x| / (d_a + d_b).x, for the position, the st and the colour */
static __inline__ void dw2n_interpolate_node(void *out, const void *a, const void *b, float t, int rot)
{
    const char *pa = (const char *)a, *pb = (const char *)b;
    dw2n_q a10 = dw2n_load(pa + 32), b11 = dw2n_load(pb + 32), a23 = dw2n_load(pa), a24 = dw2n_load(pa + 16);
    dw2n_q d15, d27 = dw2n_load(pb), d28 = dw2n_load(pb + 16), s16, s17, o;
    float w12, w13, sum, q, f;
    int k;
    for (k = 0; k < 4; k++) {
        d15.f[k] = dw2n_sub(b11.f[k], a10.f[k]);
        d27.f[k] = dw2n_sub(d27.f[k], a23.f[k]);
        d28.f[k] = dw2n_sub(d28.f[k], a24.f[k]);
    }
    w12 = dw2n_mul(a10.f[3], t);
    w13 = dw2n_mul(b11.f[3], t);
    for (k = 0; k < 4; k++) {
        s16.f[k] = dw2n_fabs_mask(dw2n_sub(a10.f[k], w12));
        s17.f[k] = dw2n_fabs_mask(dw2n_sub(b11.f[k], w13));
    }
    while (rot != 0) {                          /* PROT3W: words (1, 2, 0, 3) */
        dw2n_q r16 = s16, r17 = s17;
        s16.u[0] = r16.u[1]; s16.u[1] = r16.u[2]; s16.u[2] = r16.u[0];
        s17.u[0] = r17.u[1]; s17.u[1] = r17.u[2]; s17.u[2] = r17.u[0];
        rot--;
    }
    sum = dw2n_add(s17.f[0], s16.f[0]);
    q = dw2n_div_q(s16.f[0], sum);
    f = dw2n_fabs_mask(dw2n_add(0.0f, q));
    for (k = 0; k < 4; k++) {
        float p = dw2n_add(a10.f[k], dw2n_mul(d15.f[k], f));
        d27.f[k] = dw2n_add(dw2n_mul(d27.f[k], f), a23.f[k]);
        d28.f[k] = dw2n_add(dw2n_mul(d28.f[k], f), a24.f[k]);
        o.f[k] = p;
    }
    dw2n_store((char *)out, &d27);
    dw2n_store((char *)out + 16, &d28);
    dw2n_store((char *)out + 32, &o);
}

/* CVector3N::MulAdd: this[i].xyz = (this[i] + 0) + other[i] * scale over count vectors (a count below 2, 0 too,
   does one, keeping w; from two on, each w becomes 1: the block's VF3 starts as VF0) */
static __inline__ void dw2n_vector3n_muladd(void *self, float scale, const void *other)
{
    unsigned int count = *(unsigned int *)((char *)self + 2 * sizeof(void *)), i; /* after the data and end pointers */
    char *p = *(char **)self;
    const char *q = *(char *const *)other;
    if (count < 2) {
        dw2n_q a = dw2n_load(p), b = dw2n_load(q);
        int k;
        for (k = 0; k < 3; k++)
            a.f[k] = dw2n_madd(dw2n_add(a.f[k], 0.0f), b.f[k], scale);
        dw2n_store(p, &a);
        return;
    }
    for (i = 0; i < count; i++) {
        dw2n_q a = dw2n_load(p + 16 * i), b = dw2n_load(q + 16 * i), r;
        int k;
        for (k = 0; k < 3; k++)
            r.f[k] = dw2n_madd(dw2n_add(a.f[k], 0.0f), b.f[k], scale);
        r.f[3] = 1.0f;
        dw2n_store(p + 16 * i, &r);
    }
}

#ifndef DW2_EE_NATIVE_IMPL_ONLY
/* ------------------------------------------------------------------ the primitives' names */

typedef unsigned int ee_u128 __attribute__((mode(TI)));

#define ee_copy16 dw2n_copy16
#define ee_copy16_nomem dw2n_copy16
#define ee_copy16_split dw2n_copy16
#define ee_vsub_xyzw dw2n_vsub_xyzw
#define ee_vadd_xyzw dw2n_vadd_xyzw
#define ee_vadd_xyzw_nomem dw2n_vadd_xyzw
#define ee_vadd_inplace_xyzw_wait(destination, addend) dw2n_vadd_xyzw(destination, destination, addend)
#define ee_vadd_clamp02 dw2n_vadd_clamp02
#define ee_vscale_xyz dw2n_vscale_xyz
#define ee_vscale_xyzw dw2n_vscale_xyzw
#define ee_vdot3 dw2n_vdot3
#define ee_vdot3_readonly dw2n_vdot3
#define ee_unit_matrix dw2n_unit_matrix
#define ee_unit_matrix_nomem dw2n_unit_matrix
#define ee_vu0_sqrt dw2n_vu0_sqrt
#define ee_fabs_mask dw2n_fabs_mask
#define ee_div_s dw2n_div_s
#define ee_vu0_apply_matrix dw2n_vu0_apply_matrix
#define ee_vu0_apply_matrix_trans dw2n_vu0_apply_matrix_trans
#define ee_vu0_mul_matrix dw2n_vu0_mul_matrix
#define ee_vu0_copy_matrix dw2n_vu0_copy_matrix
#define ee_vu0_normalize3 dw2n_vu0_normalize3
#define ee_vu0_load_wc_matrices dw2n_load_wc_matrices
#define ee_vu0_dist3d dw2n_dist3d
#define ee_vu0_dist2d dw2n_dist2d
#define ee_vu0_clip2_wcm1(a, b) dw2n_clip2(0, a, b)
#define ee_vu0_clip2_wcm2(a, b) dw2n_clip2(1, a, b)
#define ee_vu0_bbox_corners dw2n_bbox_corners
#define ee_vu0_clip_bbox8_wcm1(first, second) dw2n_clip_bbox8(0, first, second)
#define ee_vu0_clip_bbox8_wcm2(first, second) dw2n_clip_bbox8(1, first, second)

/* the resident program's calls */
static __inline__ float ee_vu0_sin(float angle) { return dw2m_sin(angle); }
static __inline__ float ee_vu0_sin_nomem(float angle) { return dw2m_sin(angle); }
static __inline__ float ee_vu0_cos(float angle) { return dw2m_cos(angle); }
static __inline__ void ee_vu0_sincos(float angle, float *sine, float *cosine) { dw2m_sincos(angle, sine, cosine); }
static __inline__ void ee_vu0_sincos_nomem(float angle, float *sine, float *cosine) { dw2m_sincos(angle, sine, cosine); }
static __inline__ float ee_vu0_atan2(float y, float x) { return dw2m_atan2(y, x); }
static __inline__ void ee_vu0_rotzyx(void *matrix, const void *angles) { dw2m_rotzyx(matrix, angles); }
static __inline__ void ee_vu0_rotzyx_trans(void *matrix, const void *angles, const void *translation)
{
    dw2m_rotzyx_trans(matrix, angles, translation);
}
static __inline__ void ee_vu0_rot_matrix_x(void *dst, const void *src, float angle) { dw2m_rot_axis(0, dst, src, angle); }
static __inline__ void ee_vu0_rot_matrix_y(void *dst, const void *src, float angle) { dw2m_rot_axis(1, dst, src, angle); }
static __inline__ void ee_vu0_rot_matrix_z(void *dst, const void *src, float angle) { dw2m_rot_axis(2, dst, src, angle); }
#define EE_VU0_INIT_REGS(sc, cc, m1, at, pi2, pi, mpi, hpi) dw2m_init_regs(sc, cc, m1, at, pi2, pi, mpi, hpi)

/* VU0 data memory */
static __inline__ void ee_vu0_store_vumem(const void *vec, float addr) { dw2m_vumem_store(vec, dw2n_vumem_qw(addr)); }
static __inline__ void ee_vu0_store_vumem_viadd(const void *vec, float addr) { dw2m_vumem_store(vec, dw2n_vumem_qw(addr)); }

/* the statement forms */
#define EE_COPY16(destination, source) dw2n_copy16(destination, source)
#define EE_VSUB_XYZW(out, left, right) dw2n_vsub_xyzw(out, left, right)
#define EE_VADD_XYZW(out, left, right) dw2n_vadd_xyzw(out, left, right)
#define EE_COPY_MATRIX(dst, src) dw2n_copy_matrix(dst, src)
#define EE_COPY_MATRIX3_VF0ROW(dst, src) dw2n_copy_matrix3_vf0row(dst, src)
#define EE_VU0_LOAD_WC_MATRICES(m1, m2) dw2n_load_wc_matrices(m1, m2)
#define EE_VU0_XZ_BOUNDS5(out, p0, p1, p2, p3, p4) dw2n_xz_bounds5(out, p0, p1, p2, p3, p4)
#define EE_VU0_SCALE_CLAMP_FTOI0(out, in, k) dw2n_scale_clamp_ftoi0(out, in, k)
#define EE_VU0_PROJECT_XYZ(dir, vec) dw2n_project_xyz(dir, vec)
#define EE_VU0_PROJECT_XYZ_NM(dir, vec) dw2n_project_xyz(dir, vec)
/* EE_VU0_HALF_PROJECT_FLAG(_NM) with EE_SQC2_VF_NM, and EE_VU0_NORMAL_PIPE_*, pass registers from one statement to
   the next: their units' PC branches call dw2n_half_project_flag and dw2n_normal_pipe_* (no PC form here) */

/* the cloth */
#define EE_VU0_LOAD_MATRIX_BLOCK19(m0, m1, m2, m3, m4) dw2n_load_matrix_block19(m0, m1, m2, m3, m4)
#define EE_VU0_EULER_GLOBAL_FORCE(force, position, velocity, count, gravity, wind, coef) \
    dw2n_euler_global_force(force, position, velocity, (unsigned int)(count), gravity, wind, coef)
#define EE_VU0_EULER_SPRING(pos0, pos1, vel0, vel1, coef, force0, force1, one) \
    dw2n_euler_spring(pos0, pos1, vel0, vel1, coef, force0, force1, one)
/* the cylinder: the caller declares `dw2n_cyl dw2n_cyl_state;` (CollideWithParticle's PC branch) */
#define EE_VU0_COLLISION_PROJECT_FLAGS(prev_flags, cur_flags, position, velocity, previous, current, delta) \
    do { unsigned int dw2n_p_, dw2n_c_; \
         dw2n_collision_project_flags(&dw2n_cyl_state, &dw2n_p_, &dw2n_c_, position, velocity, previous, current, delta); \
         (prev_flags) = dw2n_p_; (cur_flags) = dw2n_c_; } while (0)
#define EE_VU0_COLLISION_PROJECT(clip, position, velocity, previous, current, delta) \
    do { unsigned int dw2n_p_, dw2n_c_; \
         dw2n_collision_project_flags(&dw2n_cyl_state, &dw2n_p_, &dw2n_c_, position, velocity, previous, current, delta); \
         (clip) = dw2n_p_ | dw2n_c_; } while (0)
#define EE_VU0_COLLISION_PROJECT_NM EE_VU0_COLLISION_PROJECT
#define EE_VU0_CYLINDER_RADIAL_PROJECT(contact, scale) dw2n_cylinder_radial_project(&dw2n_cyl_state, contact, scale)
#define EE_VU0_CYLINDER_NEGATIVE_CAP() dw2n_cylinder_negative_cap(&dw2n_cyl_state)
#define EE_VU0_CYLINDER_POSITIVE_CAP(normal) dw2n_cylinder_positive_cap(&dw2n_cyl_state, normal)
#define EE_VU0_COLLISION_LERP(t, complement) dw2n_collision_lerp(&dw2n_cyl_state, t, complement)
#define EE_VU0_CYLINDER_RADIAL_CANDIDATE(contact) dw2n_cylinder_radial_candidate(&dw2n_cyl_state, contact)
#define EE_VU0_COLLISION_LOAD_NORMAL(normal) dw2n_collision_load_normal(&dw2n_cyl_state, normal)
#define EE_VU0_CYLINDER_RADIAL_NORMAL(scale) dw2n_cylinder_radial_normal(&dw2n_cyl_state, scale)
#define EE_VU0_COLLISION_RESPONSE(position, velocity, normal, damping) \
    dw2n_collision_response(&dw2n_cyl_state, position, velocity, normal, damping)

/* the SDK's VU0 device code: no VU0 (dw2m_cop2_gone) */
#define EE_CFC2_VI(dst, n) ((dst) = (__typeof__(dst))dw2m_cop2_gone("cfc2 vi" #n))
#define EE_CFC2_VI_POLL(dst, n) ((dst) = (__typeof__(dst))dw2m_cop2_gone("cfc2 vi" #n))
#define EE_CTC2_VI(x, n) ((void)(x), (void)dw2m_cop2_gone("ctc2 vi" #n))
#define EE_QMFC2_VF(dst, n) do { dw2m_cop2_gone("qmfc2 vf" #n); __builtin_memset(&(dst), 0, sizeof(dst)); } while (0)
#define EE_QMTC2_VF(x, n) ((void)dw2m_cop2_gone("qmtc2 vf" #n))
#define EE_VSQI_VF1_VI1() ((void)dw2m_cop2_gone("vsqi"))
#define EE_VLQI_VF1_VI1() ((void)dw2m_cop2_gone("vlqi"))
#define EE_VCALLMSR_VI27() ((void)dw2m_cop2_gone("vcallmsr"))
#define EE_VU0_FBRST_RESET() ((void)dw2m_cop2_gone("FBRST"))
#define EE_VU1_FBRST_RESET(reg) ((reg) = (__typeof__(reg))(dw2m_cop2_gone("FBRST") | 0x200u))
#define EE_SQC2_VF(n, base, off) ((void)(base), (void)dw2m_cop2_gone("sqc2 vf" #n))
#define EE_SQC2_VF_NM EE_SQC2_VF
#define EE_SQC2_VF0_VF31(base) ((void)(base), (void)dw2m_cop2_gone("sqc2 vf0-vf31"))

/* the EE kernel */
#define EE_DI() \
    do { \
        unsigned int __ee_di_stat; \
        do { \
            dw2_ee_di(); \
            __ee_di_stat = dw2_ee_status() & 0x10000u; \
        } while (__ee_di_stat); \
    } while (0)
#define EE_EI() dw2_ee_ei()
#define EE_SYNC() ((void)0)
#define EE_EXIT_HANDLER() dw2_ee_ei()
#define EE_SYSCALL(num) dw2_ee_syscall(num)
#define EE_MFC0_STATUS(dst) ((dst) = (__typeof__(dst))dw2_ee_status())
#define EE_UMUL_PPMM(w1, w0, u, v) \
    do { unsigned long long ee_p_ = (unsigned long long)(unsigned int)(u) * (unsigned int)(v); \
         (w0) = (unsigned int)ee_p_; (w1) = (unsigned int)(ee_p_ >> 32); } while (0)

/* the SDK-assisted track's spellings (include/ee_macros.h) */
#ifndef EE_NO_LEGACY_SDK_NAMES
#ifndef sdk_copy16
#define sdk_copy16 ee_copy16
#endif
#define sdk_sub_vector ee_vsub_xyzw
#define sdk_add_vector ee_vadd_xyzw
#define sdk_add_clamp02_vector ee_vadd_clamp02
#define sdk_scale_xyz ee_vscale_xyz
#define sdk_dot3 ee_vdot3
#define sdk_unit_matrix ee_unit_matrix
#define sdk_identity_matrix ee_unit_matrix
#define sdk_sqrt ee_vu0_sqrt
#define sdk_abs ee_fabs_mask
#define sdk_sin_micro ee_vu0_sin
#define sdk_cos_micro ee_vu0_cos
#define sdk_sincos_micro ee_vu0_sincos
#define sdk_atan2_micro ee_vu0_atan2
#define sdk_rotzyx_trans_micro ee_vu0_rotzyx_trans
#define sdk_rotate_matrix_x_micro ee_vu0_rot_matrix_x
#define sdk_rotate_matrix_y_micro ee_vu0_rot_matrix_y
#define sdk_rotate_matrix_z_micro ee_vu0_rot_matrix_z
#endif
#endif /* DW2_EE_NATIVE_IMPL_ONLY */

#ifdef __cplusplus
}
#endif
#endif /* DW2_EE_MACROS_NATIVE_H */
