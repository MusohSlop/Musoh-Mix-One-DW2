/* libm_agree.c: the port's maths functions (port/src/mathfix.c, newlib_libm.c) over millions of inputs, for showing
   that the Linux and the Windows programs compute the same bits (tools/pc_port/libm_agree.sh builds this file once
   for Linux with gcc -m32 and once for Windows with i686-w64-mingw32-gcc, each with the two programs' own port
   objects, and compares the two outputs).

       libm_agree [N] [MXCSR] [DUMPDIR]

   For each function: N generated inputs (default 4,194,304; four kinds in turn: any bit pattern, the function's
   main range, a log-uniform magnitude, and for two arguments the pairs that matter) and the edge inputs (around
   0, the smallest normal, 1, the reduction thresholds of the trigonometric functions, the largest float, the
   infinities and NaNs, ±64 steps each; for powf and fmodf every pair of them). It prints a 64-bit hash (FNV-1a)
   of all the port's results and the count of inputs; those lines are what the two programs must share. Then,
   for this platform, how many results differ from the platform C library's function (glibc's libm through
   dlsym on Linux, MinGW/msvcrt's on Windows) and from what the program computed before the port owned the
   function (the C library's float function, or the earlier mathfix.c's double rounded to float): all, those
   where the other result is finite (with how many by more than one unit in the last place, the largest
   distance and its input), the rest (the other is NaN or infinite, the port's finite edge), and three examples
   as "input port/other" in hex. MXCSR (hex) is set before the work: default 0xffc0, the game thread's (runtime.c dw2_fpu_mode:
   round toward zero, FTZ, DAZ); 0x1f80 is the C runtime's. The x87 control word is 0x37f in both programs (the
   Linux default; the Windows host gives its threads the same). DUMPDIR: the port's raw results per function
   (FUNC.bin, 4 bytes each, little-endian) for a byte comparison. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifndef _WIN32
#include <dlfcn.h>
#endif

/* the port's definitions by their assembler names (no MinGW underscore: the port's objects are compiled with
   -fno-leading-underscore for Windows) */
float p_acosf(float) __asm__("acosf");
float p_asinf(float) __asm__("asinf");
float p_atanf(float) __asm__("atanf");
float p_sinf(float) __asm__("sinf");
float p_cosf(float) __asm__("cosf");
float p_tanf(float) __asm__("tanf");
float p_sqrtf(float) __asm__("sqrtf");
float p_powf(float, float) __asm__("powf");
float p_fmodf(float, float) __asm__("fmodf");
void p_sincosf(float, float *, float *) __asm__("sincosf");

typedef float (*f1)(float);
typedef float (*f2)(float, float);
typedef double (*d1)(double);
typedef double (*d2)(double, double);

/* the platform C library's functions */
static f1 l_acosf, l_asinf, l_atanf, l_sinf, l_cosf, l_tanf, l_sqrtf;
static f2 l_powf, l_fmodf;
static d1 l_acos, l_asin, l_tan, l_sqrt;

static void lib_init(void)
{
#ifdef _WIN32
    /* MinGW's names (with the underscore: the port's have none), the functions the Windows program took */
    l_acosf = acosf; l_asinf = asinf; l_atanf = atanf; l_sinf = sinf; l_cosf = cosf; l_tanf = tanf; l_sqrtf = sqrtf;
    l_powf = powf; l_fmodf = fmodf; l_acos = acos; l_asin = asin; l_tan = tan; l_sqrt = sqrt;
#else
    /* glibc's libm itself: in this program the names belong to the port's objects, as in the game's */
    void *m = dlopen("libm.so.6", RTLD_NOW | RTLD_LOCAL);
    if (!m) { fprintf(stderr, "no libm.so.6\n"); exit(2); }
#define L(v, n) v = (void *)dlsym(m, n); if (!v) { fprintf(stderr, "no %s\n", n); exit(2); }
    L(l_acosf, "acosf") L(l_asinf, "asinf") L(l_atanf, "atanf") L(l_sinf, "sinf") L(l_cosf, "cosf")
    L(l_tanf, "tanf") L(l_sqrtf, "sqrtf") L(l_powf, "powf") L(l_fmodf, "fmodf") L(l_acos, "acos")
    L(l_asin, "asin") L(l_tan, "tan") L(l_sqrt, "sqrt")
#endif
}

/* what the programs computed before (mathfix.c at bc6c9a2b: acosf, asinf, sqrtf and tanf were the C library's
   double functions rounded to float, with finite edges; the others were the C library's float functions) */
