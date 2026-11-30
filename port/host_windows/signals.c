/* port/host_windows/signals.c: Linux signals for the game image on Windows (dw2host.dll).

   The port uses signals in two ways (port/src/platform.c, runtime.c, eefpu.c, nanstep.c):

   * SIGALRM from setitimer(ITIMER_REAL) is the PS2's vertical-blank interrupt: 59.94 times a second the game
     thread is interrupted wherever it is and runs the game's interrupt handlers on its own stack. Game code waits
     for those handlers in busy loops, so they must arrive asynchronously. A timer thread here suspends the game
     thread, and when it is in the image's code, pushes a frame on its stack and resumes it in sig_trampoline,
     which calls the handler and then continues the interrupted context (NtContinue). When the game thread is in
     a host call that may hold a lock or block (sig_host_enter), the signal is left pending and that call runs it
     on its way out; pause() and the sleeps wake for it.
   * SIGSEGV, SIGBUS, SIGILL, SIGFPE and SIGTRAP are the CPU's exceptions: the EE float results for SSE
     instructions that leave the finite range (eefpu.c), single-stepping (nanstep.c) and crash reports. A
     vectored exception handler turns each into the Linux handler call with a Linux i386 siginfo and ucontext, and
     copies what the handler changed back into the Windows context.

   Signal numbers, structure layouts and flags are Linux i386's. */
#include "host.h"
#include <stdlib.h>

/* ---------------------------------------------------------------- Linux i386 layouts */

#define LX_SIGILL 4
#define LX_SIGTRAP 5
#define LX_SIGBUS 7
#define LX_SIGFPE 8
#define LX_SIGSEGV 11
#define LX_SIGALRM 14
#define LX_SA_SIGINFO 4

typedef struct { int signo, err, code; u32 addr; u32 pad[28]; } lx_siginfo;
/* ucontext: flags, link, stack (3 words), then mcontext: gregs[19], fpregs pointer, oldmask, cr2 */
typedef struct { u32 flags, link, ss_sp, ss_flags, ss_size; u32 gregs[19]; u32 fpregs, oldmask, cr2; u32 sigmask[32]; } lx_ucontext;
enum { G_GS, G_FS, G_ES, G_DS, G_EDI, G_ESI, G_EBP, G_ESP, G_EBX, G_EDX, G_ECX, G_EAX, G_TRAPNO, G_ERR, G_EIP, G_CS,
       G_EFL, G_UESP, G_SS };
/* _libc_fpstate: the legacy x87 area (112 bytes: 7 words, 8 x 10-byte registers, status, magic), then the
   FXSAVE image (MXCSR at 112 + 24, XMM registers at 112 + 160) */
#define LX_FP_BYTES (112 + 512)

typedef struct {
    void *handler;
    int flags;
} lx_action;

struct lx_sigaction_in { void *handler; u32 mask[32]; int flags; void *restorer; };

static lx_action actions[65];

static void ctx_to_lx(const CONTEXT *c, lx_ucontext *uc, u8 *fp)
{
    memset(uc, 0, sizeof *uc);
    uc->gregs[G_GS] = c->SegGs; uc->gregs[G_FS] = c->SegFs; uc->gregs[G_ES] = c->SegEs; uc->gregs[G_DS] = c->SegDs;
    uc->gregs[G_EDI] = c->Edi; uc->gregs[G_ESI] = c->Esi; uc->gregs[G_EBP] = c->Ebp; uc->gregs[G_ESP] = c->Esp;
    uc->gregs[G_EBX] = c->Ebx; uc->gregs[G_EDX] = c->Edx; uc->gregs[G_ECX] = c->Ecx; uc->gregs[G_EAX] = c->Eax;
    uc->gregs[G_EIP] = c->Eip; uc->gregs[G_CS] = c->SegCs; uc->gregs[G_EFL] = c->EFlags;
    uc->gregs[G_UESP] = c->Esp; uc->gregs[G_SS] = c->SegSs;
    memset(fp, 0, LX_FP_BYTES);
    memcpy(fp, &c->FloatSave, 108);          /* cw sw tag ipoff cssel dataoff datasel st[8] */
    memcpy(fp + 112, c->ExtendedRegisters, 512);
    uc->fpregs = (u32)fp;
}

