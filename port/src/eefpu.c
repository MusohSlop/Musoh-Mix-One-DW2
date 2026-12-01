/* port/src/eefpu.c: the EE FPU's results where they differ from IEEE (PC build only).

   The EE's FPU never produces Inf or NaN: a quotient by zero is the largest finite value with the quotient's sign,
   an overflow clamps to it, the square root of a negative number is the root of its magnitude, and converting
   an out-of-range float to an integer saturates. Game code relies on this without knowing it (320 / tan(0) in
   SetView gives a huge but finite projection on the PS2; on the PC it gives Inf, and later NaN, which spreads into
   every matrix of the frame).

   The game's threads run with the SSE divide-by-zero, invalid-operation and overflow exceptions unmasked. Ordinary
   arithmetic runs at full speed; the rare instruction that would leave the finite range traps, and this handler
   decodes it (SSE add, sub, mul, div, min, max, sqrt and the float/double/int conversions, scalar or packed,
   register or memory source), writes the EE's result into the destination register of the interrupted context,
   and resumes after the instruction. Double-precision operations (soft float on the EE, IEEE there) get their
   IEEE result. An instruction it does not know is re-run with the exceptions masked, and reported once.

   DW2_IEEE=1 turns this off (plain IEEE results); DW2_FPE=1 reports the first such instruction and exits.
   DW2_FPESITES=file keeps the results as they are and writes every trapping instruction's address with its count
   to the file (each new address, and every 4096 traps): the list of the places that rely on the EE's results
   (docs/pc_port/NATIVE_PLAN.md, Step 10). */
char *getenv(const char *name);
void dw2_log(const char *a, const char *b);
void dw2_crash_report(int sig, void *info, void *context);
void dw2_fpu_mode(void);
int snprintf(char *out, unsigned int size, const char *format, ...);
void backtrace_symbols_fd(void *const *frames, int size, int fd);
extern char __executable_start[], etext[];

typedef unsigned int u32;
typedef unsigned char u8;

#define F_MAX 3.4028234663852886e38

static int mode = -1;                       /* 0 IEEE, 1 EE results, 2 report and exit */

static int ee_mode(void)
{
    if (mode < 0)
        mode = getenv("DW2_IEEE") ? 0 : getenv("DW2_FPE") ? 2 : 1;
    return mode;
}

/* the calling thread computes with the EE's exceptions armed (game thread, interrupt handlers) */
void dw2_ee_fpu_on(void)
{
    u32 m;
    if (!ee_mode())
        return;
    __asm__ volatile("stmxcsr %0" : "=m"(m));
    m &= ~((1u << 7) | (1u << 9) | (1u << 10));   /* IM, ZM, OM */
    m &= ~0x3fu;                                   /* clear pending flags */
    __asm__ volatile("ldmxcsr %0" : : "m"(m));
}

static float ee_float(double r)
{
    if (r != r)
        return (float)F_MAX;
    if (r > F_MAX)
        return (float)F_MAX;
    if (r < -F_MAX)
        return (float)-F_MAX;
    return (float)r;
}

static double ee_div(double a, double b)
{
    if (b == 0.0) {
        int neg = (a < 0.0 || (a == 0.0 && 1.0 / a < 0.0)) != (1.0 / b < 0.0);
        return neg ? -F_MAX : F_MAX;
    }
    return a / b;
}

static int sat_int(double d)
{
    if (d != d) return 0x7fffffff;
    if (d >= 2147483647.0) return 0x7fffffff;
    if (d <= -2147483648.0) return (int)0x80000000u;
    return (int)d;
}

/* i386 Linux contexts: ucontext gregs at +20 (EDI 4, ESI 5, EBP 6, ESP 7, EBX 8, EDX 9, ECX 10, EAX 11, EIP 14),
   fpregs pointer at +96; in that state, MXCSR at +24*... see the offsets below (FXSR layout after the legacy area) */
#define FP_MXCSR 136
#define FP_XMM 272

static u32 gpr(const u32 *g, int r)
{
    static const int idx[8] = { 11, 10, 9, 8, 7, 6, 5, 4 };   /* eax ecx edx ebx esp ebp esi edi */
    return g[idx[r & 7]];
}

static void set_gpr(u32 *g, int r, u32 v)
{
    static const int idx[8] = { 11, 10, 9, 8, 7, 6, 5, 4 };
    g[idx[r & 7]] = v;
}

int open(const char *path, int flags, ...);
long write(int fd, const void *buf, unsigned int n);
int close(int fd);