#define F_MAX 3.4028234663852886e38
static float old_finite(double r)
{
    if (r != r) return 0.0f;
    if (r > F_MAX) return (float)F_MAX;
    if (r < -F_MAX) return (float)-F_MAX;
    return (float)r;
}
static double old_clamp1(float x) { return x != x ? 0.0 : x > 1.0f ? 1.0 : x < -1.0f ? -1.0 : (double)x; }
static float o_acosf(float x) { return (float)l_acos(old_clamp1(x)); }
static float o_asinf(float x) { return (float)l_asin(old_clamp1(x)); }
static float o_sqrtf(float x) { return old_finite(l_sqrt(x < 0.0f ? -(double)x : (double)x)); }
static float o_tanf(float x) { return old_finite(x != x ? 0.0 : l_tan(x)); }
static float o_sinf(float x) { return l_sinf(x); }
static float o_cosf(float x) { return l_cosf(x); }
static float o_atanf(float x) { return l_atanf(x); }
static float o_powf(float x, float y) { return l_powf(x, y); }
static float o_fmodf(float x, float y) { return l_fmodf(x, y); }
static float o_sqrtf_lib(float x) { return l_sqrtf(x); }
static float o_acosf_lib(float x) { return l_acosf(x); }
static float o_asinf_lib(float x) { return l_asinf(x); }
static float o_tanf_lib(float x) { return l_tanf(x); }
static float o_sinf_lib(float x) { return l_sinf(x); }
static float o_cosf_lib(float x) { return l_cosf(x); }
static float o_atanf_lib(float x) { return l_atanf(x); }
static float o_powf_lib(float x, float y) { return l_powf(x, y); }
static float o_fmodf_lib(float x, float y) { return l_fmodf(x, y); }

static unsigned int fbits(float f) { unsigned int u; memcpy(&u, &f, 4); return u; }
static float bitsf(unsigned int u) { float f; memcpy(&f, &u, 4); return f; }

/* integer-only generator: the same inputs on both platforms */
static unsigned long long rng;
static unsigned int rnd(void)
{
    rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17;
    return (unsigned int)(rng >> 16);
}
static float in_range(float r)                     /* uniform in [-r, r) on a 2^-24 grid */
{
    return ((float)(rnd() >> 8) * (1.0f / 8388608.0f) - 1.0f) * r;
}
static float log_uniform(int lo, int hi)           /* sign, an exponent in [lo, hi], any mantissa */
{
    unsigned int u = rnd();
    int e = lo + (int)(rnd() % (unsigned)(hi - lo + 1));
    return bitsf((u & 0x80000000u) | ((unsigned)(e + 127) << 23) | (u & 0x7fffffu));
}

/* edge inputs: these bit patterns, both signs, ±64 steps */
static const unsigned int EDGE[] = {
    0x00000000, 0x00000001, 0x007fffff, 0x00800000, 0x0b800000, 0x23000000, 0x31000000, 0x31800000, 0x32000000,
    0x33000000, 0x39000000, 0x3e99999a, 0x3ee00000, 0x3f000000, 0x3f2ca140, 0x3f300000, 0x3f480000, 0x3f490fd8,
    0x3f490fda, 0x3f490fdb, 0x3f79999a, 0x3f7ffff8, 0x3f800000, 0x3f800007, 0x3f980000, 0x3fc00000, 0x3fc90fd0,
    0x3fc90fdb, 0x4016cbe4, 0x401c0000, 0x40490fdb, 0x40c90fdb, 0x41490fdb, 0x42490f00, 0x42c90fdb, 0x43000000,
    0x43160000, 0x43490f80, 0x4b000000, 0x4b800000, 0x4d000000, 0x50800000, 0x5a000000, 0x7f000000, 0x7f7fffff,
    0x7f800000, 0x7fc00000, 0x7f800001, 0x7fffffff,
};
#define NEDGE (sizeof EDGE / sizeof EDGE[0])
#define STEPS 64
static int edge_inputs(float *out)
{
    int n = 0;
    for (unsigned k = 0; k < NEDGE; k++)
        for (int s = 0; s < 2; s++)
            for (int d = -STEPS; d <= STEPS; d++) {
                long long b = (long long)EDGE[k] + d;
                if (b < 0 || b > 0x7fffffff)
                    continue;
                out[n++] = bitsf((unsigned int)b | (s ? 0x80000000u : 0));
            }
    return n;
}
/* the pairs of edges for the two-argument functions: fewer steps */
static int edge_pairs(float *xs, float *ys)
{
    float e[NEDGE * 2 * 5];
    int m = 0, n = 0;
    for (unsigned k = 0; k < NEDGE; k++)
        for (int s = 0; s < 2; s++)
            for (int d = -2; d <= 2; d++) {
                long long b = (long long)EDGE[k] + d;
                if (b >= 0 && b <= 0x7fffffff)
                    e[m++] = bitsf((unsigned int)b | (s ? 0x80000000u : 0));
            }
    static const float ys_int[] = {0.5f, 2.0f, 3.0f, -1.0f, -2.0f, -3.0f, 0.25f, 1.5f, 7.0f, 100.0f};
    for (int i = 0; i < m; i++)
        for (int j = 0; j < m; j++) {
            xs[n] = e[i];
            ys[n++] = e[j];
        }
    for (int i = 0; i < m; i++)
        for (unsigned j = 0; j < sizeof ys_int / sizeof ys_int[0]; j++) {
            xs[n] = e[i];
            ys[n++] = ys_int[j];
        }
    return n;
}

