/* port/src/vu.c: the vector units in micro mode and their VIF front ends (PC build only).

   The interpreter runs VU0 (4 KB of program and data memory) for the resident program VU0_MPG_Start that game
   code starts with VCALLMS, until it is C (native plan Step 7). VU1 and its VIF are gone (Step 6): every VU1
   program is C (native_stage.c, native_model.c). VU0 shares its registers and data memory with the macro-mode state in
   dw2_vu0.h (dw2_vu0), as the hardware does.

   Execution is per instruction pair: the upper (FMAC) and lower instruction both read the registers as they were
   before the pair, then both write. Arithmetic uses the VU rules of dw2_vu0.h (denormals read as zero, results
   rounded toward zero and clamped). FMAC results are visible to the next pair (the hardware stalls on the
   dependency, so programs see the same values). Q (DIV/SQRT/RSQRT) and P (EFU) are updated after their
   latency, counted in pairs, because pipelined programs read the previous result while the next is computed;
   WAITQ/WAITP and a new DIV wait for the pending one. MAC and status flags arrive four pairs after their
   instruction (flags_note); clip flags are updated at once (no program reads them sooner than four pairs).

   VIF: NOP, STCYCL, OFFSET, BASE, ITOP, STMOD, MSKPATH3, MARK, FLUSH*, MSCAL/MSCALF/MSCNT (run the program
   now), STMASK, STROW, STCOL, MPG, DIRECT/DIRECTHL (to the GIF), and UNPACK in every format with sign/zero
   extension, STMOD offset/difference, the write mask, the CL/WL skipping and filling writes, and the TOPS
   double buffer. */
/* SSE through the compiler's vector types (the port is compiled without the system headers) */
typedef float __m128 __attribute__((vector_size(16), may_alias));
typedef int __m128i __attribute__((vector_size(16), may_alias));
typedef float dw2_m128u __attribute__((vector_size(16), aligned(1), may_alias));
#define _mm_loadu_ps(p) ((__m128)*(const dw2_m128u *)(p))
#define _mm_storeu_ps(p, x) (*(dw2_m128u *)(p) = (x))
#define _mm_add_ps(a, b) ((a) + (b))
#define _mm_sub_ps(a, b) ((a) - (b))
#define _mm_mul_ps(a, b) ((a) * (b))
#define _mm_max_ps(a, b) ((__m128)__builtin_ia32_maxps(a, b))
#define _mm_min_ps(a, b) ((__m128)__builtin_ia32_minps(a, b))
#define _mm_set1_ps(x) ((__m128){ (x), (x), (x), (x) })
#define _mm_set1_epi32(x) ((__m128i){ (x), (x), (x), (x) })
#define _mm_castps_si128(x) ((__m128i)(x))
#define _mm_castsi128_ps(x) ((__m128)(x))
#define _mm_and_si128(a, b) ((a) & (b))
#define _mm_or_si128(a, b) ((a) | (b))
#define _mm_andnot_si128(a, b) (~(a) & (b))
#define _mm_cmpeq_epi32(a, b) ((__m128i)((a) == (b)))
#define _mm_movemask_epi8(x) __builtin_ia32_movmskps((__m128)(x))      /* used on whole-lane masks only */
#define _mm_and_ps(a, b) ((__m128)((__m128i)(a) & (__m128i)(b)))
#define _mm_or_ps(a, b) ((__m128)((__m128i)(a) | (__m128i)(b)))
#define _mm_andnot_ps(a, b) ((__m128)(~(__m128i)(a) & (__m128i)(b)))
typedef short dw2_v8hi __attribute__((vector_size(16), may_alias));
#define SPLAT(x, k) ((__m128)__builtin_ia32_shufps((x), (x), (k) * 0x55))
#include "dw2_vu0.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef int s32;

void dw2_log(const char *a, const char *b);
char *getenv(const char *name);
int atoi(const char *s);
unsigned int dw2_vblanks(void);
void dw2_gif_data(const void *qw, unsigned int count);
extern unsigned int dw2_gs_stats[8], dw2_gs_path, dw2_gs_path_info;
float sqrtf(float);
float sinf(float);
double sin(double);
double cos(double);
double atan2(double, double);
int snprintf(char *out, unsigned int size, const char *format, ...);
int backtrace(void **frames, int size);
void backtrace_symbols_fd(void *const *frames, int size, int fd);
static void vu0_report_caller(void);
void *dw2_big_alloc(unsigned int size);
long long dw2_now_us(void);
extern unsigned int dw2_times[8];
float atanf(float);
float expf(float);

typedef struct vu {
    dw2_qword *vf;
    dw2_qword *acc;
    u32 *vi;                 /* 0..15 integer registers, 16 status, 17 MAC, 18 clip, 20 R, 21 I, 22 Q, 23 P */
    u8 *mem;
    u32 memsize;
    u8 *micro;
    u32 microsize;
    int unit;
    u32 pc;                  /* byte address of the next pair */
    float qpend, ppend;
    int qwait, pwait;
    u32 qstat;               /* the pending divide's status bits (I 0x10, D 0x20 and their sticky bits) */
    /* MAC and status flags are worked out when something reads them: the last FMAC result waits here. Only a
       program that reads the status register (FSAND, FSEQ, FSOR) needs every result's flags, for the sticky
       bits; `eager` says the loaded microprogram has such an instruction (scanned again after each MPG). */
    float fl[4];
    int flmask, flpend, eager, scanned;
    /* An FMAC result's flags reach the MAC and status registers four pairs after its instruction (the pipeline's
       length): a flag instruction reads the result of the pair four before it, whatever was computed since. The
       results still on their way wait here, oldest first. */
    struct flent { float r[4]; int mask; u32 n; } flq[4];
    int flqn;
    u32 pairno;              /* pairs executed, for the flags' latency */
} vu;

static u8 vu0_micro[4096];
static vu VU0;


/* DW2_TRACE containing "vu": uploads and program starts, as "unit what address count" */
static void trace(const char *what, int unit, u32 a, u32 n)
{
    static int on = -1;
    static const char hx[] = "0123456789abcdef";
    char line[64];
    int k = 0, d;
    if (on < 0) {
        const char *t = getenv("DW2_TRACE");
        on = 0;
        for (; t && *t; t++)
            if (t[0] == 'v' && t[1] == 'u')
                on = t[2] == '1' ? 2 : 1;          /* "vu1": VU1 only */
    }
    if (!on || (on == 2 && unit != 1))
        return;
    line[k++] = (char)('0' + unit);
    line[k++] = ' ';
    while (*what) line[k++] = *what++;
    line[k++] = ' ';
    for (d = 12; d >= 0; d -= 4) line[k++] = hx[(a >> d) & 15];
    line[k++] = ' ';
    for (d = 12; d >= 0; d -= 4) line[k++] = hx[(n >> d) & 15];
    line[k] = 0;
    dw2_log("vu: ", line);
}

#define VI16(r) ((r) ? (v->vi[r] & 0xffffu) : 0u)

static __inline__ __attribute__((always_inline)) float vf(vu *v, int r, int lane)
{
    if (r == 0)
        return lane == 3 ? 1.0f : 0.0f;
    return v->vf[r].f[lane];
}

static __inline__ __attribute__((always_inline)) void set_vi(vu *v, int r, u32 val)
{
    if (r)
        v->vi[r] = val & 0xffffu;
}

/* a finished DIV/SQRT/RSQRT: Q, and the status register's I and D bits (only these operations change them) */
static void q_done(vu *v)
{
    v->vi[22] = dw2_fbits(v->qpend);
    v->vi[16] = (v->vi[16] & ~0x30u) | v->qstat;
}

