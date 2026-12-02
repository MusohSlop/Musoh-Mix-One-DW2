/* port/host_windows/linux_abi.c: the Linux C library names the game image imports, with Linux i386 behaviour
   (dw2host.dll).

   The image is linked on Linux against glibc, libm and libstdc++ (tools/pc_port/pc_link.py stage 3). Its
   dynamic imports are a short list: memory and string functions, a few maths functions, file descriptors,
   mmap, threads, signals, timers and formatted output. Each is bound here by name (host_main.c). Argument and
   structure layouts, flag values and error results are glibc's on i386; both ABIs pass arguments on the stack
   and return integers in %eax and floats in st(0), so most functions map directly onto the Windows C runtime.
   Signals are in signals.c. */
#include "host.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <math.h>
#include <io.h>

void host_log_write(const char *s, unsigned int n);
void lx_run_fini(void);

/* ---------------------------------------------------------------- threads */

/* each thread that runs image code has a zeroed block at %fs:0x14 (dw2_host.h DW2_THREAD_BLOCK) */
void lx_thread_setup(void)
{
    void *block = VirtualAlloc(0, DW2_HOST_TLS_BYTES, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!block)
        host_fatal("out of memory for a thread block");
    __asm__ volatile("movl %0, %%fs:0x14" : : "r"(block) : "memory");
}

typedef struct { void *(*fn)(void *); void *arg; u32 mxcsr; u16 fcw; } thread_start;

static DWORD WINAPI thread_entry(void *p)
{
    thread_start s = *(thread_start *)p;
    HeapFree(GetProcessHeap(), 0, p);
    lx_thread_setup();
    /* a Linux thread starts with its creator's floating-point modes (the EE's rounding and flushing) */
    __asm__ volatile("ldmxcsr %0" : : "m"(s.mxcsr));
    __asm__ volatile("fldcw %0" : : "m"(s.fcw));
    CALL_IMAGE1(s.fn, s.arg);
    return 0;
}

/* Threads for the image come from a pool started before the game runs. Windows reads the program's PE headers
   at 0x00100000 to create a thread (host_main.c map_ps2_space), and once the game runs that page is PS2 RAM the
   game writes. A pool thread waits for one start, then runs it. */
#define POOL 32
static struct { HANDLE wake; volatile LONG taken; DWORD tid; thread_start *job; } pool[POOL];

static DWORD WINAPI pool_entry(void *p)
{
    int k = (int)(u32)p;
    WaitForSingleObject(pool[k].wake, INFINITE);
    return thread_entry(pool[k].job);
}

static HANDLE pool_handle[POOL];

void lx_thread_pool_init(void)
{
    int k;
    for (k = 0; k < POOL; k++) {
        pool[k].wake = CreateEventA(0, FALSE, FALSE, 0);
        pool_handle[k] = CreateThread(0, 2u << 20, pool_entry, (void *)(u32)k, STACK_SIZE_PARAM_IS_A_RESERVATION,
                                      &pool[k].tid);
        if (!pool_handle[k])
            host_fatal("cannot start the thread pool (error %lu)", GetLastError());
    }
}

/* the pool threads that run image code (for the profiler) */
int lx_pool_threads(HANDLE *out, int max)
{
    int k, n = 0;
    for (k = 0; k < POOL && n < max; k++)
        if (pool[k].taken)
            out[n++] = pool_handle[k];
    return n;
}

/* CreateThread once the game runs: with the PE headers put back at 0x00100000 for the call. The game's bytes
   there are kept and restored; the game thread is suspended meanwhile, so it cannot see the swap. */
extern u8 host_pe_headers[0x1000];
HANDLE host_create_thread_late(LPTHREAD_START_ROUTINE fn, void *arg, DWORD *tid)
{
    static CRITICAL_SECTION lock;
    static volatile LONG init;
    static u8 saved[0x1000];
    HANDLE h;
    u32 sig_suspend_game(int suspend);
    if (!InterlockedExchange(&init, 1))
        InitializeCriticalSection(&lock);
    EnterCriticalSection(&lock);
    sig_suspend_game(1);
    memcpy(saved, (void *)0x00100000u, sizeof saved);
    memcpy((void *)0x00100000u, host_pe_headers, sizeof saved);
    h = CreateThread(0, 2u << 20, fn, arg, STACK_SIZE_PARAM_IS_A_RESERVATION, tid);
    memcpy((void *)0x00100000u, saved, sizeof saved);
    sig_suspend_game(0);
    LeaveCriticalSection(&lock);
    return h;
}

