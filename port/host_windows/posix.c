/* port/host_windows/posix.c: the few POSIX calls port/src makes that MinGW's C library lacks or has otherwise
   (Windows program, native plan Step 14.4).

   port/src is compiled without system headers and declares what it calls from the C library itself, with the values
   of the Linux system it was written on (open's flags 0x241, glibc's struct dirent, CLOCK_MONOTONIC 1, a timespec
   of two longs). Whatever MinGW has with the same meaning the program takes from MinGW directly (memory and string
   functions, maths, MinGW's C99 formatted output, atoi; build.sh's aliases). The rest is here, on Windows itself:
   files on Windows handles, positional reads, anonymous memory, the clocks and sleeping, a directory listing,
   threads that start with their creator's floating-point modes, the environment as Windows keeps it, a stable
   qsort, and backtraces and names from the program's own symbol table (host_main.c). Nothing here is a signal: the
   port needs none on Windows (its interrupts are calls since native plan 10.2, and crashes go to the host's
   exception filter).

   Each function has the assembler name port/src calls it by (port/src is compiled with -fno-leading-underscore, this
   file with MinGW's names). */
#include "host.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT(name) __asm__(#name)

void host_log_write(const char *s, unsigned int n);

/* ---------------------------------------------------------------- the end of the program */

void px_exit(int code) PORT(exit);
void px_exit(int code) { host_exit(code); }
void px__exit(int code) PORT(_exit);
void px__exit(int code) { host_exit(code); }
void px_abort(void) PORT(abort);
void px_abort(void)
{
    host_log("abort()");
    host_exit(134);
}

/* ---------------------------------------------------------------- files: descriptors on Windows handles */

#define PX_O_WRONLY 1
#define PX_O_RDWR 2
#define PX_O_CREAT 0x40
#define PX_O_TRUNC 0x200
#define PX_O_APPEND 0x400
#define MAX_FD 64

static HANDLE fds[MAX_FD];
static CRITICAL_SECTION fd_lock;
static volatile LONG fd_lock_ready;

static void fd_init(void)
{
    if (fd_lock_ready != 2) {
        if (!InterlockedCompareExchange(&fd_lock_ready, 1, 0)) {
            InitializeCriticalSection(&fd_lock);
            fd_lock_ready = 2;
        }
        while (fd_lock_ready != 2)
            Sleep(0);
    }
}

int px_open(const char *path, int flags, ...) PORT(open);
int px_open(const char *path, int flags, ...)
{
    DWORD access = GENERIC_READ, disp = OPEN_EXISTING;
    HANDLE h;
    int fd;
    fd_init();
    if ((flags & 3) == PX_O_WRONLY) access = GENERIC_WRITE;
    else if ((flags & 3) == PX_O_RDWR) access = GENERIC_READ | GENERIC_WRITE;
    if (flags & PX_O_CREAT)
        disp = (flags & PX_O_TRUNC) ? CREATE_ALWAYS : OPEN_ALWAYS;
    else if (flags & PX_O_TRUNC)
        disp = TRUNCATE_EXISTING;
    h = CreateFileA(path, access, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, disp, FILE_ATTRIBUTE_NORMAL, 0);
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
    if (flags & PX_O_APPEND)
        SetFilePointer(h, 0, 0, FILE_END);
    return fd;
}

static HANDLE fd_handle(int fd)
{
    return (fd >= 3 && fd < MAX_FD) ? fds[fd] : 0;
}

int px_close(int fd) PORT(close);
int px_close(int fd)
{
    HANDLE h = fd_handle(fd);
    if (!h)
        return -1;
    fds[fd] = 0;
    CloseHandle(h);
    return 0;
}

long px_read(int fd, void *buf, u32 n) PORT(read);
long px_read(int fd, void *buf, u32 n)
{
    HANDLE h = fd_handle(fd);
    DWORD got = 0;
    if (!h)
        return -1;
    return ReadFile(h, buf, n, &got, 0) ? (long)got : -1;
}

long px_write(int fd, const void *buf, u32 n) PORT(write);
long px_write(int fd, const void *buf, u32 n)
{
    HANDLE h;
    DWORD put = 0;
    if (fd == 1 || fd == 2) {               /* the port's messages: dw2.log (and the terminal) */
        host_log_write((const char *)buf, n);
        return (long)n;
    }
    h = fd_handle(fd);
    if (!h)
        return -1;
    return WriteFile(h, buf, n, &put, 0) ? (long)put : -1;
}