static void lx_to_ctx(const lx_ucontext *uc, const u8 *fp, CONTEXT *c)
{
    c->Edi = uc->gregs[G_EDI]; c->Esi = uc->gregs[G_ESI]; c->Ebp = uc->gregs[G_EBP]; c->Esp = uc->gregs[G_ESP];
    c->Ebx = uc->gregs[G_EBX]; c->Edx = uc->gregs[G_EDX]; c->Ecx = uc->gregs[G_ECX]; c->Eax = uc->gregs[G_EAX];
    c->Eip = uc->gregs[G_EIP]; c->EFlags = uc->gregs[G_EFL];
    memcpy(&c->FloatSave, fp, 108);
    memcpy(c->ExtendedRegisters, fp + 112, 512);
}

/* run the handler for sig: 1-argument (signal) or 3-argument (SA_SIGINFO) */
static int run_handler(int sig, lx_siginfo *info, lx_ucontext *uc)
{
    void *h = actions[sig].handler;
    if (!h || h == (void *)1)
        return 0;
    CALL_IMAGE3(h, sig, info, uc);
    return 1;
}

/* ---------------------------------------------------------------- the game thread's asynchronous signals */

static DWORD game_tid;
static HANDLE game_thread;
static HANDLE game_wake;                  /* set when a signal is pending for the game thread */
static volatile LONG pending;             /* SIGALRM pending */
static volatile LONG in_host;             /* the game thread is inside a host call that may lock or block */
static volatile LONG in_signal;           /* the game thread runs a handler (the signal is blocked meanwhile) */
volatile LONG sig_stats[4];               /* ticks, redirected, run by a host call or pause, given up */

typedef LONG (NTAPI *nt_continue_t)(CONTEXT *, BOOLEAN);
static nt_continue_t nt_continue;

static void deliver_now(int sig)
{
    lx_siginfo info;
    lx_ucontext uc;
    static u8 fp[LX_FP_BYTES];
    memset(&info, 0, sizeof info);
    memset(&uc, 0, sizeof uc);
    memset(fp, 0, sizeof fp);
    uc.fpregs = (u32)fp;
    info.signo = sig;
    info.code = -1;                        /* SI_QUEUE-like: from the timer */
    run_handler(sig, &info, &uc);
}

/* runs pending signals on the game thread itself, at a point where it holds no host lock */
static void run_pending(void)
{
    while (pending && !in_signal && !in_host) {
        if (!InterlockedExchange(&pending, 0))
            break;
        in_signal = 1;
        InterlockedIncrement(&sig_stats[2]);
        deliver_now(LX_SIGALRM);
        in_signal = 0;
    }
}

void sig_host_enter(void)
{
    if (GetCurrentThreadId() == game_tid)
        InterlockedIncrement(&in_host);
}

void sig_host_leave(void)
{
    if (GetCurrentThreadId() == game_tid) {
        if (!InterlockedDecrement(&in_host) && pending)
            run_pending();
    }
}

/* the frame sig_redirect pushes on the game thread's stack */
typedef struct {
    u32 ret;                               /* fake return address (sig_trampoline never returns) */
    u32 arg;                               /* the frame itself */
    u32 pad[2];
    CONTEXT ctx;                           /* the interrupted context */
    lx_siginfo info;
    lx_ucontext uc;
    u8 fp[LX_FP_BYTES];
} sig_frame;

/* A redirect that did not take. SetThreadContext reports success, but now and then the thread goes on where it
   was (seen on Windows 11 with this 32-bit program under WOW64: once in a thousand or so, when the thread was
   stopped in a tight loop of game code). The handler then never ran and never ended, in_signal stayed set, and no
   further tick was delivered: the attract opening, which waits for the vertical blank in such a loop, froze.
   Every redirect has a number, the trampoline notes the number it runs for, and the timer looks: a thread that is
   in game code with a redirect it has not started is given the tick again. */
static volatile LONG redirect_seq, tramp_seq, redirect_lost;
static volatile LONG in_exception;        /* the game thread runs a fault handler (SIGFPE, SIGSEGV) from veh */