static u32 lx_pthread_self(void) { return (u32)GetCurrentThreadId(); }   /* (platform.c: which thread polls the blanks) */

static int lx_pthread_create(u32 *t, const void *attr, void *(*fn)(void *), void *arg)
{
    thread_start *s = (thread_start *)HeapAlloc(GetProcessHeap(), 0, sizeof *s);
    DWORD tid;
    HANDLE h;
    int k;
    (void)attr;
    s->fn = fn;
    s->arg = arg;
    __asm__ volatile("stmxcsr %0" : "=m"(s->mxcsr));
    __asm__ volatile("fnstcw %0" : "=m"(s->fcw));
    for (k = 0; k < POOL; k++)
        if (pool[k].wake && !InterlockedExchange(&pool[k].taken, 1)) {
            pool[k].job = s;
            SetEvent(pool[k].wake);
            if (t)
                *t = pool[k].tid;
            return 0;
        }
    host_log("pthread_create: the thread pool is used up, creating one more");
    h = host_create_thread_late(thread_entry, s, &tid);
    if (!h) {
        host_log("pthread_create: CreateThread failed (error %lu)", GetLastError());
        return 11;                         /* EAGAIN */
    }
    CloseHandle(h);
    if (t)
        *t = tid;
    return 0;
}

/* ---------------------------------------------------------------- exit */

static struct { void (*fn)(void *); void *arg; } atexit_list[64];
static volatile LONG natexit;

static int lx_cxa_atexit(void (*fn)(void *), void *arg, void *dso)
{
    LONG k = InterlockedIncrement(&natexit) - 1;
    (void)dso;
    if (k >= 64)
        return -1;
    atexit_list[k].fn = fn;
    atexit_list[k].arg = arg;
    return 0;
}

void lx_run_exit_handlers(void)
{
    static volatile LONG once;
    LONG k;
    if (InterlockedExchange(&once, 1))
        return;
    for (k = natexit > 64 ? 64 : natexit; k-- > 0;)
        CALL_IMAGE1(atexit_list[k].fn, atexit_list[k].arg);
    lx_run_fini();
}

void host_exit(int code)
{
    host_log("exit %d", code);
    input_rumble_off();
    if (code == 4 || code == 5 || code == 134)   /* the game's crash report, a failed port buffer, abort() */
        host_crash_log(0, 1);
    TerminateProcess(GetCurrentProcess(), (UINT)code);
    for (;;) ;
}

static void lx_exit(int code)
{
    lx_run_exit_handlers();
    host_exit(code);
}

static void lx__exit(int code) { host_exit(code); }

static void lx_abort(void)
{
    host_log("abort()");
    host_exit(134);
}

/* ---------------------------------------------------------------- files: Linux descriptors on Windows handles */

#define LX_O_WRONLY 1
#define LX_O_RDWR 2
#define LX_O_CREAT 0x40
#define LX_O_TRUNC 0x200
#define LX_O_APPEND 0x400
#define MAX_FD 64

static HANDLE fds[MAX_FD];
static CRITICAL_SECTION fd_lock;
static int fd_lock_ready;

static void fd_init(void)
{
    if (!fd_lock_ready) {
        InitializeCriticalSection(&fd_lock);
        fd_lock_ready = 1;
    }
}

static int lx_open(const char *path, int flags, ...)
{
    DWORD access = GENERIC_READ, disp = OPEN_EXISTING;
    HANDLE h;
    int fd;
    fd_init();
    if ((flags & 3) == LX_O_WRONLY) access = GENERIC_WRITE;
    else if ((flags & 3) == LX_O_RDWR) access = GENERIC_READ | GENERIC_WRITE;
    if (flags & LX_O_CREAT)
        disp = (flags & LX_O_TRUNC) ? CREATE_ALWAYS : OPEN_ALWAYS;
    else if (flags & LX_O_TRUNC)
        disp = TRUNCATE_EXISTING;
    sig_host_enter();
    h = CreateFileA(path, access, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, disp, FILE_ATTRIBUTE_NORMAL, 0);
    sig_host_leave();
    if (h == INVALID_HANDLE_VALUE)
        return -1;
    EnterCriticalSection(&fd_lock);
    for (fd = 3; fd < MAX_FD && fds[fd]; fd++)
        ;
    if (fd < MAX_FD)
        fds[fd] = h;
    LeaveCriticalSection(&fd_lock);
    if (fd >= MAX_FD) {
        CloseHandle(h);
        return -1;
    }
    if (flags & LX_O_APPEND)
        SetFilePointer(h, 0, 0, FILE_END);
    return fd;
}