struct fn {
    const char *name;
    f1 p1; f2 p2;              /* the port's */
    f1 o1; f2 o2;              /* the program's before */
    f1 l1; f2 l2;              /* the C library's float function */
    float range;               /* main range of the inputs */
    int lo, hi;                /* exponents of the log-uniform inputs */
};

static unsigned long long fnv(unsigned long long h, unsigned int w)
{
    for (int i = 0; i < 4; i++) {
        h ^= (w >> (8 * i)) & 0xff;
        h *= 0x100000001b3ull;
    }
    return h;
}

static void set_mode(unsigned int mxcsr)
{
    unsigned short cw = 0x37f;
    __asm__ volatile("fldcw %0" : : "m"(cw));
    __asm__ volatile("ldmxcsr %0" : : "m"(mxcsr));
}

/* differing results: all of them; those where the other result is a finite number (the rest are the port's
   finite edges against a NaN or an infinity), with the largest distance in units of the last place */
struct diff { long n, nfin, big; long long maxulp; float x[3], y[3]; unsigned int got[3], want[3]; int k;
              float mx, my; unsigned int mgot, mwant; };
static long long ordered(unsigned int b) { return (b & 0x80000000u) ? -(long long)(b & 0x7fffffffu) : (long long)b; }
static void note(struct diff *d, float x, float y, unsigned int got, unsigned int want)
{
    d->n++;
    if ((want & 0x7f800000u) == 0x7f800000u)
        return;
    long long u = ordered(got) - ordered(want);
    if (u < 0) u = -u;
    if (u > d->maxulp) { d->maxulp = u; d->mx = x; d->my = y; d->mgot = got; d->mwant = want; }
    if (u > 1) d->big++;
    if (d->k < 3) { d->x[d->k] = x; d->y[d->k] = y; d->got[d->k] = got; d->want[d->k] = want; d->k++; }
    d->nfin++;
}
static void show(const char *fn, const char *what, struct diff *d, long n, int two)
{
    printf("  %-6s %-10s %8ld of %ld differ (%.3f %%): %ld where it is finite (%.3f %%; %ld by more than 1 ulp, "
           "at most %lld ulp), %ld where it is NaN or infinite", fn, what, d->n, n, 100.0 * d->n / n, d->nfin,
           100.0 * d->nfin / n, d->big, d->maxulp, d->n - d->nfin);
    if (d->maxulp > 1) {
        if (two)
            printf("; largest (%08x,%08x) %08x/%08x", fbits(d->mx), fbits(d->my), d->mgot, d->mwant);
        else
            printf("; largest %08x %08x/%08x", fbits(d->mx), d->mgot, d->mwant);
    }
    for (int i = 0; i < d->k; i++) {
        if (two)
            printf("; (%08x,%08x) %08x/%08x", fbits(d->x[i]), fbits(d->y[i]), d->got[i], d->want[i]);
        else
            printf("; %08x %08x/%08x", fbits(d->x[i]), d->got[i], d->want[i]);
    }
    printf("\n");
}

