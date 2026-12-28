/* port/src/vu0lib.c: the SDK's libvu0 vector maths in C (PC build only), under the port's names: sceVu0<Name> is
   dw2m_<Name> here, and tools/pc_port/pc_link.py gives the game's references (and the game's own functions named
   sceVu0..., CS::sceVu0ViewVolumeClip and sceVu0ParallelLight) the same renaming, so no SDK name is left in the
   image (docs/pc_port/NATIVE_PLAN.md section 15).

   Written from the library's machine code (assembly functions in 247_libvu0.c of the executable), keeping each
   function's lanes, masks and operation order: a matrix is four 16-byte rows m[0..3], and "apply" sums
   m[0]*v.x + m[1]*v.y + m[2]*v.z + m[3]*v.w in that order, as the VU's ACC chain does. Points that are easy to get
   wrong and are kept as the original does them:
     * sceVu0Normalize and sceVu0OuterProduct write w = 0.
     * sceVu0DivVector multiplies by the reciprocal (VU DIV into Q, then MULQ).
     * sceVu0InversMatrix is the rigid-body inverse (transpose of the 3x3, translation -R^T t, w of row 3 kept).
     * The rotation matrices use the library's own sine polynomial (_sceVu0ecossin) on pi/2 -/+ angle, and the
       cosine as sqrt(1 - s*s), not libm.
     * The clip tests use the VU sticky zero and sign flags: a difference <= 0 counts as outside.
     * FTOI conversions truncate and saturate like the VU (C casts are undefined out of range). */

/* Disable auto-vectorization: it can compare NaN lanes before the checks. */
#pragma GCC optimize("no-tree-vectorize")

typedef float vec[4];
typedef int ivec[4];

float sqrtf(float);

static const float ecossin_c[4] = { 2.601886990305502e-06f, -0.00019807413627859205f, 0.008333025500178337f,
                                    -0.16666656732559204f };
static const float half_pi = 1.5707963705062866f;

/* The VU never makes Inf or NaN: DIV by zero gives the largest finite value with the quotient's sign, SQRT
   reads |x|, and results are clamped to the finite range. Normalising a zero vector therefore gives zero (0 times
   the largest value), where IEEE arithmetic would give NaN. */
#define VU_MAX 3.4028234663852886e38f
static float vclamp(float f)
{
    if (f != f) return VU_MAX;
    if (f > VU_MAX) return VU_MAX;
    if (f < -VU_MAX) return -VU_MAX;
    return f;
}
/* a result computed in double, as a float: clamped to the finite range (never the overflow the float operation
   would give: native plan Step 10.1), else rounded as the thread rounds (toward zero: the same
   float as the float operation, whose exact result the double holds or truncates) */
static float vfin(double r)
{
    if (r != r) return VU_MAX;
    if (r > VU_MAX) return VU_MAX;
    if (r < -VU_MAX) return -VU_MAX;
    return (float)r;
}
static float vdiv(float a, float b)
{
    if (b == 0.0f) {
        int neg = (a < 0.0f) != (*(unsigned int *)&b >> 31);
        return neg ? -VU_MAX : VU_MAX;
    }
    return vfin((double)a / (double)b);
}
static float vsqrt(float x) { return sqrtf(x < 0.0f ? -x : x); }
static float vin(float f) { return vclamp(f); }
#define VM(a, b) vfin((double)vin(a) * (double)vin(b))
#define VA(a, b) vfin((double)vin(a) + (double)vin(b))
#define VS(a, b) vfin((double)vin(a) - (double)vin(b))

static int ftoi(float f, float scale)
{
    float v = f * scale;
    if (v != v)
        return 0;
    if (v >= 2147483647.0f)
        return 2147483647;
    if (v <= -2147483648.0f)
        return (int)0x80000000u;
    return (int)v;
}

#if __SIZEOF_POINTER__ == 8
typedef float lib_row __attribute__((vector_size(16)));
typedef int lib_bits __attribute__((vector_size(16)));

/* Match vin before arithmetic, including vclamp's positive result for either
   sign of NaN. Infinities retain their sign. Inputs may be unaligned. */