static HANDLE fd_handle(int fd)
{
    return (fd >= 3 && fd < MAX_FD) ? fds[fd] : 0;
}

static int lx_close(int fd)
{
    HANDLE h = fd_handle(fd);
    if (!h)
        return -1;
    fds[fd] = 0;
    CloseHandle(h);
    return 0;
}

static long lx_read(int fd, void *buf, u32 n)
{
    HANDLE h = fd_handle(fd);
    DWORD got = 0;
    BOOL ok;
    if (!h)
        return -1;
    sig_host_enter();
    ok = ReadFile(h, buf, n, &got, 0);
    sig_host_leave();
    return ok ? (long)got : -1;
}

static long lx_write(int fd, const void *buf, u32 n)
{
    HANDLE h;
    DWORD put = 0;
    BOOL ok;
    if (fd == 1 || fd == 2) {
        sig_host_enter();
        host_log_write((const char *)buf, n);
        sig_host_leave();
        return (long)n;
    }
    h = fd_handle(fd);
    if (!h)
        return -1;
    sig_host_enter();
    ok = WriteFile(h, buf, n, &put, 0);
    sig_host_leave();
    return ok ? (long)put : -1;
}

static long lx_pread(int fd, void *buf, u32 n, long off)
{
    HANDLE h = fd_handle(fd);
    OVERLAPPED o;
    DWORD got = 0;
    BOOL ok;
    if (!h)
        return -1;
    memset(&o, 0, sizeof o);
    o.Offset = (DWORD)off;
    sig_host_enter();
    ok = ReadFile(h, buf, n, &got, &o);
    sig_host_leave();
    if (!ok && GetLastError() == ERROR_HANDLE_EOF)
        return 0;
    return ok ? (long)got : -1;
}

static long lx_pwrite(int fd, const void *buf, u32 n, long off)
{
    HANDLE h = fd_handle(fd);
    OVERLAPPED o;
    DWORD put = 0;
    BOOL ok;
    if (!h)
        return -1;
    memset(&o, 0, sizeof o);
    o.Offset = (DWORD)off;
    sig_host_enter();
    ok = WriteFile(h, buf, n, &put, &o);
    sig_host_leave();
    return ok ? (long)put : -1;
}

static long lx_lseek(int fd, long off, int whence)
{
    HANDLE h = fd_handle(fd);
    DWORD r;
    if (!h)
        return -1;
    r = SetFilePointer(h, off, 0, whence == 2 ? FILE_END : whence == 1 ? FILE_CURRENT : FILE_BEGIN);
    return r == INVALID_SET_FILE_POINTER ? -1 : (long)r;
}

static int lx_ftruncate(int fd, long len)
{
    HANDLE h = fd_handle(fd);
    if (!h || SetFilePointer(h, len, 0, FILE_BEGIN) == INVALID_SET_FILE_POINTER || !SetEndOfFile(h))
        return -1;
    return 0;
}

static int lx_mkdir(const char *path, unsigned int mode)
{
    (void)mode;
    return CreateDirectoryA(path, 0) ? 0 : -1;
}

/* directories: glibc's i386 struct dirent for readdir (32-bit inode and offset) */
typedef struct { u32 ino; int off; u16 reclen; u8 type; char name[256]; } lx_dirent;
typedef struct { HANDLE find; WIN32_FIND_DATAA data; int first; lx_dirent out; } lx_dir;

static void *lx_opendir(const char *path)
{
    char pattern[MAX_PATH + 4];
    lx_dir *d;
    DWORD attr = GetFileAttributesA(path);
    if (attr == INVALID_FILE_ATTRIBUTES || !(attr & FILE_ATTRIBUTE_DIRECTORY))
        return 0;
    d = (lx_dir *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof *d);
    snprintf(pattern, sizeof pattern, "%s/*", path);
    d->find = FindFirstFileA(pattern, &d->data);
    d->first = 1;
    return d;
}