static void commit_q(vu *v) { if (v->qwait) { q_done(v); v->qwait = 0; } }
static void commit_p(vu *v) { if (v->pwait) { v->vi[23] = dw2_fbits(v->ppend); v->pwait = 0; } }

static __inline__ __attribute__((always_inline)) float qreg(vu *v) { return dw2_bitsf(v->vi[22]); }

/* MAC flags for a result written to the lanes in mask; status Z/S/U/O and their sticky bits */
static void set_flags(vu *v, const float *r, int mask)
{
    u32 mac = 0, st = v->vi[16] & 0xff0u;       /* I and D stay: they belong to the divide unit */
    int lane;
    for (lane = 0; lane < 4; lane++) {
        int bit = 3 - lane;
        u32 u = dw2_fbits(r[lane]);
        if (!(mask & (8 >> lane)))
            continue;
        if (!(u & 0x7fffffffu)) mac |= 1u << bit;
        if (u & 0x80000000u) mac |= 1u << (bit + 4);
        if ((u & 0x7fffffffu) == 0x7f7fffffu) mac |= 1u << (bit + 12);
    }
    if (mac & 0x000f) st |= 0x41;
    if (mac & 0x00f0) st |= 0x82;
    if (mac & 0x0f00) st |= 0x104;
    if (mac & 0xf000) st |= 0x208;
    v->vi[17] = mac;
    v->vi[16] = st;
}

/* a result's flags reach the registers: at once for a program that reads the status register (its sticky bits
   need every result), else kept as the last one until something reads the flags */
static __inline__ void flags_land(vu *v, const struct flent *e)
{
    if (v->eager) {
        set_flags(v, e->r, e->mask);
        return;
    }
    v->fl[0] = e->r[0]; v->fl[1] = e->r[1]; v->fl[2] = e->r[2]; v->fl[3] = e->r[3];
    v->flmask = e->mask;
    v->flpend = 1;
}

/* the results of pair `upto` and earlier have arrived */
static __inline__ void flags_age(vu *v, u32 upto)
{
    int k = 0, i;
    while (k < v->flqn && (s32)(upto - v->flq[k].n) >= 0)
        flags_land(v, &v->flq[k++]);
    if (k) {
        for (i = k; i < v->flqn; i++)
            v->flq[i - k] = v->flq[i];
        v->flqn -= k;
    }
}

/* an FMAC instruction's result, in the pair v->pairno */
static __inline__ void flags_note(vu *v, const float *r, int mask)
{
    struct flent *e;
    flags_age(v, v->pairno - 4);
    if (v->flqn >= 4)
        flags_age(v, v->flq[0].n);                 /* (cannot happen: one FMAC a pair) */
    e = &v->flq[v->flqn++];
    e->r[0] = r[0]; e->r[1] = r[1]; e->r[2] = r[2]; e->r[3] = r[3];
    e->mask = mask;
    e->n = v->pairno;
}

/* a flag instruction in the pair v->pairno reads the registers: the results up to four pairs back.
   DRAW_POLY_NW (weapons, rigid models) tests `suba.z ACC, vf26, I` with an fmand four pairs later, past an
   add.w and a mula; DRAW_ARROW does the same. With the newest result's flags there instead, every weapon vertex
   counted as beyond the far plane and none was drawn. */
static __inline__ void flags_read(vu *v)
{
    flags_age(v, v->pairno - 4);
    if (v->flpend) {
        v->flpend = 0;
        set_flags(v, v->fl, v->flmask);
    }
}

/* everything on its way arrives (the program stops; a native routine sets its last flags) */
static __inline__ void flags_sync(vu *v)
{
    int k;
    for (k = 0; k < v->flqn; k++)
        flags_land(v, &v->flq[k]);
    v->flqn = 0;
    if (v->flpend) {
        v->flpend = 0;
        set_flags(v, v->fl, v->flmask);
    }
}

/* does the microprogram memory hold an instruction that reads the status register? */
static void scan_micro(vu *v)
{
    u32 a;
    v->scanned = 1;
    v->eager = 0;
    for (a = 0; a + 8 <= v->microsize; a += 8) {
        u32 lo = *(const u32 *)(v->micro + a), hi = *(const u32 *)(v->micro + a + 4), k = lo >> 25;
        if ((hi & 0x80000000u) || (lo & 0x80000000u))
            continue;                                  /* the I register's value, or a lower OP instruction */
        if (k == 0x14 || k == 0x16 || k == 0x17) {
            v->eager = 1;
            return;
        }
    }
}

/* lane masks for a dest field (x is bit 8 and lane 0) */
#define LM_ROW(m) { ((m) & 8) ? ~0u : 0u, ((m) & 4) ? ~0u : 0u, ((m) & 2) ? ~0u : 0u, ((m) & 1) ? ~0u : 0u }
static const u32 lane_mask[16][4] = {
    LM_ROW(0), LM_ROW(1), LM_ROW(2), LM_ROW(3), LM_ROW(4), LM_ROW(5), LM_ROW(6), LM_ROW(7),
    LM_ROW(8), LM_ROW(9), LM_ROW(10), LM_ROW(11), LM_ROW(12), LM_ROW(13), LM_ROW(14), LM_ROW(15) };

/* d = the lanes of r that mask selects, the others as they are */
static __inline__ __attribute__((always_inline)) void put_lanes(float *d, const float *r, int mask)
{
    if (mask == 15) {
        _mm_storeu_ps(d, _mm_loadu_ps(r));
    } else if (mask) {
        __m128 m = _mm_loadu_ps((const float *)lane_mask[mask]);
        _mm_storeu_ps(d, _mm_or_ps(_mm_and_ps(m, _mm_loadu_ps(r)), _mm_andnot_ps(m, _mm_loadu_ps(d))));
    }
}

/* the VU's view of four values: an Inf/NaN pattern is the largest finite value of its sign */
static __inline__ __attribute__((always_inline)) __m128 vfix(__m128 r)
{
    const __m128i ex = _mm_set1_epi32(0x7f800000);
    __m128i u = _mm_castps_si128(r);
    __m128i bad = _mm_cmpeq_epi32(_mm_and_si128(u, ex), ex);
    if (__builtin_expect(_mm_movemask_epi8(bad), 0)) {
        __m128i fix = _mm_or_si128(_mm_and_si128(u, _mm_set1_epi32((int)0x80000000u)), _mm_set1_epi32(0x7f7fffff));
        u = _mm_or_si128(_mm_and_si128(bad, fix), _mm_andnot_si128(bad, u));
        return _mm_castsi128_ps(u);
    }
    return r;
}

/* one FMAC operation; op: 0 add 1 sub 2 mul 3 madd 4 msub 5 max 6 mini; bc: -1 vector, 0-3 lane, 4 Q, 5 I.
   fd < 0 writes ACC. Results go to out[] (written by the caller after the pair). */
/* VU operands and results in single precision. The thread runs with the EE's MXCSR (round toward zero, denormals
   flushed in and out: dw2_fpu_mode), so only Inf/NaN patterns need handling: the VU reads and writes them as the
   largest finite value of their sign. */
static __inline__ float vin(float f)
{
    u32 u = dw2_fbits(f);
    return (u & 0x7f800000u) == 0x7f800000u ? dw2_bitsf((u & 0x80000000u) | 0x7f7fffffu) : f;
}

static __inline__ float vout(float r)
{
    u32 u = dw2_fbits(r);
    return (u & 0x7f800000u) == 0x7f800000u ? dw2_bitsf((u & 0x80000000u) | 0x7f7fffffu) : r;
}