/* a read at an offset, which leaves the descriptor's position to the other thread reading it (the music stream
   and the game read the disc image through one descriptor: port/src/cdvd.c) */
long px_pread(int fd, void *buf, u32 n, long off) PORT(pread);
long px_pread(int fd, void *buf, u32 n, long off)
{
    HANDLE h = fd_handle(fd);
    OVERLAPPED o;
    DWORD got = 0;
    if (!h)
        return -1;
    memset(&o, 0, sizeof o);
    o.Offset = (DWORD)off;
    if (!ReadFile(h, buf, n, &got, &o))
        return GetLastError() == ERROR_HANDLE_EOF ? 0 : -1;
    return (long)got;
}

long px_lseek(int fd, long off, int whence) PORT(lseek);
long px_lseek(int fd, long off, int whence)
{
    HANDLE h = fd_handle(fd);
    DWORD r;
    if (!h)
        return -1;
    r = SetFilePointer(h, off, 0, whence == 2 ? FILE_END : whence == 1 ? FILE_CURRENT : FILE_BEGIN);
    return r == INVALID_SET_FILE_POINTER ? -1 : (long)r;
}

int px_mkdir(const char *path, unsigned int mode) PORT(mkdir);
int px_mkdir(const char *path, unsigned int mode)
{
    (void)mode;
    return CreateDirectoryA(path, 0) ? 0 : -1;
}

/* rename as POSIX has it: the new name replaces an existing file (memcard.c puts a finished save in place) */
int px_rename(const char *from, const char *to) PORT(rename);
int px_rename(const char *from, const char *to)
{
    return MoveFileExA(from, to, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) ? 0 : -1;
}

/* directories: the entry as port/src/memcard.c reads it (glibc's struct dirent of the same width: i386's in the
   32-bit program, x86-64's in the 64-bit one, the name at 11 or 19) */
typedef struct { __UINTPTR_TYPE__ ino; __INTPTR_TYPE__ off; u16 reclen; u8 type; char name[256]; } px_dirent;
typedef struct { HANDLE find; WIN32_FIND_DATAA data; int first; px_dirent out; } px_dir;

void *px_opendir(const char *path) PORT(opendir);
void *px_opendir(const char *path)
{
    char pattern[MAX_PATH + 4];
    px_dir *d;
    DWORD attr = GetFileAttributesA(path);
    if (attr == INVALID_FILE_ATTRIBUTES || !(attr & FILE_ATTRIBUTE_DIRECTORY))
        return 0;
    d = (px_dir *)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof *d);
    if (!d)
        return 0;
    snprintf(pattern, sizeof pattern, "%s/*", path);
    d->find = FindFirstFileA(pattern, &d->data);
    d->first = 1;
    return d;
}