int main(int argc, char **argv)
{
    long N = argc > 1 ? atol(argv[1]) : 4194304;
    unsigned int mxcsr = argc > 2 ? (unsigned int)strtoul(argv[2], 0, 16) : 0xffc0;
    const char *dump = argc > 3 ? argv[3] : 0;
    lib_init();
    struct fn fns[] = {
        {"acosf", p_acosf, 0, o_acosf, 0, o_acosf_lib, 0, 1.0625f, -40, 1},
        {"asinf", p_asinf, 0, o_asinf, 0, o_asinf_lib, 0, 1.0625f, -40, 1},
        {"atanf", p_atanf, 0, o_atanf, 0, o_atanf_lib, 0, 64.0f, -40, 40},
        {"sinf", p_sinf, 0, o_sinf, 0, o_sinf_lib, 0, 1024.0f, -40, 40},
        {"cosf", p_cosf, 0, o_cosf, 0, o_cosf_lib, 0, 1024.0f, -40, 40},
        {"tanf", p_tanf, 0, o_tanf, 0, o_tanf_lib, 0, 1024.0f, -40, 40},
        {"sqrtf", p_sqrtf, 0, o_sqrtf, 0, o_sqrtf_lib, 0, 65536.0f, -126, 127},
        {"powf", 0, p_powf, 0, o_powf, 0, o_powf_lib, 64.0f, -20, 20},
        {"fmodf", 0, p_fmodf, 0, o_fmodf, 0, o_fmodf_lib, 4096.0f, -30, 30},
    };
    long cap = N + (long)(NEDGE * 2 * 5) * (NEDGE * 2 * 5 + 10) + NEDGE * 2 * (2 * STEPS + 1);
    float *xs = malloc(cap * sizeof(float)), *ys = malloc(cap * sizeof(float));
    unsigned int *out = malloc(cap * sizeof(unsigned int));
    if (!xs || !ys || !out) return 2;
    printf("libm_agree: %s, %ld generated inputs per function, MXCSR %04x\n",
#ifdef _WIN32
           "windows",
#else
           "linux",
#endif
           N, mxcsr);
    long sincos_bad = 0;
    for (unsigned k = 0; k < sizeof fns / sizeof fns[0]; k++) {
        struct fn *f = &fns[k];
        int two = f->p2 != 0;
        rng = 0x9e3779b97f4a7c15ull ^ (k * 0x1000193ull);
        long n = 0;
        for (long i = 0; i < N; i++) {
            float x, y = 0.0f;
            switch (i & 3) {
            case 0: x = bitsf(rnd()); y = bitsf(rnd()); break;
            case 1: x = in_range(f->range); y = in_range(16.0f); break;
            case 2: x = log_uniform(f->lo, f->hi); y = log_uniform(-20, 6); break;
            default:
                if (two && f->p2 == p_powf) {    /* a negative or small base, an integer or half exponent */
                    x = in_range(4.0f);
                    y = (float)((int)(rnd() % 61) - 30) * ((rnd() & 1) ? 1.0f : 0.5f);
                } else if (two) {                /* fmodf: x and y within a few factors of two */
                    x = in_range(1024.0f);
                    y = x * in_range(0.75f);
                } else {
                    x = in_range(f->range * 0.0625f);
                }
            }
            xs[n] = x;
            ys[n++] = y;
        }
        if (two)
            n += edge_pairs(xs + n, ys + n);
        else
            n += edge_inputs(xs + n);
        if (n > cap) { fprintf(stderr, "too many inputs\n"); return 2; }

        set_mode(mxcsr);
        for (long i = 0; i < n; i++)
            out[i] = fbits(two ? f->p2(xs[i], ys[i]) : f->p1(xs[i]));
        struct diff dl = {0}, dold = {0};
        for (long i = 0; i < n; i++) {
            unsigned int want = fbits(two ? f->l2(xs[i], ys[i]) : f->l1(xs[i]));
            if (want != out[i])
                note(&dl, xs[i], ys[i], out[i], want);
            unsigned int was = fbits(two ? f->o2(xs[i], ys[i]) : f->o1(xs[i]));
            if (was != out[i])
                note(&dold, xs[i], ys[i], out[i], was);
        }
        if (f->p1 == p_sinf || f->p1 == p_cosf)
            for (long i = 0; i < n; i++) {
                float s, c;
                p_sincosf(xs[i], &s, &c);
                if (fbits(f->p1 == p_sinf ? s : c) != out[i])
                    sincos_bad++;
            }
        {
            unsigned int m0 = 0x1f80;
            __asm__ volatile("ldmxcsr %0" : : "m"(m0));
        }
        unsigned long long h = 0xcbf29ce484222325ull;
        for (long i = 0; i < n; i++)
            h = fnv(h, out[i]);
        printf("%-6s inputs %8ld  hash %016llx\n", f->name, n, h);
        show(f->name, "C library", &dl, n, two);
        show(f->name, "before", &dold, n, two);
        if (dump) {
            char path[512];
            snprintf(path, sizeof path, "%s/%s.bin", dump, f->name);
            FILE *fp = fopen(path, "wb");
            if (fp) { fwrite(out, 4, n, fp); fclose(fp); }
        }
    }
    printf("sincosf %s sinf and cosf (%ld differ)\n", sincos_bad ? "DIFFERS from" : "equals", sincos_bad);
    return 0;
}
