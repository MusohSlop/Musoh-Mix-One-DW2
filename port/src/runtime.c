/* port/src/runtime.c: the port runtime's core state (PC build only).

   The EE kernel hooks a few primitives contain (port/include/ee_macros_native.h), the report for stubbed functions,
   and crash backtraces (the watchdog is in platform.c). */

/* Host C library, declared here because the port is compiled without system headers. */
typedef unsigned int dw2_size_t;
int write(int fd, const void *buf, dw2_size_t n);
char *getenv(const char *name);
int atoi(const char *s);
unsigned int alarm(unsigned int seconds);
typedef void (*dw2_sighandler)(int);
dw2_sighandler signal(int sig, dw2_sighandler handler);
int backtrace(void **buffer, int size);
void backtrace_symbols_fd(void *const *buffer, int size, int fd);
void _exit(int status);
int dw2_in_heap(unsigned int a);          /* ps2mem.c */


/* The C library's character table. The game was built against newlib, whose toupper and isdigit are macros over
   this table, so the game's own code indexes it: (_ctype_ + 1)[c], 1 an upper-case letter, 2 lower case, 4 a
   digit, 8 space, 16 punctuation, 32 control, 64 a hex letter, 128 the blank. Nothing defined it and the link
   gave it 257 zero bytes: dprint (012_moji) then knew no %d and no digit, and the three file readers that
   upper-case a disc path (cd_read_buf and its siblings) left it as it came. */
const unsigned char _ctype_[257] = {
    0,
    [1 + 0x00 ... 1 + 0x08] = 32, [1 + 0x09 ... 1 + 0x0d] = 32 | 8, [1 + 0x0e ... 1 + 0x1f] = 32,
    [1 + ' '] = 8 | 128,
    [1 + '!' ... 1 + '/'] = 16, [1 + '0' ... 1 + '9'] = 4, [1 + ':' ... 1 + '@'] = 16,
    [1 + 'A' ... 1 + 'F'] = 1 | 64, [1 + 'G' ... 1 + 'Z'] = 1, [1 + '[' ... 1 + '`'] = 16,
    [1 + 'a' ... 1 + 'f'] = 2 | 64, [1 + 'g' ... 1 + 'z'] = 2, [1 + '{' ... 1 + '~'] = 16,
    [1 + 0x7f] = 32,
};

static dw2_size_t dw2_len(const char *s)
{
    dw2_size_t n = 0;
    while (s[n])
        n++;
    return n;
}

void dw2_log(const char *a, const char *b)
{
    write(2, "[dw2] ", 6);
    write(2, a, dw2_len(a));
    if (b)
        write(2, b, dw2_len(b));
    write(2, "\n", 1);
}

void dw2_stub_report(const char *name)
{
    dw2_log("stub called: ", name);
}

int dw2_ee_syscall(int number)
{
    (void)number;
    return 0;
}

unsigned int dw2_ee_status(void)
{
    return 0x10000;   /* Status.EIE set: interrupts enabled */
}

void dw2_ee_di(void)
{
}

void dw2_ee_ei(void)
{
}

static void dw2_hex(char *out, unsigned int v)
{
    static const char hx[] = "0123456789abcdef";
    int k;
    for (k = 0; k < 8; k++)
        out[k] = hx[(v >> (28 - 4 * k)) & 15];
    out[8] = 0;
}

extern char __executable_start[], etext[];