void *px_readdir(void *p) PORT(readdir);
void *px_readdir(void *p)
{
    px_dir *d = (px_dir *)p;
    if (!d || d->find == INVALID_HANDLE_VALUE)
        return 0;
    if (!d->first && !FindNextFileA(d->find, &d->data))
        return 0;
    d->first = 0;
    memset(&d->out, 0, sizeof d->out);
    d->out.ino = 1;
    d->out.reclen = sizeof d->out;
    d->out.type = (d->data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 4 : 8;   /* DT_DIR, DT_REG */
    lstrcpynA(d->out.name, d->data.cFileName, sizeof d->out.name);
    return &d->out;
}

int px_closedir(void *p) PORT(closedir);
int px_closedir(void *p)
{
    px_dir *d = (px_dir *)p;
    if (!d)
        return -1;
    if (d->find != INVALID_HANDLE_VALUE)
        FindClose(d->find);
    HeapFree(GetProcessHeap(), 0, d);
    return 0;
}

/* ---------------------------------------------------------------- memory: anonymous mappings (port/src/heap.c) */

#define PX_MAP_FIXED 0x10
#define PX_MAP_ANONYMOUS 0x20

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

void *px_mmap(void *addr, u32 len, int prot, int flags, int fd, long off) PORT(mmap);
void *px_mmap(void *addr, u32 len, int prot, int flags, int fd, long off)
{
    void *p;
    (void)off;
    if (!(flags & PX_MAP_ANONYMOUS) || fd >= 0 || (flags & PX_MAP_FIXED)) {
        host_log("mmap: only anonymous memory at an address of Windows' choosing is provided");
        return (void *)-1;
    }
    /* The address is a hint, as on Linux: where it is free, else anywhere. Anywhere is from 0xb0000000 downwards,
       beside the heap's place in a digest run (heap.c: 0xa4000000), where the game's numbers seldom fall (tiny
       negative floats), as Linux maps high: the port's large buffers (dw2_big_alloc: the frame's packet buffers,
       whose pointers the tick digest hashes as their PS2 addresses) must not lie where a number of the game could
       be taken for a pointer into them. Bottom-up they lay at 0x0a.. (a unit's 0x0a5c0000 was), Wine's
       MEM_TOP_DOWN gives 0x3ddd0000 and below (small positive floats), and above 0xc0000000 Wine has nothing to
       give. (A 32-bit Windows without the upper 2 GB gives what it has.) That placement is for digest runs only
       (DW2_DIGEST), as heap.c's dw2_big_alloc does on Linux: in a player's run Windows chooses the address, which
       its address randomisation moves from run to run (the native plan's final audit: no mapping at a fixed
       address). */
    static int digest = -1;
    if (digest < 0)
        digest = getenv("DW2_DIGEST") != 0;
    p = addr ? VirtualAlloc(addr, len, MEM_RESERVE | MEM_COMMIT, win_prot(prot)) : 0;
    if (!p && !digest)
        p = VirtualAlloc(0, len, MEM_RESERVE | MEM_COMMIT, win_prot(prot));
    if (!p && digest) {
        static haddr below = 0xb0000000u;
        static CRITICAL_SECTION lock;
        static volatile LONG init;
        haddr at = below, size = (len + 0xffffu) & ~(haddr)0xffffu;
        MEMORY_BASIC_INFORMATION mi;
        if (InterlockedCompareExchange(&init, 1, 0) == 0) {
            InitializeCriticalSection(&lock);
            init = 2;
        }
        while (init != 2)
            Sleep(0);
        EnterCriticalSection(&lock);
        /* (tried at each place: Wine reports the upper 2 GB as one reservation of its own and still allocates
           there; what is committed is skipped whole, anything else a megabyte at a time) */
        while (!p && at > 0x80000000u + size) {
            at = (at - size) & ~(haddr)0xffffu;
            p = VirtualAlloc((void *)at, len, MEM_RESERVE | MEM_COMMIT, win_prot(prot));
            if (!p && VirtualQuery((void *)at, &mi, sizeof mi) && mi.State == MEM_COMMIT &&
                (haddr)mi.AllocationBase < at)
                at = (haddr)mi.AllocationBase;                           /* (next: below what is there) */
            else if (!p)
                at = at + size - (1u << 20);
        }
        if (p)
            below = at;
        LeaveCriticalSection(&lock);
    }
    if (!p)
        p = VirtualAlloc(0, len, MEM_RESERVE | MEM_COMMIT | MEM_TOP_DOWN, win_prot(prot));
    if (p && len >= (1u << 20))
        host_log("memory: %u KB at %p", (unsigned int)(len >> 10), p);
    return p ? p : (void *)-1;
}

/* the game's C++ code deletes what the game's allocator gave it (port/src/heap.c), never MinGW's */
extern void dw2_game_free(void *p) PORT(free);
void px_operator_delete(void *p) PORT(_ZdlPv);
void px_operator_delete_array(void *p) PORT(_ZdaPv);
void px_operator_delete(void *p) { dw2_game_free(p); }
void px_operator_delete_array(void *p) { dw2_game_free(p); }

/* ---------------------------------------------------------------- time */

long long host_now_us(void)
{
    static LARGE_INTEGER f;
    LARGE_INTEGER t;
    if (!f.QuadPart)
        QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&t);
    return (long long)(t.QuadPart / f.QuadPart) * 1000000LL + (long long)(t.QuadPart % f.QuadPart) * 1000000LL / f.QuadPart;
}

struct px_timespec { long tv_sec, tv_nsec; };