/* DW2_FPESITES: the trapping instructions and their counts */
#define SITES 2048
static struct { u32 ip, n; } sites[SITES];
static int sites_on = -1, nsites;
static unsigned int traps;
static void sites_write(void)
{
    static const char *path;
    char line[40];
    int fd, k;
    if (!path)
        path = getenv("DW2_FPESITES");
    fd = open(path, 0x241, 0644);
    if (fd < 0)
        return;
    for (k = 0; k < nsites; k++) {
        int n = snprintf(line, sizeof line, "%08x %u\n", sites[k].ip, sites[k].n);
        write(fd, line, (unsigned int)n);
    }
    close(fd);
}
static void site_note(u32 ip)
{
    int k;
    if (sites_on < 0)
        sites_on = getenv("DW2_FPESITES") != 0;
    if (!sites_on)
        return;
    traps++;
    for (k = 0; k < nsites; k++)
        if (sites[k].ip == ip) {
            sites[k].n++;
            if (!(traps & 4095))
                sites_write();
            return;
        }
    if (nsites < SITES) {
        sites[nsites].ip = ip;
        sites[nsites++].n = 1;
        sites_write();
    }
}

void dw2_ee_fpe(int sig, void *info, void *context)
{
    int code = *(int *)((char *)info + 8);
    u32 *g = (u32 *)((char *)context + 20);
    u8 *fp = *(u8 **)((char *)context + 96);
    const u8 *ip = (const u8 *)g[14], *p = ip;
    int pfx = 0, op, modrm, md, reg, rm, single, packed, n, lane;
    u32 addr = 0;
    u8 *xmm;
    if (code <= 2 || !fp || ee_mode() != 1) {    /* integer division, no FP state, or report mode */
        dw2_crash_report(sig, info, context);
        return;
    }
    dw2_fpu_mode();                              /* the handler starts with the default MXCSR: compute the
                                                    results below with the EE's rounding (toward zero) */
    site_note((u32)ip);
    xmm = fp + FP_XMM;
    for (;; p++) {
        if (*p == 0x66 || *p == 0xf2 || *p == 0xf3) pfx = *p;
        else if (*p == 0x2e || *p == 0x3e || *p == 0x26 || *p == 0x36 || *p == 0x64 || *p == 0x65) ;
        else break;
    }
    if (*p != 0x0f)
        goto unknown;
    op = p[1];
    modrm = p[2];
    p += 3;
    md = modrm >> 6;
    reg = (modrm >> 3) & 7;
    rm = modrm & 7;
    if (md != 3) {
        if (rm == 4) {                          /* SIB */
            int sib = *p++, scale = sib >> 6, index = (sib >> 3) & 7, base = sib & 7;
            if (base == 5 && md == 0) { addr = *(const u32 *)p; p += 4; }
            else addr = gpr(g, base);
            if (index != 4) addr += gpr(g, index) << scale;
        } else if (rm == 5 && md == 0) {
            addr = *(const u32 *)p;
            p += 4;
        } else {
            addr = gpr(g, rm);
        }
        if (md == 1) { addr += (u32)(int)(signed char)*p; p += 1; }
        else if (md == 2) { addr += *(const u32 *)p; p += 4; }
    }
    single = pfx == 0xf3 || pfx == 0;       /* ss or ps */
    packed = pfx == 0 || pfx == 0x66;
    n = packed ? (single ? 4 : 2) : 1;
    switch (op) {
    case 0x51: case 0x58: case 0x59: case 0x5c: case 0x5d: case 0x5e: case 0x5f:
        for (lane = 0; lane < n; lane++) {
            double a, b, r;
            if (single) {
                a = ((float *)(xmm + reg * 16))[lane];
                b = md == 3 ? ((float *)(xmm + rm * 16))[lane] : ((const float *)addr)[lane];
            } else {
                a = ((double *)(xmm + reg * 16))[lane];
                b = md == 3 ? ((double *)(xmm + rm * 16))[lane] : ((const double *)addr)[lane];
            }
            switch (op) {
            case 0x51: r = b < 0 ? -b : b; { double s = r, x = s > 1 ? s : 1; int k; for (k = 0; k < 60; k++) x = 0.5 * (x + s / x); r = s == 0 ? 0 : x; } break;
            case 0x58: r = a + b; break;
            case 0x59: r = a * b; break;
            case 0x5c: r = a - b; break;
            case 0x5d: r = a < b ? a : b; break;
            case 0x5e: r = single ? ee_div(a, b) : a / b; break;
            default: r = a > b ? a : b; break;
            }
            if (single)
                ((float *)(xmm + reg * 16))[lane] = ee_float(r);
            else
                ((double *)(xmm + reg * 16))[lane] = r;
        }
        break;
    case 0x5a:                                  /* cvtss2sd / cvtsd2ss (scalar), cvtps2pd / cvtpd2ps */
        if (pfx == 0xf2) {
            double v = md == 3 ? *(double *)(xmm + rm * 16) : *(const double *)addr;
            *(float *)(xmm + reg * 16) = ee_float(v);
        } else if (pfx == 0xf3) {
            double v = md == 3 ? *(float *)(xmm + rm * 16) : *(const float *)addr;
            *(double *)(xmm + reg * 16) = v;
        } else {
            goto unknown;
        }
        break;
    case 0x2e: case 0x2f: {                    /* (u)comiss / (u)comisd: a NaN operand reads as the largest value */
        double a, b;
        u32 fl = g[16] & ~0x8d5u;               /* EFLAGS: clear OF SF ZF AF PF CF */
        static int noted;
        if (pfx == 0x66) {
            a = *(double *)(xmm + reg * 16);
            b = md == 3 ? *(double *)(xmm + rm * 16) : *(const double *)addr;
        } else {
            a = *(float *)(xmm + reg * 16);
            b = md == 3 ? *(float *)(xmm + rm * 16) : *(const float *)addr;
        }
        {   /* a NaN pattern is a number to the EE: the largest magnitude, with the pattern's sign */
            u32 abits = *(u32 *)(xmm + reg * 16 + (pfx == 0x66 ? 4 : 0));
            u32 bbits = md == 3 ? *(u32 *)(xmm + rm * 16 + (pfx == 0x66 ? 4 : 0))
                                : *(const u32 *)(addr + (pfx == 0x66 ? 4 : 0));
            if (a != a) a = (abits & 0x80000000u) ? -F_MAX : F_MAX;
            if (b != b) b = (bbits & 0x80000000u) ? -F_MAX : F_MAX;
            if (a < b) fl |= 1u;                /* CF */
            else if (a == b) fl |= 0x40u;       /* ZF */
            g[16] = fl;
            if (noted < 8) {                    /* the first few places, with the callers on the stack */
                static u32 seen[8];
                int k;
                for (k = 0; k < noted; k++)
                    if (seen[k] == (u32)ip)
                        break;
                if (k == noted) {
                    char line[64];
                    void *frames[8];
                    u32 *sp = (u32 *)g[7], lo = (u32)__executable_start, hi = (u32)etext;
                    int m = 0, i;
                    seen[noted++] = (u32)ip;
                    snprintf(line, sizeof line, "%08x operands %08x %08x", (u32)ip, abits, bbits);
                    dw2_log("ee fpu: NaN compared (it came from elsewhere) at ", line);
                    frames[m++] = (void *)ip;
                    for (i = 0; i < 200 && m < 8; i++)
                        if (sp[i] >= lo && sp[i] < hi)
                            frames[m++] = (void *)sp[i];
                    backtrace_symbols_fd(frames, m, 2);
                }
            }
        }
        break;
    }
    case 0x5b:                                  /* cvttps2dq (F3) / cvtps2dq (66): four saturating conversions */
        if (pfx != 0xf3 && pfx != 0x66)
            goto unknown;
        for (lane = 0; lane < 4; lane++) {
            float v = md == 3 ? ((float *)(xmm + rm * 16))[lane] : ((const float *)addr)[lane];
            ((int *)(xmm + reg * 16))[lane] = sat_int(v);
        }
        break;
    case 0x2c: case 0x2d:                      /* cvt(t)ss2si / cvt(t)sd2si: saturate */
        if (pfx == 0xf3)
            set_gpr(g, reg, (u32)sat_int(md == 3 ? *(float *)(xmm + rm * 16) : *(const float *)addr));
        else if (pfx == 0xf2)
            set_gpr(g, reg, (u32)sat_int(md == 3 ? *(double *)(xmm + rm * 16) : *(const double *)addr));
        else
            goto unknown;
        break;
    default:
        goto unknown;
    }
    *(u32 *)(fp + FP_MXCSR) &= ~0x3fu;          /* the exception is handled: no pending flags */
    g[14] = (u32)p;
    return;
unknown:
    {   /* re-run it with the exceptions masked (IEEE result), and say so once per address */
        static u32 seen[16];
        int i, found = 0;
        for (i = 0; i < 16; i++)
            if (seen[i] == (u32)ip) found = 1;
        if (!found) {
            static int next;
            char line[12];
            static const char hx[] = "0123456789abcdef";
            int k;
            seen[next++ & 15] = (u32)ip;
            for (k = 0; k < 8; k++) line[k] = hx[((u32)ip >> (28 - 4 * k)) & 15];
            line[8] = 0;
            dw2_log("ee fpu: instruction not emulated, IEEE result at ", line);
        }
        *(u32 *)(fp + FP_MXCSR) |= (1u << 7) | (1u << 9) | (1u << 10);
        *(u32 *)(fp + FP_MXCSR) &= ~0x3fu;
    }
}