/* i386 Linux: siginfo's si_addr at +12; ucontext's gregs at +20 (EBP 6, ESP 7, EIP 14). */
void dw2_crash_report(int sig, void *info, void *context)
{
    void *frames[64];
    char line[64];
    unsigned int *g = (unsigned int *)((char *)context + 20), eip = g[14], esp = g[7], *sp = (unsigned int *)esp;
    unsigned int lo = (unsigned int)__executable_start, hi = (unsigned int)etext;
    int n = backtrace(frames, 64), i, m = 0;
    dw2_log(sig == 11 ? "crash: SIGSEGV" : sig == 8 ? "crash: SIGFPE (integer divide by zero?)" :
            sig == 4 ? "crash: SIGILL" : "crash: SIGBUS", 0);
    dw2_hex(line, *(unsigned int *)((char *)info + 12));
    dw2_log("  fault address ", line);
    dw2_hex(line, eip);
    dw2_log("  eip ", line);
    {   /* the general registers: eax ecx edx ebx esi edi ebp esp */
        static const int order[8] = { 11, 10, 9, 8, 5, 4, 6, 7 };
        char regs[80];
        int k;
        for (k = 0; k < 8; k++) {
            dw2_hex(regs + 9 * k, g[order[k]]);
            regs[9 * k + 8] = ' ';
        }
        regs[71] = 0;
        dw2_log("  eax ecx edx ebx esi edi ebp esp ", regs);
    }
    if (g[6] > 0x1000 && !(g[6] & 3)) {   /* the faulting function's frame (game units keep frame pointers): its
                                           return address and first six argument words */
        const unsigned int *fp2 = (const unsigned int *)g[6];
        char args[72];
        int k;
        for (k = 0; k < 7; k++) {
            dw2_hex(args + 9 * k, fp2[1 + k]);
            args[9 * k + 8] = ' ';
        }
        args[62] = 0;
        dw2_log("  return address and arguments ", args);
        for (k = 0; k < 3; k++) {     /* the callers' frames: return address, three arguments, and the first
                                         64 bytes the first argument points at when it is in the PS2 RAM */
            unsigned int up = fp2[0], p0, j;
            char row[160];
            if (up <= (unsigned int)fp2 || (up & 3) || up - (unsigned int)fp2 > 0x10000)
                break;
            fp2 = (const unsigned int *)up;
            for (j = 0; j < 4; j++) {
                dw2_hex(row + 9 * j, fp2[1 + j]);
                row[9 * j + 8] = ' ';
            }
            row[35] = 0;
            dw2_log("  caller: return address and arguments ", row);
            {
                static const char *const which[3] = { "    at the first argument: ", "    at the second argument: ",
                                                      "    at the third argument: " };
                unsigned int a;
                for (a = 0; a < 3; a++) {
                    p0 = fp2[2 + a];
                    if (((p0 >= 0x00100000u && p0 < 0x01ffffc0u) || dw2_in_heap(p0)) && !(p0 & 3)) {
                        for (j = 0; j < 16; j++) {
                            dw2_hex(row + 9 * j, ((const unsigned int *)p0)[j]);
                            row[9 * j + 8] = ' ';
                        }
                        row[143] = 0;
                        dw2_log(which[a], row);
                    }
                }
            }
        }
    }
    dw2_log("backtrace:", 0);
    backtrace_symbols_fd(frames, n, 2);
    /* the unwinder stops at a bad PC (a call through a null pointer): code addresses on the stack instead */
    frames[m++] = (void *)eip;
    for (i = 0; i < 256 && m < 24; i++)
        if (sp[i] >= lo && sp[i] < hi)
            frames[m++] = (void *)sp[i];
    dw2_log("code addresses on the stack (newest first):", 0);
    backtrace_symbols_fd(frames, m, 2);
    {   /* the Linux host is part of this program: it writes the crash log file (on Windows the host does it when
           this process ends with code 4) */
        extern void dw2_crash_file(const char *what) __attribute__((weak));
        if (dw2_crash_file)
            dw2_crash_file("a fault in the game's code");
    }
    _exit(4);
}

/* The game's thread runs on a stack inside the emulated PS2 RAM (0x01f80000-0x01fc0000; pc_link wraps main,
   -Wl,--wrap=main). It went there because game code reads variables it never set: a stale host stack word near
   0xff000000 is a NaN pattern. That reason is gone (native plan Step 9.4): game units are compiled with
   -ftrivial-auto-var-init=zero, every local starts at zero, and CollisionDetectUnitLine's one difference is
   guarded in source; on the host's stack Free Mode and the soak run tick for tick as here. It stays here for now
   because the renderer names what it draws by address with the PS2's masks (draw2d.c d2_name: bit 31 read as the
   scratchpad, & 0x01ffffff): a stack object near 0xff000000 (the opening builds some of its packets in locals)
   gets the name of a scratchpad address, and 30 of the opening's 55 lockstep frames came out differently. Once
   the renderer names by whole addresses, delete this and --wrap=main (pc_link.py, build.sh). DW2_HOSTSTACK=1 runs
   the game on the host's stack (tests). */
int __real_main(int argc, char **argv);
static int game_argc, game_ret;
static char **game_argv;

static void game_on_its_stack(void)
{
    game_ret = __real_main(game_argc, game_argv);
}

int __wrap_main(int argc, char **argv)
{
    unsigned int top = 0x01fc0000u - 64u;
    game_argc = argc;
    game_argv = argv;
    if (getenv("DW2_HOSTSTACK")) {
        game_on_its_stack();
        return game_ret;
    }
    __asm__ volatile("movl %%esp, %%esi\n\t"
                     "movl %0, %%esp\n\t"
                     "call *%1\n\t"
                     "movl %%esi, %%esp"
                     : : "r"(top), "r"(game_on_its_stack) : "esi", "eax", "ecx", "edx", "memory", "cc");
    return game_ret;
}

struct dw2_sigaction {
    void (*action)(int, void *, void *);
    unsigned int mask[32];
    int flags;
    void (*restorer)(void);
};
int sigaction(int sig, const struct dw2_sigaction *act, struct dw2_sigaction *old);

/* The EE FPU and the VUs are single precision, round toward zero and flush denormals. The PC build computes
   in SSE (pc_link: -msse2 -mfpmath=sse, no x87 extended intermediates); MXCSR gets the EE's rounding and
   flushing: RC = toward zero (bits 13-14), FTZ (bit 15), DAZ (bit 6), all exceptions masked. Linux starts a
   signal handler with the default MXCSR, so the vblank handler calls this too. */
void dw2_fpu_mode(void)
{
    unsigned int m = 0x1f80u | (3u << 13) | (1u << 15) | (1u << 6);
    __asm__ volatile("ldmxcsr %0" : : "m"(m));
}

