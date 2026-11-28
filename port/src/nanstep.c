/* port/src/nanstep.c: find where a NaN is born (PC build only, a debugging aid).

   DW2_NANSTEP=N: from vertical blank N the game's thread runs one instruction at a time (the x86 trap flag), and
   after every scalar SSE instruction (movss loads, arithmetic, conversions) the trap handler looks at the
   instruction's destination register. The first time an instruction at some address leaves an Inf/NaN bit
   pattern there, it is reported with its address, symbol, the value, the context's MXCSR and (for the first
   few) the code addresses on the stack. Loads are reported too: a NaN that arrives from memory names the
   function that read it. Stepping stops after DW2_NANSTEP_MAX reports (default 40).

   DW2_NANSTEP_FN=name[,name...] (up to 8) steps only inside those functions and what they call: each gets a
   breakpoint (int3) at its entry from vertical blank N on, and stepping runs from the entry to the return.
   Whole-thread stepping is slow (a frame takes minutes in the build guest); this is the usable form.

   The VU interpreter is not stepped (dw2_vu0_callms pauses and resumes it): it cannot make a NaN, and it is most
   of the instructions of a frame. Signal handlers are not stepped either (the kernel clears the trap flag for
   them). The vertical blank keeps real time, so the game drops frames while it is stepped. */
typedef unsigned int u32;
typedef unsigned char u8;

char *getenv(const char *name);
int atoi(const char *s);
int snprintf(char *out, unsigned int size, const char *format, ...);
void dw2_log(const char *a, const char *b);
unsigned int dw2_vblanks(void);
void backtrace_symbols_fd(void *const *frames, int size, int fd);
void *dlsym(void *handle, const char *name);
int mprotect(void *addr, unsigned int len, int prot);

struct dw2_sigaction3 {
    void (*action)(int, void *, void *);
    unsigned int mask[32];
    int flags;
    void (*restorer)(void);
};
int sigaction(int sig, const struct dw2_sigaction3 *act, struct dw2_sigaction3 *old);

extern char __executable_start[], etext[];

static int want = -1, limit = 40;
static volatile int active;                  /* the trap flag is (to be) set on the game thread */
static u32 prev_eip, snap[8], seen[512];
static int nseen;

static struct { u8 *at; u8 orig; int in; } bp[8];
static int nbp, bps_in;
static u32 ret_addr, ret_sp, steps;
static int entries;

static void bps_insert(void)
{
    int i;
    for (i = 0; i < nbp; i++)
        if (!bp[i].in) {
            *bp[i].at = 0xcc;
            bp[i].in = 1;
        }
    bps_in = 1;
}

static void report(u32 *g, u8 *fp, const u8 *p, int r, u32 v)
{
    char line[160];
    void *at = (void *)p;
    snprintf(line, sizeof line, "%08x op %02x %s xmm%d = %08x mxcsr %08x blank %u", (u32)p, p[2],
             (p[2] == 0x10 && (p[3] & 0xc0) != 0xc0) ? "load" : "result", r, v, *(u32 *)(fp + 136), dw2_vblanks());
    dw2_log("nanstep: ", line);
    backtrace_symbols_fd(&at, 1, 2);
    if (nseen <= 12) {
        void *frames[8];
        u32 *sp = (u32 *)g[7], lo = (u32)__executable_start, hi = (u32)etext;
        int m = 0, i;
        for (i = 0; i < 200 && m < 8; i++)
            if (sp[i] >= lo && sp[i] < hi)
                frames[m++] = (void *)sp[i];
        backtrace_symbols_fd(frames, m, 2);
    }
}

