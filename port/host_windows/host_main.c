/* port/host_windows/host_main.c: the Windows host's start-up and ELF loader (dw2host.dll).

   dw2.exe (launcher.c) calls dw2host_run with its own image base. From there:

   1. The launcher's image, which only held the PS2 address range free, is unmapped. Main RAM becomes one
      32 MB page-file section mapped at 0x00100000 (executable: the program lives in it, as on the PS2) and at
      the uncached mirrors 0x20100000 and 0x30100000, so a write through any alias is seen through the others.
      The EE register window (0x10000000), VU memory (0x11000000), the GS privileged registers (0x12000000) and
      the scratchpad (0x70000000) are plain memory, as in the Linux build (port/src/ps2mem.c).
   2. dw2.elf, the game image that tools/pc_port/pc_link.py links for this host, is read from beside dw2.exe and
      its segments are copied to their addresses, which lie inside the RAM window.
   3. Its imports (the Linux C library names the image calls) are bound to linux_abi.c, which gives each the
      Linux i386 behaviour the image was compiled against.
   4. dw2_host in the image is pointed at this host's services (dw2_host.h): the window and the pad.
   5. The game thread runs the image's initialisers and main; this first thread runs the window.

   Nothing from the game is part of the host: the program image is built from the decomp, and every game file
   is read at run time from the user's own disc image in gamefiles\ (port/src/cdvd.c). */
#include "host.h"
#include <stdio.h>
#include <stdarg.h>

u32 img_lo = 0xffffffffu, img_hi, img_text_lo = 0xffffffffu, img_text_hi;
char host_dir[MAX_PATH];
extern IMAGE_DOS_HEADER __ImageBase;
HMODULE host_module = (HMODULE)&__ImageBase;
u8 host_pe_headers[0x1000];         /* the launcher's PE headers, data directories cleared (map_ps2_space) */

/* ---------------------------------------------------------------- log */

static HANDLE log_file = INVALID_HANDLE_VALUE;
static CRITICAL_SECTION log_lock;
static int log_console;

void host_log_write(const char *s, unsigned int n)
{
    DWORD w;
    if (log_file != INVALID_HANDLE_VALUE)
        WriteFile(log_file, s, n, &w, 0);
    if (log_console)
        WriteFile(GetStdHandle(STD_ERROR_HANDLE), s, n, &w, 0);
}

void host_log(const char *fmt, ...)
{
    char buf[1024];
    int n;
    va_list ap;
    va_start(ap, fmt);
    n = vsnprintf(buf, sizeof buf - 2, fmt, ap);
    va_end(ap);
    if (n < 0) n = 0;
    if (n > (int)sizeof buf - 2) n = sizeof buf - 2;
    buf[n++] = '\n';
    EnterCriticalSection(&log_lock);
    host_log_write("[host] ", 7);
    host_log_write(buf, (unsigned int)n);
    LeaveCriticalSection(&log_lock);
}

void host_fatal(const char *fmt, ...)
{
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    host_log("fatal: %s", buf);
    MessageBoxA(0, buf, "Dynasty Warriors 2", MB_OK | MB_ICONERROR);
    ExitProcess(9);
}

static void log_open(void)
{
    char path[MAX_PATH + 16];
    InitializeCriticalSection(&log_lock);
    snprintf(path, sizeof path, "%sdw2.log", host_dir);
    log_file = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    /* started from a terminal: also write there */
    if (AttachConsole(ATTACH_PARENT_PROCESS) || GetEnvironmentVariableA("DW2_CONSOLE", path, 4)) {
        if (!GetStdHandle(STD_ERROR_HANDLE) || GetStdHandle(STD_ERROR_HANDLE) == INVALID_HANDLE_VALUE)
            AllocConsole();
        log_console = 1;
    }
}

/* ---------------------------------------------------------------- calling image code */