int px_clock_gettime(int clock, struct px_timespec *ts) PORT(clock_gettime);
int px_clock_gettime(int clock, struct px_timespec *ts)
{
    if (clock == 0) {                       /* CLOCK_REALTIME */
        FILETIME ft;
        unsigned long long t;
        GetSystemTimePreciseAsFileTime(&ft);
        t = host_time_count(ft) - 116444736000000000ULL;
        ts->tv_sec = (long)(t / 10000000ULL);
        ts->tv_nsec = (long)(t % 10000000ULL) * 100;
    } else {                                /* CLOCK_MONOTONIC */
        long long us = host_now_us();
        ts->tv_sec = (long)(us / 1000000);
        ts->tv_nsec = (long)(us % 1000000) * 1000;
    }
    return 0;
}

/* a sleep as short as asked: a high-resolution waitable timer of the thread's own (Windows 10 1803 and later),
   else Sleep's milliseconds */
int px_nanosleep(const struct px_timespec *req, struct px_timespec *rem) PORT(nanosleep);
int px_nanosleep(const struct px_timespec *req, struct px_timespec *rem)
{
    static DWORD slot = TLS_OUT_OF_INDEXES;
    static volatile LONG init;
    HANDLE timer = 0;
    long long ns = (long long)req->tv_sec * 1000000000LL + req->tv_nsec;
    if (rem)
        rem->tv_sec = rem->tv_nsec = 0;
    if (ns <= 0)
        return 0;
    if (InterlockedCompareExchange(&init, 1, 0) == 0) {
        slot = TlsAlloc();
        init = 2;
    }
    while (init != 2)
        Sleep(0);
    if (slot != TLS_OUT_OF_INDEXES) {       /* the thread's timer: made at its first sleep (INVALID: none to be had) */
        timer = (HANDLE)TlsGetValue(slot);
        if (!timer) {
            timer = CreateWaitableTimerExW(0, 0, 0x00000002 /* CREATE_WAITABLE_TIMER_HIGH_RESOLUTION */,
                                           TIMER_ALL_ACCESS);
            if (!timer) {
                static volatile LONG told;
                if (!InterlockedExchange(&told, 1))
                    host_log("sleeping: no high-resolution timer here (error %lu): ntdll's delay", GetLastError());
                timer = INVALID_HANDLE_VALUE;
            }
            TlsSetValue(slot, timer);
        }
        if (timer == INVALID_HANDLE_VALUE)
            timer = 0;
    }
    if (timer) {
        LARGE_INTEGER due;
        due.QuadPart = -(ns + 99) / 100;    /* relative, in 100 ns */
        if (SetWaitableTimer(timer, &due, 0, 0, 0, FALSE)) {
            WaitForSingleObject(timer, INFINITE);
            return 0;
        }
    }
    {   /* no such timer (an older Windows, Wine): ntdll's delay in 100 ns steps, as fine as the system's clock */
        typedef LONG (WINAPI *delay_fn)(BOOLEAN, PLARGE_INTEGER);
        static delay_fn delay;
        static volatile LONG looked;
        LARGE_INTEGER d;
        if (!looked) {
            delay = (delay_fn)(void *)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtDelayExecution");
            looked = 1;
        }
        if (delay) {
            d.QuadPart = -(ns + 99) / 100;
            delay(FALSE, &d);
            return 0;
        }
    }
    Sleep((DWORD)((ns + 999999) / 1000000));
    return 0;
}

int px_sched_yield(void) PORT(sched_yield);
int px_sched_yield(void) { SwitchToThread(); return 0; }

/* ---------------------------------------------------------------- threads */

/* A thread of the port starts with its creator's floating-point modes, as a Linux thread does (the EE's rounding
   and flushing in MXCSR, and the x87 control word: Windows starts a thread with 53-bit x87 precision). */
typedef struct { void *(*fn)(void *); void *arg; u32 mxcsr; u16 fcw; } thread_start;

#define MAX_THREADS 32
static HANDLE port_threads[MAX_THREADS];
static volatile LONG nport_threads;

/* the threads the port started (the host's profiler, host_main.c) */
int host_port_threads(HANDLE *out, int max)
{
    int k, n = nport_threads < MAX_THREADS ? (int)nport_threads : MAX_THREADS;
    for (k = 0; k < n && k < max; k++)
        out[k] = port_threads[k];
    return k;
}