#define VU_INLINE static __inline__ __attribute__((always_inline))
/* the operation with every operand and intermediate result put through vfix: the rule itself. fmac_i below
   computes without, and comes here when an Inf/NaN pattern turned up anywhere (it hardly ever does) */
static __attribute__((noinline)) __m128 fmac_exact(int op, __m128 a, __m128 b, __m128 acc)
{
    __m128 r;
    a = vfix(a);
    b = vfix(b);
    switch (op) {
    case 0: r = _mm_add_ps(a, b); break;
    case 1: r = _mm_sub_ps(a, b); break;
    case 2: r = _mm_mul_ps(a, b); break;
    case 3: r = _mm_add_ps(vfix(acc), vfix(_mm_mul_ps(a, b))); break;
    case 4: r = _mm_sub_ps(vfix(acc), vfix(_mm_mul_ps(a, b))); break;
    case 5: r = _mm_max_ps(a, b); break;                   /* a > b ? a : b */
    default: r = _mm_min_ps(a, b); break;                  /* a < b ? a : b */
    }
    return vfix(r);
}

/* lanes whose exponent is all ones (Inf or NaN patterns) */
#define VU_BAD(x) _mm_cmpeq_epi32(_mm_and_si128(_mm_castps_si128(x), ex), ex)
/* One check does for the sums and products: an Inf or NaN operand makes the product or sum one too (Inf * 0 and
   Inf - Inf are NaN), and so on through ACC + a * b to the result; and a result that is neither came from
   operands and a product that were neither. MAX and MINI pass an operand on, and x86's take the second operand
   when either is a NaN, so there the operands are checked. */
VU_INLINE void fmac_i(vu *v, int op, int mask, int fs, int ft, int bc, float *out, int flags)
{
    const __m128i ex = _mm_set1_epi32(0x7f800000);
    __m128 a = _mm_loadu_ps(v->vf[fs].f), b, r, acc = a;      /* vu_run keeps VF0's storage at (0, 0, 0, 1) */
    __m128i bad;
    if (bc < 0)
        b = _mm_loadu_ps(v->vf[ft].f);
    else
        b = _mm_set1_ps(bc == 4 ? qreg(v) : bc == 5 ? dw2_bitsf(v->vi[21]) : v->vf[ft].f[bc]);
    switch (op) {
    case 0: r = _mm_add_ps(a, b); bad = VU_BAD(r); break;
    case 1: r = _mm_sub_ps(a, b); bad = VU_BAD(r); break;
    case 2: r = _mm_mul_ps(a, b); bad = VU_BAD(r); break;
    case 3:
        acc = _mm_loadu_ps(v->acc->f);
        r = _mm_add_ps(acc, _mm_mul_ps(a, b));
        bad = VU_BAD(r);
        break;
    case 4:
        acc = _mm_loadu_ps(v->acc->f);
        r = _mm_sub_ps(acc, _mm_mul_ps(a, b));
        bad = VU_BAD(r);
        break;
    case 5: r = _mm_max_ps(a, b); bad = _mm_or_si128(VU_BAD(a), VU_BAD(b)); break;     /* a > b ? a : b */
    default: r = _mm_min_ps(a, b); bad = _mm_or_si128(VU_BAD(a), VU_BAD(b)); break;    /* a < b ? a : b */
    }
    if (__builtin_expect(_mm_movemask_epi8(bad), 0))
        r = fmac_exact(op, a, b, acc);
    _mm_storeu_ps(out, r);
    if (flags)
        flags_note(v, out, mask);
}
static void fmac(vu *v, int op, int mask, int fs, int ft, int bc, float *out, int flags)
{
    fmac_i(v, op, mask, fs, ft, bc, out, flags);
}

static int ftoi_sat(double d)
{
    if (d >= 2147483647.0) return 2147483647;
    if (d <= -2147483648.0) return (int)0x80000000u;
    return (int)d;
}

/* pending register writes of the pair */
typedef struct wr { int kind, reg, mask; float f[4]; } wr;   /* kind 1 VF, 2 ACC */

/* A pair decoded once (checked against the words in micro memory at every execution): the common forms run
   from these fields, everything else goes through upper() and lower(). */
typedef struct dpair {
    u32 lo, hi;
    u8 uk;                   /* 0 NOP, 1 an FMAC operation (fmac()'s operands below), 2 other */
    u8 uop, umask, ufs, uft, ureg, ukind, uflags;
    signed char ubc;
    u8 lk;                   /* 0 NOP, 1 LQ, 2 SQ, 3 LQI, 4 SQI, 5 other, 6 the I register's value */
    u8 lmask, lis, lit, valid;
    short limm;
} dpair;
static dpair vu0_dec[512];

/* op as a plain FMAC operation: fmac()'s op and broadcast, the destination kind (1 VF, 2 ACC) and whether it
   sets flags. 0 for every other upper instruction. The same tables as upper(). */
