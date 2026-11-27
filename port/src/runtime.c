/* port/src/runtime.c: the port runtime's core state (PC build only).

   The VU0/EE state the game's primitives run on (port/include/dw2_vu0.h), the EE kernel hooks a few primitives
   contain, the report for stubbed functions, and crash backtraces (the watchdog is in platform.c).
   The VU0 microprogram (VU0_MPG_Start: sin, cos, atan2, rotation matrices) is not implemented yet:
   dw2_vu0_callms reports the first call and leaves the registers as they are. */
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

void dw2_vu0_callms(unsigned int address)
{
    static int reported;
    (void)address;
    if (!reported++)
        dw2_log("VU0 microprogram call (not implemented yet)", 0);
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

static void dw2_crash(int sig)
{
    void *frames[64];
    int n = backtrace(frames, 64);
    dw2_log(sig == 11 ? "crash: SIGSEGV, backtrace" : "crash: signal, backtrace", 0);
    backtrace_symbols_fd(frames, n, 2);
    _exit(4);
}

__attribute__((constructor)) static void dw2_runtime_init(void)
{
    signal(11, dw2_crash);   /* SIGSEGV */
    signal(7, dw2_crash);    /* SIGBUS */
    signal(4, dw2_crash);    /* SIGILL */
    signal(8, dw2_crash);    /* SIGFPE */
}
