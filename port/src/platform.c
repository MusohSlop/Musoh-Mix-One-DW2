/* port/src/platform.c: the EE kernel, SIF/IOP, GS timing and device services the game calls (PC build only).

   Interrupts: AddIntcHandler / EnableIntc keep the game's handlers; a 60 Hz timer (setitimer, SIGALRM) is the
   vertical blank. Each tick flips the GS CSR field bit, sets VSINT, and calls the enabled handlers for
   INTC_VBLANK_S (2) and INTC_VBLANK_E (3) on the main thread's stack, as an interrupt would. sceGsSyncV
   waits for the next tick. With DW2_WATCHDOG=N in the environment, the tick prints a backtrace of the
   interrupted code after N seconds and exits (the build guest has no debugger).
   SIF/IOP: the IOP is not emulated; module loads, reboots and syncs succeed at once.
   GS / DMA / VIF / VU: headless for now. DMA channel pointers are the PS2 register addresses (mapped by
   ps2mem.c); sceDmaSend accepts a packet and does nothing with it yet (the renderer is phase 5). */
#include "ps2mem.h"

typedef unsigned int dw2_size_t;
typedef void (*dw2_sighandler)(int);
dw2_sighandler signal(int sig, dw2_sighandler handler);
struct dw2_timeval { long tv_sec, tv_usec; };
struct dw2_itimerval { struct dw2_timeval interval, value; };
int setitimer(int which, const struct dw2_itimerval *nv, struct dw2_itimerval *old);
int pause(void);
int backtrace(void **buffer, int size);
void backtrace_symbols_fd(void *const *buffer, int size, int fd);
char *getenv(const char *name);
int atoi(const char *s);
void _exit(int status);
void dw2_log(const char *a, const char *b);
int sched_yield(void);
void dw2_fpu_mode(void);
void dw2_gs_vsync(void);

/* ---------------------------------------------------------------- interrupts and the vertical blank */

#define DW2_MAX_HANDLERS 16
static struct { int cause; int (*fn)(int); int used; } handlers[DW2_MAX_HANDLERS];
static volatile unsigned int intc_mask;
static volatile unsigned int vblank_count;
static volatile int in_tick;

static void run_handlers(int cause)
{
    int i;
    if (!(intc_mask & (1u << cause)))
        return;
    for (i = 0; i < DW2_MAX_HANDLERS; i++)
        if (handlers[i].used && handlers[i].cause == cause)
            handlers[i].fn(cause);
}

static void vblank_tick(int sig)
{
    (void)sig;
    if (in_tick)
        return;
    in_tick = 1;
    dw2_fpu_mode();
    vblank_count++;
    DW2_REG64(DW2_GS_CSR) |= 1ull << 3;       /* VSINT */
    /* During the vblank-start interrupt FIELD still reads the field that just ended (main_callback waits for
       FIELD to differ from its counter's parity); it flips after the handlers. */
    run_handlers(2);
    run_handlers(3);
    DW2_REG64(DW2_GS_CSR) ^= 1ull << 13;      /* FIELD */
    dw2_gs_vsync();
    {   /* DW2_BACKTRACE_AT=N[,M...]: where the game is at those vertical blanks (keeps running) */
        static const char *at = (const char *)1;
        const char *p;
        if (at == (const char *)1)
            at = getenv("DW2_BACKTRACE_AT");
        for (p = at; p && *p;) {
            unsigned int n = 0;
            while (*p >= '0' && *p <= '9')
                n = n * 10 + (unsigned int)(*p++ - '0');
            if (*p == ',')
                p++;
            if (n == vblank_count) {
                void *frames[64];
                int k = backtrace(frames, 64);
                dw2_log("backtrace at the requested vertical blank:", 0);
                backtrace_symbols_fd(frames, k, 2);
            }
        }
    }
    in_tick = 0;
}

/* The watchdog has its own signal (SIGPROF, CPU time), so it also fires inside a stuck interrupt handler. */
static void watchdog(int sig)
{
    void *frames[64];
    int n = backtrace(frames, 64);
    (void)sig;
    dw2_log(in_tick ? "watchdog (inside the vblank handler): backtrace" : "watchdog: backtrace", 0);
    backtrace_symbols_fd(frames, n, 2);
    _exit(3);
}