static int fmac_form(u32 op, int *k, int *bc, int *kind, int *flags)
{
    int f = op & 63;
    if (f < 0x3c) {
        static const signed char opk[64] = {
            0, 0, 0, 0, 1, 1, 1, 1, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 2, 2, 2, 2, 2, 5, 2, 6,
            0, 3, 0, 3, 1, 4, 1, 4, 0, 3, 2, 5, 1, 4, -2, 6, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
        int kk = opk[f];
        if (kk < 0)
            return 0;
        *k = kk;
        if (f < 0x1c) *bc = f & 3;
        else if (f == 0x1c || f == 0x20 || f == 0x21 || f == 0x24 || f == 0x25) *bc = 4;
        else if (f == 0x1d || f == 0x1e || f == 0x1f || f == 0x22 || f == 0x23 || f == 0x26 || f == 0x27) *bc = 5;
        else *bc = -1;
        *kind = 1;
        *flags = kk != 5 && kk != 6;
        return 1;
    } else {
        int s = ((op >> 6) & 31) << 2 | (op & 3);
        if ((s >= 0x10 && s <= 0x17) || s == 0x1d || s == 0x1f || s == 0x2e || s == 0x2f)
            return 0;
        if (s < 0x10) { *k = s < 4 ? 0 : s < 8 ? 1 : s < 12 ? 3 : 4; *bc = s & 3; }
        else if (s >= 0x18 && s < 0x1c) { *k = 2; *bc = s & 3; }
        else switch (s) {
            case 0x1c: *k = 2; *bc = 4; break;
            case 0x1e: *k = 2; *bc = 5; break;
            case 0x20: *k = 0; *bc = 4; break;
            case 0x21: *k = 3; *bc = 4; break;
            case 0x22: *k = 0; *bc = 5; break;
            case 0x23: *k = 3; *bc = 5; break;
            case 0x24: *k = 1; *bc = 4; break;
            case 0x25: *k = 4; *bc = 4; break;
            case 0x26: *k = 1; *bc = 5; break;
            case 0x27: *k = 4; *bc = 5; break;
            case 0x28: *k = 0; *bc = -1; break;
            case 0x29: *k = 3; *bc = -1; break;
            case 0x2a: *k = 2; *bc = -1; break;
            case 0x2c: *k = 1; *bc = -1; break;
            case 0x2d: *k = 4; *bc = -1; break;
            default: return 0;
        }
        *kind = 2;
        *flags = 1;
        return 1;
    }
}

static void decode_pair(dpair *d, u32 lo, u32 hi)
{
    int k, bc, kind, flags;
    d->lo = lo;
    d->hi = hi;
    d->valid = 1;
    if (hi == 0x000002ffu) {
        d->uk = 0;
    } else if (fmac_form(hi, &k, &bc, &kind, &flags)) {
        d->uk = 1;
        d->uop = (u8)k;
        d->ubc = (signed char)bc;
        d->ukind = (u8)kind;
        d->uflags = (u8)flags;
        d->umask = (u8)((hi >> 21) & 15);
        d->uft = (u8)((hi >> 16) & 31);
        d->ufs = (u8)((hi >> 11) & 31);
        d->ureg = (u8)((hi >> 6) & 31);
    } else {
        d->uk = 2;
    }
    d->lmask = (u8)((lo >> 21) & 15);
    d->lit = (u8)((lo >> 16) & 31);
    d->lis = (u8)((lo >> 11) & 31);
    d->limm = (short)((s32)(lo << 21) >> 21);
    if (hi & 0x80000000u) d->lk = 6;
    else if (lo == 0x8000033cu) d->lk = 0;
    else if (!(lo & 0x80000000u) && (lo >> 25) == 0x00) d->lk = 1;
    else if (!(lo & 0x80000000u) && (lo >> 25) == 0x01) d->lk = 2;
    else if ((lo & 0x80000000u) && (lo & 63) >= 0x3c && ((((lo >> 6) & 31) << 2) | (lo & 3)) == 0x34) d->lk = 3;
    else if ((lo & 0x80000000u) && (lo & 63) >= 0x3c && ((((lo >> 6) & 31) << 2) | (lo & 3)) == 0x35) d->lk = 4;
    else d->lk = 5;
}

VU_INLINE void upper_i(vu *v, u32 op, wr *w, const int nf)
{
    int dest = (op >> 21) & 15, ft = (op >> 16) & 31, fs = (op >> 11) & 31, fd = (op >> 6) & 31, f = op & 63;
    float *r = w->f;
    w->kind = 0;
    if (op == 0x000002ffu)                               /* NOP */
        return;
    w->mask = dest;
    if (f < 0x3c) {
        static const signed char opk[64] = {
            0, 0, 0, 0, 1, 1, 1, 1, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 2, 2, 2, 2, 2, 5, 2, 6,
            0, 3, 0, 3, 1, 4, 1, 4, 0, 3, 2, 5, 1, 4, -2, 6, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
        int k = f < 64 ? opk[f] : -1, bc;
        if (k == -1)
            return;
        if (f < 0x1c) bc = f & 3;
        else if (f == 0x1c || f == 0x20 || f == 0x21 || f == 0x24 || f == 0x25) bc = 4;
        else if (f == 0x1d || f == 0x1e || f == 0x1f || f == 0x22 || f == 0x23 || f == 0x26 || f == 0x27) bc = 5;
        else bc = -1;
        if (k == -2) {           /* OPMSUB: fd = ACC - fs.yzx * ft.zxy (xyz) */
            double a[3] = { dw2_vu_in(vf(v, fs, 1)), dw2_vu_in(vf(v, fs, 2)), dw2_vu_in(vf(v, fs, 0)) };
            double b[3] = { dw2_vu_in(vf(v, ft, 2)), dw2_vu_in(vf(v, ft, 0)), dw2_vu_in(vf(v, ft, 1)) };
            int i;
            for (i = 0; i < 3; i++)
                r[i] = dw2_vu_out(dw2_vu_in(v->acc->f[i]) - (double)dw2_vu_out(a[i] * b[i]));
            r[3] = 0;
            if (!nf) flags_note(v, r, dest & 14);
            w->mask = dest & 14;
        } else {
            fmac_i(v, k, dest, fs, ft, bc, r, k != 5 && k != 6 && !nf);
        }
        w->kind = 1;
        w->reg = fd;
    } else {
        int s = ((op >> 6) & 31) << 2 | (op & 3), bc;
        switch (s) {
        case 0x10: case 0x11: case 0x12: case 0x13: {        /* ITOF0/4/12/15 */
            static const float sc[4] = { 1.0f, 1.0f / 16, 1.0f / 4096, 1.0f / 32768 };
            int i;
            for (i = 0; i < 4; i++)
                r[i] = (float)(s32)dw2_fbits(vf(v, fs, i)) * sc[s & 3];
            w->kind = 1; w->reg = ft;
            break;
        }
        case 0x14: case 0x15: case 0x16: case 0x17: {        /* FTOI0/4/12/15 */
            static const double sc[4] = { 1.0, 16.0, 4096.0, 32768.0 };
            int i;
            for (i = 0; i < 4; i++)
                r[i] = dw2_bitsf((u32)ftoi_sat(dw2_vu_in(vf(v, fs, i)) * sc[s & 3]));
            w->kind = 1; w->reg = ft;
            break;
        }
        case 0x1d: {                                        /* ABS */
            int i;
            for (i = 0; i < 4; i++)
                r[i] = dw2_bitsf(dw2_fbits(vf(v, fs, i)) & 0x7fffffffu);
            w->kind = 1; w->reg = ft;
            break;
        }
        case 0x1f: {                                        /* CLIP fs.xyz against ft.w */
            double wv = dw2_vu_in(vf(v, ft, 3)), ww = wv < 0 ? -wv : wv;
            double x = dw2_vu_in(vf(v, fs, 0)), y = dw2_vu_in(vf(v, fs, 1)), z = dw2_vu_in(vf(v, fs, 2));
            u32 c = (v->vi[18] << 6) & 0xffffffu;
            if (x > ww) c |= 1; if (x < -ww) c |= 2;
            if (y > ww) c |= 4; if (y < -ww) c |= 8;
            if (z > ww) c |= 16; if (z < -ww) c |= 32;
            v->vi[18] = c;
            break;
        }
        case 0x2e: {                                        /* OPMULA */
            r[0] = dw2_vu_out(dw2_vu_in(vf(v, fs, 1)) * dw2_vu_in(vf(v, ft, 2)));
            r[1] = dw2_vu_out(dw2_vu_in(vf(v, fs, 2)) * dw2_vu_in(vf(v, ft, 0)));
            r[2] = dw2_vu_out(dw2_vu_in(vf(v, fs, 0)) * dw2_vu_in(vf(v, ft, 1)));
            r[3] = 0;
            if (!nf) flags_note(v, r, 14);
            w->kind = 2; w->mask = 14;
            break;
        }
        case 0x2f: break;                                   /* NOP */
        default: {
            int k;
            if (s < 0x10) { k = s < 4 ? 0 : s < 8 ? 1 : s < 12 ? 3 : 4; bc = s & 3; }
            else if (s >= 0x18 && s < 0x1c) { k = 2; bc = s & 3; }
            else switch (s) {
                case 0x1c: k = 2; bc = 4; break;   /* MULAq */
                case 0x1e: k = 2; bc = 5; break;   /* MULAi */
                case 0x20: k = 0; bc = 4; break;   /* ADDAq */
                case 0x21: k = 3; bc = 4; break;
                case 0x22: k = 0; bc = 5; break;
                case 0x23: k = 3; bc = 5; break;
                case 0x24: k = 1; bc = 4; break;
                case 0x25: k = 4; bc = 4; break;
                case 0x26: k = 1; bc = 5; break;
                case 0x27: k = 4; bc = 5; break;
                case 0x28: k = 0; bc = -1; break;  /* ADDA */
                case 0x29: k = 3; bc = -1; break;
                case 0x2a: k = 2; bc = -1; break;
                case 0x2c: k = 1; bc = -1; break;
                case 0x2d: k = 4; bc = -1; break;
                default: return;
            }
            fmac_i(v, k, dest, fs, ft, bc, r, !nf);
            w->kind = 2;
            break;
        }
        }
    }
}

/* (the interpreter's copy: every result's flags are kept) */
static void upper(vu *v, u32 op, wr *w)
{
    upper_i(v, op, w, 0);
}

static __inline__ __attribute__((always_inline)) void commit(vu *v, const wr *w)
{
    if (w->kind == 1) {
        if (w->reg)
            put_lanes(v->vf[w->reg].f, w->f, w->mask);
    } else if (w->kind == 2) {
        put_lanes(v->acc->f, w->f, w->mask);
    }
}

VU_INLINE u8 *qaddr_i(vu *v, const int unit, u32 qw)
{
    if (unit == 0 && ((qw * 16) & 0x4000u)) {              /* VU0 reaching VU1's registers */
        static dw2_qword slot;
        u32 off = (qw * 16) & 0x3ffu;
        if (off < 0x200u)
            return (u8 *)dw2_vu1_reg_word(off & 0x1f0u);
        slot.u[0] = *dw2_vu1_reg_word(off & 0x3f0u);             /* an integer register: readable, not writable here */
        slot.u[1] = slot.u[2] = slot.u[3] = 0;
        return (u8 *)&slot;
    }
    return v->mem + ((qw * 16) & (v->memsize - 1));
}
static u8 *qaddr(vu *v, u32 qw)
{
    return qaddr_i(v, v->unit, qw);
}

static float efu_in(vu *v, int fs, int lane) { return (float)dw2_vu_in(vf(v, fs, lane)); }

/* the lower instruction; returns a branch target (byte address) or -1; sets *lw for a VF load */
VU_INLINE long lower_i(vu *v, u32 op, wr *lw, const u32 pc, const int unit)
{
    int it = (op >> 16) & 31, is = (op >> 11) & 31, id = (op >> 6) & 31, dest = (op >> 21) & 15;
    s32 imm11 = (s32)(op << 21) >> 21;
    lw->kind = 0;
    if (op == 0x8000033cu)                               /* NOP (move vf0, vf0 with no lanes) */
        return -1;
    if (op & 0x80000000u) {
        int f = op & 63;
        switch (f) {
        case 0x30: set_vi(v, id, VI16(is) + VI16(it)); return -1;           /* IADD */
        case 0x31: set_vi(v, id, VI16(is) - VI16(it)); return -1;           /* ISUB */
        case 0x32: set_vi(v, it, VI16(is) + (u32)((s32)(op << 21) >> 27)); return -1;   /* IADDI imm5 */
        case 0x34: set_vi(v, id, VI16(is) & VI16(it)); return -1;           /* IAND */
        case 0x35: set_vi(v, id, VI16(is) | VI16(it)); return -1;           /* IOR */
        default: break;
        }
        if (f >= 0x3c) {
            int s = ((op >> 6) & 31) << 2 | (op & 3), lane, fsf = (op >> 21) & 3, ftf = (op >> 23) & 3;
            switch (s) {
            case 0x30: case 0x31: {                     /* MOVE, MR32 */
                lw->kind = 1; lw->reg = it; lw->mask = dest;
                for (lane = 0; lane < 4; lane++)
                    lw->f[lane] = vf(v, is, s == 0x31 ? (lane + 1) & 3 : lane);
                return -1;
            }
            case 0x34: case 0x36: {                     /* LQI, LQD */
                const float *m;
                if (s == 0x36) set_vi(v, is, VI16(is) - 1);
                m = (const float *)qaddr_i(v, unit, VI16(is));
                lw->kind = 1; lw->reg = it; lw->mask = dest;
                _mm_storeu_ps(lw->f, _mm_loadu_ps(m));
                if (s == 0x34) set_vi(v, is, VI16(is) + 1);
                return -1;
            }
            case 0x35: case 0x37: {                     /* SQI, SQD: fs to (it) */
                float *m;
                if (s == 0x37) set_vi(v, it, VI16(it) - 1);
                m = (float *)qaddr_i(v, unit, VI16(it));
                put_lanes(m, v->vf[is].f, dest);
                if (s == 0x35) set_vi(v, it, VI16(it) + 1);
                return -1;
            }
            case 0x38: case 0x39: case 0x3a: {          /* DIV, SQRT, RSQRT */
                double a = dw2_vu_in(vf(v, is, fsf)), b = dw2_vu_in(vf(v, it, ftf)), r;
                commit_q(v);
                {   /* the divide unit's status: I (invalid: 0/0, root of a negative) 0x10, D (x/0) 0x20, with
                       their sticky bits 0x400 and 0x800; programs test them (the resident ATAN2 returns 0 for
                       atan2(0, 0) on I) */
                    int neg = ((dw2_fbits(vf(v, is, fsf)) ^ dw2_fbits(vf(v, it, ftf))) & 0x80000000u) != 0;
                    double big = neg ? -3.4028234663852886e38 : 3.4028234663852886e38;
                    v->qstat = 0;
                    if (s == 0x38) {
                        if (b == 0) { v->qstat = a == 0 ? 0x410 : 0x820; r = big; }
                        else r = a / b;
                    } else if (s == 0x39) {
                        if (b < 0) v->qstat = 0x410;
                        r = sqrtf((float)(b < 0 ? -b : b));
                    } else if (b == 0) {
                        v->qstat = a == 0 ? 0xc30 : 0x820;
                        r = a == 0 ? (neg ? -0.0 : 0.0) : big;
                    } else {
                        if (b < 0) v->qstat = 0x410;
                        r = a / sqrtf((float)(b < 0 ? -b : b));
                    }
                }
                v->qpend = dw2_vu_out(r);
                v->qwait = s == 0x3a ? 13 : 7;
                return -1;
            }
            case 0x3b: commit_q(v); return -1;          /* WAITQ */
            case 0x3c: set_vi(v, it, dw2_fbits(vf(v, is, fsf)) & 0xffffu); return -1;    /* MTIR */
            case 0x3d:                                  /* MFIR */
                lw->kind = 1; lw->reg = it; lw->mask = dest;
                for (lane = 0; lane < 4; lane++) lw->f[lane] = dw2_bitsf((u32)(s32)(short)VI16(is));
                return -1;
            case 0x3e: {                                /* ILWR */
                const u32 *m = (const u32 *)qaddr_i(v, unit, VI16(is));
                for (lane = 0; lane < 4; lane++)
                    if (dest & (8 >> lane)) { set_vi(v, it, m[lane] & 0xffff); break; }
                return -1;
            }
            case 0x3f: {                                /* ISWR */
                u32 *m = (u32 *)qaddr_i(v, unit, VI16(is));
                for (lane = 0; lane < 4; lane++)
                    if (dest & (8 >> lane)) m[lane] = VI16(it);
                return -1;
            }
            case 0x40: case 0x41: {                     /* RNEXT, RGET */
                u32 r = v->vi[20];
                if (s == 0x40) {
                    u32 x = (r >> 4) & 1, y = (r >> 22) & 1;
                    r = ((r << 1) | (x ^ y)) & 0x7fffff;
                    v->vi[20] = r;
                }
                lw->kind = 1; lw->reg = it; lw->mask = dest;
                for (lane = 0; lane < 4; lane++) lw->f[lane] = dw2_bitsf(r | 0x3f800000u);
                return -1;
            }
            case 0x42: v->vi[20] = dw2_fbits(vf(v, is, fsf)) & 0x7fffff; return -1;   /* RINIT */
            case 0x43: v->vi[20] = (v->vi[20] ^ dw2_fbits(vf(v, is, fsf))) & 0x7fffff; return -1;   /* RXOR */
            case 0x64:                                  /* MFP */
                lw->kind = 1; lw->reg = it; lw->mask = dest;
                for (lane = 0; lane < 4; lane++) lw->f[lane] = dw2_bitsf(v->vi[23]);
                return -1;
            case 0x68: case 0x69: set_vi(v, it, 0); return -1;   /* XTOP, XITOP (VU1's; VU0 reads 0) */
            case 0x6c: return -1;                        /* XGKICK (VU1's) */
            case 0x7b: commit_p(v); return -1;          /* WAITP */
            default:
                if (s >= 0x70) {                        /* EFU */
                    float x = efu_in(v, is, 0), y = efu_in(v, is, 1), z = efu_in(v, is, 2), w4 = efu_in(v, is, 3), a = efu_in(v, is, fsf), p;
                    switch (s) {
                    case 0x70: p = x * x + y * y + z * z; break;                     /* ESADD */
                    case 0x71: p = 1.0f / (x * x + y * y + z * z); break;            /* ERSADD */
                    case 0x72: p = sqrtf(x * x + y * y + z * z); break;              /* ELENG */
                    case 0x73: p = 1.0f / sqrtf(x * x + y * y + z * z); break;       /* ERLENG */
                    case 0x74: p = atanf(y / x); break;                              /* EATANxy */
                    case 0x75: p = atanf(z / x); break;                              /* EATANxz */
                    case 0x76: p = x + y + z + w4; break;                            /* ESUM */
                    case 0x78: p = sqrtf(a); break;                                  /* ESQRT */
                    case 0x79: p = 1.0f / sqrtf(a); break;                           /* ERSQRT */
                    case 0x7a: p = 1.0f / a; break;                                  /* ERCPR */
                    case 0x7c: p = sinf(a); break;                                   /* ESIN */
                    case 0x7d: p = atanf(a); break;                                  /* EATAN */
                    case 0x7e: p = expf(-a); break;                                  /* EEXP */
                    default: return -1;
                    }
                    commit_p(v);
                    v->ppend = dw2_vu_out(p);
                    v->pwait = 12;
                }
                return -1;
            }
        }
        return -1;
    }
    switch (op >> 25) {
    case 0x00: {                                        /* LQ */
        const float *m = (const float *)qaddr_i(v, unit, (VI16(is) + (u32)imm11) & 0xffff);
        lw->kind = 1; lw->reg = it; lw->mask = dest;
        _mm_storeu_ps(lw->f, _mm_loadu_ps(m));
        return -1;
    }
    case 0x01: {                                        /* SQ fs to (it + imm) */
        float *m = (float *)qaddr_i(v, unit, (VI16(it) + (u32)imm11) & 0xffff);
        put_lanes(m, v->vf[is].f, dest);
        return -1;
    }
    case 0x04: {                                        /* ILW */
        const u32 *m = (const u32 *)qaddr_i(v, unit, (VI16(is) + (u32)imm11) & 0xffff);
        int lane;
        for (lane = 0; lane < 4; lane++)
            if (dest & (8 >> lane)) { set_vi(v, it, m[lane] & 0xffff); break; }
        return -1;
    }
    case 0x05: {                                        /* ISW */
        u32 *m = (u32 *)qaddr_i(v, unit, (VI16(is) + (u32)imm11) & 0xffff);
        int lane;
        for (lane = 0; lane < 4; lane++)
            if (dest & (8 >> lane)) m[lane] = VI16(it);
        return -1;
    }
    case 0x08: case 0x09: {                             /* IADDIU, ISUBIU */
        u32 imm15 = ((op >> 10) & 0x7800) | (op & 0x7ff);
        set_vi(v, it, (op >> 25) == 0x08 ? VI16(is) + imm15 : VI16(is) - imm15);
        return -1;
    }
    case 0x10: set_vi(v, 1, (v->vi[18] & 0xffffff) == (op & 0xffffff)); return -1;          /* FCEQ */
    case 0x11: v->vi[18] = op & 0xffffff; return -1;                                          /* FCSET */
    case 0x12: set_vi(v, 1, (v->vi[18] & op & 0xffffff) != 0); return -1;                    /* FCAND */
    case 0x13: set_vi(v, 1, ((v->vi[18] | op) & 0xffffff) == 0xffffff); return -1;          /* FCOR */
    case 0x14: { u32 imm12 = ((op >> 10) & 0x800) | (op & 0x7ff); flags_read(v); set_vi(v, it, (v->vi[16] & 0xfff) == imm12); return -1; }  /* FSEQ */
    case 0x15: { u32 imm12 = ((op >> 10) & 0x800) | (op & 0x7ff); flags_sync(v); v->vi[16] = (v->vi[16] & 0x3f) | (imm12 & 0xfc0); return -1; }  /* FSSET */
    case 0x16: { u32 imm12 = ((op >> 10) & 0x800) | (op & 0x7ff); flags_read(v); set_vi(v, it, v->vi[16] & imm12); return -1; }  /* FSAND */
    case 0x17: { u32 imm12 = ((op >> 10) & 0x800) | (op & 0x7ff); flags_read(v); set_vi(v, it, v->vi[16] | imm12); return -1; }  /* FSOR */
    case 0x18: flags_read(v); set_vi(v, it, (v->vi[17] & 0xffff) == VI16(is)); return -1;   /* FMEQ */
    case 0x1a: flags_read(v); set_vi(v, it, v->vi[17] & VI16(is)); return -1;                /* FMAND */
    case 0x1b: flags_read(v); set_vi(v, it, (v->vi[17] & 0xffff) | VI16(is)); return -1;     /* FMOR */
    case 0x1c: set_vi(v, it, v->vi[18] & 0xfff); return -1;                                   /* FCGET */
    case 0x20: return (long)(pc + 8 + (u32)imm11 * 8);                                     /* B */
    case 0x21: set_vi(v, it, (pc + 16) / 8); return (long)(pc + 8 + (u32)imm11 * 8);  /* BAL */
    case 0x24: return (long)(VI16(is) * 8);                                                   /* JR */
    case 0x25: { long t = (long)(VI16(is) * 8); set_vi(v, it, (pc + 16) / 8); return t; }  /* JALR */
    case 0x28: return VI16(is) == VI16(it) ? (long)(pc + 8 + (u32)imm11 * 8) : -1;        /* IBEQ */
    case 0x29: return VI16(is) != VI16(it) ? (long)(pc + 8 + (u32)imm11 * 8) : -1;        /* IBNE */
    case 0x2c: return (short)VI16(is) < 0 ? (long)(pc + 8 + (u32)imm11 * 8) : -1;         /* IBLTZ */
    case 0x2d: return (short)VI16(is) > 0 ? (long)(pc + 8 + (u32)imm11 * 8) : -1;         /* IBGTZ */
    case 0x2e: return (short)VI16(is) <= 0 ? (long)(pc + 8 + (u32)imm11 * 8) : -1;        /* IBLEZ */
    case 0x2f: return (short)VI16(is) >= 0 ? (long)(pc + 8 + (u32)imm11 * 8) : -1;        /* IBGEZ */
    default:
        return -1;
    }
}

static long lower(vu *v, u32 op, wr *lw, int *stop)
{
    (void)stop;
    return lower_i(v, op, lw, v->pc, v->unit);
}

/* run from byte address start until the E bit (and its delay slot) */
static unsigned int vu_last_pairs;      /* pairs the last vu_run executed (DW2_VUSTATS) */

static void vu_run(vu *v, u32 start)
{
    long branch = -1;
    int ending = 0, guard = 0;
    dpair *dec;
    v->pc = start & (v->microsize - 1);
    v->vf[0].f[0] = v->vf[0].f[1] = v->vf[0].f[2] = 0.0f;   /* VF0 is (0, 0, 0, 1): the fast paths read its storage */
    v->vf[0].f[3] = 1.0f;
    if (!v->scanned)
        scan_micro(v);
    dec = vu0_dec;
    while (guard++ < 500000) {
        u32 lo = *(const u32 *)(v->micro + v->pc), hi = *(const u32 *)(v->micro + v->pc + 4);
        dpair *d = &dec[v->pc >> 3];
        v->pairno++;
        wr uw, lw;
        long target = -1;
        int stop = 0;
        if (!d->valid || d->lo != lo || d->hi != hi)
            decode_pair(d, lo, hi);
        if (v->qwait && --v->qwait == 0) { q_done(v); }
        if (v->pwait && --v->pwait == 0) { v->vi[23] = dw2_fbits(v->ppend); }
        if (d->uk == 1) {
            fmac(v, d->uop, d->umask, d->ufs, d->uft, d->ubc, uw.f, d->uflags);
            uw.kind = d->ukind;
            uw.reg = d->ureg;
            uw.mask = d->umask;
        } else if (d->uk == 0) {
            uw.kind = 0;
        } else {
            upper(v, hi, &uw);
        }
        lw.kind = 0;
        switch (d->lk) {
        case 0: break;
        case 6: v->vi[21] = lo; break;                 /* I bit: the lower word is the I register */
        case 1:                                        /* LQ */
            _mm_storeu_ps(lw.f, _mm_loadu_ps((const float *)qaddr(v, (VI16(d->lis) + (u32)(s32)d->limm) & 0xffff)));
            lw.kind = 1; lw.reg = d->lit; lw.mask = d->lmask;
            break;
        case 2:                                        /* SQ */
            put_lanes((float *)qaddr(v, (VI16(d->lit) + (u32)(s32)d->limm) & 0xffff), v->vf[d->lis].f, d->lmask);
            break;
        case 3:                                        /* LQI */
            _mm_storeu_ps(lw.f, _mm_loadu_ps((const float *)qaddr(v, VI16(d->lis))));
            lw.kind = 1; lw.reg = d->lit; lw.mask = d->lmask;
            set_vi(v, d->lis, VI16(d->lis) + 1);
            break;
        case 4:                                        /* SQI */
            put_lanes((float *)qaddr(v, VI16(d->lit)), v->vf[d->lis].f, d->lmask);
            set_vi(v, d->lit, VI16(d->lit) + 1);
            break;
        default:
            target = lower(v, lo, &lw, &stop);
            break;
        }
        if (!(lw.kind == 1 && uw.kind == 1 && lw.reg == uw.reg))
            commit(v, &uw);
        commit(v, &lw);
        if (ending)
            break;
        if (hi & 0x40000000u)
            ending = 1;                                /* E bit: one more pair (the delay slot) */
        if (branch >= 0) {
            v->pc = (u32)branch & (v->microsize - 1);
            branch = -1;
        } else {
            v->pc = (v->pc + 8) & (v->microsize - 1);
        }
        if (target >= 0)
            branch = target;
    }
    vu_last_pairs = (unsigned int)guard;
    v->pc = (v->pc + 8) & (v->microsize - 1);
    flags_sync(v);
    if (guard >= 500000) {
        static int reports;
        trace("did-not-end", v->unit, start, 0);
        if (reports++ < 20) {
            char line[40];
            static const char hx[] = "0123456789abcdef";
            int k = 0, d;
            line[k++] = (char)('0' + v->unit);
            line[k++] = ' ';
            for (d = 12; d >= 0; d -= 4) line[k++] = hx[(start >> d) & 15];
            line[k++] = ' ';
            for (d = 12; d >= 0; d -= 4) line[k++] = hx[(v->pc >> d) & 15];
            line[k] = 0;
            dw2_log("vu: program did not end (unit, start, pc): ", line);
            if (v->unit == 0)
                vu0_report_caller();
        }
    }
}

/* ---------------------------------------------------------------- VU0's program memory

   InitVU (PC guard) loads the resident program (dw2_vu0_code_load); port/src/native_vu0.c checks it is there. */
static unsigned int micro_gen = 1;          /* counts the microprogram uploads (MPG) */
int dw2_vu0_micro_is(unsigned int addr, const void *code, unsigned int bytes)
{
    return addr + bytes <= 4096 && !__builtin_memcmp(vu0_micro + addr, code, bytes);
}
unsigned int dw2_vu0_micro_gen(void) { return micro_gen; }
/* InitVU (PC guard): VU0's resident program into VU0's program memory, without the VIF. Its packet (VU0_MPG_Start)
   holds two MPGs: 256 instruction pairs to address 0 (the code word at byte 0x34 of the packet, the pairs from 0x38)
   and 165 to 0x800 (the code at 0x83c, from 0x840); anything else is logged and not loaded. */
void dw2_vu0_code_load(const char *pk)
{
    const u32 *c1 = (const u32 *)(pk + 0x34), *c2 = (const u32 *)(pk + 0x83c);
    if (*c1 != 0x4a000000u || *c2 != 0x4aa50100u) {
        char line[64];
        snprintf(line, sizeof line, "%08x %08x", *c1, *c2);
        dw2_log("vu0: the resident program's packet is not as expected, not loaded: ", line);
        return;
    }
    __builtin_memcpy(vu0_micro, pk + 0x38, 0x800);
    __builtin_memcpy(vu0_micro + 0x800, pk + 0x840, 0xa5 * 8);
    VU0.scanned = 0;
    micro_gen++;
}

/* ---------------------------------------------------------------- VU0 (VCALLMS from game code) */

static void vu_run(vu *v, u32 start);

static void vu0_init(void)
{
    if (VU0.vf)
        return;
    VU0.vf = dw2_vu0.vf;
    VU0.acc = &dw2_vu0.acc;
    VU0.vi = dw2_vu0.vi;
    VU0.mem = dw2_vu0.mem;
    VU0.memsize = 4096;
    VU0.micro = vu0_micro;
    VU0.microsize = 4096;
    VU0.unit = 0;
}

/* DW2_VU0TEST=1: at the first VCALLMS, run the resident routines on known inputs and print the results beside
   libm's (the registers are restored afterwards). */
static void vu0_selftest(void)
{
    static const float angs[] = { 0.0f, 0.1f, 0.5f, 1.0f, 1.5f, 1.6f, 2.0f, 3.0f, 3.2f, 4.0f, 4.8f, 5.0f, 6.2f,
                                  6.3f, 7.0f, 10.0f, 100.0f, -0.1f, -0.5f, -1.0f, -1.6f, -2.0f, -3.0f, -3.2f,
                                  -4.0f, -4.8f, -5.0f, -6.3f, -7.0f, -10.0f, -100.0f };
    static const float yx[][2] = { { 0, 1 }, { 1, 1 }, { 1, 0 }, { 1, -1 }, { 0, -1 }, { -1, -1 }, { -1, 0 },
                                   { -1, 1 }, { 0.5f, 2 }, { 2, 0.5f }, { -300, 4 }, { 4, -300 }, { 0, 0 },
                                   { 1e-3f, 1e3f }, { 1e3f, 1e-3f } };
    static dw2_vu0_state save;
    char line[256];
    unsigned int i, j, e;
    save = dw2_vu0;
    for (i = 21; i < 32; i++) {
        snprintf(line, sizeof line, "vf%u = %g %g %g %g", i, (double)dw2_vu0.vf[i].f[0], (double)dw2_vu0.vf[i].f[1],
                 (double)dw2_vu0.vf[i].f[2], (double)dw2_vu0.vf[i].f[3]);
        dw2_log("vu0 test: ", line);
    }
    for (i = 0; i < sizeof angs / sizeof angs[0]; i++) {
        float a = angs[i], sn, cs, s2, c2;
        dw2_vu0.vf[1].f[0] = a; vu_run(&VU0, 0x00); sn = dw2_vu0.vf[1].f[0];
        dw2_vu0.vf[1].f[0] = a; vu_run(&VU0, 0x10); cs = dw2_vu0.vf[1].f[0];
        dw2_vu0.vf[1].f[0] = a; vu_run(&VU0, 0x20); s2 = dw2_vu0.vf[1].f[0]; c2 = dw2_vu0.vf[2].f[0];
        snprintf(line, sizeof line, "a=%g sin %g (%g) cos %g (%g) sincos %g %g%s", (double)a, (double)sn, sin(a),
                 (double)cs, cos(a), (double)s2, (double)c2,
                 (sn - sin(a) > 0.01 || sn - sin(a) < -0.01 || cs - cos(a) > 0.01 || cs - cos(a) < -0.01 ||
                  s2 - sin(a) > 0.01 || s2 - sin(a) < -0.01 || c2 - cos(a) > 0.01 || c2 - cos(a) < -0.01)
                 ? "  WRONG" : "");
        dw2_log("vu0 test: ", line);
    }
    for (i = 0; i < sizeof yx / sizeof yx[0]; i++) {
        float r;
        dw2_vu0.vf[1].f[0] = yx[i][0]; dw2_vu0.vf[2].f[0] = yx[i][1];
        vu_run(&VU0, 0x30); r = dw2_vu0.vf[1].f[0];
        snprintf(line, sizeof line, "atan2(%g, %g) = %g (%g)%s", (double)yx[i][0], (double)yx[i][1], (double)r,
                 atan2(yx[i][0], yx[i][1]),
                 (r - atan2(yx[i][0], yx[i][1]) > 0.01 || r - atan2(yx[i][0], yx[i][1]) < -0.01) ? "  WRONG" : "");
        dw2_log("vu0 test: ", line);
    }
    for (e = 0x40; e <= 0x80; e += 0x10) {
        for (j = 0; j < 4; j++)
            for (i = 0; i < 4; i++)
                dw2_vu0.vf[16 + j].f[i] = i == j ? 1.0f : 0.0f;
        dw2_vu0.vf[1].f[0] = 0.3f; dw2_vu0.vf[1].f[1] = -0.5f; dw2_vu0.vf[1].f[2] = 2.0f; dw2_vu0.vf[1].f[3] = 0.0f;
        dw2_vu0.vf[2].f[0] = 10.0f; dw2_vu0.vf[2].f[1] = 20.0f; dw2_vu0.vf[2].f[2] = 30.0f; dw2_vu0.vf[2].f[3] = 1.0f;
        vu_run(&VU0, e);
        for (j = 0; j < 4; j++) {
            snprintf(line, sizeof line, "entry %02x row %u: %g %g %g %g", e, j, (double)dw2_vu0.vf[16 + j].f[0],
                     (double)dw2_vu0.vf[16 + j].f[1], (double)dw2_vu0.vf[16 + j].f[2], (double)dw2_vu0.vf[16 + j].f[3]);
            dw2_log("vu0 test: ", line);
        }
    }
    dw2_vu0 = save;
}

static dw2_qword vu0_in1, vu0_in2;
static unsigned int vu0_entry;

/* a VU0 routine that did not end: its inputs and who called it */
static void vu0_report_caller(void)
{
    void *frames[24];
    char line[160];
    int n = backtrace(frames, 24);
    snprintf(line, sizeof line, "entry %02x vf1 %08x %08x %08x %08x vf2 %08x %08x %08x %08x", vu0_entry,
             vu0_in1.u[0], vu0_in1.u[1], vu0_in1.u[2], vu0_in1.u[3], vu0_in2.u[0], vu0_in2.u[1], vu0_in2.u[2],
             vu0_in2.u[3]);
    dw2_log("vu0: ", line);
    backtrace_symbols_fd(frames, n, 2);
}

/* The x87 register stack must be empty wherever game code calls out (it computes in SSE; the x87 unit only
   carries float return values). A function that returns a float to a caller that declared it void or int
   leaves one register in use per call; after eight, every float return overflows the stack and reads back as
   the default NaN (0xffc00000). DW2_X87=1 reports each change of the depth seen at a VCALLMS, with the caller. */
static int x87_depth(void)
{
    struct { unsigned int cw, sw, tw, a, b, c, d; } env;
    int n = 0, k;
    __asm__ volatile("fnstenv %0\n\tfldenv %0" : "+m"(env));
    for (k = 0; k < 8; k++)
        if (((env.tw >> (2 * k)) & 3) != 3)
            n++;
    return n;
}

static void x87_watch(void)
{
    static int on = -1, last, said;
    int d;
    if (on < 0)
        on = getenv("DW2_X87") != 0;
    if (!on || said > 40)
        return;
    d = x87_depth();
    if (d != last) {
        void *frames[24];
        char line[64];
        int n = backtrace(frames, 24);
        snprintf(line, sizeof line, "%d (was %d), blank %u", d, last, dw2_vblanks());
        dw2_log("x87: registers in use at a VCALLMS: ", line);
        backtrace_symbols_fd(frames, n, 2);
        last = d;
        said++;
    }
}

/* the interpreter's run of the resident program from `address` (MXCSR already the VU's) */
static void vu0_interpret(unsigned int address)
{
    VU0.qwait = VU0.pwait = 0;
    vu_run(&VU0, address);      /* the macros pass vcallms's operand as written: a byte address */
    commit_q(&VU0);
    commit_p(&VU0);
}

void dw2_vu0_callms(unsigned int address)
{
    static int tested;
    vu0_init();
    x87_watch();
    if (!tested) {
        tested = 1;
        if (getenv("DW2_VU0TEST"))
            vu0_selftest();
    }
    vu0_in1 = dw2_vu0.vf[1];
    vu0_in2 = dw2_vu0.vf[2];
    vu0_entry = address;
    {   /* a NaN/Inf pattern handed to a resident routine: report the first few (the routine never ends on one) */
        static int said;
        if (said < 6 && address <= 0x80 && (((vu0_in1.u[0] & 0x7f800000u) == 0x7f800000u) ||
                                            (address >= 0x40 && address <= 0x50 &&
                                             (((vu0_in1.u[1] & 0x7f800000u) == 0x7f800000u) ||
                                              ((vu0_in1.u[2] & 0x7f800000u) == 0x7f800000u))))) {
            char line[40];
            said++;
            snprintf(line, sizeof line, "blank %u", dw2_vblanks());
            dw2_log("vu0: NaN input, ", line);
            vu0_report_caller();
        }
    }
    trace("callms", 0, address, 0);
    {   /* The routine makes the VU's results itself, in every lane, used or not: the float survey's
           exceptions (DW2_FPESITES) stay masked while it runs. */
        u32 saved, masked;
        int dw2_native_vu0_call(unsigned int address, void (*interpret)(unsigned int));   /* native_vu0.c */
        __asm__ volatile("stmxcsr %0" : "=m"(saved));
        masked = (saved | 0x1f80u) & ~0x3fu;
        __asm__ volatile("ldmxcsr %0" : : "m"(masked));
        VU0.qwait = VU0.pwait = 0;     /* (a macro-mode divide still under way is dropped, as before) */
        if (!dw2_native_vu0_call(address, vu0_interpret))
            vu0_interpret(address);
        saved &= ~0x3fu;
        __asm__ volatile("ldmxcsr %0" : : "m"(saved));
    }
}