/* call fn(a, b, c, d) with %esp 16-byte aligned at the call, as image code expects */
u32 call_image4(const void *fn, u32 a, u32 b, u32 c, u32 d)
{
    u32 r, args[4];
    args[0] = a; args[1] = b; args[2] = c; args[3] = d;
    __asm__ volatile(
        "movl %%esp, %%edi\n\t"
        "subl $16, %%esp\n\t"
        "andl $-16, %%esp\n\t"
        "movl 0(%%esi), %%ecx\n\t" "movl %%ecx, 0(%%esp)\n\t"
        "movl 4(%%esi), %%ecx\n\t" "movl %%ecx, 4(%%esp)\n\t"
        "movl 8(%%esi), %%ecx\n\t" "movl %%ecx, 8(%%esp)\n\t"
        "movl 12(%%esi), %%ecx\n\t" "movl %%ecx, 12(%%esp)\n\t"
        "call *%%eax\n\t"
        "movl %%edi, %%esp"
        : "=a"(r)
        : "a"(fn), "S"(args)
        : "edi", "ecx", "edx", "memory", "cc");
    return r;
}

/* ---------------------------------------------------------------- the PS2 address space */

typedef LONG (NTAPI *nt_unmap_t)(HANDLE, PVOID);

static void map_ps2_space(void *launcher_base)
{
    static const struct { u32 at, size; const char *what; } plain[] = {
        { 0x10000000u, 0x10000, "EE registers" },
        { 0x11000000u, 0x10000, "VU memory" },
        { 0x12000000u, 0x10000, "GS privileged registers" },
        { 0x70000000u, 0x10000, "scratchpad" },
    };
    nt_unmap_t unmap = (nt_unmap_t)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtUnmapViewOfSection");
    HANDLE ram;
    void *v;
    int i, tries;
    LONG st;
    /* Windows keeps reading the program's PE headers at its original base, 0x00100000: the kernel takes default
       thread stack sizes from them (every CreateThread fails with ERROR_BAD_EXE_FORMAT without them) and window
       creation reads them too. PS2 RAM takes the launcher's place there, so a copy of the headers, with every
       data directory cleared (nothing may be looked up through them), is written into its first page below. The
       host creates all of its threads before the game runs and may write that page. */
    u8 *headers = host_pe_headers;
    memcpy(headers, launcher_base, 0x1000);
    {
        IMAGE_NT_HEADERS32 *nt = (IMAGE_NT_HEADERS32 *)(headers + ((IMAGE_DOS_HEADER *)headers)->e_lfanew);
        memset(nt->OptionalHeader.DataDirectory, 0, sizeof nt->OptionalHeader.DataDirectory);
    }
    st = unmap(GetCurrentProcess(), launcher_base);
    if (st)
        host_fatal("cannot release the launcher's address range (status %lx)", (unsigned long)st);
    ram = CreateFileMappingA(INVALID_HANDLE_VALUE, 0, PAGE_EXECUTE_READWRITE, 0, 0x02000000u, 0);
    if (!ram)
        host_fatal("cannot create the PS2 main RAM object (error %lu)", GetLastError());
    for (tries = 0; tries < 50; tries++) {
        v = MapViewOfFileEx(ram, FILE_MAP_WRITE | FILE_MAP_READ | FILE_MAP_EXECUTE, 0, 0x00100000u, 0x01f00000u,
                            (void *)0x00100000u);
        if (v)
            break;
        Sleep(1);   /* another thread of the process took part of the range for a moment: try again */
    }
    if (!v)
        host_fatal("cannot map the PS2 main RAM at 0x00100000 (error %lu)", GetLastError());
    memcpy(v, headers, 0x1000);
    if (!MapViewOfFileEx(ram, FILE_MAP_WRITE | FILE_MAP_READ, 0, 0x00100000u, 0x01f00000u, (void *)0x20100000u) ||
        !MapViewOfFileEx(ram, FILE_MAP_WRITE | FILE_MAP_READ, 0, 0x00100000u, 0x01f00000u, (void *)0x30100000u))
        host_fatal("cannot map the uncached RAM mirrors (error %lu)", GetLastError());
    for (i = 0; i < (int)(sizeof plain / sizeof plain[0]); i++)
        if (!VirtualAlloc((void *)plain[i].at, plain[i].size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE))
            host_fatal("cannot map the PS2 %s at %08x (error %lu)", plain[i].what, plain[i].at, GetLastError());
}

/* ---------------------------------------------------------------- ELF */

typedef struct { u8 ident[16]; u16 type, machine; u32 version, entry, phoff, shoff, flags;
                 u16 ehsize, phentsize, phnum, shentsize, shnum, shstrndx; } Elf32_Ehdr;