static void *lx_readdir(void *p)
{
    lx_dir *d = (lx_dir *)p;
    if (!d || d->find == INVALID_HANDLE_VALUE)
        return 0;
    if (!d->first && !FindNextFileA(d->find, &d->data))
        return 0;
    d->first = 0;
    memset(&d->out, 0, sizeof d->out);
    d->out.ino = 1;
    d->out.reclen = sizeof d->out;
    d->out.type = (d->data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 4 : 8;   /* DT_DIR, DT_REG */
    strncpy(d->out.name, d->data.cFileName, 255);
    return &d->out;
}

static int lx_closedir(void *p)
{
    lx_dir *d = (lx_dir *)p;
    if (!d)
        return -1;
    if (d->find != INVALID_HANDLE_VALUE)
        FindClose(d->find);
    HeapFree(GetProcessHeap(), 0, d);
    return 0;
}

static int lx_memfd_create(const char *name, unsigned int flags)
{
    (void)name; (void)flags;
    return -1;                             /* the host maps the RAM object itself (host_main.c) */
}

/* ---------------------------------------------------------------- memory */

#define LX_MAP_FIXED 0x10
#define LX_MAP_ANONYMOUS 0x20

static DWORD win_prot(int prot)
{
    switch (prot & 7) {
    case 0: return PAGE_NOACCESS;
    case 1: return PAGE_READONLY;
    case 2: case 3: return PAGE_READWRITE;
    case 4: return PAGE_EXECUTE;
    case 5: return PAGE_EXECUTE_READ;
    default: return PAGE_EXECUTE_READWRITE;
    }
}

static void *lx_mmap(void *addr, u32 len, int prot, int flags, int fd, long off)
{
    void *p;
    (void)off;
    if (!(flags & LX_MAP_ANONYMOUS) || fd >= 0) {
        host_log("mmap of a file is not provided");
        return (void *)-1;
    }
    if (flags & LX_MAP_FIXED) {
        MEMORY_BASIC_INFORMATION m;
        if (VirtualQuery(addr, &m, sizeof m) && m.State == MEM_COMMIT) {   /* already ours (the PS2 windows) */
            memset(addr, 0, len);
            return addr;
        }
        p = VirtualAlloc(addr, len, MEM_RESERVE | MEM_COMMIT, win_prot(prot));
        return p == addr ? p : (void *)-1;
    }
    p = addr ? VirtualAlloc(addr, len, MEM_RESERVE | MEM_COMMIT, win_prot(prot)) : 0;
    if (!p)
        p = VirtualAlloc(0, len, MEM_RESERVE | MEM_COMMIT, win_prot(prot));
    return p ? p : (void *)-1;
}

static int lx_mprotect(void *addr, u32 len, int prot)
{
    DWORD old;
    return VirtualProtect(addr, len, win_prot(prot), &old) ? 0 : -1;
}

static void lx_operator_delete(void *p)
{
    static void (*image_free)(void *);
    if (!image_free)
        image_free = (void (*)(void *))img_symbol("free");
    if (p && image_free)
        CALL_IMAGE1(image_free, p);
}

/* ---------------------------------------------------------------- time */

static int lx_clock_gettime(int clock, long *ts)
{
    if (clock == 0) {                      /* CLOCK_REALTIME */
        FILETIME ft;
        unsigned long long t;
        GetSystemTimePreciseAsFileTime(&ft);
        t = (((unsigned long long)ft.dwHighDateTime << 32) | ft.dwLowDateTime) - 116444736000000000ULL;
        ts[0] = (long)(t / 10000000ULL);
        ts[1] = (long)(t % 10000000ULL) * 100;
    } else {
        long long us = host_now_us();
        ts[0] = (long)(us / 1000000);
        ts[1] = (long)(us % 1000000) * 1000;
    }
    return 0;
}

static int lx_nanosleep(const long *req, long *rem)
{
    long long us = (long long)req[0] * 1000000LL + req[1] / 1000;
    int intr;
    if (rem) { rem[0] = 0; rem[1] = 0; }
    sig_host_enter();
    intr = sig_wait_us(us > 0 ? us : (req[1] > 0 ? 1 : 0));
    sig_host_leave();
    return intr ? -1 : 0;
}

/* ---------------------------------------------------------------- output */

static int lx_vsnprintf(char *out, u32 size, const char *fmt, va_list ap)
{
    return __mingw_vsnprintf(out, size, fmt, ap);
}

static int lx_snprintf(char *out, u32 size, const char *fmt, ...)
{
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = lx_vsnprintf(out, size, fmt, ap);
    va_end(ap);
    return n;
}

static int lx_sprintf(char *out, const char *fmt, ...)
{
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = __mingw_vsprintf(out, fmt, ap);
    va_end(ap);
    return n;
}

static int lx_printf(const char *fmt, ...)
{
    char buf[2048];
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = lx_vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (n > (int)sizeof buf - 1) n = sizeof buf - 1;
    if (n > 0)
        lx_write(1, buf, (u32)n);
    return n;
}

static int lx_puts(const char *s)
{
    lx_write(1, s, (u32)strlen(s));
    lx_write(1, "\n", 1);
    return 1;
}

/* ---------------------------------------------------------------- backtraces and symbols */

static int readable_frame(const u32 *fp)
{
    MEMORY_BASIC_INFORMATION m;
    if (!fp || ((u32)fp & 3))
        return 0;
    if (!VirtualQuery(fp, &m, sizeof m) || m.State != MEM_COMMIT || (m.Protect & (PAGE_NOACCESS | PAGE_GUARD)))
        return 0;
    return (u32)fp + 8 <= (u32)m.BaseAddress + m.RegionSize;
}

static int lx_backtrace(void **buf, int n)
{
    const u32 *fp;
    int k = 0;
    __asm__ volatile("movl %%ebp, %0" : "=r"(fp));
    while (k < n && readable_frame(fp)) {
        const u32 *up = (const u32 *)fp[0];
        buf[k++] = (void *)fp[1];
        if (up <= fp || (u32)up - (u32)fp > 0x100000u)
            break;
        fp = up;
    }
    return k;
}

static void lx_backtrace_symbols_fd(void *const *buf, int n, int fd)
{
    int i;
    for (i = 0; i < n; i++) {
        char line[256];
        u32 a = (u32)buf[i], off = 0;
        const char *s = img_symbol_at(a, &off);
        int len;
        if (s)
            len = snprintf(line, sizeof line, "  %08x %s+0x%x\n", a, s, off);
        else {
            HMODULE m = 0;
            char name[MAX_PATH] = "?";
            if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                   (const char *)a, &m)) {
                char *slash;
                GetModuleFileNameA(m, name, sizeof name);
                slash = strrchr(name, '\\');
                if (slash) memmove(name, slash + 1, strlen(slash));
            }
            len = snprintf(line, sizeof line, "  %08x %s+0x%x\n", a, name, m ? a - (u32)m : a);
        }
        lx_write(fd, line, (u32)len);
    }
}