static DWORD WINAPI thread_entry(void *p)
{
    thread_start s = *(thread_start *)p;
    HeapFree(GetProcessHeap(), 0, p);
    __asm__ volatile("ldmxcsr %0" : : "m"(s.mxcsr));
    __asm__ volatile("fldcw %0" : : "m"(s.fcw));
    s.fn(s.arg);
    return 0;
}

int px_pthread_create(u32 *t, const void *attr, void *(*fn)(void *), void *arg) PORT(pthread_create);
int px_pthread_create(u32 *t, const void *attr, void *(*fn)(void *), void *arg)
{
    thread_start *s = (thread_start *)HeapAlloc(GetProcessHeap(), 0, sizeof *s);
    DWORD tid;
    HANDLE h;
    (void)attr;
    if (!s)
        return 11;                          /* EAGAIN */
    s->fn = fn;
    s->arg = arg;
    __asm__ volatile("stmxcsr %0" : "=m"(s->mxcsr));
    __asm__ volatile("fnstcw %0" : "=m"(s->fcw));
    h = CreateThread(0, 2u << 20, thread_entry, s, STACK_SIZE_PARAM_IS_A_RESERVATION, &tid);
    if (!h) {
        host_log("pthread_create: CreateThread failed (error %lu)", GetLastError());
        HeapFree(GetProcessHeap(), 0, s);
        return 11;
    }
    {
        LONG k = InterlockedIncrement(&nport_threads) - 1;
        if (k < MAX_THREADS)
            port_threads[k] = h;
        else
            CloseHandle(h);
    }
    if (t)
        *t = tid;
    return 0;
}

u32 px_pthread_self(void) PORT(pthread_self);
u32 px_pthread_self(void) { return (u32)GetCurrentThreadId(); }

/* A thread's signal mask (the port's threads block every signal, render.c and others): the program has no signals,
   so there is nothing to block. */
int px_pthread_sigmask(int how, const void *set, void *old) PORT(pthread_sigmask);
int px_pthread_sigmask(int how, const void *set, void *old)
{
    (void)how; (void)set;
    if (old)
        memset(old, 0, 128);
    return 0;
}

/* ---------------------------------------------------------------- the environment */

/* getenv reads the environment as Windows keeps it (the host sets DW2_GAMEFILES, DW2_SAVES and the voice discs with
   SetEnvironmentVariable; the C library's getenv sees only what was there at the start). A value stays where it was
   returned for as long as it is unchanged. */
char *px_getenv(const char *name) PORT(getenv);
char *px_getenv(const char *name)
{
    static struct { char *name, *value; } kept[64];
    static int nkept;
    static CRITICAL_SECTION lock;
    static volatile LONG init;
    char small[512], *v = small, *r = 0;
    DWORD n = GetEnvironmentVariableA(name, small, sizeof small);
    int k;
    if (!n)
        return 0;
    if (n >= sizeof small) {
        v = (char *)HeapAlloc(GetProcessHeap(), 0, n + 1);
        if (!v || GetEnvironmentVariableA(name, v, n + 1) > n)
            return 0;
    }
    if (InterlockedCompareExchange(&init, 1, 0) == 0) {
        InitializeCriticalSection(&lock);
        init = 2;
    }
    while (init != 2)
        Sleep(0);
    EnterCriticalSection(&lock);
    for (k = 0; k < nkept; k++)
        if (!strcmp(kept[k].name, name) && !strcmp(kept[k].value, v)) {
            r = kept[k].value;
            break;
        }
    if (!r) {
        size_t ln = strlen(name), lv = strlen(v);
        char *b = (char *)HeapAlloc(GetProcessHeap(), 0, ln + lv + 2);
        if (b) {
            memcpy(b, name, ln + 1);
            memcpy(b + ln + 1, v, lv + 1);
            r = b + ln + 1;
            if (nkept < 64) {
                kept[nkept].name = b;
                kept[nkept++].value = r;
            }
        }
    }
    LeaveCriticalSection(&lock);
    if (v != small)
        HeapFree(GetProcessHeap(), 0, v);
    return r;
}

/* ---------------------------------------------------------------- qsort */