typedef struct { u32 type, offset, vaddr, paddr, filesz, memsz, flags, align; } Elf32_Phdr;
typedef struct { u32 name, type, flags, addr, offset, size, link, info, addralign, entsize; } Elf32_Shdr;
typedef struct { u32 name, value, size; u8 info, other; u16 shndx; } Elf32_Sym;
typedef struct { u32 offset, info; } Elf32_Rel;
typedef struct { int tag; u32 val; } Elf32_Dyn;

static u8 *elf;                      /* the whole file, kept for its symbol table */
static const Elf32_Sym *symtab;
static u32 nsyms;
static const char *strtab;
static u32 *by_addr;                 /* indices of function and object symbols, sorted by address */
static u32 nby_addr;
static u32 dt_init, dt_init_array, dt_init_arraysz, dt_fini, dt_fini_array, dt_fini_arraysz;

void *img_symbol(const char *name)
{
    u32 i;
    for (i = 0; i < nsyms; i++)
        if (symtab[i].shndx && symtab[i].value && (symtab[i].info >> 4) != 0 && !strcmp(strtab + symtab[i].name, name))
            return (void *)symtab[i].value;
    for (i = 0; i < nsyms; i++)      /* a local one if no global has the name */
        if (symtab[i].shndx && symtab[i].value && !strcmp(strtab + symtab[i].name, name))
            return (void *)symtab[i].value;
    return 0;
}

static int cmp_addr(const void *a, const void *b)
{
    u32 x = symtab[*(const u32 *)a].value, y = symtab[*(const u32 *)b].value;
    return x < y ? -1 : x > y;
}

const char *img_symbol_at(u32 addr, u32 *offset)
{
    u32 lo = 0, hi = nby_addr;
    const Elf32_Sym *s;
    if (!nby_addr || addr < img_lo || addr >= img_hi)
        return 0;
    while (hi - lo > 1) {
        u32 mid = (lo + hi) / 2;
        if (symtab[by_addr[mid]].value <= addr) lo = mid; else hi = mid;
    }
    s = &symtab[by_addr[lo]];
    if (s->value > addr || (s->size && addr - s->value >= s->size + 64))
        return 0;
    *offset = addr - s->value;
    return strtab + s->name;
}

static u8 *read_file(const char *path, u32 *size)
{
    HANDLE f = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    DWORD n, got;
    u8 *p;
    if (f == INVALID_HANDLE_VALUE)
        return 0;
    n = GetFileSize(f, 0);
    p = (u8 *)VirtualAlloc(0, n + 16, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!p || !ReadFile(f, p, n, &got, 0) || got != n)
        host_fatal("cannot read %s", path);
    CloseHandle(f);
    *size = n;
    return p;
}

static const char *unbound_name[256];
static int nunbound;

/* one reporting function per unbound import name (the PLT slot calls it with no way to say which) */
#define UNBOUND(k) static void unbound_##k(void) { host_fatal("the game called %s, which this host does not provide", unbound_name[k]); }
UNBOUND(0) UNBOUND(1) UNBOUND(2) UNBOUND(3) UNBOUND(4) UNBOUND(5) UNBOUND(6) UNBOUND(7)
static void (*const unbound_fns[8])(void) = { unbound_0, unbound_1, unbound_2, unbound_3, unbound_4, unbound_5,
                                              unbound_6, unbound_7 };