static inline lib_row read_row(const float *src)
{
    lib_bits bits, mag, finite;
    __builtin_memcpy(&bits, src, sizeof bits);
    mag = bits & 0x7fffffff;
    finite = mag < 0x7f800000;
    return (lib_row)((bits & finite) | (0x7f7fffff & ~finite) |
                     ((mag == 0x7f800000) & bits & (int)0x80000000u));
}
#endif

static void apply(float *out, const vec *m, const float *v)
{
#if __SIZEOF_POINTER__ == 8
    /* The game runs with round-to-zero, DAZ and FTZ. Keep each multiply
       separate from the next add and finish all loads before writing out. */
    lib_row x = read_row(v), acc = read_row(m[0]) * x[0];
    acc = acc + read_row(m[1]) * x[1];
    acc = acc + read_row(m[2]) * x[2];
    acc = acc + read_row(m[3]) * x[3];
    __builtin_memcpy(out, &acc, sizeof acc);
#else
    float r[4];
    int i;
    for (i = 0; i < 4; i++) {           /* operands read as the VU does (Inf/NaN as the largest value), each step clamped */
        float acc = VM(m[0][i], v[0]);
        acc = VA(acc, VM(m[1][i], v[1]));
        acc = VA(acc, VM(m[2][i], v[2]));
        r[i] = VA(acc, VM(m[3][i], v[3]));
    }
    for (i = 0; i < 4; i++)
        out[i] = r[i];
#endif
}

void dw2m_ApplyMatrix(float *v0, vec *m0, float *v1) { apply(v0, m0, v1); }

void dw2m_MulMatrix(vec *m0, vec *m1, vec *m2)
{
    vec a[4];
    int i, j;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            a[i][j] = m1[i][j];           /* m1 is read once, before the loop (m0 may alias it) */
    for (i = 0; i < 4; i++)
        apply(m0[i], a, m2[i]);
}

void dw2m_OuterProduct(float *v0, float *v1, float *v2)
{
    float x = v1[1] * v2[2] - v2[1] * v1[2];
    float y = v1[2] * v2[0] - v2[2] * v1[0];
    float z = v1[0] * v2[1] - v2[0] * v1[1];
    v0[0] = x; v0[1] = y; v0[2] = z; v0[3] = 0.0f;
}

float dw2m_InnerProduct(float *v0, float *v1)
{
    float x = v0[0] * v1[0], y = v0[1] * v1[1], z = v0[2] * v1[2];
    return (x + y) + z;
}

void dw2m_Normalize(float *v0, float *v1)
{
    float x = v1[0], y = v1[1], z = v1[2];
    float l = VA(VA(VM(x, x), VM(y, y)), VM(z, z));   /* (in double and clamped: a product past the float range
                                                     overflowed and trapped, DE soak 2026-12-01) */
    float q = vdiv(1.0f, 0.0f + vsqrt(l));
    v0[0] = VM(x, q); v0[1] = VM(y, q); v0[2] = VM(z, q); v0[3] = 0.0f;
}

void dw2m_TransposeMatrix(vec *m0, vec *m1)
{
    vec t;
    int i, j;
    for (i = 0; i < 4; i++)
        for (j = i + 1; j < 4; j++) {
            float a = m1[i][j], b = m1[j][i];
            m0[i][j] = b;
            m0[j][i] = a;
        }
    for (i = 0; i < 4; i++)
        m0[i][i] = m1[i][i];
    (void)t;
}

void dw2m_InversMatrix(vec *m0, vec *m1)
{
    vec r[3];
    float p[4], q[3];
    int i, j;
    for (i = 0; i < 4; i++)
        p[i] = m1[3][i];
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++)
            r[i][j] = m1[j][i];
        r[i][3] = 0.0f;                   /* row 3's xyz is cleared before the transpose */
    }
    for (i = 0; i < 3; i++) {
        float acc = r[0][i] * p[0];
        acc = acc + r[1][i] * p[1];
        q[i] = acc + r[2][i] * p[2];
    }
    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++)
            m0[i][j] = r[i][j];
    for (i = 0; i < 3; i++)
        m0[3][i] = 0.0f - q[i];
    m0[3][3] = p[3];
}

void dw2m_DivVector(float *v0, float *v1, float q)
{
    float r = vdiv(1.0f, q);
    int i;
    for (i = 0; i < 4; i++)
        v0[i] = vclamp(v1[i] * r);
}