/* A stable sort, as glibc's qsort is (a merge sort): the Linux program's order for equal elements, which the
   game's draw sorts show (CEffect3D's smoke sorted by depth). */
static void merge_sort(char *a, char *tmp, u32 n, u32 size, int (*cmp)(const void *, const void *))
{
    u32 h, i, j, k;
    if (n < 2)
        return;
    h = n / 2;
    merge_sort(a, tmp, h, size, cmp);
    merge_sort(a + h * size, tmp, n - h, size, cmp);
    if (cmp(a + (h - 1) * size, a + h * size) <= 0)
        return;
    memcpy(tmp, a, h * size);
    i = 0, j = h, k = 0;
    while (i < h && j < n) {
        if (cmp(tmp + i * size, a + j * size) <= 0)
            memcpy(a + k++ * size, tmp + i++ * size, size);
        else
            memmove(a + k++ * size, a + j++ * size, size);
    }
    while (i < h)
        memcpy(a + k++ * size, tmp + i++ * size, size);
}

void px_qsort(void *base, u32 n, u32 size, int (*cmp)(const void *, const void *)) PORT(qsort);
void px_qsort(void *base, u32 n, u32 size, int (*cmp)(const void *, const void *))
{
    char stack[4096], *tmp = stack;
    if (n < 2 || !size)
        return;
    if ((n / 2 + 1) * size > sizeof stack) {
        tmp = (char *)HeapAlloc(GetProcessHeap(), 0, (n / 2 + 1) * size);
        if (!tmp)
            host_fatal("qsort: out of memory");
    }
    merge_sort((char *)base, tmp, n, size, cmp);
    if (tmp != stack)
        HeapFree(GetProcessHeap(), 0, tmp);
}

/* ---------------------------------------------------------------- backtraces and names */

static int readable_frame(const haddr *fp)
{
    MEMORY_BASIC_INFORMATION m;
    if (!fp || ((haddr)fp & (sizeof(haddr) - 1)))
        return 0;
    if (!VirtualQuery(fp, &m, sizeof m) || m.State != MEM_COMMIT || (m.Protect & (PAGE_NOACCESS | PAGE_GUARD)))
        return 0;
    return (haddr)fp + 2 * sizeof(haddr) <= (haddr)m.BaseAddress + m.RegionSize;
}

/* the return addresses of the frames from fp up (the game's and the port's code keep frame pointers) */
int host_backtrace_from(const haddr *fp, void **buf, int n)
{
    int k = 0;
    while (k < n && readable_frame(fp) && fp[1]) {     /* (a return address of 0: the thread's first frame) */
        const haddr *up = (const haddr *)fp[0];
        buf[k++] = (void *)fp[1];
        if (up <= fp || (haddr)up - (haddr)fp > 0x100000u)
            break;
        fp = up;
    }
    return k;
}

int px_backtrace(void **buf, int n) PORT(backtrace);
int px_backtrace(void **buf, int n)
{
    return host_backtrace_from((const haddr *)__builtin_frame_address(0), buf, n);
}

/* one line an address: the function of the program it is in, or the module */
void host_symbol_line(haddr a, char *line, int size)
{
    u32 off = 0;
    const char *s = img_symbol_at(a, &off);
    if (s)
        snprintf(line, size, "  %0*llx %s+0x%x\n", (int)sizeof(haddr) * 2, (unsigned long long)a, s, off);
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
        snprintf(line, size, "  %0*llx %s+0x%x\n", (int)sizeof(haddr) * 2, (unsigned long long)a, name,
                 (u32)(m ? a - (haddr)m : a));
    }
}

void px_backtrace_symbols_fd(void *const *buf, int n, int fd) PORT(backtrace_symbols_fd);
void px_backtrace_symbols_fd(void *const *buf, int n, int fd)
{
    int i;
    for (i = 0; i < n; i++) {
        char line[256];
        host_symbol_line((haddr)buf[i], line, sizeof line);
        px_write(fd, line, (u32)strlen(line));
    }
}

/* a global of the program by name (port/src/platform.c: DW2_PEEK, DW2_POKE) */
void *px_dlsym(void *handle, const char *name) PORT(dlsym);
void *px_dlsym(void *handle, const char *name)
{
    (void)handle;
    return img_symbol(name);
}