static void load_elf(void)
{
    char path[MAX_PATH + 16];
    u32 size, i, nrel;
    const Elf32_Ehdr *eh;
    const Elf32_Phdr *ph;
    const Elf32_Shdr *sh;
    const Elf32_Dyn *dyn = 0;
    const Elf32_Sym *dynsym = 0;
    const char *dynstr = 0;
    const Elf32_Rel *rel;
    u32 jmprel = 0, pltrelsz = 0, reltab = 0, relsz = 0;
    snprintf(path, sizeof path, "%sdw2.elf", host_dir);
    elf = read_file(path, &size);
    if (!elf)
        host_fatal("The game program dw2.elf was not found beside dw2.exe (%s).", path);
    eh = (const Elf32_Ehdr *)elf;
    if (memcmp(eh->ident, "\177ELF", 4) || eh->ident[4] != 1 || eh->machine != 3 || eh->type != 2)
        host_fatal("%s is not a 32-bit x86 ELF executable", path);
    ph = (const Elf32_Phdr *)(elf + eh->phoff);
    {   /* the segments outside the PS2 range (the code, tools/pc_port/pc_link.py CODE_BASE): one region */
        u32 lo = 0xffffffffu, hi = 0;
        for (i = 0; i < eh->phnum; i++)
            if (ph[i].type == 1 && ph[i].vaddr >= 0x02000000u) {
                if (ph[i].vaddr < lo) lo = ph[i].vaddr;
                if (ph[i].vaddr + ph[i].memsz > hi) hi = ph[i].vaddr + ph[i].memsz;
            }
        lo &= ~0xffffu;
        hi = (hi + 0xfffu) & ~0xfffu;
        if (hi && VirtualAlloc((void *)lo, hi - lo, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE) != (void *)lo)
            host_fatal("dw2.elf: cannot place the code at %08x-%08x (error %lu)", lo, hi, GetLastError());
    }
    for (i = 0; i < eh->phnum; i++) {
        if (ph[i].type == 1) {           /* PT_LOAD */
            u32 lo = ph[i].vaddr & ~0xfffu, hi = (ph[i].vaddr + ph[i].memsz + 0xfffu) & ~0xfffu;
            if (lo < 0x02000000u && (lo < 0x00100000u || hi > 0x01f58000u))   /* ps2mem.h DW2_HEAP_TOP */
                host_fatal("dw2.elf: a segment overlaps the PS2 RAM layout's fixed parts (%08x)", ph[i].vaddr);
            memcpy((void *)ph[i].vaddr, elf + ph[i].offset, ph[i].filesz);
            memset((u8 *)ph[i].vaddr + ph[i].filesz, 0, ph[i].memsz - ph[i].filesz);
            if (ph[i].vaddr < img_lo) img_lo = ph[i].vaddr;
            if (ph[i].vaddr + ph[i].memsz > img_hi) img_hi = ph[i].vaddr + ph[i].memsz;
            if (ph[i].flags & 1) {        /* PF_X */
                if (ph[i].vaddr < img_text_lo) img_text_lo = ph[i].vaddr;
                if (ph[i].vaddr + ph[i].memsz > img_text_hi) img_text_hi = ph[i].vaddr + ph[i].memsz;
            }
        } else if (ph[i].type == 2) {    /* PT_DYNAMIC */
            dyn = (const Elf32_Dyn *)ph[i].vaddr;
        } else if (ph[i].type == 7) {
            host_fatal("dw2.elf uses ELF thread-local storage, which this host does not provide");
        }
    }
    /* the full symbol table (the image is linked with -g and not stripped) */
    sh = (const Elf32_Shdr *)(elf + eh->shoff);
    for (i = 0; i < eh->shnum; i++)
        if (sh[i].type == 2) {           /* SHT_SYMTAB */
            symtab = (const Elf32_Sym *)(elf + sh[i].offset);
            nsyms = sh[i].size / sizeof(Elf32_Sym);
            strtab = (const char *)(elf + sh[sh[i].link].offset);
        }
    if (symtab) {
        by_addr = (u32 *)VirtualAlloc(0, nsyms * 4 + 4, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        for (i = 0; i < nsyms; i++) {
            int type = symtab[i].info & 15;
            if (symtab[i].shndx && symtab[i].value >= img_lo && symtab[i].value < img_hi && (type == 1 || type == 2))
                by_addr[nby_addr++] = i;
        }
        qsort(by_addr, nby_addr, 4, cmp_addr);
    }
    if (!dyn)
        host_fatal("dw2.elf has no dynamic section");
    for (; dyn->tag; dyn++) {
        switch (dyn->tag) {
        case 5: dynstr = (const char *)dyn->val; break;
        case 6: dynsym = (const Elf32_Sym *)dyn->val; break;
        case 23: jmprel = dyn->val; break;
        case 2: pltrelsz = dyn->val; break;
        case 17: reltab = dyn->val; break;
        case 18: relsz = dyn->val; break;
        case 12: dt_init = dyn->val; break;
        case 13: dt_fini = dyn->val; break;
        case 25: dt_init_array = dyn->val; break;
        case 27: dt_init_arraysz = dyn->val; break;
        case 26: dt_fini_array = dyn->val; break;
        case 28: dt_fini_arraysz = dyn->val; break;
        }
    }
    for (int pass = 0; pass < 2; pass++) {
        rel = (const Elf32_Rel *)(pass ? jmprel : reltab);
        nrel = (pass ? pltrelsz : relsz) / sizeof(Elf32_Rel);
        for (i = 0; rel && i < nrel; i++) {
            u32 type = rel[i].info & 0xff, s = rel[i].info >> 8;
            const Elf32_Sym *sym = &dynsym[s];
            const char *name = dynstr + sym->name;
            u32 *at = (u32 *)rel[i].offset;
            void *def;
            if (type == 8) {             /* R_386_RELATIVE */
                continue;                /* a fixed-address executable: already final */
            }
            if (type == 5) {             /* R_386_COPY: library data the image keeps a copy of */
                memset(at, 0, sym->size);   /* only C++ type information nothing in the game compares */
                continue;
            }
            if (type != 6 && type != 7 && type != 1)
                host_fatal("dw2.elf: relocation type %u (%s) is not supported", type, name);
            def = lx_resolve(name);
            if (!def && sym->shndx)      /* the image's own definition (a weak import it also defines) */
                def = (void *)sym->value;
            if (!def && !strcmp(name, "__gmon_start__"))
                def = 0;
            else if (!def) {
                if (nunbound < 8) {
                    unbound_name[nunbound] = name;
                    def = (void *)unbound_fns[nunbound++];
                } else {
                    def = (void *)unbound_fns[7];
                }
                host_log("import %s: not provided by the host", name);
            }
            if (type == 1)
                *at += (u32)def;
            else
                *at = (u32)def;
        }
    }
    host_log("dw2.elf loaded: %08x-%08x, %u symbols", img_lo, img_hi, nsyms);
}

/* ---------------------------------------------------------------- the game thread */

static dw2_host_api host_api;
HANDLE host_game_thread;

static void run_initialisers(void)
{
    u32 i, off;
    int trace = GetEnvironmentVariableA("DW2_HOSTTRACE", 0, 0) != 0;
    if (dt_init)
        CALL_IMAGE0(dt_init);
    for (i = 0; i < dt_init_arraysz / 4; i++) {
        u32 fn = ((u32 *)dt_init_array)[i];
        if (trace) {
            const char *s = img_symbol_at(fn, &off);
            host_log("initialiser %08x %s", fn, s ? s : "?");
        }
        if (fn && fn != 0xffffffffu)
            CALL_IMAGE3(fn, 0, 0, 0);
    }
    if (trace)
        host_log("initialisers done");
}

void lx_run_fini(void)
{
    u32 i;
    for (i = dt_fini_arraysz / 4; i-- > 0;) {
        u32 fn = ((u32 *)dt_fini_array)[i];
        if (fn && fn != 0xffffffffu)
            CALL_IMAGE0(fn);
    }
    if (dt_fini)
        CALL_IMAGE0(dt_fini);
}

static DWORD WINAPI game_thread(void *arg)
{
    static char *argv[2] = { "dw2", 0 };
    static char *envp[1] = { 0 };
    void *main_fn = img_symbol("__wrap_main");
    u32 ret;
    (void)arg;
    lx_thread_setup();
    host_log("game thread: initialisers");
    if (!main_fn)
        main_fn = img_symbol("main");
    if (!main_fn)
        host_fatal("dw2.elf has no main");
    run_initialisers();
    ret = CALL_IMAGE3(main_fn, 1, argv, envp);
    host_log("the game's main returned %d", (int)ret);
    host_exit((int)ret);
}

/* every 5 s (DW2_HOSTSTATUS=1, or always until the first frame): vertical blanks, signal delivery, frames, and
   where the game thread is */
extern volatile LONG sig_stats[4];
u32 sig_game_eip(u32 *chain, int max);
extern volatile LONG video_frames;

static DWORD WINAPI status_thread(void *arg)
{
    unsigned int (*vblanks)(void) = (unsigned int (*)(void))img_symbol("dw2_vblanks");
    const unsigned int *heap_top = (const unsigned int *)img_symbol("heap_top");
    const unsigned int *game_frames = (const unsigned int *)img_symbol("giFrameCnt");
    int always = GetEnvironmentVariableA("DW2_HOSTSTATUS", 0, 0) != 0;
    (void)arg;
    for (;;) {
        u32 eip, off = 0;
        const char *s;
        Sleep(5000);
        if (!always && video_frames)
            continue;
        {
            u32 chain[8];
            char line[600];
            int k, n = 0;
            eip = sig_game_eip(chain, 8);
            s = img_symbol_at(eip, &off);
            host_log("status: game frames %u heap top %08x vblanks %u ticks %ld redirected %ld deferred-run %ld missed %ld frames %ld game at %08x %s+%x",
                     game_frames ? *game_frames : 0, heap_top ? *heap_top : 0, vblanks ? vblanks() : 0, sig_stats[0], sig_stats[1], sig_stats[2], sig_stats[3], video_frames,
                     eip, s ? s : "(host or system)", off);
            line[0] = 0;
            for (k = 0; k < 8 && chain[k] && n < 520; k++) {
                s = img_symbol_at(chain[k], &off);
                n += snprintf(line + n, sizeof line - n, " %s+%x", s ? s : "?", off);
            }
            host_log("  stack:%s", line);
        }
    }
    return 0;
}

/* DW2_HOSTPROFILE=1: sample where each thread that runs image code is, 1000 times a second; every 10 s write the
   ten busiest functions of each thread with their share of its samples */
int lx_pool_threads(HANDLE *out, int max);
extern HANDLE host_game_thread;
#define PROF_SLOTS 4096
typedef struct { u32 fn; u32 count; } prof_slot;

static DWORD WINAPI profile_thread(void *arg)
{
    static prof_slot slots[17][PROF_SLOTS];
    static u32 totals[17];
    HANDLE th[17];
    u32 round = 0;
    (void)arg;
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
    for (;;) {
        int n, t;
        Sleep(1);
        th[0] = host_game_thread;
        n = 1 + lx_pool_threads(th + 1, 16);
        for (t = 0; t < n; t++) {
            CONTEXT c;
            u32 eip, off = 0, h, k;
            const char *s;
            if (SuspendThread(th[t]) == (DWORD)-1)
                continue;
            c.ContextFlags = CONTEXT_CONTROL;
            eip = GetThreadContext(th[t], &c) ? c.Eip : 0;
            ResumeThread(th[t]);
            s = img_symbol_at(eip, &off);
            eip = s ? eip - off : 1;      /* 1: outside the image (the host, Windows) */
            h = (eip * 2654435761u) >> 20;
            for (k = 0; k < 64; k++, h = (h + 1) & (PROF_SLOTS - 1))
                if (slots[t][h].fn == eip || !slots[t][h].fn) {
                    slots[t][h].fn = eip;
                    slots[t][h].count++;
                    totals[t]++;
                    break;
                }
        }
        if (++round % 10000)
            continue;
        for (t = 0; t < n; t++) {
            int r;
            if (!totals[t])
                continue;
            host_log("profile: thread %d (%s), %u samples", t, t ? "port" : "game", totals[t]);
            for (r = 0; r < 10; r++) {
                u32 best = 0, k, off = 0;
                for (k = 1; k < PROF_SLOTS; k++)
                    if (slots[t][k].count > slots[t][best].count)
                        best = k;
                if (!slots[t][best].count)
                    break;
                {
                    const char *s = slots[t][best].fn == 1 ? "(host or system)" : img_symbol_at(slots[t][best].fn, &off);
                    host_log("  %5.1f%%  %s", 100.0 * slots[t][best].count / totals[t], s ? s : "?");
                }
                slots[t][best].count = 0;
            }
            memset(slots[t], 0, sizeof slots[t]);
            totals[t] = 0;
        }
    }
    return 0;
}

/* a mod disc: DW2_MODFILES, else gamefiles\us\undub.iso (the user's disc with the UNDUB applied by
   tools/pc_port/apply_xdelta.py). The port's cdvd.c takes voices and movies from it when the settings say so. */
static void find_mod_files(void)
{
    extern int host_mod_present;
    char path[MAX_PATH + 64];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    if (!GetEnvironmentVariableA("DW2_MODFILES", path, sizeof path)) {
        snprintf(path, sizeof path, "%sgamefiles\\us\\undub.iso", host_dir);
        if (GetFileAttributesA(path) == INVALID_FILE_ATTRIBUTES) {
            snprintf(path, sizeof path, "%sgamefiles\\us\\*.xdelta", host_dir);
            h = FindFirstFileA(path, &fd);
            if (h != INVALID_HANDLE_VALUE) {
                FindClose(h);
                host_log("a patch is in gamefiles\\us (%s) but not applied: make gamefiles\\us\\undub.iso from it and your "
                         "disc image with tools/pc_port/apply_xdelta.py", fd.cFileName);
            }
            return;
        }
        SetEnvironmentVariableA("DW2_MODFILES", path);
    }
    host_mod_present = 1;
    host_log("mod disc: %s", path);
}

/* the disc image: DW2_GAMEFILES, else gamefiles\us\disc.bin, else the largest .bin or .iso in gamefiles\us */
static void find_game_files(void)
{
    char path[MAX_PATH + 64], best[MAX_PATH + 64];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    unsigned long long best_size = 0;
    const char *pat[2] = { "*.bin", "*.iso" };
    int k;
    if (GetEnvironmentVariableA("DW2_GAMEFILES", path, sizeof path))
        return;
    snprintf(path, sizeof path, "%sgamefiles\\us\\disc.bin", host_dir);
    if (GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) {
        SetEnvironmentVariableA("DW2_GAMEFILES", path);
        return;
    }
    best[0] = 0;
    for (k = 0; k < 2; k++) {
        snprintf(path, sizeof path, "%sgamefiles\\us\\%s", host_dir, pat[k]);
        h = FindFirstFileA(path, &fd);
        if (h == INVALID_HANDLE_VALUE)
            continue;
        do {
            unsigned long long sz = ((unsigned long long)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
            if (!lstrcmpiA(fd.cFileName, "undub.iso"))
                continue;                  /* (that is the mod disc, not the game's) */
            if (sz > best_size) {
                best_size = sz;
                snprintf(best, sizeof best, "%sgamefiles\\us\\%s", host_dir, fd.cFileName);
            }
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    if (!best[0])
        host_fatal("No game files found.\n\nPut your own copy of Dynasty Warriors 2 (USA) in\n%sgamefiles\\us\\\n"
                   "as a disc image: the data track .bin (2352-byte sectors) or an .iso.", host_dir);
    SetEnvironmentVariableA("DW2_GAMEFILES", best);
}

__declspec(dllexport) void __stdcall dw2host_run(void *launcher_base)
{
    HANDLE th;
    DWORD tid;
    char *slash;
    /* everything that allocates comes after the PS2 range is ours */
    map_ps2_space(launcher_base);
    GetModuleFileNameA(0, host_dir, sizeof host_dir);
    slash = strrchr(host_dir, '\\');
    if (slash) slash[1] = 0; else host_dir[0] = 0;
    SetCurrentDirectoryA(host_dir);
    log_open();
    host_log("PS2 address space mapped");
    find_game_files();
    find_mod_files();
    {
        char gf[MAX_PATH];
        GetEnvironmentVariableA("DW2_GAMEFILES", gf, sizeof gf);
        host_log("game files: %s", gf);
    }
    load_elf();
    host_api.version = DW2_HOST_API_VERSION;
    host_api.present = video_present;
    host_api.pad = input_pad;
    host_api.audio_start = audio_start;
    {
        int video_setting(int which);
        void video_set_setting(int which, int value);
        int input_bind(int op, int button, char *text, int size);
        host_api.setting = video_setting;
        host_api.set_setting = video_set_setting;
        host_api.bind = input_bind;
    }
    {
        dw2_host_api **slot = (dw2_host_api **)img_symbol("dw2_host");
        if (!slot)
            host_fatal("dw2.elf has no dw2_host (it was not built for this host)");
        *slot = &host_api;
    }
    video_init();
    {
        const dw2_gpu_api *video_gpu(void);
        host_api.gpu = video_gpu();        /* before the image's first thread starts */
    }
    input_init();
    audio_init();
    /* every host thread starts here, while the PE header copy at 0x00100000 is intact (map_ps2_space) */
    th = CreateThread(0, 4u << 20, game_thread, 0, CREATE_SUSPENDED | STACK_SIZE_PARAM_IS_A_RESERVATION, &tid);
    if (!th)
        host_fatal("cannot start the game thread (error %lu)", GetLastError());
    sig_init(tid, th);
    lx_thread_pool_init();
    CreateThread(0, 64 << 10, status_thread, 0, 0, 0);
    host_game_thread = th;
    if (GetEnvironmentVariableA("DW2_HOSTPROFILE", 0, 0))
        CreateThread(0, 64 << 10, profile_thread, 0, 0, 0);
    ResumeThread(th);
    video_run();
}