static void *lx_dlsym(void *handle, const char *name)
{
    (void)handle;
    return img_symbol(name);
}

/* ---------------------------------------------------------------- the rest */

static char *lx_getenv(const char *name)
{
    static char values[16][512];
    static volatile LONG next;
    char *v = values[(InterlockedIncrement(&next) - 1) & 15];
    DWORD n = GetEnvironmentVariableA(name, v, 512);
    if (n >= 512) {                        /* a long value (a test's DW2_PAD script): read once and kept */
        static struct { char name[32]; char *value; } longs[8];
        static CRITICAL_SECTION lock;
        static volatile LONG init;
        char *r = 0;
        int k;
        if (!InterlockedExchange(&init, 1))
            InitializeCriticalSection(&lock);
        EnterCriticalSection(&lock);
        for (k = 0; k < 8 && longs[k].value; k++)
            if (!strcmp(longs[k].name, name))
                break;
        if (k < 8 && !longs[k].value && strlen(name) < sizeof longs[k].name) {
            char *b = (char *)HeapAlloc(GetProcessHeap(), 0, n + 1);
            if (b && GetEnvironmentVariableA(name, b, n + 1) < n + 1) {
                strcpy(longs[k].name, name);
                longs[k].value = b;
            }
        }
        if (k < 8)
            r = longs[k].value;
        LeaveCriticalSection(&lock);
        return r;
    }
    return n ? v : 0;
}

static void lx_sincos(double x, double *s, double *c)
{
    *s = sin(x);
    *c = cos(x);
}