__attribute__((constructor(102))) static void dw2_platform_init(void)
{
    struct dw2_itimerval t;
    const char *w = getenv("DW2_WATCHDOG");
    if (w) {
        struct dw2_itimerval d;
        d.interval.tv_sec = d.interval.tv_usec = 0;
        d.value.tv_sec = atoi(w);
        d.value.tv_usec = 0;
        signal(27, watchdog);                 /* SIGPROF */
        setitimer(2, &d, 0);                  /* ITIMER_PROF */
    }
    signal(14, vblank_tick);                  /* SIGALRM */
    t.interval.tv_sec = 0;
    t.interval.tv_usec = 16683;               /* NTSC field rate, 59.94 Hz */
    t.value = t.interval;
    setitimer(0, &t, 0);                      /* ITIMER_REAL */
}

int AddIntcHandler(int cause, int (*fn)(int), int next)
{
    int i;
    (void)next;
    for (i = 0; i < DW2_MAX_HANDLERS; i++)
        if (!handlers[i].used) {
            handlers[i].cause = cause;
            handlers[i].fn = fn;
            handlers[i].used = 1;
            return i + 1;
        }
    return -1;
}

int RemoveIntcHandler(int cause, int id)
{
    (void)cause;
    if (id >= 1 && id <= DW2_MAX_HANDLERS)
        handlers[id - 1].used = 0;
    return 0;
}

int EnableIntc(int cause)
{
    int was = (intc_mask >> cause) & 1;
    intc_mask |= 1u << cause;
    return !was;
}

int DisableIntc(int cause)
{
    int was = (intc_mask >> cause) & 1;
    intc_mask &= ~(1u << cause);
    return was;
}

void FlushCache(int mode) { (void)mode; }
void iFlushCache(int mode) { (void)mode; }

/* ---------------------------------------------------------------- GS */

unsigned int dw2_vblanks(void) { return vblank_count; }

int sceGsSyncV(int mode)
{
    unsigned int start = vblank_count;
    (void)mode;
    while (vblank_count == start)
        pause();
    return (int)((DW2_REG64(DW2_GS_CSR) >> 13) & 1);
}

int sceGsSyncPath(int mode, unsigned short timeout) { (void)mode; (void)timeout; return 0; }
void sceGsResetPath(void) { }
/* The rest of the GS library (sceGsResetGraph, sceGsSetDef*, sceGsSwapDBuff*, ...) is the matched library source,
   built for PC (tools/pc_port/pc_link.py PC_LIBRARY_TUS): it writes the GS registers mapped by ps2mem.c. */

/* ---------------------------------------------------------------- DMA, VIF, VU */

static const unsigned int dma_chan_base[10] = {
    0x10008000u, 0x10009000u, 0x1000a000u, 0x1000b000u, 0x1000b400u,
    0x1000c000u, 0x1000c400u, 0x1000c800u, 0x1000d000u, 0x1000d400u };

void *sceDmaGetChan(int id) { return (id >= 0 && id < 10) ? (void *)dma_chan_base[id] : 0; }
int sceDmaReset(int mode) { (void)mode; return 0; }
/* sceDmaSend: port/src/dmac.c (the DMA controller thread runs the transfer). */
int sceDmaPause(void *chan) { (void)chan; return 0; }
void sceDevVif0Reset(void) { }
void sceDevVif1Reset(void) { }
int sceDevVif1Pause(int mode) { (void)mode; return 0; }
void sceDevVu0Reset(void) { }
void sceDevVu1Reset(void) { }
void sceVpu0Reset(void) { }

/* ---------------------------------------------------------------- SIF / IOP */

void sceSifInitRpc(unsigned int mode) { (void)mode; }
int sceSifRebootIop(const char *image) { (void)image; return 1; }
int sceSifSyncIop(void) { return 1; }
int sceSifLoadModule(const char *path, int argc, const char *args) { (void)path; (void)argc; (void)args; return 1; }
int sceSifInitIopHeap(void) { return 0; }
void *sceSifAllocIopHeap(unsigned int size)
{
    static unsigned int next = 0x00100000u;   /* an IOP-side address the game only passes back to the IOP */
    unsigned int at = next;
    next += (size + 63u) & ~63u;
    return (void *)at;
}

/* ---------------------------------------------------------------- GS kernel calls */

static unsigned long long gs_imr;
static int gs_crt_mode[3];
void GsPutIMR(unsigned long long imr) { gs_imr = imr; }
unsigned long long GsGetIMR(void) { return gs_imr; }
void SetGsCrt(short interlace, short mode, short field)
{
    gs_crt_mode[0] = interlace;
    gs_crt_mode[1] = mode;
    gs_crt_mode[2] = field;
}
