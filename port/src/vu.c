/* port/src/vu.c: the vector units in micro mode and their VIF front ends (PC build only).

   One interpreter runs both units: VU1 (16 KB micro memory and data memory, XGKICK to the GS) for the render
   programs the game uploads through VIF1, and VU0 (4 KB each) for the resident program VU0_MPG_Start that
   game code starts with VCALLMS. VU0 shares its registers and data memory with the macro-mode state in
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
void dw2_gs_xgkick(const unsigned char *mem, unsigned int addr, unsigned int size);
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

static u8 vu1_mem[16384], vu1_micro[16384], vu0_micro[4096];
static dw2_qword vu1_vf[32], vu1_acc;
/* (port/src/native_model.c, until the programs that load it are native too: a VU1 register as it is now, in the
   stream's order on this thread) */
void dw2_vu1_vf_get(int r, unsigned int out[4])
{
    __builtin_memcpy(out, vu1_vf[r & 31].u, 16);
}
static u32 vu1_vi[32];
unsigned int dw2_vu1_i(void) { return vu1_vi[21]; }             /* the I register */
unsigned int dw2_vu1_clip(void) { return vu1_vi[18]; }          /* the clip flags */
unsigned int dw2_vu1_vi_get(int r) { return vu1_vi[r & 31]; }
void dw2_vu1_clip_set(unsigned int c) { vu1_vi[18] = c & 0xffffffu; }
unsigned int dw2_vu1_pc(void);                                  /* where an MSCNT goes on (below) */
static vu VU1 = { vu1_vf, &vu1_acc, vu1_vi, vu1_mem, 16384, vu1_micro, 16384, 1, 0, 0, 0, 0, 0 };
static vu VU0;
unsigned int dw2_vu1_pc(void) { return VU1.pc; }
/* (port/src/native_stage.c: a set-up program done in C leaves the registers as the program would) */
void dw2_vu1_vf_set(int r, const unsigned int in[4])
{
    if (r & 31)
        __builtin_memcpy(vu1_vf[r & 31].u, in, 16);
}
void dw2_vu1_acc_set(const unsigned int in[4]) { __builtin_memcpy(vu1_acc.u, in, 16); }
void dw2_vu1_vi_set(int r, unsigned int val)
{
    r &= 31;
    if (r && r < 16)
        vu1_vi[r] = val & 0xffffu;
    else if (r >= 16)
        vu1_vi[r] = val;
}
void dw2_vu1_pc_set(unsigned int pc) { VU1.pc = pc & 0x3ff8u; }
unsigned int dw2_vu1_top(void);
void dw2_vu1_kick(unsigned int qw) { dw2_gs_xgkick(VU1.mem, qw, VU1.memsize); }
static u32 vu1_top;          /* TOP for XTOP: the VIF's TOPS when the program started */
unsigned int dw2_vu1_top(void) { return vu1_top; }
static u32 vu1_itop;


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
static dpair vu1_dec[2048], vu0_dec[512];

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

/* VU1's registers as VU0 addresses them: byte offsets 0-0x1ff are VF00-VF31, 0x200-0x3ff are VI00-VI31, one per
   quadword with the value in its first word (the other words read as zero). */
unsigned int *dw2_vu1_reg_word(unsigned int offset)
{
    static unsigned int none;
    offset &= 0x3ffu;
    if (offset < 0x200u)
        return &vu1_vf[offset >> 4].u[(offset >> 2) & 3];
    if (!(offset & 0xcu))
        return &vu1_vi[(offset - 0x200u) >> 4];
    none = 0;
    return &none;
}