static void trap(int sig, void *info, void *context)
{
    u32 *g = (u32 *)((char *)context + 20), eip = g[14];
    u8 *fp = *(u8 **)((char *)context + 96);
    u32 *xmm = (u32 *)(fp + 272);
    int k;
    (void)sig; (void)info;
    for (k = 0; k < nbp; k++)
        if (bp[k].in && (u32)bp[k].at == eip - 1) {      /* a function's entry: step until it returns */
            *bp[k].at = bp[k].orig;
            bp[k].in = 0;
            g[14] = eip = eip - 1;
            if (!active) {
                active = 1;
                prev_eip = 0;
                ret_sp = g[7];
                ret_addr = *(u32 *)g[7];
                steps = 0;
                if (entries++ < 12) {
                    void *at = (void *)eip;
                    dw2_log("nanstep: entered", 0);
                    backtrace_symbols_fd(&at, 1, 2);
                }
            }
            g[16] |= 0x100u;
            break;
        }
    if (!active) {
        g[16] &= ~0x100u;
        return;
    }
    steps++;
    if (nbp && eip == ret_addr && g[7] > ret_sp) {       /* back in the caller */
        if (entries <= 12) {
            char line[48];
            snprintf(line, sizeof line, "%u instructions, blank %u", steps, dw2_vblanks());
            dw2_log("nanstep: returned after ", line);
        }
        active = 0;
        g[16] &= ~0x100u;
        if (want != -2)
            bps_insert();
        return;
    }
    if (prev_eip) {
        const u8 *p = (const u8 *)prev_eip;
        int scalar = (p[0] == 0xf3 && p[1] == 0x0f &&
                      (p[2] == 0x10 || p[2] == 0x2a || p[2] == 0x51 || (p[2] >= 0x58 && p[2] <= 0x5f))) ||
                     (p[0] == 0xf2 && p[1] == 0x0f && p[2] == 0x5a);
        if (scalar) {
            int r = (p[3] >> 3) & 7;
            u32 v = xmm[4 * r];
            if ((v & 0x7f800000u) == 0x7f800000u && snap[r] != v) {
                for (k = 0; k < nseen; k++)
                    if (seen[k] == prev_eip)
                        break;
                if (k == nseen && nseen < 512) {
                    seen[nseen++] = prev_eip;
                    report(g, fp, p, r, v);
                    if (nseen >= limit) {
                        dw2_log("nanstep: report limit reached, stepping ends", 0);
                        active = 0;
                        want = -2;
                        g[16] &= ~0x100u;
                        return;
                    }
                }
            }
        }
    }
    for (k = 0; k < 8; k++)
        snap[k] = xmm[4 * k];
    prev_eip = eip;
}

void dw2_nanstep_pause(void)
{
    if (active)
        __asm__ volatile("pushfl\n\tandl $0xfffffeff, (%esp)\n\tpopfl");
}

void dw2_nanstep_resume(void)
{
    if (want == -1) {
        const char *e = getenv("DW2_NANSTEP");
        want = e ? atoi(e) : -2;
        if (want >= 0) {
            struct dw2_sigaction3 sa;
            int i;
            for (i = 0; i < 32; i++)
                sa.mask[i] = 0xffffffffu;             /* nothing interrupts the trap handler */
            sa.action = trap;
            sa.flags = 4;                             /* SA_SIGINFO */
            sa.restorer = 0;
            sigaction(5, &sa, 0);                     /* SIGTRAP */
            e = getenv("DW2_NANSTEP_MAX");
            if (e)
                limit = atoi(e);
            e = getenv("DW2_NANSTEP_FN");
            while (e && *e && nbp < 8) {
                char name[96];
                int n = 0;
                u8 *f;
                while (*e && *e != ',' && n < 95)
                    name[n++] = *e++;
                name[n] = 0;
                if (*e == ',')
                    e++;
                f = (u8 *)dlsym(0, name);
                if (!f) {
                    dw2_log("nanstep: no such function: ", name);
                    continue;
                }
                mprotect((void *)((u32)f & ~0xfffu), 0x2000, 7);
                bp[nbp].at = f;
                bp[nbp].orig = *f;
                bp[nbp].in = 0;
                nbp++;
            }
        }
    }
    if (want < 0)
        return;
    if (nbp) {
        if (!bps_in && dw2_vblanks() >= (unsigned int)want) {
            dw2_log("nanstep: breakpoints set", 0);
            bps_insert();
        }
        if (!active)
            return;
    } else if (!active) {
        if (dw2_vblanks() < (unsigned int)want)
            return;
        dw2_log("nanstep: stepping the game thread from here", 0);
        prev_eip = 0;
        active = 1;
    }
    __asm__ volatile("pushfl\n\torl $0x100, (%esp)\n\tpopfl");
}