static void __cdecl sig_trampoline(u32 dummy, sig_frame *f)
{
    (void)dummy;
    tramp_seq = redirect_seq;
    for (;;) {
        ctx_to_lx(&f->ctx, &f->uc, f->fp);
        memset(&f->info, 0, sizeof f->info);
        f->info.signo = LX_SIGALRM;
        f->info.code = -1;
        run_handler(LX_SIGALRM, &f->info, &f->uc);
        lx_to_ctx(&f->uc, f->fp, &f->ctx);
        /* a tick that came during the handler is run now, as Linux runs a signal that was blocked during its
           own handler when the handler returns */
        if (!pending || !InterlockedExchange(&pending, 0))
            break;
    }
    in_signal = 0;
    nt_continue(&f->ctx, FALSE);
    host_fatal("NtContinue failed after a signal handler");
}

/* the game thread is suspended: start the handler in it if it is in the image's code. 1 if started. */
static int sig_redirect(void)
{
    CONTEXT c;
    u32 sp;
    sig_frame *f;
    memset(&c, 0, sizeof c);
    c.ContextFlags = CONTEXT_FULL | CONTEXT_FLOATING_POINT | CONTEXT_EXTENDED_REGISTERS;
    if (!GetThreadContext(game_thread, &c))
        return 0;
    if (c.Eip < img_text_lo || c.Eip >= img_text_hi)
        return 0;                          /* in a host function or the system: later */
    if (in_exception)
        return 0;                          /* in the game's own fault handler: later */
    sp = (c.Esp - sizeof(sig_frame) - 64) & ~63u;
    f = (sig_frame *)sp;
    f->ctx = c;                            /* the stack page is committed memory: the game thread is suspended */
    f->ret = 0;
    f->arg = (u32)f;
    c.Esp = sp - 4;                        /* as if called: [esp] return address, [esp+4] dummy, [esp+8] frame */
    ((u32 *)c.Esp)[0] = 0;
    ((u32 *)c.Esp)[1] = 0;
    ((u32 *)c.Esp)[2] = (u32)f;
    c.Eip = (u32)sig_trampoline;
    c.ContextFlags = CONTEXT_CONTROL;
    if (!SetThreadContext(game_thread, &c))
        return 0;
    InterlockedIncrement(&redirect_seq);
    return 1;
}

/* the timer's check for a redirect that did not take (see sig_trampoline): 1 if the tick was given back */
static int redirect_check(void)
{
    CONTEXT c;
    int lost = 0;
    if (!in_signal || in_exception || tramp_seq == redirect_seq)
        return 0;
    if (SuspendThread(game_thread) == (DWORD)-1)
        return 0;
    memset(&c, 0, sizeof c);
    c.ContextFlags = CONTEXT_CONTROL;
    if (in_signal && !in_exception && tramp_seq != redirect_seq && GetThreadContext(game_thread, &c) &&
        c.Eip >= img_text_lo && c.Eip < img_text_hi) {
        tramp_seq = redirect_seq;          /* this redirect is over */
        in_signal = 0;
        InterlockedExchange(&pending, 1);
        lost = 1;
        if (InterlockedIncrement(&redirect_lost) == 1)
            host_log("a vertical blank's redirect of the game thread did not take; it is delivered again (reported once)");
    }
    ResumeThread(game_thread);
    return lost;
}

/* ---------------------------------------------------------------- the interval timer */

static volatile long long timer_period_us;   /* 0: stopped */
static HANDLE timer_event;

long long host_now_us(void)
{
    static LARGE_INTEGER f;
    LARGE_INTEGER t;
    if (!f.QuadPart)
        QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&t);
    return (long long)(t.QuadPart / f.QuadPart) * 1000000LL + (long long)(t.QuadPart % f.QuadPart) * 1000000LL / f.QuadPart;
}

static HANDLE make_timer(void)
{
    HANDLE t = CreateWaitableTimerExW(0, 0, 0x00000002 /* CREATE_WAITABLE_TIMER_HIGH_RESOLUTION */, TIMER_ALL_ACCESS);
    if (!t)
        t = CreateWaitableTimerW(0, FALSE, 0);
    return t;
}

/* sleep until host_now_us() >= until, with a high-resolution timer and a short spin at the end */
static void sleep_until(HANDLE timer, long long until)
{
    long long now = host_now_us();
    if (until - now > 1200) {
        LARGE_INTEGER due;
        due.QuadPart = -(until - now - 700) * 10;
        SetWaitableTimer(timer, &due, 0, 0, 0, FALSE);
        WaitForSingleObject(timer, INFINITE);
    }
    while (host_now_us() < until)
        YieldProcessor();
}