static int lx_personality(void) { return 3; }          /* _URC_FATAL_PHASE1_ERROR: the game throws nothing */
static int lx_libc_start_main(void) { host_fatal("__libc_start_main: the host starts the image itself"); }

/* qsort with the image's comparator called on an aligned stack */
static int (*q_cmp)(const void *, const void *);
static int q_call(const void *a, const void *b) { return (int)CALL_IMAGE2(q_cmp, a, b); }
static void lx_qsort(void *base, u32 n, u32 size, int (*cmp)(const void *, const void *))
{
    static CRITICAL_SECTION lock;
    static volatile LONG init;
    int (*was)(const void *, const void *);
    if (!InterlockedExchange(&init, 1))
        InitializeCriticalSection(&lock);
    EnterCriticalSection(&lock);
    was = q_cmp;
    q_cmp = cmp;
    qsort(base, n, size, q_call);
    q_cmp = was;
    LeaveCriticalSection(&lock);
}

static int lx_sched_yield(void) { SwitchToThread(); return 0; }

/* ---------------------------------------------------------------- the name table */

#define F(n, f) { n, (void *)(f) }
static const struct { const char *name; void *fn; } table[] = {
    F("_ZdaPv", lx_operator_delete), F("_ZdlPv", lx_operator_delete),
    F("__cxa_atexit", lx_cxa_atexit), F("__gxx_personality_v0", lx_personality),
    F("__libc_start_main", lx_libc_start_main),
    F("_exit", lx__exit), F("exit", lx_exit), F("abort", lx_abort),
    F("acos", acos), F("asin", asin), F("atan2", atan2), F("atanf", atanf), F("expf", expf), F("fmodf", fmodf),
    F("log", log), F("powf", powf), F("sincos", lx_sincos), F("sinf", sinf), F("cosf", cosf), F("sqrt", sqrt),
    F("sqrtf", sqrtf), F("tan", tan), F("sin", sin), F("cos", cos), F("atan", atan), F("fabs", fabs),
    F("floor", floor), F("ceil", ceil), F("pow", pow), F("exp", exp), F("tanf", tanf), F("atan2f", atan2f),
    F("logf", logf), F("floorf", floorf), F("ceilf", ceilf), F("acosf", acosf), F("asinf", asinf),
    F("fmod", fmod),
    F("atoi", atoi), F("getenv", lx_getenv), F("qsort", lx_qsort), F("rand", rand), F("srand", srand),
    F("strcat", strcat), F("strchr", strchr), F("strcpy", strcpy), F("strlen", strlen), F("strcmp", strcmp),
    F("strncmp", strncmp), F("strncpy", strncpy), F("strrchr", strrchr), F("strstr", strstr),
    F("memcpy", memcpy), F("memmove", memmove), F("memset", memset), F("memcmp", memcmp),
    F("backtrace", lx_backtrace), F("backtrace_symbols_fd", lx_backtrace_symbols_fd), F("dlsym", lx_dlsym),
    F("clock_gettime", lx_clock_gettime), F("nanosleep", lx_nanosleep), F("sched_yield", lx_sched_yield),
    F("open", lx_open), F("close", lx_close), F("read", lx_read), F("write", lx_write), F("lseek", lx_lseek),
    F("pread", lx_pread), F("pwrite", lx_pwrite), F("ftruncate", lx_ftruncate), F("memfd_create", lx_memfd_create),
    F("mkdir", lx_mkdir), F("opendir", lx_opendir), F("readdir", lx_readdir), F("closedir", lx_closedir),
    F("mmap", lx_mmap), F("mprotect", lx_mprotect),
    F("pause", lx_pause), F("setitimer", lx_setitimer), F("sigaction", lx_sigaction), F("signal", lx_signal),
    F("pthread_create", lx_pthread_create), F("pthread_sigmask", lx_pthread_sigmask), F("pthread_self", lx_pthread_self),
    F("printf", lx_printf), F("puts", lx_puts), F("snprintf", lx_snprintf), F("sprintf", lx_sprintf),
    F("vsnprintf", lx_vsnprintf),
};

void *lx_resolve(const char *name)
{
    unsigned int i;
    for (i = 0; i < sizeof table / sizeof table[0]; i++)
        if (!strcmp(table[i].name, name))
            return table[i].fn;
    return 0;
}