void dw2m_DivVectorXYZ(float *v0, float *v1, float q)
{
    float r = vdiv(1.0f, q), w = v1[3];
    int i;
    for (i = 0; i < 3; i++)
        v0[i] = vclamp(v1[i] * r);
    v0[3] = w;
}

void dw2m_InterVector(float *v0, float *v1, float *v2, float t)
{
    float u = 1.0f - t;
    int i;
    for (i = 0; i < 4; i++)
        v0[i] = v1[i] * t + v2[i] * u;
}

void dw2m_InterVectorXYZ(float *v0, float *v1, float *v2, float t)
{
    float u = 1.0f - t, w = v1[3];
    int i;
    for (i = 0; i < 3; i++)
        v0[i] = v1[i] * t + v2[i] * u;
    v0[3] = w;
}

void dw2m_AddVector(float *v0, float *v1, float *v2) { int i; for (i = 0; i < 4; i++) v0[i] = v1[i] + v2[i]; }
void dw2m_SubVector(float *v0, float *v1, float *v2) { int i; for (i = 0; i < 4; i++) v0[i] = v1[i] - v2[i]; }
void dw2m_MulVector(float *v0, float *v1, float *v2) { int i; for (i = 0; i < 4; i++) v0[i] = v1[i] * v2[i]; }
void dw2m_ScaleVector(float *v0, float *v1, float t) { int i; for (i = 0; i < 4; i++) v0[i] = v1[i] * t; }

void dw2m_ScaleVectorXYZ(float *v0, float *v1, float t)
{
    float w = v1[3];
    int i;
    for (i = 0; i < 3; i++)
        v0[i] = v1[i] * t;
    v0[3] = w;
}

void dw2m_TransMatrix(vec *m0, vec *m1, float *tv)
{
    float t[3] = { m1[3][0] + tv[0], m1[3][1] + tv[1], m1[3][2] + tv[2] };
    float w = m1[3][3];
    int i, j;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 4; j++)
            m0[i][j] = m1[i][j];
    m0[3][0] = t[0]; m0[3][1] = t[1]; m0[3][2] = t[2]; m0[3][3] = w;
}

void dw2m_CopyVector(float *v0, float *v1) { int i; for (i = 0; i < 4; i++) v0[i] = v1[i]; }
void dw2m_CopyVectorXYZ(float *v0, float *v1) { v0[0] = v1[0]; v0[1] = v1[1]; v0[2] = v1[2]; }

void dw2m_CopyMatrix(vec *m0, vec *m1)
{
    int i, j;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            m0[i][j] = m1[i][j];
}

void dw2m_FTOI4Vector(int *v0, float *v1) { int i; for (i = 0; i < 4; i++) v0[i] = ftoi(v1[i], 16.0f); }
void dw2m_FTOI0Vector(int *v0, float *v1) { int i; for (i = 0; i < 4; i++) v0[i] = ftoi(v1[i], 1.0f); }
void dw2m_ITOF4Vector(float *v0, int *v1) { int i; for (i = 0; i < 4; i++) v0[i] = (float)v1[i] * 0.0625f; }
void dw2m_ITOF0Vector(float *v0, int *v1) { int i; for (i = 0; i < 4; i++) v0[i] = (float)v1[i]; }

void dw2m_UnitMatrix(vec *m0)
{
    int i, j;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            m0[i][j] = i == j ? 1.0f : 0.0f;
}

/* (s, c): s = the library polynomial for sin(t), c = +/-sqrt(1 - s*s) (negative when neg). */
static void ecossin(float t, int neg, float *s, float *c)
{
    float t2 = t * t, p[4], x;
    int i;
    for (i = 0; i < 4; i++)
        p[i] = ecossin_c[i] * t;
    for (i = 0; i < 4; i++)
        p[i] = p[i] * t2;
    for (i = 0; i < 3; i++)
        p[i] = p[i] * t2;
    x = t + p[3];
    p[0] = p[0] * t2;
    p[1] = p[1] * t2;
    x = x + p[2];
    p[0] = p[0] * t2;
    x = x + p[1];
    x = x + p[0];
    *s = 0.0f + x;
    {
        float r = 0.0f + vsqrt(1.0f - x * x);
        *c = neg ? 0.0f - r : 0.0f + r;
    }
}

