/* port/src/runtime.c: the port runtime's core state (PC build only).

   The VU0/EE state the game's primitives run on (port/include/dw2_vu0.h), the EE kernel hooks a few primitives
   contain, the report for stubbed functions, and crash backtraces (the watchdog is in platform.c).
   The VU0 microprogram (VU0_MPG_Start) runs in port/src/vu.c. */
#include "dw2_vu0.h"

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

dw2_vu0_state dw2_vu0;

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

/* dw2_vu0_callms: port/src/vu.c runs the resident VU0 program. */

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
                    if (p0 >= 0x00100000u && p0 < 0x01ffffc0u && !(p0 & 3)) {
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

/* The game's thread runs on a stack inside the emulated PS2 RAM (0x01f80000-0x01fc0000, 256 KB: the gap between
   the VU programs' .vutext and .vudata, cdvd.c; the PS2's own stack is 64 KB), as on the console, where the
   stack is at the top of RAM. Game code reads variables it never set: check_move hands
   CollisionDetectCobjUnit a vector whose height is whatever the stack held. On the PS2 a stale stack word is
   usually a PS2 address (0x00200000-0x01ffffff), which as a float is about 1e-38: zero, for the game's purposes.
   The host's stack is near 0xff000000, and such a word as a float is a NaN pattern, the largest negative number to
   the EE: units walked through walls and off the map. pc_link wraps main (-Wl,--wrap=main). */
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
    if (getenv("DW2_HOSTSTACK")) {                    /* debug: the host's stack, as before */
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

/* SSE exceptions on the game's thread are eefpu.c's (EE results; DW2_FPE=1 reports the first instead).
   DW2_FPE=2 (debug) also traps x87 invalid operations and divisions (libm computes on the x87 unit). */
void dw2_ee_fpu_on(void);
void dw2_ee_fpe(int sig, void *info, void *context);

void dw2_fpu_trap_game(void)
{
    if (!getenv("DW2_FPE"))
        return;
    if (getenv("DW2_FPE")[0] == '2') {   /* the x87 unit too (libm computes there; also traps on NaN data loads) */
        unsigned short cw;
        __asm__ volatile("fnstcw %0" : "=m"(cw));
        cw &= (unsigned short)~((1u << 0) | (1u << 2));   /* IM, ZM */
        __asm__ volatile("fclex; fldcw %0" : : "m"(cw));
    }
}

__attribute__((constructor)) static void dw2_runtime_init(void)
{
    static const int sigs[4] = { 11, 7, 4, 8 };       /* SIGSEGV SIGBUS SIGILL SIGFPE */
    struct dw2_sigaction sa;
    int i;
    dw2_fpu_mode();
    dw2_fpu_trap_game();
    for (i = 0; i < 32; i++)
        sa.mask[i] = 0;
    sa.action = dw2_crash_report;
    sa.flags = 4;                                     /* SA_SIGINFO */
    sa.restorer = 0;
    for (i = 0; i < 3; i++)
        sigaction(sigs[i], &sa, 0);
    sa.action = dw2_ee_fpe;                           /* SIGFPE: the EE FPU's results (eefpu.c), else a report */
    sigaction(sigs[3], &sa, 0);
    dw2_ee_fpu_on();
}