/* hold the game thread still (1) or let it go (0); nothing when called on the game thread itself */
u32 sig_suspend_game(int suspend)
{
    if (!game_thread || GetCurrentThreadId() == game_tid)
        return 0;
    return suspend ? SuspendThread(game_thread) : ResumeThread(game_thread);
}

/* the delivery state, for status reports: in a host call (count), in a handler, a tick pending */
void sig_state(long *v) { v[0] = in_host; v[1] = in_signal; v[2] = pending; }

/* where the game thread is now (status reports) */
u32 sig_game_eip(u32 *chain, int max)
{
    CONTEXT c;
    u32 eip = 0;
    int n = 0;
    if (!game_thread || SuspendThread(game_thread) == (DWORD)-1)
        return 0;
    c.ContextFlags = CONTEXT_CONTROL | CONTEXT_INTEGER;
    if (GetThreadContext(game_thread, &c)) {
        u32 *sp = (u32 *)c.Esp, i;
        eip = c.Eip;
        /* code addresses of the image on the stack, newest first (game units keep frame pointers, host and
           system code may not: scan instead of walking) */
        for (i = 0; i < 4096 && n < max; i++) {
            MEMORY_BASIC_INFORMATION m;
            if ((((u32)(sp + i)) & 0xfff) == 0 &&
                (!VirtualQuery(sp + i, &m, sizeof m) || m.State != MEM_COMMIT))
                break;
            if (sp[i] >= img_text_lo && sp[i] < img_text_hi)
                chain[n++] = sp[i];
        }
    }
    ResumeThread(game_thread);
    if (n < max)
        chain[n] = 0;
    return eip;
}

static void signal_game(void)
{
    InterlockedIncrement(&sig_stats[0]);
    redirect_check();
    InterlockedExchange(&pending, 1);
    SetEvent(game_wake);
    /* try to interrupt it where it is; give up for this tick after a few attempts (a host call or the handler
       running it will take it) */
    for (int tries = 0; tries < 40 && pending; tries++) {
        if (in_host || in_signal)
            return;                        /* run_pending / the trampoline takes it */
        if (SuspendThread(game_thread) == (DWORD)-1)
            return;
        {   /* SuspendThread only asks; reading the context waits until the thread has really stopped */
            CONTEXT stop;
            stop.ContextFlags = CONTEXT_CONTROL;
            GetThreadContext(game_thread, &stop);
        }
        if (!in_host && !in_signal && pending) {
            in_signal = 1;
            if (InterlockedExchange(&pending, 0)) {
                if (!sig_redirect()) {
                    pending = 1;
                    in_signal = 0;
                } else {
                    InterlockedIncrement(&sig_stats[1]);
                }
            } else {
                in_signal = 0;
            }
        }
        ResumeThread(game_thread);
        if (!pending)
            return;
        Sleep(0);
    }
    if (pending)
        InterlockedIncrement(&sig_stats[3]);
}

static DWORD WINAPI timer_thread(void *arg)
{
    HANDLE t = make_timer();
    long long next = 0;
    (void)arg;
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    for (;;) {
        long long p = timer_period_us;
        if (!p) {
            WaitForSingleObject(timer_event, INFINITE);
            next = 0;
            continue;
        }
        if (!next)
            next = host_now_us() + p;
        sleep_until(t, next);
        next += p;
        if (host_now_us() - next > 4 * p)
            next = host_now_us() + p;      /* far behind (a debugger, a stall): no burst of ticks */
        if (actions[LX_SIGALRM].handler && actions[LX_SIGALRM].handler != (void *)1)
            signal_game();
    }
    return 0;
}

int lx_setitimer(int which, const void *nv, void *old)
{
    const long *v = (const long *)nv;      /* struct itimerval: interval {sec, usec}, value {sec, usec} */
    if (old)
        memset(old, 0, 16);
    if (which != 0) {                      /* ITIMER_PROF (watchdog, profiler): not on this host */
        host_log("setitimer(%d): only ITIMER_REAL is provided", which);
        return 0;
    }
    timer_period_us = (long long)v[0] * 1000000LL + v[1];
    SetEvent(timer_event);
    return 0;
}