/* the angle the library feeds the polynomial: pi/2 - a, or pi/2 + a (and a negative root) for a < 0 */
static void angle(float a, float *sn, float *cs)
{
    float s, c;
    if (a < 0.0f)
        ecossin(half_pi + a, 1, &s, &c);
    else
        ecossin(half_pi - a, 0, &s, &c);
    *sn = c;                               /* the polynomial gave cos(a); the root is sin(a) */
    *cs = s;
}

static void rotate(vec *m0, vec *m1, const vec *r)
{
    int i;
    for (i = 0; i < 4; i++)
        apply(m0[i], r, m1[i]);
}

void dw2m_RotMatrixZ(vec *m0, vec *m1, float rz)
{
    float s, c;
    vec r[4] = { { 0 } };
    angle(rz, &s, &c);
    r[0][0] = c; r[0][1] = s;
    r[1][0] = 0.0f - s; r[1][1] = c;
    r[2][2] = 1.0f;
    r[3][3] = 1.0f;
    rotate(m0, m1, r);
}

void dw2m_RotMatrixX(vec *m0, vec *m1, float rx)
{
    float s, c;
    vec r[4] = { { 0 } };
    angle(rx, &s, &c);
    r[0][0] = 1.0f;
    r[1][1] = c; r[1][2] = s;
    r[2][1] = 0.0f - s; r[2][2] = c;
    r[3][3] = 1.0f;
    rotate(m0, m1, r);
}

void dw2m_RotMatrixY(vec *m0, vec *m1, float ry)
{
    float s, c;
    vec r[4] = { { 0 } };
    angle(ry, &s, &c);
    r[0][0] = c; r[0][2] = 0.0f - s;
    r[1][1] = 1.0f;
    r[2][0] = s; r[2][2] = c;
    r[3][3] = 1.0f;
    rotate(m0, m1, r);
}

void dw2m_RotMatrix(vec *m0, vec *m1, float *rot)
{
    dw2m_RotMatrixZ(m0, m1, rot[2]);
    dw2m_RotMatrixY(m0, m0, rot[1]);
    dw2m_RotMatrixX(m0, m0, rot[0]);
}

void dw2m_ClampVector(float *v0, float *v1, float min, float max)
{
    int i;
    for (i = 0; i < 4; i++) {
        float v = v1[i];
        v = v > min ? v : min;
        v0[i] = v < max ? v : max;
    }
}

void dw2m_CameraMatrix(vec *m, float *p, float *zd, float *yd)
{
    vec w[4], xd;
    dw2m_UnitMatrix(w);
    dw2m_OuterProduct(xd, yd, zd);
    dw2m_Normalize(w[0], xd);
    dw2m_Normalize(w[2], zd);
    dw2m_OuterProduct(w[1], w[2], w[0]);
    dw2m_TransMatrix(w, w, p);
    dw2m_InversMatrix(m, w);
}

void dw2m_NormalLightMatrix(vec *m, float *l0, float *l1, float *l2)
{
    vec t;
    dw2m_ScaleVector(t, l0, -1.0f);
    dw2m_Normalize(m[0], t);
    dw2m_ScaleVector(t, l1, -1.0f);
    dw2m_Normalize(m[1], t);
    dw2m_ScaleVector(t, l2, -1.0f);
    dw2m_Normalize(m[2], t);
    m[3][0] = m[3][1] = m[3][2] = m[3][3] = 0.0f;
    dw2m_TransposeMatrix(m, m);
}

void dw2m_LightColorMatrix(vec *m, float *c0, float *c1, float *c2, float *a)
{
    dw2m_CopyVector(m[0], c0);
    dw2m_CopyVector(m[1], c1);
    dw2m_CopyVector(m[2], c2);
    dw2m_CopyVector(m[3], a);
}

void dw2m_ViewScreenMatrix(vec *m, float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax,
                            float nearz, float farz)
{
    vec w[4];
    float range = -zmin + zmax;
    float a = farz * nearz * range;
    float b = -zmax * nearz + zmin * farz;
    float d = -nearz + farz;
    a = vdiv(a, d);
    b = vdiv(b, d);
    dw2m_UnitMatrix(m);
    m[1][1] = scrz;
    m[0][0] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[2][3] = 1.0f;
    m[3][2] = 1.0f;
    dw2m_UnitMatrix(w);
    w[0][0] = ax;
    w[1][1] = ay;
    w[2][2] = a;
    w[3][0] = cx;
    w[3][1] = cy;
    w[3][2] = b;
    dw2m_MulMatrix(m, w, m);
}