VU_INLINE u8 *qaddr_i(vu *v, const int unit, u32 qw)
{
    if (unit == 1)
        return vu1_mem + ((qw * 16) & 16383u);
    if (unit == 0 && ((qw * 16) & 0x4000u)) {              /* VU0 reaching VU1's registers */
        static dw2_qword slot;
        u32 off = (qw * 16) & 0x3ffu;
        if (off < 0x200u)
            return (u8 *)&vu1_vf[off >> 4];
        slot.u[0] = vu1_vi[(off - 0x200u) >> 4];             /* an integer register: readable, not writable here */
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
unsigned long long dw2_vu_cycles[4];        /* DW2_OPENINGLOG: processor cycles in VU1 programs, in their XGKICKs, in VIF1 data */
int dw2_vu_cycles_on;
static __inline__ unsigned long long vu_tsc(void) { return __builtin_ia32_rdtsc(); }
/* XGKICK. DW2_VUCHECK runs a compiled program first with its packets only noted (vu1_exec, below). */
static int kick_hold = -1, kick_n;
static u32 kick_note[2][64];
static void vu_kick(vu *v, u32 addr)
{
    u32 h = 2166136261u, a;
    if (kick_hold >= 0) {                   /* a checked run: where the packet is and what the memory holds */
        for (a = 0; a < v->memsize; a += 4)
            h = (h ^ *(const u32 *)(v->mem + a)) * 16777619u;
        if (kick_n < 32) {
            kick_note[kick_hold][kick_n * 2] = addr;
            kick_note[kick_hold][kick_n * 2 + 1] = h;
        }
        kick_n++;
        if (kick_hold == 0)
            return;
    }
    if (dw2_vu_cycles_on) {
        unsigned long long t0 = vu_tsc();
        dw2_gs_xgkick(v->mem, addr, v->memsize);
        dw2_vu_cycles[1] += vu_tsc() - t0;
        return;
    }
    dw2_gs_xgkick(v->mem, addr, v->memsize);
}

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
            case 0x68: set_vi(v, it, unit ? vu1_top : 0); return -1;     /* XTOP */
            case 0x69: set_vi(v, it, unit ? vu1_itop : 0); return -1;    /* XITOP */
            case 0x6c:                                  /* XGKICK */
                if (unit) vu_kick(v, VI16(is));
                return -1;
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
    dec = v->unit ? vu1_dec : vu0_dec;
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

/* ---------------------------------------------------------------- compiled programs (VU1)

   The interpreter spends most of a pair on finding out what the pair is. The game's VU1 programs are fixed data,
   so tools/pc_port/vu_compile.py writes each of them out as a C function, one vuc_pair() call a pair with the
   pair's words as constants (vu_compiled.h, generated into the build directory at link time). vuc_pair is the
   interpreter's loop body: upper_i and lower_i are the same code upper() and lower() run, inlined, and the
   compiler folds the decoding away. The generator adds the control flow and the one thing the interpreter cannot
   know: which results' MAC flags nothing reads (`nf`), so they need not be kept.

   A function is used only while the microprogram memory holds exactly the words it was made from (checked after
   every upload), and never for a program that reads the status register (its sticky bits need every result).
   DW2_VUC=0 turns the compiled programs off; DW2_VUC=check runs every program both ways, the compiled one first
   with its XGKICKs held back, and reports the first difference in registers, memory or packets. */
static unsigned int micro_gen = 1;          /* counts the microprogram uploads (MPG) */
/* (port/src/native_stage.c: is this program the one in VU1 micro memory at addr) */
unsigned int dw2_vu1_micro_gen(void) { return micro_gen; }
int dw2_vu0_micro_is(unsigned int addr, const void *code, unsigned int bytes)
{
    return addr + bytes <= 4096 && !__builtin_memcmp(vu0_micro + addr, code, bytes);
}
unsigned int dw2_vu0_micro_gen(void) { return micro_gen; }
int dw2_vu1_micro_is(unsigned int addr, const void *code, unsigned int bytes)
{
    return addr + bytes <= 16384 && !__builtin_memcmp(vu1_micro + addr, code, bytes);
}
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
struct vuc_unit { const char *name; u32 start, end; const u32 *code; int (*fn)(vu *v, u32 pc); };

/* nf: nothing reads this pair's MAC flags; pn: the pair counter, kept by the caller in a local; sync: the pair
   notes or reads flags, which goes by the counter in v */
VU_INLINE long vuc_pair(vu *v, const u32 pc, const u32 lo, const u32 hi, const int nf, u32 *pn, const int sync)
{
    wr uw, lw;
    long target = -1;
    ++*pn;
    if (sync)
        v->pairno = *pn;
    if (__builtin_expect(v->qwait | v->pwait, 0)) {
        if (v->qwait && --v->qwait == 0) { q_done(v); }
        if (v->pwait && --v->pwait == 0) { v->vi[23] = dw2_fbits(v->ppend); }
    }
    upper_i(v, hi, &uw, nf);
    lw.kind = 0;
    if (hi & 0x80000000u)
        v->vi[21] = lo;                             /* I bit: the lower word is the I register */
    else
        target = lower_i(v, lo, &lw, pc, 1);
    if (!(lw.kind == 1 && uw.kind == 1 && lw.reg == uw.reg))
        commit(v, &uw);
    commit(v, &lw);
    return target;
}

#ifdef DW2_VU_COMPILED
#include "vu_compiled.h"
#else
static const struct vuc_unit vuc_units[1];
#define VUC_UNITS 0
#endif

/* (port/src/native_stage.c) does VU1 micro memory hold the named program now: the build's table of the disc's
   programs (vu_compiled.h), compared with micro memory once per upload */
int dw2_vu1_program_is(const char *name)
{
    static unsigned int gen;
    static const char *last_name;
    static int last;
    int k;
    if (gen == micro_gen && last_name == name)
        return last;
    gen = micro_gen;
    last_name = name;
    last = 0;
    for (k = 0; k < VUC_UNITS; k++) {
        const struct vuc_unit *u = &vuc_units[k];
        const char *a = u->name, *b = name;
        while (*a && *a == *b) { a++; b++; }
        if (*a || *b)
            continue;
        last = u->end <= 16384 && !__builtin_memcmp(vu1_micro + u->start, u->code, u->end - u->start);
        break;
    }
    return last;
}

unsigned int dw2_vu_counts[4];              /* program-memory checks after uploads, program starts (the opening's report) */
static const struct vuc_unit *vuc_map[2048];
static unsigned int vuc_stats[4];           /* runs compiled, runs interpreted, differences found, checks */

static void vuc_remap(vu *v)
{
    int k;
    u32 a;
    __builtin_memset(vuc_map, 0, sizeof vuc_map);
    for (k = 0; k < VUC_UNITS; k++) {
        const struct vuc_unit *u = &vuc_units[k];
        if (u->end <= v->microsize && !__builtin_memcmp(v->micro + u->start, u->code, u->end - u->start))
            for (a = u->start; a < u->end; a += 8)
                vuc_map[a >> 3] = u;
    }
}

static void vuc_run(vu *v, u32 start)
{
    u32 pc = start, n0 = v->pairno;
    v->vf[0].f[0] = v->vf[0].f[1] = v->vf[0].f[2] = 0.0f;
    v->vf[0].f[3] = 1.0f;
    for (;;) {
        const struct vuc_unit *u = vuc_map[pc >> 3];
        int r;
        if (!u) {                                   /* the program went on into code that is not compiled */
            unsigned int done = v->pairno - n0;
            vu_run(v, pc);
            vu_last_pairs += done;
            return;
        }
        r = u->fn(v, pc);
        if (r == 1)
            break;
        if (r == 2) {
            static int reports;
            if (reports++ < 20)
                dw2_log("vu: compiled program did not end: ", u->name);
            break;
        }
        pc = v->pc;
    }
    flags_sync(v);
    vu_last_pairs = v->pairno - n0;
}

struct vu_snap {
    dw2_qword vf[32], acc;
    u32 vi[32];
    float qpend, ppend;
    int qwait, pwait;
    u32 qstat;
    float fl[4];
    int flmask, flpend;
    struct flent flq[4];
    int flqn;
    u32 pairno, pc;
    u8 mem[16384];
};

static void snap(vu *v, struct vu_snap *s, int put)
{
    if (put) {
        __builtin_memcpy(v->vf, s->vf, sizeof s->vf); __builtin_memcpy(v->vi, s->vi, sizeof s->vi);
        __builtin_memcpy(v->mem, s->mem, sizeof s->mem); __builtin_memcpy(v->flq, s->flq, sizeof s->flq);
        __builtin_memcpy(v->fl, s->fl, sizeof s->fl);
        *v->acc = s->acc; v->qpend = s->qpend; v->ppend = s->ppend; v->qwait = s->qwait; v->pwait = s->pwait;
        v->qstat = s->qstat; v->flmask = s->flmask; v->flpend = s->flpend; v->flqn = s->flqn; v->pairno = s->pairno;
        v->pc = s->pc;
    } else {
        __builtin_memcpy(s->vf, v->vf, sizeof s->vf); __builtin_memcpy(s->vi, v->vi, sizeof s->vi);
        __builtin_memcpy(s->mem, v->mem, sizeof s->mem); __builtin_memcpy(s->flq, v->flq, sizeof s->flq);
        __builtin_memcpy(s->fl, v->fl, sizeof s->fl);
        s->acc = *v->acc; s->qpend = v->qpend; s->ppend = v->ppend; s->qwait = v->qwait; s->pwait = v->pwait;
        s->qstat = v->qstat; s->flmask = v->flmask; s->flpend = v->flpend; s->flqn = v->flqn; s->pairno = v->pairno;
        s->pc = v->pc;
    }
}

static void vuc_checked(vu *v, u32 start)
{
    static struct vu_snap *before, *after;
    const struct vuc_unit *u = vuc_map[start >> 3];
    char what[160];
    int n1, k;
    u32 a;
    if (!before) {
        before = dw2_big_alloc(sizeof *before);
        after = dw2_big_alloc(sizeof *after);
    }
    snap(v, before, 0);
    kick_hold = 0; kick_n = 0;
    vuc_run(v, start);
    n1 = kick_n;
    snap(v, after, 0);
    snap(v, before, 1);
    kick_hold = 1; kick_n = 0;
    vu_run(v, start);
    kick_hold = -1;
    vuc_stats[3]++;
    what[0] = 0;
    if (n1 != kick_n)
        snprintf(what, sizeof what, "%d packets, the interpreter %d", n1, kick_n);
    for (k = 0; !what[0] && k < n1 && k < 32; k++)
        if (kick_note[0][k * 2] != kick_note[1][k * 2] || kick_note[0][k * 2 + 1] != kick_note[1][k * 2 + 1])
            snprintf(what, sizeof what, "packet %d: at %x, the interpreter's at %x%s", k, kick_note[0][k * 2], kick_note[1][k * 2],
                     kick_note[0][k * 2] == kick_note[1][k * 2] ? " (the memory differs)" : "");
    for (k = 1; !what[0] && k < 32; k++)
        for (a = 0; a < 4; a++)
            if (after->vf[k].u[a] != v->vf[k].u[a]) {
                snprintf(what, sizeof what, "vf%d[%u] %08x, the interpreter %08x", k, a, after->vf[k].u[a], v->vf[k].u[a]);
                break;
            }
    for (a = 0; !what[0] && a < 4; a++)
        if (after->acc.u[a] != v->acc->u[a])
            snprintf(what, sizeof what, "ACC[%u] %08x, the interpreter %08x", a, after->acc.u[a], v->acc->u[a]);
    for (k = 1; !what[0] && k < 24; k++)
        if (k != 16 && k != 17 && k != 19 && after->vi[k] != v->vi[k])
            snprintf(what, sizeof what, "vi%d %x, the interpreter %x", k, after->vi[k], v->vi[k]);
    if (!what[0] && after->pc != v->pc)
        snprintf(what, sizeof what, "ends at %x, the interpreter at %x", after->pc, v->pc);
    if (!what[0] && after->pairno != v->pairno)
        snprintf(what, sizeof what, "%u pairs, the interpreter %u", after->pairno - before->pairno, v->pairno - before->pairno);
    if (!what[0] && (after->qwait != v->qwait || after->pwait != v->pwait || dw2_fbits(after->qpend) != dw2_fbits(v->qpend) ||
                     dw2_fbits(after->ppend) != dw2_fbits(v->ppend)))
        snprintf(what, sizeof what, "the pending Q or P differs");
    for (a = 0; !what[0] && a < 16384; a += 4)
        if (*(const u32 *)(after->mem + a) != *(const u32 *)(v->mem + a))
            snprintf(what, sizeof what, "memory %x (quadword %u): %08x, the interpreter %08x", a, a >> 4,
                     *(const u32 *)(after->mem + a), *(const u32 *)(v->mem + a));
    if (what[0]) {
        char line[240];
        if (vuc_stats[2]++ < 40) {
            snprintf(line, sizeof line, "%s from %04x: %s", u ? u->name : "?", start, what);
            dw2_log("vu check: a compiled program differs: ", line);
        }
    }
}

/* run a VU1 program: compiled where it can be */
static void vu_exec(vu *v, u32 start)
{
    static int mode = -1;
    static unsigned int gen;
    if (mode < 0) {
        const char *e = getenv("DW2_VUC");
        mode = !e ? 1 : e[0] == '0' ? 0 : e[0] == 'c' ? 2 : 1;
        if (VUC_UNITS == 0)
            mode = 0;
        if (mode == 2)
            dw2_log("vu: DW2_VUC=check: every compiled program is run both ways", 0);
    }
    start &= v->microsize - 1;
    if (!mode || v->unit != 1) {
        vu_run(v, start);
        return;
    }
    if (gen != micro_gen) {
        gen = micro_gen;
        vuc_remap(v);
        dw2_vu_counts[0]++;
    }
    dw2_vu_counts[1]++;
    if (!v->scanned)
        scan_micro(v);
    if (v->eager || !vuc_map[start >> 3]) {
        vuc_stats[1]++;
        vu_run(v, start);
        return;
    }
    vuc_stats[0]++;
    if (mode == 2)
        vuc_checked(v, start);
    else if (dw2_vu_cycles_on) {
        unsigned long long t0 = vu_tsc();
        vuc_run(v, start);
        dw2_vu_cycles[0] += vu_tsc() - t0;
    } else
        vuc_run(v, start);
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

/* ---------------------------------------------------------------- VIF */

typedef struct vif {
    vu *v;
    int unit;
    u32 cycle, mode, mask, row[4], col[4], base, offset, itop, tops;
    int dbf;
    int cmd, left, num, addr, imm, usn, masked, written, cl_count;
    u32 code, fill[4];
    int nfill;
    u8 pend[24];                 /* UNPACK bytes not yet a whole vector */
    int npend;
    int direct_new;              /* (DW2_LIST=check) a DIRECT whose data has not come yet */
} vif;

static vif VIF[2];
extern int dw2_list_checking;            /* port/src/render.c: DW2_LIST=check compares the events with the list */
void r_list_seen(unsigned int kind, unsigned int a, unsigned int b);

static void vif_init(void)
{
    if (VIF[1].v)
        return;
    vu0_init();
    VIF[0].v = &VU0; VIF[0].unit = 0;
    VIF[1].v = &VU1; VIF[1].unit = 1;
}

/* the UNPACK being fed: element size in bits and elements per vector */
static void unpack_shape(int cmd, int *bits, int *elems)
{
    int vn = (cmd >> 2) & 3, vl = cmd & 3;
    *elems = vn + 1;
    *bits = vl == 3 ? 16 : 32 >> vl;
    if (vl == 3) *elems = 1;     /* V4-5: one 16-bit value per vector */
}

/* write one vector (from data, or mask-only filling when data is null) at the current UNPACK address */
static void unpack_vector(vif *x, const u32 *vals)
{
    int cl = x->cycle & 0xff, wl = (x->cycle >> 8) & 0xff, row = x->cl_count < 3 ? x->cl_count : 3, lane;
    u32 *m = (u32 *)(x->v->mem + ((u32)x->addr * 16 & (x->v->memsize - 1)));
    if (vals && !x->masked && x->mode == 0) {      /* plain data: the usual vector */
        m[0] = vals[0]; m[1] = vals[1]; m[2] = vals[2]; m[3] = vals[3];
    } else
    for (lane = 0; lane < 4; lane++) {
        int mk = x->masked ? (x->mask >> (row * 8 + lane * 2)) & 3 : 0;
        u32 d;
        if (!vals && mk == 0)
            mk = 1;              /* filling writes take ROW where the mask says data */
        switch (mk) {
        case 0:
            d = vals[lane];
            if (x->mode == 1) d += x->row[lane];
            else if (x->mode == 2) { d += x->row[lane]; x->row[lane] = d; }
            m[lane] = d;
            break;
        case 1: m[lane] = x->row[lane]; break;
        case 2: m[lane] = x->col[row]; break;
        default: break;
        }
    }
    x->addr++;
    x->written++;
    if (wl && cl) {
        x->cl_count++;
        if (cl >= wl) {          /* skipping write: after WL vectors, skip CL-WL qwords */
            if (x->cl_count >= wl) { x->addr += cl - wl; x->cl_count = 0; }
        } else if (x->cl_count >= wl) {
            x->cl_count = 0;
        }
    }
}

/* decode one vector from its packed bytes into four lanes */
static void unpack_decode(vif *x, const u8 *raw, u32 *out)
{
    int vn = (x->cmd >> 2) & 3, vl = x->cmd & 3, n = vn + 1, i;
    u32 e[4] = { 0, 0, 0, 0 };
    if (vl == 3) {               /* V4-5 */
        u32 c = raw[0] | raw[1] << 8;
        out[0] = (c & 31) << 3; out[1] = ((c >> 5) & 31) << 3; out[2] = ((c >> 10) & 31) << 3; out[3] = ((c >> 15) & 1) << 7;
        return;
    }
    for (i = 0; i < n; i++) {
        if (vl == 0) e[i] = raw[i * 4] | raw[i * 4 + 1] << 8 | raw[i * 4 + 2] << 16 | (u32)raw[i * 4 + 3] << 24;
        else if (vl == 1) { u32 h = raw[i * 2] | raw[i * 2 + 1] << 8; e[i] = x->usn ? h : (u32)(s32)(short)h; }
        else { u32 c = raw[i]; e[i] = x->usn ? c : (u32)(s32)(signed char)c; }
    }
    if (n == 1) { out[0] = out[1] = out[2] = out[3] = e[0]; }
    else if (n == 2) { out[0] = e[0]; out[1] = e[1]; out[2] = e[0]; out[3] = e[1]; }
    else if (n == 3) { out[0] = e[0]; out[1] = e[1]; out[2] = e[2]; out[3] = 0; }
    else { out[0] = e[0]; out[1] = e[1]; out[2] = e[2]; out[3] = e[3]; }
}

static int unpack_data_words(vif *x)
{
    int cl = x->cycle & 0xff, wl = (x->cycle >> 8) & 0xff, n, bits, elems;
    unpack_shape(x->cmd, &bits, &elems);
    if (wl <= cl || !wl) n = x->num;
    else n = cl * (x->num / wl) + (x->num % wl < cl ? x->num % wl : cl);
    return (n * bits * elems + 31) / 32;
}

/* ---------------------------------------------------------------- the model program's vertex loop, natively

   In a battle about 1600 of a frame's 1900 VU1 program starts are DRAW_POLY of MPG_Start (entry 0x10, code at
   0x490-0x718): for each vertex of a batch, two bone-weighted normals through the light matrices to a colour,
   two bone-weighted positions through the screen matrices to XYZ, fog and the clip flag, written as STQ, RGBA,
   XYZF2 and kicked. Interpreted it costs 31 instruction pairs a vertex. hle_draw_poly does the same arithmetic in
   the same order with SSE and leaves every register and memory word as the program does, including the values of
   the vertex after the batch that the pipelined loop reads ahead.

   It runs only when the loaded microprogram is that program (a hash of its code, taken again after each MPG),
   when the program reads no status flags (v->eager), and when the batch has no wrapped or overlapping addresses.
   The fast arithmetic differs from the VU's only if a value leaves the finite range; every chain's result is
   checked, and such a batch is run by the interpreter instead, as is the read-ahead vertex's arithmetic (exact
   form, vfix at each step: that vertex is whatever follows the batch in memory).

   DW2_VUCHECK=1 runs both on every call and reports any register or memory word that differs (the interpreter's
   result is used). DW2_VUHLE=0 turns the native routine off. */
#define HLE_DRAW_POLY_HASH 0x728db2c79c52df91ull           /* FNV-1a of micro 0x490-0x720 and the entry at 0x10 */
#define QW(i) ((float *)(mem + (((u32)(i) & 0x3ffu) << 4)))
#define QWU(i) ((u32 *)(mem + (((u32)(i) & 0x3ffu) << 4)))
#define QWU_OF(m, i) ((u32 *)((m) + (((u32)(i) & 0x3ffu) << 4)))

static u64 hle_hash_now;                     /* of the loaded program; 0 until taken */
static int hle_mode = -1;                    /* 0 off, 1 on, 2 check against the interpreter */
static unsigned int hle_native;
static unsigned int hle_fb[8];               /* why hle_draw_poly handed a batch back: 0 empty, 1 eager flags, 2 wrap, 3 overlap,
                                                4 matrices reach the output, 5 6 a value left the finite range */

static u64 hle_hash(vu *v)
{
    u64 h = 0xcbf29ce484222325ull;
    u32 a;
    for (a = 0x10; a < 0x20; a++) h = (h ^ v->micro[a]) * 0x100000001b3ull;
    for (a = 0x490; a < 0x720; a++) h = (h ^ v->micro[a]) * 0x100000001b3ull;
    return h | 1;
}

static __inline__ __m128i ftoi_v(__m128 x, float scale)
{
    __m128 sc = x * _mm_set1_ps(scale);
    __m128i r = (__m128i)__builtin_ia32_cvttps2dq(sc);
    return r ^ (__m128i)(sc >= _mm_set1_ps(2147483648.0f));      /* positive overflow saturates */
}

/* fs * ft as the VU does it (exact = the interpreter's fmac with the Inf/NaN rule at every step) */
#define MULA(x, a, b) ((x) ? (__m128)vfix((__m128)(vfix(a) * vfix(b))) : (__m128)((a) * (b)))
#define MADD(x, acc, a, b) ((x) ? (__m128)vfix((__m128)(vfix(acc) + vfix((__m128)(vfix(a) * vfix(b))))) : (__m128)((acc) + (a) * (b)))

/* light-space normal of a vertex: rows 13-15 of bone a and of bone b (before the MAX with 0) */
static __inline__ __m128 hle_normal(u8 *mem, int exact, u32 a, u32 b, __m128 n0, __m128 n1, __m128 *accout)
{
    __m128 acc = MULA(exact, _mm_loadu_ps(QW(13 + a)), SPLAT(n0, 0));
    acc = MADD(exact, acc, _mm_loadu_ps(QW(14 + a)), SPLAT(n0, 1));
    acc = MADD(exact, acc, _mm_loadu_ps(QW(15 + a)), SPLAT(n0, 2));
    acc = MADD(exact, acc, _mm_loadu_ps(QW(13 + b)), SPLAT(n1, 0));
    acc = MADD(exact, acc, _mm_loadu_ps(QW(14 + b)), SPLAT(n1, 1));
    *accout = acc;
    return MADD(exact, acc, _mm_loadu_ps(QW(15 + b)), SPLAT(n1, 2));
}

/* screen position of a vertex: rows 200-203 of bone a and of bone b */
static __inline__ __m128 hle_position(u8 *mem, int exact, u32 a, u32 b, __m128 p0, __m128 p1, __m128 s200a,
                                      __m128 s201a, __m128 *accout)
{
    __m128 acc = MULA(exact, s200a, SPLAT(p0, 0));
    acc = MADD(exact, acc, s201a, SPLAT(p0, 1));
    acc = MADD(exact, acc, _mm_loadu_ps(QW(202 + a)), SPLAT(p0, 2));
    acc = MADD(exact, acc, _mm_loadu_ps(QW(203 + a)), SPLAT(p0, 3));
    acc = MADD(exact, acc, _mm_loadu_ps(QW(200 + b)), SPLAT(p1, 0));
    acc = MADD(exact, acc, _mm_loadu_ps(QW(201 + b)), SPLAT(p1, 1));
    acc = MADD(exact, acc, _mm_loadu_ps(QW(202 + b)), SPLAT(p1, 2));
    *accout = acc;
    return MADD(exact, acc, _mm_loadu_ps(QW(203 + b)), SPLAT(p1, 3));
}

/* 1 if the batch was run here (registers and memory as the program leaves them; the packet kicked when `kick`) */
static int hle_draw_poly(vu *v, int kick)
{
    static const u32 xyz_lanes[4] = { ~0u, ~0u, ~0u, 0 };
    u8 *mem = v->mem;
    const __m128i expo = _mm_set1_epi32(0x7f800000);
    const __m128 xyz = _mm_loadu_ps((const float *)xyz_lanes), zero = _mm_set1_ps(0.0f);
    u32 top = vu1_top & 0xffffu, obase = (v->vi[14] & 0xffffu) ? 0x387u : 0x30eu;
    u32 raw = QWU(top + 3)[0] & 0xffffu, count = raw & (v->vi[8] & 0xffffu), j, maxb = 0;
    u32 vi6 = top + 4, vi7 = vi6 + count, out = obase + 4, ba, bb, clip = 0, qstat = 0, sticky = 0;
    __m128 c12, c13, c14, c15, lim, n0, n1, p0, p1, nrm, pos, acc, col, v18, st2;
    __m128i bad = _mm_set1_epi32(0), ci, pi;
    float fog, w26, clipadd, q = 0, w24, w18, y31, y24;
    dw2_qword h2, v19, v2, sum;
    if (!count || v->eager)
        return hle_fb[count ? 1 : 0]++, 0;
    if (top + 4 + count + 4 * (count + 1) > 1024 || obase + 4 + 3 * count > 1024)
        return hle_fb[2]++, 0;                                          /* an address would wrap */
    if (top < obase + 4 + 3 * count && obase < top + 4 + count + 4 * (count + 1))
        return hle_fb[3]++, 0;                                          /* the batch overlaps its output */
    for (j = 0; j < count; j++) {                          /* (the read-ahead vertex's are handled in the loop) */
        const u32 *e = QWU(vi6 + j);
        if ((e[2] & 0xffffu) > maxb) maxb = e[2] & 0xffffu;
        if ((e[3] & 0xffffu) > maxb) maxb = e[3] & 0xffffu;
    }
    if (maxb + 204 > obase)
        return hle_fb[4]++, 0;                                          /* matrices reach the output area */
    commit_q(v);
    commit_p(v);
    /* START0: the packet header (the batch's first four quadwords; word 2.y gets data word 12.y added) */
    h2 = *(dw2_qword *)QW(top + 2);
    y31 = (float)(s32)h2.u[1];
    y24 = (float)(s32)QWU(12)[1];
    sum.f[0] = sum.f[2] = sum.f[3] = 0.0f;
    sum.f[1] = y31 + y24;
    {
        __m128i yi = ftoi_v(vfix(_mm_loadu_ps(sum.f)), 1.0f);
        h2.u[1] = (u32)yi[1];
    }
    __builtin_memcpy(QW(obase + 0), QW(top + 0), 16);
    __builtin_memcpy(QW(obase + 1), QW(top + 1), 16);
    __builtin_memcpy(QW(obase + 3), QW(top + 3), 16);
    __builtin_memcpy(QW(obase + 2), &h2, 16);
    /* constants of the batch (INIT_POLY left them) */
    c12 = vfix(_mm_loadu_ps(v->vf[12].f)); c13 = vfix(_mm_loadu_ps(v->vf[13].f));
    c14 = vfix(_mm_loadu_ps(v->vf[14].f)); c15 = vfix(_mm_loadu_ps(v->vf[15].f));
    lim = vfix(_mm_loadu_ps(v->vf[29].f));
    fog = vfix(_mm_loadu_ps(v->vf[16].f))[3];
    w26 = vfix(_mm_loadu_ps(v->vf[26].f))[3];
    if (w26 < 0) w26 = -w26;
    clipadd = vfix(_mm_loadu_ps(v->vf[27].f))[0];
    w24 = vfix(_mm_loadu_ps(v->vf[24].f))[3];
    if (!(w24 > 0.0f)) w24 = 0.0f;                         /* MAX.xyzw vf24, vf24, vf00x: the w lane too */
    v19 = v->vf[19];
    v2 = v->vf[2];
    /* START1: vertex 0 */
    ba = QWU(vi6)[2] & 0xffffu;
    bb = QWU(vi6)[3] & 0xffffu;
    n0 = _mm_loadu_ps(QW(vi7)); n1 = _mm_loadu_ps(QW(vi7 + 1));
    p0 = _mm_loadu_ps(QW(vi7 + 2)); p1 = _mm_loadu_ps(QW(vi7 + 3));
    vi7 += 4;
    nrm = hle_normal(mem, 0, ba, bb, n0, n1, &acc);
    bad = (__m128i)__builtin_ia32_pmaxsw128((dw2_v8hi)bad, (dw2_v8hi)((__m128i)_mm_and_ps(nrm, xyz) & expo));
    nrm = _mm_max_ps(nrm, zero);
    pos = hle_position(mem, 0, ba, bb, p0, p1, _mm_loadu_ps(QW(200 + ba)), _mm_loadu_ps(QW(201 + ba)), &acc);
    bad = (__m128i)__builtin_ia32_pmaxsw128((dw2_v8hi)bad, (dw2_v8hi)((__m128i)pos & expo));
    ba = QWU(vi6 + 1)[2] & 0xffffu;
    bb = QWU(vi6 + 1)[3] & 0xffffu;
    for (j = 0; j < count; j++) {
        __m128 nn, pn, colacc, s200a, s201a;
        float wq = pos[3];
        int exact = j + 1 == count;                        /* the read-ahead vertex: the VU's arithmetic exactly */
        u32 f = 0, w18bits;
        w18 = fog + n0[3];
        if ((dw2_fbits(n0[3]) & 0x7f800000u) == 0x7f800000u)
            return hle_fb[5]++, 0;
        n0 = _mm_loadu_ps(QW(vi7)); n1 = _mm_loadu_ps(QW(vi7 + 1));
        /* colour of vertex j */
        colacc = c12 * SPLAT(nrm, 0);
        colacc = colacc + c13 * SPLAT(nrm, 1);
        colacc = colacc + c14 * SPLAT(nrm, 2);
        col = colacc + c15;
        bad = (__m128i)__builtin_ia32_pmaxsw128((dw2_v8hi)bad, (dw2_v8hi)((__m128i)_mm_and_ps(col, xyz) & expo));
        /* Q = 1 / w, and the clip flags of vertex j */
        if (wq == 0.0f) {
            qstat = 0x820;
            sticky |= 0x800;
            q = dw2_bitsf((dw2_fbits(wq) & 0x80000000u) | 0x7f7fffffu);
        } else {
            qstat = 0;
            q = 1.0f / wq;
        }
        if (pos[0] > w26) f |= 1; if (pos[0] < -w26) f |= 2;
        if (pos[1] > w26) f |= 4; if (pos[1] < -w26) f |= 8;
        if (pos[2] > w26) f |= 16; if (pos[2] < -w26) f |= 32;
        clip = ((clip << 6) | f) & 0xffffffu;
        /* normal of vertex j + 1 */
        nn = hle_normal(mem, exact, ba, bb, n0, n1, &acc);
        if (!exact)
            bad = (__m128i)__builtin_ia32_pmaxsw128((dw2_v8hi)bad, (dw2_v8hi)((__m128i)_mm_and_ps(nn, xyz) & expo));
        st2 = _mm_loadu_ps(QW(vi6 + j));
        v2.f[0] = st2[0];
        v2.f[1] = st2[1];
        v18 = pos * _mm_set1_ps(q);
        p0 = _mm_loadu_ps(QW(vi7 + 2));
        /* the program loads these two rows before it stores STQ; the read-ahead vertex's bone words are not bone
           numbers (they are the first words of the vertex data), so its rows can be anywhere, the output included */
        s200a = _mm_loadu_ps(QW(200 + ba));
        s201a = _mm_loadu_ps(QW(201 + ba));
        __builtin_memcpy(QW(out), v2.f, 12);                /* SQI.xyz: S, T and vf02.z; the fourth word stays */
        col = _mm_min_ps(col, lim);
        p1 = _mm_loadu_ps(QW(vi7 + 3));
        vi7 += 4;
        /* position of vertex j + 1 */
        pn = hle_position(mem, exact, ba, bb, p0, p1, s200a, s201a, &acc);
        if (!exact)
            bad = (__m128i)__builtin_ia32_pmaxsw128((dw2_v8hi)bad, (dw2_v8hi)((__m128i)pn & expo));
        nn = exact ? (__m128)vfix(_mm_max_ps(vfix(nn), zero)) : (__m128)_mm_max_ps(nn, zero);
        if (clip & 0x010410u)
            w18 = w18 + clipadd;
        ci = ftoi_v(col, 1.0f);
        v19.u[0] = (u32)ci[0]; v19.u[1] = (u32)ci[1]; v19.u[2] = (u32)ci[2];
        pi = ftoi_v(v18, 16.0f);
        {
            __m128i wi = ftoi_v(_mm_set1_ps(w18), 16.0f);
            w18bits = (u32)wi[0];
        }
        ba = QWU(vi6 + j + 2)[2] & 0xffffu;
        bb = QWU(vi6 + j + 2)[3] & 0xffffu;
        __builtin_memcpy(QW(out + 1), &v19, 16);
        {
            u32 *o = QWU(out + 2);
            o[0] = (u32)pi[0]; o[1] = (u32)pi[1]; o[2] = (u32)pi[2]; o[3] = w18bits;
        }
        out += 3;
        nrm = nn;
        pos = pn;
        if (j + 1 == count) {                              /* the registers as the last iteration leaves them */
            v->vf[18].u[0] = (u32)pi[0]; v->vf[18].u[1] = (u32)pi[1]; v->vf[18].u[2] = (u32)pi[2];
            v->vf[18].u[3] = w18bits;
        }
    }
    {
        __m128i t = (__m128i)((__m128i)bad == _mm_set1_epi32(0x7f800000));
        if (__builtin_ia32_movmskps((__m128)t))
            return hle_fb[6]++, 0;                                      /* a value left the finite range: the interpreter's job */
    }
    _mm_storeu_ps(v->vf[1].f, p0); _mm_storeu_ps(v->vf[3].f, p1);
    v->vf[2] = v2;
    _mm_storeu_ps(v->vf[17].f, pos);
    v->vf[19] = v19;
    __builtin_memcpy(&v->vf[20], QW(200 + (QWU(vi6 + count)[3] & 0xffffu)), 16);
    __builtin_memcpy(&v->vf[21], QW(201 + (QWU(vi6 + count)[3] & 0xffffu)), 16);
    __builtin_memcpy(&v->vf[22], QW(202 + (QWU(vi6 + count)[3] & 0xffffu)), 16);
    __builtin_memcpy(&v->vf[23], QW(203 + (QWU(vi6 + count)[3] & 0xffffu)), 16);
    {
        dw2_qword n;
        _mm_storeu_ps(n.f, nrm);
        n.f[3] = w24;
        v->vf[24] = n;
    }
    _mm_storeu_ps(v->vf[28].f, n1);
    _mm_storeu_ps(v->vf[31].f, n0);
    _mm_storeu_ps(v->acc->f, acc);
    v->vi[22] = dw2_fbits(q);
    v->vi[16] = ((v->vi[16] & ~0x30u) | qstat | sticky);
    v->vi[18] = clip;
    v->vi[1] = 1;
    v->vi[2] = raw;
    v->vi[3] = bb;
    v->vi[4] = ba;
    v->vi[5] = top;
    v->vi[6] = (top + 4 + count) & 0xffffu;
    v->vi[7] = vi7 & 0xffffu;
    v->vi[11] = 0;
    v->vi[12] = obase;
    v->vi[13] = out & 0xffffu;
    v->vi[14] = (1u - (v->vi[14] & 0xffffu)) & 0xffffu;
    flags_note(v, v->vf[17].f, 15);
    flags_sync(v);
    v->pc = 0x720;
    if (kick)
        dw2_gs_xgkick(v->mem, obase, v->memsize);
    return 1;
}

/* run DRAW_POLY: natively when it applies, else (or also, to compare) interpreted */
static void run_draw_poly(vu *v, u32 start)
{
    static dw2_qword s_vf[32], s_acc;
    static u32 s_vi[32];
    static u8 *s_mem;
    static int reports;
    if (hle_mode < 0) {
        const char *e = getenv("DW2_VUHLE");
        hle_mode = getenv("DW2_VUCHECK") ? 2 : (e && e[0] == '0') ? 0 : 1;
    }
    if (!hle_hash_now || !v->scanned) {
        if (!v->scanned)
            scan_micro(v);
        hle_hash_now = hle_hash(v);
        if (getenv("DW2_TRACE")) {
            char line[40];
            snprintf(line, sizeof line, "%08x%08x", (u32)(hle_hash_now >> 32), (u32)hle_hash_now);
            dw2_log("vu: DRAW_POLY code hash ", line);
        }
    }
    if (!hle_mode || hle_hash_now != (HLE_DRAW_POLY_HASH | 1)) {
        vu_exec(v, start);
        return;
    }
    if (hle_mode == 1) {
        if (!hle_draw_poly(v, 1))
            vu_exec(v, start);
        else
            hle_native++;
        return;
    }
    /* check: the native result against the interpreter's, from the same state */
    {
        static unsigned int calls;
        if (++calls % 20000 == 0) {
            char line[64];
            snprintf(line, sizeof line, "%u batches, %u run natively, %d reports", calls, hle_native, reports);
            dw2_log("vu check: ", line);
        }
    }
    if (!s_mem)
        s_mem = dw2_big_alloc(2 * 16384);
    __builtin_memcpy(s_vf, v->vf, sizeof s_vf);
    s_acc = *v->acc;
    __builtin_memcpy(s_vi, v->vi, sizeof s_vi);
    __builtin_memcpy(s_mem, v->mem, 16384);
    if (hle_draw_poly(v, 0)) {
        static dw2_qword h_vf[32], h_acc;
        hle_native++;
        static u32 h_vi[32];
        u32 k, bad = 0;
        __builtin_memcpy(h_vf, v->vf, sizeof h_vf);
        h_acc = *v->acc;
        __builtin_memcpy(h_vi, v->vi, sizeof h_vi);
        __builtin_memcpy(s_mem + 16384, v->mem, 16384);
        __builtin_memcpy(v->vf, s_vf, sizeof s_vf);
        *v->acc = s_acc;
        __builtin_memcpy(v->vi, s_vi, sizeof s_vi);
        __builtin_memcpy(v->mem, s_mem, 16384);
        vu_exec(v, start);
        for (k = 0; k < 32 * 4 && reports < 40; k++)
            if (v->vf[k / 4].u[k % 4] != h_vf[k / 4].u[k % 4] && k / 4) {
                char line[96];
                snprintf(line, sizeof line, "vf%u lane %u: %08x, native %08x", k / 4, k % 4, v->vf[k / 4].u[k % 4], h_vf[k / 4].u[k % 4]);
                dw2_log("vu check: ", line);
                reports++; bad = 1;
            }
        for (k = 0; k < 4 && reports < 40; k++)
            if (v->acc->u[k] != h_acc.u[k]) {
                char line[96];
                snprintf(line, sizeof line, "ACC lane %u: %08x, native %08x", k, v->acc->u[k], h_acc.u[k]);
                dw2_log("vu check: ", line);
                reports++; bad = 1;
            }
        for (k = 1; k < 24 && reports < 40; k++)
            if (v->vi[k] != h_vi[k] && k != 17 && k != 19) {
                char line[96];
                snprintf(line, sizeof line, "vi%u: %08x, native %08x", k, v->vi[k], h_vi[k]);
                dw2_log("vu check: ", line);
                reports++; bad = 1;
            }
        if (v->vi[17] != h_vi[17] && reports < 40) {
            char line[96];
            snprintf(line, sizeof line, "MAC flags: %08x, native %08x", v->vi[17], h_vi[17]);
            dw2_log("vu check: ", line);
            reports++; bad = 1;
        }
        for (k = 0; k < 4096 && reports < 40; k++)
            if (((u32 *)v->mem)[k] != ((u32 *)(s_mem + 16384))[k]) {
                char line[96];
                snprintf(line, sizeof line, "memory quadword %u word %u: %08x, native %08x", k / 4, k % 4,
                         ((u32 *)v->mem)[k], ((u32 *)(s_mem + 16384))[k]);
                dw2_log("vu check: ", line);
                reports++; bad = 1;
            }
        if (bad && reports <= 40) {
            char line[64];
            snprintf(line, sizeof line, "top %u count %u", vu1_top & 0xffffu, QWU_OF(s_mem, (vu1_top & 0xffffu) + 3)[0] & 0x7fffu);
            dw2_log("vu check: a DRAW_POLY batch differs: ", line);
        }
    } else {
        vu_exec(v, start);
    }
}

/* ---------------------------------------------------------------- Stage_base_code3 (THIRD_*) natively

   The stage shader for lit, textured, fogged cells known to be inside the view (docs/pc_port/vu1_programs.md
   3.1, program 7; VU 0x3800-0x3af8). In a battle it is the busiest interpreted program: each MSCNT resumes it at
   0x3ae8 (`b THIRD_START`). Input at TOP: qw TOP.x = groups; per group a word of sets (.x), a three-quadword
   GIF/A+D header and per set a GIF tag (NLOOP in x) with N positions, N normals, N colours and N UVs. Per vertex:
   light = max(0, light directions . normal) through the light colour matrix (+ ambient), times the vertex colour,
   min 255, ftoi0 (A = vf30.x); position through the screen matrix, x/y/z * Q, fog = vf30.z + vf30.w * Q in [0, 255],
   ftoi4; STQ = (u, v, 1) * Q; clip-space position through clipw, and the ADC bit (0x8000 in XYZF's word 3) when
   any of the triangle's last three vertices is outside. Output STQ, RGBAQ, XYZF2 from TOP + 0x106, then XGKICK.

   This runs the program's own instruction sequence, with the interpreter's arithmetic (fmac: the Inf/NaN rule on
   operands, product and sum; FTOI and CLIP through dw2_vu_in in double), every load and store in program order (so
   overlapping input and output behave the same), and leaves registers, ACC, Q and the status, clip and MAC flags
   as the interpreter does. DW2_VUCHECK=1 runs both and compares; DW2_VUHLE=0 turns it off. */
static __inline__ __m128 vmul(__m128 a, __m128 b) { return vfix(vfix(a) * vfix(b)); }
static __inline__ __m128 vmadd(__m128 acc, __m128 a, __m128 b) { return vfix(vfix(acc) + vfix(vfix(a) * vfix(b))); }
static __inline__ __m128 vmax(__m128 a, __m128 b) { return vfix(_mm_max_ps(vfix(a), vfix(b))); }
static __inline__ __m128 vmin(__m128 a, __m128 b) { return vfix(_mm_min_ps(vfix(a), vfix(b))); }
static __inline__ __m128 lanes(__m128 d, __m128 r, int mask)
{
    __m128 m = _mm_loadu_ps((const float *)lane_mask[mask]);
    return _mm_or_ps(_mm_and_ps(m, r), _mm_andnot_ps(m, d));
}
#define BC(x, k) _mm_set1_ps((x)[k])
#define LDQ(i) _mm_loadu_ps(QW(i))
#define STQ(i, r) _mm_storeu_ps(QW(i), (r))

static __m128 ftoi_lanes(__m128 x, double sc)
{
    float in[4], out[4];
    int i;
    _mm_storeu_ps(in, x);
    for (i = 0; i < 4; i++)
        out[i] = dw2_bitsf((u32)ftoi_sat(dw2_vu_in(in[i]) * sc));
    return _mm_loadu_ps(out);
}

static u64 third_hash_seen;
static unsigned int third_gen;
#define THIRD_HASH 0x53a8885ba6b03dedull     /* DW2_TRACE prints "vu: THIRD code hash" for the loaded code */

static u64 third_hash(vu *v)
{
    u64 h = 0xcbf29ce484222325ull;
    u32 a;
    for (a = 0x3800; a < 0x3af8; a++) h = (h ^ v->micro[a]) * 0x100000001b3ull;
    return h | 1;
}

/* 1 if the batch was run here (the packet kicked when `kick`) */
#define B(x, k) _mm_set1_ps((x)[k])
static int hle_third(vu *v, int kick)
{
    u8 *mem = v->mem;
    const __m128 zero = _mm_set1_ps(0.0f);
    __m128 m1, m2, m3, m4, m5, m6, m7, m9, m10, m11, m12, m13, m14, m15, m16, f30, f0, iv, qv;
    __m128 f8, f17, f18, f20, f21, f24, f25, f26, f27, f28, f29, f31, acc, last_mul = zero;
    u32 vi[16], top = vu1_top & 0xffffu, clip, st16, qstat = v->qstat;
    float q;
    int k, have_mul = 0;
    if (v->eager)
        return 0;
    {   /* every set has vertices (with N = 0 the program would count 65535 down): else the interpreter */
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
    }
    commit_q(v);
    commit_p(v);
    for (k = 0; k < 16; k++)
        vi[k] = v->vi[k] & 0xffffu;
    vi[0] = 0;
    st16 = v->vi[16];
    clip = v->vi[18];
    q = qreg(v);
    iv = _mm_set1_ps(dw2_bitsf(v->vi[21]));
    f0 = (__m128){ 0.0f, 0.0f, 0.0f, 1.0f };
#define R(k) _mm_loadu_ps(v->vf[k].f)
    m1 = R(1); m2 = R(2); m3 = R(3); m4 = R(4); m5 = R(5); m6 = R(6); m7 = R(7);
    m9 = R(9); m10 = R(10); m11 = R(11); m12 = R(12); m13 = R(13); m14 = R(14); m15 = R(15); m16 = R(16);
    f30 = R(30);
    f8 = R(8); f17 = R(17); f18 = R(18); f20 = R(20); f21 = R(21); f24 = R(24); f25 = R(25); f26 = R(26);
    f27 = R(27); f28 = R(28); f29 = R(29); f31 = R(31);
#undef R
    acc = _mm_loadu_ps(v->acc->f);
#define DIVQ() do { \
        double a_ = dw2_vu_in(1.0f), b_ = dw2_vu_in(f28[3]), r_; \
        int neg_ = (dw2_fbits(f28[3]) & 0x80000000u) != 0; \
        qstat = 0; \
        if (b_ == 0) { qstat = a_ == 0 ? 0x410 : 0x820; r_ = neg_ ? -3.4028234663852886e38 : 3.4028234663852886e38; } \
        else r_ = a_ / b_; \
        q = dw2_vu_out(r_); \
        st16 = (st16 & ~0x30u) | qstat; \
    } while (0)
    /* 3ae8 b THIRD_START; THIRD_START */
    vi[1] = top;
    vi[2] = (vi[1] + 0x106) & 0xffff;
    vi[8] = (vi[1] + 1) & 0xffff;
    for (;;) {                                         /* THIRD_GROUP_LOOP */
        f25 = LDQ(vi[8] + 1); f26 = LDQ(vi[8] + 2); f27 = LDQ(vi[8] + 3);
        vi[3] = 3;
        STQ(vi[2] + 0, f25); STQ(vi[2] + 1, f26); STQ(vi[2] + 2, f27);
        vi[7] = (vi[2] + vi[3]) & 0xffff;
        vi[3] = 4;
        vi[6] = (vi[3] + vi[8]) & 0xffff;
        for (;;) {                                     /* THIRD_SETDATA_LOOP */
            vi[10] = QWU(vi[6])[0] & 0xffff;
            vi[14] = QWU(vi[6])[3] & 0xffff;
            vi[11] = 0x7fff;
            vi[3] = (vi[6] + 1) & 0xffff;
            vi[12] = vi[10] & vi[11];
            vi[4] = (vi[3] + vi[12]) & 0xffff;
            vi[5] = (vi[4] + vi[12]) & 0xffff;
            f8 = LDQ(vi[4]); vi[4] = (vi[4] + 1) & 0xffff;
            f17 = LDQ(vi[3]); vi[3] = (vi[3] + 1) & 0xffff;
            f20 = LDQ(vi[6]);
            vi[13] = (vi[11] + 1) & 0xffff;
            acc = vmul(m5, B(f8, 0));
            acc = vmadd(acc, m6, B(f8, 1));
            vi[6] = (vi[5] + vi[12]) & 0xffff;
            f29 = vmadd(acc, m7, B(f8, 2));
            STQ(vi[7], f20); vi[7] = (vi[7] + 1) & 0xffff;
            acc = vmul(m1, B(f17, 0));
            acc = vmadd(acc, m2, B(f17, 1));
            acc = vmadd(acc, m3, B(f17, 2));
            f28 = vmadd(acc, m4, B(f0, 3));
            clip = 0;
            f8 = vmax(f29, B(f0, 0));
            DIVQ();
            for (;;) {                                 /* THIRD_LOOP */
                __m128 t;
                acc = vmul(m9, B(f8, 0));
                acc = vmadd(acc, m10, B(f8, 1));
                acc = vmadd(acc, m11, B(f8, 2));
                f21[3] = f30[0];                                                   /* mr32.w vf21, vf30 */
                f8 = vmadd(acc, m12, B(f0, 3));
                f21 = lanes(f21, LDQ(vi[5]), 14); vi[5] = (vi[5] + 1) & 0xffff;     /* lqi.xyz */
                qv = _mm_set1_ps(q);
                acc = lanes(acc, vmul(f0, B(f30, 2)), 1);                          /* mula.w ACC, vf00, vf30z */
                f28 = lanes(f28, vmadd(acc, f30, qv), 1);                          /* madd.w vf28, vf30, Q */
                f31 = lanes(f31, vmul(f28, qv), 14);                               /* mul.xyz vf31, vf28, Q */
                f21 = lanes(f21, vmul(f21, f8), 14);                               /* mul.xyz vf21, vf21, vf08 */
                acc = vmul(m13, B(f17, 0));
                f20[2] = f0[3];                                                    /* mr32.z vf20, vf00 */
                acc = vmadd(acc, m14, B(f17, 1));
                f20 = lanes(f20, LDQ(vi[6]), 12); vi[6] = (vi[6] + 1) & 0xffff;    /* lqi.xy */
                f31 = lanes(f31, vmin(f28, iv), 1);                                /* mini.w vf31, vf28, I */
                f21 = vmin(f21, iv);
                acc = vmadd(acc, m15, B(f17, 2));
                f24 = vmadd(acc, m16, B(f0, 3));
                f17 = LDQ(vi[3]); vi[3] = (vi[3] + 1) & 0xffff;
                f31 = lanes(f31, vmax(f31, B(f0, 0)), 1);                          /* max.w vf31, vf31, vf00x */
                f21 = ftoi_lanes(f21, 1.0);
                f8 = LDQ(vi[4]); vi[4] = (vi[4] + 1) & 0xffff;
                acc = vmul(m5, B(f8, 0));
                acc = vmadd(acc, m6, B(f8, 1));
                f18 = ftoi_lanes(f31, 16.0);
                {                                                                  /* clipw.xyz vf24, vf24 */
                    double wv = dw2_vu_in(f24[3]), ww = wv < 0 ? -wv : wv;
                    double x = dw2_vu_in(f24[0]), y = dw2_vu_in(f24[1]), z = dw2_vu_in(f24[2]);
                    u32 c = (clip << 6) & 0xffffffu;
                    if (x > ww) c |= 1; if (x < -ww) c |= 2;
                    if (y > ww) c |= 4; if (y < -ww) c |= 8;
                    if (z > ww) c |= 16; if (z < -ww) c |= 32;
                    clip = c;
                }
                vi[7] = (vi[7] + 3) & 0xffff;
                f29 = vmadd(acc, m7, B(f8, 2));
                STQ(vi[7] - 2, f21);
                acc = vmul(m1, B(f17, 0));
                acc = vmadd(acc, m2, B(f17, 1));
                vi[2] = dw2_fbits(f18[3]) & 0xffff;                                /* mtir vi02, vf18w */
                acc = vmadd(acc, m3, B(f17, 2));
                STQ(vi[7] - 1, f18);
                f28 = vmadd(acc, m4, B(f0, 3));
                vi[12] = (vi[12] - 1) & 0xffff;
                t = vmul(f20, qv);                                                 /* mul.xyz vf20, vf20, Q */
                last_mul = t;
                have_mul = 1;
                f20 = lanes(f20, t, 14);
                vi[1] = (clip & 0x3ffff) != 0;                                     /* fcand vi01, 0x3ffff */
                f8 = vmax(f29, B(f0, 0));
                vi[9] = (vi[2] + vi[13]) & 0xffff;
                k = vi[1] != 0;                                                    /* ibeq vi01, vi00 */
                DIVQ();
                if (k)
                    QWU(vi[7] - 1)[3] = vi[9];                                     /* isw.w vi09, -1(vi07) */
                k = vi[12] != 0;                                                   /* ibne vi12, vi00 */
                STQ(vi[7] - 3, f20);
                if (!k)
                    break;
            }
            vi[1] = QWU(vi[8])[0] & 0xffff;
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
    vi[2] = 0x106;
    vi[2] = (vi[2] + vi[3]) & 0xffff;
    if (kick)
        dw2_gs_xgkick(v->mem, vi[2], v->memsize);
    /* the registers as the interpreter leaves them */
#define W(k, x) _mm_storeu_ps(v->vf[k].f, (x))
    W(8, f8); W(17, f17); W(18, f18); W(20, f20); W(21, f21); W(24, f24); W(25, f25); W(26, f26); W(27, f27);
    W(28, f28); W(29, f29); W(31, f31);
#undef W
    _mm_storeu_ps(v->acc->f, acc);
    for (k = 1; k < 16; k++)
        v->vi[k] = vi[k];
    v->vi[18] = clip;
    v->vi[22] = dw2_fbits(q);
    v->qpend = q;
    v->qstat = qstat;
    v->qwait = 0;
    v->vi[16] = st16;
    if (have_mul) {                                    /* MAC flags: the last flag-setting FMAC (mul.xyz vf20) */
        float r[4];
        _mm_storeu_ps(r, last_mul);
        set_flags(v, r, 14);
    }
    v->pc = 0x3ae8;
    return 1;
}
#undef DIVQ
#undef B

/* DW2_VUCHECK: the native program and the interpreter from the same state; report the differences in registers,
   flags and VU memory (the interpreter's result stays) */
static void vu1_compare(vu *v, const char *name, u32 start, int (*native)(vu *, int))
{
    static dw2_qword s_vf[32], s_acc, h_vf[32], h_acc;
    static u32 s_vi[32], h_vi[32];
    static u8 *s_mem;
    static int reports;
    static unsigned int calls, same;
    u32 k, bad = 0;
    char line[128];
    if (!s_mem)
        s_mem = dw2_big_alloc(2 * 16384);
    __builtin_memcpy(s_vf, v->vf, sizeof s_vf);
    s_acc = *v->acc;
    __builtin_memcpy(s_vi, v->vi, sizeof s_vi);
    __builtin_memcpy(s_mem, v->mem, 16384);
    if (!native(v, 0)) {
        vu_exec(v, start);
        return;
    }
    __builtin_memcpy(h_vf, v->vf, sizeof h_vf);
    h_acc = *v->acc;
    __builtin_memcpy(h_vi, v->vi, sizeof h_vi);
    __builtin_memcpy(s_mem + 16384, v->mem, 16384);
    __builtin_memcpy(v->vf, s_vf, sizeof s_vf);
    *v->acc = s_acc;
    __builtin_memcpy(v->vi, s_vi, sizeof s_vi);
    __builtin_memcpy(v->mem, s_mem, 16384);
    vu_exec(v, start);
    calls++;
    for (k = 4; k < 32 * 4 && reports < 40; k++)
        if (v->vf[k / 4].u[k % 4] != h_vf[k / 4].u[k % 4]) {
            snprintf(line, sizeof line, "%s vf%u lane %u: %08x, native %08x", name, k / 4, k % 4, v->vf[k / 4].u[k % 4], h_vf[k / 4].u[k % 4]);
            dw2_log("vu check: ", line); reports++; bad = 1;
        }
    for (k = 0; k < 4 && reports < 40; k++)
        if (v->acc->u[k] != h_acc.u[k]) {
            snprintf(line, sizeof line, "%s ACC lane %u: %08x, native %08x", name, k, v->acc->u[k], h_acc.u[k]);
            dw2_log("vu check: ", line); reports++; bad = 1;
        }
    for (k = 1; k < 24 && reports < 40; k++)
        if (v->vi[k] != h_vi[k] && k != 19 && k != 20) {
            snprintf(line, sizeof line, "%s vi%u: %08x, native %08x", name, k, v->vi[k], h_vi[k]);
            dw2_log("vu check: ", line); reports++; bad = 1;
        }
    if (v->pc != 0x3ae8 && reports < 40) {
        snprintf(line, sizeof line, "%s pc %04x", name, v->pc);
        dw2_log("vu check: ", line); reports++; bad = 1;
    }
    for (k = 0; k < 4096 && reports < 40; k++)
        if (((u32 *)v->mem)[k] != ((u32 *)(s_mem + 16384))[k]) {
            snprintf(line, sizeof line, "%s memory quadword %u word %u: %08x, native %08x", name, k / 4, k % 4,
                     ((u32 *)v->mem)[k], ((u32 *)(s_mem + 16384))[k]);
            dw2_log("vu check: ", line); reports++; bad = 1;
        }
    if (!bad)
        same++;
    if (calls % 5000 == 0) {
        snprintf(line, sizeof line, "%s: %u batches compared, %u the same, %d reports", name, calls, same, reports);
        dw2_log("vu check: ", line);
    }
}

/* run THIRD from its MSCNT: natively when it applies, else (or also, to compare) interpreted */
static void run_third(vu *v)
{
    if (hle_mode < 0) {
        const char *e = getenv("DW2_VUHLE");
        hle_mode = getenv("DW2_VUCHECK") ? 2 : (e && e[0] == '0') ? 0 : 1;
    }
    if (third_gen != micro_gen) {
        third_gen = micro_gen;
        third_hash_seen = third_hash(v);
        if (getenv("DW2_TRACE")) {
            char line[40];
            snprintf(line, sizeof line, "%08x%08x", (u32)(third_hash_seen >> 32), (u32)third_hash_seen);
            dw2_log("vu: THIRD code hash ", line);
        }
    }
    if (!hle_mode || third_hash_seen != THIRD_HASH) {
        vu_exec(v, v->pc);
        return;
    }
    if (hle_mode == 1) {
        if (!hle_third(v, 1))
            vu_exec(v, v->pc);
        return;
    }
    vu1_compare(v, "THIRD", v->pc, hle_third);
}

/* DW2_VUSTATS=N: every N vertical blanks, the VU1 programs by time: start address, a hash of the 256 bytes of code
   from there (programs share addresses; MSCNT continues the last one), calls, interpreted pairs and microseconds */
#define VUS_N 64
static struct { u32 start; u32 hash; unsigned int calls, pairs; unsigned long long us; } vus[VUS_N];
static void vu_stats(vu *v, u32 start, unsigned int us)
{
    static int every = -2;
    static unsigned int last_blank;
    static u32 last_hash;
    u32 h = 2166136261u, a;
    int k;
    if (every == -2) {
        const char *e = getenv("DW2_VUSTATS");
        every = e ? atoi(e) : -1;
    }
    if (every <= 0)
        return;
    for (a = 0; a < 256; a++)                 /* MSCNT (0x10000 | the resume address): the code from there */
        h = (h ^ v->micro[((start & 0xffff) + a) & (v->microsize - 1)]) * 16777619u;
    (void)last_hash;
    for (k = 0; k < VUS_N; k++)
        if ((vus[k].start == start && vus[k].hash == h) || !vus[k].calls) {
            vus[k].start = start;
            vus[k].hash = h;
            vus[k].calls++;
            vus[k].pairs += vu_last_pairs;
            vus[k].us += us;
            break;
        }
    if (dw2_vblanks() - last_blank >= (unsigned int)every) {
        unsigned long long total = 0;
        last_blank = dw2_vblanks();
        for (k = 0; k < VUS_N; k++)
            total += vus[k].us;
        dw2_log("vu stats: start hash calls pairs ms share", 0);
        {
            char fb[96];
            snprintf(fb, sizeof fb, "draw_poly native %u, handed back: empty %u eager %u wrap %u overlap %u matrices %u range %u %u",
                     hle_native, hle_fb[0], hle_fb[1], hle_fb[2], hle_fb[3], hle_fb[4], hle_fb[5], hle_fb[6]);
            dw2_log("  ", fb);
            for (k = 0; k < 8; k++) hle_fb[k] = 0;
            hle_native = 0;
            snprintf(fb, sizeof fb, "compiled runs %u, interpreted %u; checked %u, differences %u", vuc_stats[0], vuc_stats[1],
                     vuc_stats[3], vuc_stats[2]);
            dw2_log("  ", fb);
            vuc_stats[0] = vuc_stats[1] = 0;
        }
        for (;;) {
            int best = -1;
            char line[96];
            for (k = 0; k < VUS_N; k++)
                if (vus[k].calls && (best < 0 || vus[k].us > vus[best].us))
                    best = k;
            if (best < 0)
                break;
            snprintf(line, sizeof line, "%s%04x %08x %7u %10u %7u %3u%%", vus[best].start >> 16 ? "cnt " : "cal ", vus[best].start & 0xffff, vus[best].hash,
                     vus[best].calls, vus[best].pairs, (unsigned int)(vus[best].us / 1000),
                     total ? (unsigned int)(vus[best].us * 100 / total) : 0);
            if (vus[best].us * 50 >= total)
                dw2_log("  ", line);
            vus[best].calls = 0;
        }
        for (k = 0; k < VUS_N; k++)
            vus[k].calls = 0, vus[k].pairs = 0, vus[k].us = 0;
    }
}

static int vu1_dump_out;
/* DW2_GSCENSUS: VU1 program starts by the address of the data that started them and the program's start (byte
   address; continued programs as 0x80000000 | where they go on), every 600 vertical blanks to vucensus.txt */
extern unsigned int dw2_census_src;
extern int dw2_census_on;
static struct vcen { u32 src, start, n; } *vcens;
static int nvcens;
static void vu_census(u32 start)
{
    u32 src = dw2_census_src;
    static unsigned int dumped;
    int i;
    if (!vcens)
        vcens = dw2_big_alloc(16384 * sizeof *vcens);
    static int *slot;
    u32 h = (src * 0x9e3779b1u ^ start * 0x85ebca6bu) >> 17;
    if (!slot) {
        slot = dw2_big_alloc(32768 * sizeof *slot);
        for (i = 0; i < 32768; i++)
            slot[i] = -1;
    }
    for (;; h = (h + 1) & 32767) {
        i = slot[h];
        if (i < 0 || (vcens[i].src == src && vcens[i].start == start))
            break;
    }
    if (i >= 0)
        vcens[i].n++;
    else if (nvcens < 16384) {
        slot[h] = nvcens;
        vcens[nvcens].src = src;
        vcens[nvcens].start = start;
        vcens[nvcens++].n = 1;
    }
    if (dw2_vblanks() / 600 != dumped) {
        static char *buf;
        int fd, o = 0;
        int open(const char *path, int flags, ...), write(int fd, const void *b, unsigned int n), close(int fd);
        dumped = dw2_vblanks() / 600;
        if (!buf)
            buf = dw2_big_alloc(16384 * 48);
        for (i = 0; i < nvcens; i++)
            o += snprintf(buf + o, 48, "vu1 src %08x start %08x n %u\n", vcens[i].src, vcens[i].start, vcens[i].n);
        fd = open("vucensus.txt", 0x241, 0644);
        if (fd >= 0) {
            write(fd, buf, (unsigned int)o);
            close(fd);
        }
    }
}

/* (port/src/native_stage.c, native_model.c) VU1 data memory by quadword, read and written */
void dw2_vu1_mem_get(unsigned int qw, unsigned int n, unsigned int *out)
{
    unsigned int k;
    for (k = 0; k < n; k++)
        __builtin_memcpy(out + k * 4, vu1_mem + ((qw + k) & 1023) * 16, 16);
}
void dw2_vu1_mem_set(unsigned int qw, unsigned int n, const unsigned int *in)
{
    unsigned int k;
    for (k = 0; k < n; k++)
        __builtin_memcpy(vu1_mem + ((qw + k) & 1023) * 16, in + k * 4, 16);
}

static void run_program(vif *x, u32 start, int cont)
{
    vu *v = x->v;
    trace(cont ? "mscnt" : "mscal", x->unit, cont ? v->pc : start * 8, 0);
    if (x->unit == 1) {
        vu1_top = x->tops;
        vu1_itop = x->itop;
        x->tops = x->base + (x->dbf ? x->offset : 0);
        x->dbf ^= 1;
        dw2_gs_stats[3]++;
        {   /* a stage set-up program done in C (port/src/native_stage.c) */
            int dw2_native_setup(unsigned int at, int cont);
            if (dw2_native_setup(cont ? v->pc : start * 8, cont))
                return;
        }
        if (dw2_census_on > 0)
            vu_census(cont ? v->pc | 0x80000000u : start * 8);
    }
    dw2_gs_path_info = cont ? v->pc | 0x80000000u : start * 8;
    {   /* DW2_VU1DUMP=START,BLANK: VU1 data quadwords 0-7 and 100-103 when the program at byte START starts after
           vertical blank BLANK (three times), as hex words */
        static int want = -2, after, done;
        if (want == -2) {
            const char *e = getenv("DW2_VU1DUMP");
            want = -1;
            if (e) {
                want = 0;
                while (*e && *e != ',') { int c = *e++; want = want * 16 + (c <= '9' ? c - '0' : (c | 32) - 'a' + 10); }
                if (*e == ',') after = atoi(e + 1);
            }
        }
        if (want >= 0 && x->unit == 1 && !cont && (int)(start * 8) == want && (int)dw2_vblanks() > after && done < 3) {
            static const int rows[24] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 97, 98, 99, 141, 142, 143, 144,
                                          328, 329, 330, 331 };   /* (141-144, 328-331: the weapon hand's matrices) */
            static const char hx[] = "0123456789abcdef";
            int r, i, d, k;
            done++;
            vu1_dump_out = 1;
            {
                char tl[64];
                snprintf(tl, sizeof tl, "top %x itop %x vi14 %x", vu1_top, vu1_itop, v->vi[14] & 0xffffu);
                dw2_log("vu1 mem: ", tl);
            }
            for (r = 0; r < 24; r++) {
                char line[64];
                const u32 *q = (const u32 *)(v->mem + rows[r] * 16);
                k = 0;
                for (i = 0; i < 4; i++) {
                    for (d = 28; d >= 0; d -= 4) line[k++] = hx[(q[i] >> d) & 15];
                    line[k++] = ' ';
                }
                line[k] = 0;
                dw2_log("vu1 mem: ", line);
            }
        }
    }
    {
        /* (timed only when something reports the time: the opening starts 6000 programs a frame, and two clock
           readings each, through the host, were a fifth of the VIF's time) */
        static int timed = -1;
        long long t0;
        u32 resume = v->pc;
        if (timed < 0)
            timed = getenv("DW2_VUSTATS") || getenv("DW2_GPUSTATS") || getenv("DW2_TIMELINE");
        t0 = timed ? dw2_now_us() : 0;
        vu_last_pairs = 0;
        extern volatile int dw2_opening_runs;      /* the opening runs: its own programs are at these addresses */
        if (x->unit == 1 && !cont && start * 8 == 0x10 && !dw2_opening_runs)
            run_draw_poly(v, 0x10);
        else if (x->unit == 1 && cont && v->pc == 0x3ae8 && !dw2_opening_runs)
            run_third(v);
        else
            vu_exec(v, cont ? v->pc : start * 8);
        if (x->unit == 1 && vu1_dump_out) {            /* DW2_VU1DUMP: what that program left for the GS */
            int r;
            u32 ob = v->vi[12] & 0x3ffu;
            vu1_dump_out = 0;
            for (r = 0; r < 16; r++) {
                char line[80];
                const u32 *q = (const u32 *)(v->mem + ((ob + (u32)r) & 0x3ffu) * 16);
                snprintf(line, sizeof line, "%03x: %08x %08x %08x %08x", ob + (u32)r, q[0], q[1], q[2], q[3]);
                dw2_log("vu1 out: ", line);
            }
        }
        if (x->unit == 1 && timed) {
            unsigned int dt = (unsigned int)(dw2_now_us() - t0);
            dw2_times[1] += dt;    /* (the GIF channel's slot: it is always 0) */
            vu_stats(v, cont ? 0x10000u | resume : start * 8, dt);
        }
        if (x->unit == 1) {
            void dw2_native_program_done(void);     /* port/src/native_stage.c */
            dw2_native_program_done();
        }
    }
}

static void vif_word(vif *x, u32 w)
{
    if (x->cmd >= 0 && x->left > 0) {
        switch (x->cmd) {
        case 0x50: case 0x51:
            x->fill[x->nfill++] = w;
            x->direct_new = 0;
            if (x->nfill == 4) { dw2_gs_path = 2; dw2_gif_data(x->fill, 1); dw2_gs_path = 0; x->nfill = 0; }
            break;
        case 0x4a:
            x->v->scanned = 0;
            micro_gen++;
            *(u32 *)(x->v->micro + ((u32)x->addr & (x->v->microsize - 1) & ~3u)) = w;
            x->addr += 4;
            break;
        case 0x20: x->mask = w; break;
        case 0x30: x->row[4 - x->left] = w; break;
        case 0x31: x->col[4 - x->left] = w; break;
        default: {                       /* UNPACK data: a byte stream cut into vectors */
            int bits, elems, vb, k;
            unpack_shape(x->cmd, &bits, &elems);
            vb = bits * elems / 8;
            for (k = 0; k < 4; k++)
                x->pend[x->npend++] = (u8)(w >> (k * 8));
            while (x->npend >= vb && x->written < x->num) {
                u32 out[4];
                int cl = x->cycle & 0xff, wl = (x->cycle >> 8) & 0xff, j;
                unpack_decode(x, x->pend, out);
                unpack_vector(x, out);
                for (j = vb; j < x->npend; j++)
                    x->pend[j - vb] = x->pend[j];
                x->npend -= vb;
                /* filling write: after CL data vectors, WL-CL vectors from the mask */
                while (wl > cl && cl && x->cl_count >= cl && x->written < x->num)
                    unpack_vector(x, 0);
            }
            break;
        }
        }
        if (--x->left == 0)
            x->cmd = -1;
        return;
    }
    {
        int cmd = (w >> 24) & 0x7f, num = (w >> 16) & 0xff, imm = w & 0xffff;
        x->cmd = -1;
        x->code = w;
        if (x->unit == 1) {   /* DW2_CHAINDUMP=BLANK: every VIF1 code of the transfers after vertical blank BLANK, for one
                                 frame's worth (60,000 codes), to chaindump.txt, with the address of the data that
                                 brought it (docs/pc_port/NATIVE_PLAN.md: the native families' layouts) */
            static int want = -2, fd = -1;
            static unsigned int left = 60000;
            extern unsigned int dw2_census_src;
            if (want == -2) {
                const char *e = getenv("DW2_CHAINDUMP");
                want = e ? atoi(e) : -1;
            }
            if (want >= 0 && left && dw2_vblanks() > (unsigned int)want) {
                char line[80];
                int k;
                int open(const char *path, int flags, ...), write(int fd, const void *b, unsigned int n);
                if (fd < 0)
                    fd = open("chaindump.txt", 0x241, 0644);
                k = snprintf(line, sizeof line, "%08x %02x %3d %04x  src %08x\n", w, cmd, num, imm, dw2_census_src);
                if (fd >= 0)
                    write(fd, line, (unsigned int)k);
                left--;
            }
        }
        switch (cmd) {
        case 0x00: break;
        case 0x01: x->cycle = (u32)imm; break;
        case 0x02: x->offset = imm & 0x3ff; x->dbf = 0; x->tops = x->base; break;
        case 0x03: x->base = imm & 0x3ff; break;
        case 0x04: x->itop = imm & 0x3ff; break;
        case 0x05: x->mode = imm & 3; break;
        case 0x07:                                                    /* MARK */
            if (x->unit == 1 && (imm & 0xc000)) {
                void dw2_native_mark(unsigned int imm);                /* port/src/native_model.c */
                if (dw2_list_checking)
                    r_list_seen(1, (u32)imm & 0xffff, 0);
                dw2_native_mark((u32)imm & 0xffff);
            }
            break;
        case 0x06: case 0x10: case 0x11: case 0x13: break;
        case 0x14: case 0x15: run_program(x, (u32)imm, 0); break;   /* MSCAL, MSCALF */
        case 0x17: run_program(x, 0, 1); break;                     /* MSCNT */
        case 0x20: x->cmd = cmd; x->left = 1; break;
        case 0x30: case 0x31: x->cmd = cmd; x->left = 4; break;
        case 0x4a: x->cmd = cmd; x->left = (num ? num : 256) * 2; x->addr = imm * 8; trace("mpg", x->unit, (u32)imm * 8, (u32)(num ? num : 256)); break;
        case 0x50: case 0x51: x->cmd = cmd; x->left = (imm ? imm : 65536) * 4; x->nfill = 0; x->direct_new = 1; break;
        default:
            if (cmd >= 0x60) {
                x->cmd = cmd;
                x->num = num ? num : 256;
                x->masked = (cmd >> 4) & 1;
                x->usn = (imm >> 14) & 1;
                x->addr = (imm & 0x3ff) + ((imm & 0x8000) ? (int)x->tops : 0);
                x->written = 0;
                x->cl_count = 0;
                x->npend = 0;
                x->left = unpack_data_words(x);
                trace("unpack", x->unit, (u32)(cmd << 8) | (x->mode << 4) | x->usn, x->cycle);
                if (!x->left) {
                    while (x->written < x->num) unpack_vector(x, 0);
                    x->cmd = -1;
                }
            }
            break;
        }
    }
}

static void vif_data(vif *x, const u32 *w, unsigned int count, int tte)
{
    unsigned int i, n = count * 4;
    if (tte) {                           /* a DMA tag's upper half: two VIF codes */
        vif_word(x, w[2]);
        vif_word(x, w[3]);
        return;
    }
    for (i = 0; i < n; i++) {
        if ((x->cmd == 0x50 || x->cmd == 0x51) && x->nfill == 0 && (i & 3) == 0 && n - i >= 4 && x->left >= 4) {
            unsigned int qn = (n - i) / 4, want = (unsigned int)x->left / 4;
            if (qn > want) qn = want;
            {   /* DW2_DIRECTLOG=N: after vertical blank N, each kind of DIRECT data once (by its first two tag
                   words): where it lies, how long, its first three quadwords */
                static int dl = -2, left = 80;
                static u32 seen[80][2];
                if (dl == -2) {
                    const char *e = getenv("DW2_DIRECTLOG");
                    dl = e ? atoi(e) : -1;
                }
                if (dl >= 0 && left > 0 && dw2_vblanks() > (unsigned int)dl) {
                    const u32 *q = w + i;
                    int j;
                    for (j = 0; j < 80 - left; j++)
                        if (seen[j][0] == q[1] && seen[j][1] == q[2])
                            break;
                    if (j == 80 - left) {
                        char line[220];
                        seen[j][0] = q[1]; seen[j][1] = q[2];
                        left--;
                        snprintf(line, sizeof line, "at %08x, %u of %d qwords: %08x %08x %08x %08x | %08x %08x %08x %08x | %08x %08x %08x %08x",
                                 (u32)q, qn, x->left / 4, q[0], q[1], q[2], q[3], q[4], q[5], q[6], q[7], q[8], q[9], q[10], q[11]);
                        dw2_log("direct: ", line);
                    }
                }
            }
            if (x->direct_new && x->unit == 1 && dw2_list_checking)
                r_list_seen(2, (u32)(w + i), (u32)x->left / 4);
            x->direct_new = 0;
            dw2_gs_path = 2;
            dw2_gif_data(w + i, qn);
            dw2_gs_path = 0;
            x->left -= (int)qn * 4;
            i += qn * 4 - 1;
            if (!x->left) x->cmd = -1;
            continue;
        }
        /* UNPACK V4-32 with no mask, mode or cycle skipping (all of this game's): whole quadwords are copied */
        if (x->cmd == 0x6c && x->left >= 4 && !(x->left & 3) && x->npend == 0 && x->mode == 0 &&
            (x->cycle & 0xff) == ((x->cycle >> 8) & 0xff) && n - i >= 4) {
            unsigned int k = (n - i) / 4, want = (unsigned int)x->left / 4, j, wl = (x->cycle >> 8) & 0xff;
            if (x->written == 0) {
                extern const u32 *dw2_vu_unpack_src;    /* (DW2_NATIVECHECK, port/src/native_model.c) */
                dw2_vu_unpack_src = w + i;
            }
            if (k > want) k = want;
            for (j = 0; j < k; j++)
                __builtin_memcpy(x->v->mem + (((u32)x->addr + j) * 16 & (x->v->memsize - 1)), w + i + 4 * j, 16);
            x->addr += (int)k;
            x->written += (int)k;
            if (wl)
                x->cl_count = (int)(((unsigned int)x->cl_count + k) % wl);
            x->left -= (int)k * 4;
            i += k * 4 - 1;
            if (!x->left) x->cmd = -1;
            continue;
        }
        /* UNPACK in any other format: the vectors that lie whole in these words are decoded where they are (the
           opening's models come as V3-32, V4-8 and V2-16 by the hundred thousand a frame; word by word through
           the byte queue below this was a third of the VIF's time). What is left of a vector cut by the end of
           the words goes into the queue, and vif_word carries on from there. */
        if (x->cmd >= 0x60 && x->left > 0 && x->npend == 0) {
            int ubits, uelems, vb, cl = x->cycle & 0xff, wl = (x->cycle >> 8) & 0xff;
            unsigned int kw = n - i, avail, j;
            const u8 *q = (const u8 *)(w + i);
            static int check = -1;
            static u8 *m0, *m1;
            vif x0;
            unpack_shape(x->cmd, &ubits, &uelems);
            vb = ubits * uelems / 8;
            if (kw > (unsigned int)x->left)
                kw = (unsigned int)x->left;
            avail = kw * 4;
            if (check < 0) {                 /* DW2_VIFCHECK=1: every such stretch is also decoded word by word */
                check = getenv("DW2_VIFCHECK") != 0;
                if (check) {
                    m0 = dw2_big_alloc(16384);
                    m1 = dw2_big_alloc(16384);
                }
            }
            if (check) {
                x0 = *x;
                __builtin_memcpy(m0, x->v->mem, x->v->memsize);
            }
            while (avail >= (unsigned int)vb && x->written < x->num) {
                u32 out[4];
                unpack_decode(x, q, out);
                unpack_vector(x, out);
                q += vb;
                avail -= (unsigned int)vb;
                while (wl > cl && cl && x->cl_count >= cl && x->written < x->num)
                    unpack_vector(x, 0);
            }
            x->left -= (int)kw;
            if (!x->left) {
                x->cmd = -1;
            } else {
                for (j = 0; j < avail && j < sizeof x->pend; j++)
                    x->pend[j] = q[j];
                x->npend = (int)j;
            }
            if (check) {
                static unsigned int done, bad;
                vif x1 = *x;
                int same;
                __builtin_memcpy(m1, x->v->mem, x->v->memsize);
                *x = x0;
                __builtin_memcpy(x->v->mem, m0, x->v->memsize);
                for (j = 0; j < kw; j++)
                    vif_word(x, w[i + j]);
                /* (bytes left in the queue past npend, or after the UNPACK's last word, are not state) */
                same = !__builtin_memcmp(m1, x->v->mem, x->v->memsize) && x1.cmd == x->cmd && x1.left == x->left &&
                       x1.addr == x->addr && x1.written == x->written && x1.cl_count == x->cl_count && (x->cmd < 0 || x1.npend == x->npend) &&
                       (x->cmd < 0 || !__builtin_memcmp(x1.pend, x->pend, (unsigned int)x->npend)) && !__builtin_memcmp(x1.row, x->row, sizeof x->row);
                done++;
                if (!same && bad++ < 20) {
                    char line[120];
                    snprintf(line, sizeof line, "format %02x, %u words, cycle %04x mode %d masked %d", x0.cmd, kw, x0.cycle, x0.mode, x0.masked);
                    dw2_log("vif check: the direct UNPACK differs: ", line);
                }
                if (done % 2000000 == 0) {
                    char line[60];
                    snprintf(line, sizeof line, "%u stretches, %u different", done, bad);
                    dw2_log("vif check: ", line);
                }
            }
            i += kw - 1;
            continue;
        }
        vif_word(x, w[i]);
    }
}

void dw2_vif1_data(const void *qw, unsigned int count, int tte)
{
    vif_init();
    if (dw2_vu_cycles_on) {
        unsigned long long t0 = vu_tsc();
        vif_data(&VIF[1], (const u32 *)qw, count, tte);
        dw2_vu_cycles[2] += vu_tsc() - t0;
        return;
    }
    vif_data(&VIF[1], (const u32 *)qw, count, tte);
}

void dw2_vif0_data(const void *qw, unsigned int count, int tte)
{
    vif_init();
    vif_data(&VIF[0], (const u32 *)qw, count, tte);
}

__attribute__((constructor)) static void vu_ctor(void)
{
    VIF[0].cmd = VIF[1].cmd = -1;
}