/* ---------------------------------------------------------------- waiting */

int lx_pause(void)
{
    if (GetCurrentThreadId() != game_tid) {
        Sleep(INFINITE);
        return -1;
    }
    InterlockedIncrement(&in_host);        /* the timer leaves the signal to this loop */
    for (;;) {
        if (pending && !in_signal) {
            if (InterlockedExchange(&pending, 0)) {
                in_signal = 1;
                InterlockedIncrement(&sig_stats[2]);
                deliver_now(LX_SIGALRM);
                in_signal = 0;
                InterlockedDecrement(&in_host);
                return -1;                 /* EINTR */
            }
        }
        WaitForSingleObject(game_wake, 2);
    }
}

/* wait us microseconds; on the game thread a pending signal ends the wait early and runs (1) */
int sig_wait_us(long long us)
{
    static DWORD tls = TLS_OUT_OF_INDEXES;
    HANDLE t;
    long long until = host_now_us() + us;
    int game = GetCurrentThreadId() == game_tid;
    if (us <= 0) {
        SwitchToThread();
        return 0;
    }
    if (tls == TLS_OUT_OF_INDEXES)
        tls = TlsAlloc();
    t = (HANDLE)TlsGetValue(tls);
    if (!t) {
        t = make_timer();
        TlsSetValue(tls, t);
    }
    /* (A nap shorter than a millisecond used to be a loop of SwitchToThread until its time was up. A thread that
       naps while it has nothing to do, as the port's DMA, GS and clock threads do, then never sleeps: with no
       other thread wanting its processor the yield returns at once, and each of them kept a core busy all the
       time, the title screen included: four cores at 100 %. The timer below is a high-resolution one where
       Windows has them (10, 1803 on): a nap of 20 microseconds comes back after about half a millisecond, which is
       what the waits are written for: they spin first for what is microseconds away and nap for the rest.) */
    for (;;) {
        long long now = host_now_us();
        LARGE_INTEGER due;
        HANDLE h[2];
        if (now >= until)
            return 0;
        due.QuadPart = -(until - now) * 10;
        SetWaitableTimer(t, &due, 0, 0, 0, FALSE);
        h[0] = t;
        h[1] = game_wake;
        if (WaitForMultipleObjects(game ? 2 : 1, h, FALSE, INFINITE) == WAIT_OBJECT_0 + 1 &&
            pending && !in_signal && in_host <= 1) {
            InterlockedDecrement(&in_host);
            run_pending();
            InterlockedIncrement(&in_host);
            return 1;
        }
    }
}

/* ---------------------------------------------------------------- handlers */

int lx_sigaction(int sig, const void *act, void *old)
{
    const struct lx_sigaction_in *a = (const struct lx_sigaction_in *)act;
    struct lx_sigaction_in *o = (struct lx_sigaction_in *)old;
    if (sig <= 0 || sig > 64)
        return -1;
    if (o) {
        memset(o, 0, sizeof *o);
        o->handler = actions[sig].handler;
        o->flags = actions[sig].flags;
    }
    if (a) {
        actions[sig].handler = a->handler;
        actions[sig].flags = a->flags;
    }
    return 0;
}

void *lx_signal(int sig, void *handler)
{
    void *was;
    if (sig <= 0 || sig > 64)
        return (void *)-1;
    was = actions[sig].handler;
    actions[sig].handler = handler;
    actions[sig].flags = 0;
    return was;
}

int lx_pthread_sigmask(int how, const void *set, void *old)
{
    (void)how; (void)set;                  /* signals here only ever go to the game thread */
    if (old)
        memset(old, 0, 128);
    return 0;
}

/* ---------------------------------------------------------------- CPU exceptions */

static volatile u32 watch_page;          /* DW2_WATCHPAGE=hex address: report the first write to that page */

static int in_ps2_range(u32 a)
{
    return (a >= 0x00100000u && a < 0x02000000u) || (a >> 28) == 1 || (a >> 28) == 2 || (a >> 28) == 3 ||
           (a >> 28) == 7;
}