void dw2m_DropShadowMatrix(vec *m, float *lp, float a, float b, float c, int mode)
{
    float x = lp[0], y = lp[1], z = lp[2];
    if (mode) {
        float ax = a * x, by = b * y, cz = c * z, d = (ax + by) + cz, e = 1.0f - d;
        m[0][3] = a; m[1][3] = b; m[2][3] = c;
        m[3][0] = -x; m[3][1] = -y; m[3][2] = -z;
        m[1][0] = b * x; m[0][1] = a * y;
        m[2][0] = c * x; m[2][1] = c * y;
        m[3][3] = e - 1.0f;
        m[0][0] = ax + e; m[1][1] = by + e; m[2][2] = cz + e;
        m[0][2] = a * z; m[1][2] = b * z;
    } else {
        float ax = a * x, by = b * y, cz = c * z, d = (ax + by) + cz, f = vdiv(-1.0f, d);
        m[0][3] = 0.0f; m[1][3] = 0.0f; m[2][3] = 0.0f;
        m[3][3] = VM(f, -d);                /* (f is the largest value when d is 0) */
        m[0][0] = VM(f, ax - d);
        m[1][0] = VM(f, b * x);
        m[2][0] = VM(f, c * x);
        m[3][0] = VM(f, -x);
        m[0][1] = VM(f, a * y);
        m[1][1] = VM(f, by - d);
        m[2][1] = VM(f, c * y);
        m[3][1] = VM(f, -y);
        m[0][2] = VM(f, a * z);
        m[1][2] = VM(f, b * z);
        m[2][2] = VM(f, cz - d);
        m[3][2] = VM(f, -z);
    }
}

static void rot_trans_pers(int *v0, vec *m, float *v1, int mode)
{
    float p[4], q;
    apply(p, m, v1);
    q = vdiv(1.0f, p[3]);
    p[0] = vclamp(p[0] * q); p[1] = vclamp(p[1] * q); p[2] = vclamp(p[2] * q);
    v0[0] = ftoi(p[0], 16.0f);
    v0[1] = ftoi(p[1], 16.0f);
    v0[2] = mode ? ftoi(p[2], 1.0f) : ftoi(p[2], 16.0f);
    v0[3] = mode ? ftoi(p[3], 1.0f) : ftoi(p[3], 16.0f);
}

void dw2m_RotTransPers(int *v0, vec *m0, float *v1, int mode) { rot_trans_pers(v0, m0, v1, mode); }

void dw2m_RotTransPersN(ivec *v0, vec *m0, vec *v1, int n, int mode)
{
    int i;
    for (i = 0; i < n; i++)
        rot_trans_pers(v0[i], m0, v1[i], mode);
}

/* a difference that is zero or negative sets the VU's sticky zero or sign flag */
static int outside(float d) { return !(d > 0.0f); }

int dw2m_ClipScreen(float *v0)
{
    return outside(v0[0]) || outside(v0[1]) || outside(v0[3]) ||
           outside(4096.0f - v0[0]) || outside(4096.0f - v0[1]);
}

int dw2m_ClipScreen3(float *v0, float *v1, float *v2)
{
    return dw2m_ClipScreen(v0) || dw2m_ClipScreen(v1) || dw2m_ClipScreen(v2);
}

int dw2m_ClipAll(float *minv, float *maxv, vec *ms, vec *vm, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        float p[4];
        apply(p, ms, vm[i]);
        if (!(outside(VS(p[0], VM(minv[0], p[3]))) || outside(VS(p[1], VM(minv[1], p[3]))) || outside(VS(p[3], vin(minv[3]))) ||
              outside(VS(VM(maxv[0], p[3]), p[0])) || outside(VS(VM(maxv[1], p[3]), p[1])) || outside(VS(vin(maxv[3]), p[3]))))
            return 0;
    }
    return 1;
}

/* sceVpu0Reset (libvu0): VU0's reset through the FBRST register; there is no VU0 on the PC, so nothing to reset
   (was port/src/platform.c's empty sceVpu0Reset) */
void dw2m_Vpu0Reset(void)
{
}