/* Every SSE exception stays masked (dw2_fpu_mode): the game's source says where it relies on the EE's finite
   float results (include/ee_float.h; native plan, Step 10.1).

   DW2_FPESITES=file, a test build's survey of such places: the game's thread and its interrupt handlers compute
   with the divide-by-zero, invalid-operation and overflow exceptions armed. An instruction that would leave the
   finite range traps; its address is noted with its count (written to the file at each new address and every
   4096 traps), it is run again with them masked (its IEEE result, which the game then computes on), and a
   single step after it arms them again. Map an address with addr2line -f -e on the running program. */
int open(const char *path, int flags, ...);
int close(int fd);
int snprintf(char *out, unsigned int size, const char *format, ...);

#define FPE_ARMED ((1u << 7) | (1u << 9) | (1u << 10))   /* IM, ZM, OM */
#define FPE_FLAGS ((1u << 0) | (1u << 2) | (1u << 3))    /* IE, ZE, OE */
/* i386 Linux contexts (port/host_windows/signals.c builds the same): gregs at +20 (EIP 14, EFLAGS 16), the
   float state's pointer at +96, MXCSR at +136 in it */
#define CTX_GREGS(c) ((unsigned int *)((char *)(c) + 20))
#define CTX_MXCSR(c) (*(unsigned char **)((char *)(c) + 96) ? \
                      (unsigned int *)(*(unsigned char **)((char *)(c) + 96) + 136) : (unsigned int *)0)

static char fpe_path[256];
static struct { unsigned int ip, n; } fpe_sites[2048];
static int fpe_nsites;
static unsigned int fpe_traps;
static volatile int fpe_stepping;

static void fpe_write(void)
{
    char line[40];
    int fd = open(fpe_path, 0x241, 0644), k;
    if (fd < 0)
        return;
    for (k = 0; k < fpe_nsites; k++)
        write(fd, line, (dw2_size_t)snprintf(line, sizeof line, "%08x %u\n", fpe_sites[k].ip, fpe_sites[k].n));
    close(fd);
}

static void fpe_note(unsigned int ip)
{
    int k;
    fpe_traps++;
    for (k = 0; k < fpe_nsites && fpe_sites[k].ip != ip; k++)
        ;
    if (k == fpe_nsites) {
        if (k == (int)(sizeof fpe_sites / sizeof fpe_sites[0]))
            return;
        fpe_sites[k].ip = ip;
        fpe_nsites++;
    }
    fpe_sites[k].n++;
    if (fpe_sites[k].n == 1 || !(fpe_traps & 4095))
        fpe_write();
}

/* the calling thread computes with the survey's exceptions armed (the game's thread, its interrupt handlers) */
void dw2_fpe_arm(void)
{
    unsigned int m;
    if (!fpe_path[0])
        return;
    __asm__ volatile("stmxcsr %0" : "=m"(m));
    m = (m & ~FPE_ARMED) & ~0x3fu;
    __asm__ volatile("ldmxcsr %0" : : "m"(m));
}

static void fpe_trap(int sig, void *info, void *context)   /* SIGFPE */
{
    unsigned int *g = CTX_GREGS(context), *mx = CTX_MXCSR(context);
    if (!fpe_path[0] || !mx || !(*mx & FPE_FLAGS)) {      /* not the survey's: an integer division by zero */
        dw2_crash_report(sig, info, context);
        return;
    }
    fpe_note(g[14]);
    *mx = (*mx | FPE_ARMED) & ~0x3fu;
    g[16] |= 0x100u;                                       /* the trap flag: SIGTRAP after the instruction */
    fpe_stepping = 1;
}

static void fpe_step(int sig, void *info, void *context)   /* SIGTRAP */
{
    unsigned int *g = CTX_GREGS(context), *mx = CTX_MXCSR(context);
    if (!fpe_stepping || !mx) {
        dw2_crash_report(sig, info, context);
        return;
    }
    fpe_stepping = 0;
    g[16] &= ~0x100u;
    *mx = (*mx & ~FPE_ARMED) & ~0x3fu;
}

__attribute__((constructor)) static void dw2_runtime_init(void)
{
    static const int sigs[4] = { 11, 7, 4, 8 };       /* SIGSEGV SIGBUS SIGILL SIGFPE */
    struct dw2_sigaction sa;
    const char *e = getenv("DW2_FPESITES");
    int i;
    dw2_fpu_mode();
    for (i = 0; e && e[i] && i < (int)sizeof fpe_path - 1; i++)
        fpe_path[i] = e[i];
    for (i = 0; i < 32; i++)
        sa.mask[i] = 0;
    sa.action = dw2_crash_report;
    sa.flags = 4;                                     /* SA_SIGINFO */
    sa.restorer = 0;
    for (i = 0; i < 3; i++)
        sigaction(sigs[i], &sa, 0);
    sa.action = fpe_trap;                             /* SIGFPE: the survey's, else a report */
    sigaction(sigs[3], &sa, 0);
    if (fpe_path[0]) {
        sa.action = fpe_step;
        sigaction(5, &sa, 0);                         /* SIGTRAP */
    }
    dw2_fpe_arm();
}