static LONG CALLBACK veh(EXCEPTION_POINTERS *ep)
{
    EXCEPTION_RECORD *er = ep->ExceptionRecord;
    CONTEXT *c = ep->ContextRecord;
    lx_siginfo info;
    lx_ucontext uc;
    u8 fp[LX_FP_BYTES];
    int sig = 0, code = 0;
    u32 addr = (u32)er->ExceptionAddress;
    int image = c->Eip >= img_text_lo && c->Eip < img_text_hi;
    if (watch_page && er->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && er->NumberParameters >= 2 &&
        er->ExceptionInformation[0] == 1 && ((u32)er->ExceptionInformation[1] & ~0xfffu) == watch_page) {
        /* DW2_WATCHPAGE: the first write to the watched page, then the page is writable again */
        u32 off = 0, k, *sp = (u32 *)c->Esp;
        const char *s = img_symbol_at(c->Eip, &off);
        DWORD old;
        host_log("watched page %08x: first write to %08lx at %08lx %s+%x", watch_page,
                 (unsigned long)er->ExceptionInformation[1], c->Eip, s ? s : "?", off);
        for (k = 0; k < 256; k++)
            if (sp[k] >= img_text_lo && sp[k] < img_text_hi) {
                s = img_symbol_at(sp[k], &off);
                host_log("  on the stack: %08x %s+%x", sp[k], s ? s : "?", off);
            }
        VirtualProtect((void *)watch_page, 0x1000, PAGE_EXECUTE_READWRITE, &old);
        watch_page = 0;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    switch (er->ExceptionCode) {
    case EXCEPTION_ACCESS_VIOLATION:
    case EXCEPTION_IN_PAGE_ERROR:
        if (!image && !(er->NumberParameters >= 2 && in_ps2_range((u32)er->ExceptionInformation[1])))
            return EXCEPTION_CONTINUE_SEARCH;
        sig = LX_SIGSEGV;
        code = 1;
        if (er->NumberParameters >= 2)
            addr = (u32)er->ExceptionInformation[1];
        break;
    case EXCEPTION_DATATYPE_MISALIGNMENT:
        if (!image) return EXCEPTION_CONTINUE_SEARCH;
        sig = LX_SIGBUS; code = 1;
        break;
    case EXCEPTION_ILLEGAL_INSTRUCTION:
    case EXCEPTION_PRIV_INSTRUCTION:
        if (!image) return EXCEPTION_CONTINUE_SEARCH;
        sig = LX_SIGILL; code = 1;
        break;
    case EXCEPTION_INT_DIVIDE_BY_ZERO:
        sig = LX_SIGFPE; code = 1;         /* FPE_INTDIV */
        break;
    case EXCEPTION_INT_OVERFLOW:
        sig = LX_SIGFPE; code = 2;
        break;
    case EXCEPTION_FLT_DIVIDE_BY_ZERO:
    case EXCEPTION_FLT_INVALID_OPERATION:
    case EXCEPTION_FLT_OVERFLOW:
    case EXCEPTION_FLT_UNDERFLOW:
    case EXCEPTION_FLT_INEXACT_RESULT:
    case EXCEPTION_FLT_DENORMAL_OPERAND:
    case EXCEPTION_FLT_STACK_CHECK:
    case 0xC00002B4u:                      /* STATUS_FLOAT_MULTIPLE_FAULTS */
    case 0xC00002B5u: {                    /* STATUS_FLOAT_MULTIPLE_TRAPS: SSE */
        u32 mx = *(u32 *)(c->ExtendedRegisters + 24);
        sig = LX_SIGFPE;
        code = (mx & 1) ? 7 : (mx & 4) ? 3 : (mx & 8) ? 4 : (mx & 16) ? 5 : (mx & 32) ? 6 : 7;
        if (er->ExceptionCode == EXCEPTION_FLT_DIVIDE_BY_ZERO) code = 3;
        break;
    }
    case EXCEPTION_SINGLE_STEP:
    case EXCEPTION_BREAKPOINT:
        if (!actions[LX_SIGTRAP].handler)
            return EXCEPTION_CONTINUE_SEARCH;
        sig = LX_SIGTRAP; code = er->ExceptionCode == EXCEPTION_SINGLE_STEP ? 2 : 1;
        break;
    default:
        return EXCEPTION_CONTINUE_SEARCH;
    }
    if (!actions[sig].handler || actions[sig].handler == (void *)1)
        return EXCEPTION_CONTINUE_SEARCH;
    memset(&info, 0, sizeof info);
    info.signo = sig;
    info.code = code;
    info.addr = addr;
    ctx_to_lx(c, &uc, fp);
    uc.gregs[G_TRAPNO] = sig == LX_SIGSEGV ? 14 : sig == LX_SIGFPE ? 19 : 0;
    /* No vertical blank inside a fault handler: sig_redirect looks at this counter once the thread is stopped.
       (It used to count in in_signal, which the timer thread also writes: SuspendThread returns before a thread
       on another processor has stopped, so the two writes could cross and leave in_signal set or negative for
       good. The opening's cloth simulation raises float traps by the thousand and froze on it.) */
    if (GetCurrentThreadId() == game_tid)
        InterlockedIncrement(&in_exception);
    run_handler(sig, &info, &uc);
    if (GetCurrentThreadId() == game_tid)
        InterlockedDecrement(&in_exception);
    lx_to_ctx(&uc, fp, c);
    return EXCEPTION_CONTINUE_EXECUTION;
}

static LONG WINAPI last_chance(EXCEPTION_POINTERS *ep)
{
    u32 off = 0;
    const char *s = img_symbol_at(ep->ContextRecord->Eip, &off);
    host_log("unhandled exception %08lx at %08lx (%s+%x), address %08lx", ep->ExceptionRecord->ExceptionCode,
             ep->ContextRecord->Eip, s ? s : "?", off,
             ep->ExceptionRecord->NumberParameters >= 2 ? (unsigned long)ep->ExceptionRecord->ExceptionInformation[1] : 0ul);
    host_crash_note("unhandled exception %08lx at %08lx (%s, +%x), address %08lx", ep->ExceptionRecord->ExceptionCode,
                    ep->ContextRecord->Eip, s ? s : "outside the game's code", off,
                    ep->ExceptionRecord->NumberParameters >= 2 ? (unsigned long)ep->ExceptionRecord->ExceptionInformation[1] : 0ul);
    {   /* for the crash log: the registers, and the game's code addresses found on the stack (newest first) */
        const CONTEXT *c = ep->ContextRecord;
        MEMORY_BASIC_INFORMATION mi;
        const u32 *sp = (const u32 *)c->Esp;
        u32 k, shown = 0;
        host_log("  eax %08lx ecx %08lx edx %08lx ebx %08lx esi %08lx edi %08lx ebp %08lx esp %08lx", c->Eax, c->Ecx,
                 c->Edx, c->Ebx, c->Esi, c->Edi, c->Ebp, c->Esp);
        if (VirtualQuery(sp, &mi, sizeof mi) && mi.State == MEM_COMMIT && !(mi.Protect & (PAGE_NOACCESS | PAGE_GUARD))) {
            u32 words = (u32)(((const char *)mi.BaseAddress + mi.RegionSize - (const char *)sp) / 4);
            for (k = 0; k < words && k < 1024 && shown < 24; k++)
                if (sp[k] >= img_text_lo && sp[k] < img_text_hi) {
                    s = img_symbol_at(sp[k], &off);
                    host_log("  on the stack: %08x %s+%x", sp[k], s ? s : "?", off);
                    shown++;
                }
        }
    }
    host_exit(4);
}

void sig_init(DWORD tid, HANDLE th)
{
    game_tid = tid;
    game_thread = th;
    game_wake = CreateEventA(0, FALSE, FALSE, 0);
    timer_event = CreateEventA(0, FALSE, FALSE, 0);
    nt_continue = (nt_continue_t)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtContinue");
    AddVectoredExceptionHandler(1, veh);
    {
        char w[32];
        if (GetEnvironmentVariableA("DW2_WATCHPAGE", w, sizeof w)) {
            DWORD old;
            watch_page = (u32)strtoul(w, 0, 16) & ~0xfffu;
            VirtualProtect((void *)watch_page, 0x1000, PAGE_EXECUTE_READ, &old);
        }
    }
    SetUnhandledExceptionFilter(last_chance);
    timeBeginPeriod(1);
    CreateThread(0, 64 << 10, timer_thread, 0, 0, 0);
}
