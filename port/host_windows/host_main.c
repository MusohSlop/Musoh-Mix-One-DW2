/* port/host_windows/host_main.c: the Windows host's start-up and ELF loader (dw2host.dll).

   dw2.exe (launcher.c) calls dw2host_run with its own image base. From there:

   1. The launcher's image, which only held the PS2 address range free, is unmapped. Main RAM becomes one
      32 MB page-file section mapped at 0x00100000 (executable: the program lives in it, as on the PS2). Neither
      the uncached mirrors, the scratchpad nor a hardware register page is mapped (native plan Step 9.1-9.3), as
      in the Linux build (port/src/ps2mem.c).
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
u32 img_bias;                       /* where a relocatable image (ET_DYN) lies, less its link addresses */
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

/* ---------------------------------------------------------------- crash log

   When the game stops because of an error (a fault in its code or the host's, the game's own crash report, an
   abort, a renderer error once the game runs), a file "crash log <date> <time>.txt" is written beside the
   program: what happened, the settings, and this run's dw2.log, which by then holds the details (where, the
   registers, the calls that led there). One file a crash; nothing is sent anywhere. DW2_NOCRASHBOX=1: no message
   box after it (unattended runs). */
volatile LONG host_started;              /* the game runs: an error from here on is a crash, not a start-up problem */
static char crash_what[400];

void host_crash_note(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(crash_what, sizeof crash_what, fmt, ap);
    va_end(ap);
}

static void crash_put(HANDLE out, const char *s)
{
    DWORD w;
    WriteFile(out, s, (DWORD)strlen(s), &w, 0);
}

static void crash_copy(HANDLE out, const char *name, DWORD most)
{
    char path[MAX_PATH + 16], note[96];
    static char buf[65536];
    HANDLE in;
    DWORD size, n, w;
    snprintf(path, sizeof path, "%s%s", host_dir, name);
    in = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, 0, 0);
    if (in == INVALID_HANDLE_VALUE) {
        crash_put(out, "(no such file)\r\n");
        return;
    }
    size = GetFileSize(in, 0);
    if (size != INVALID_FILE_SIZE && size > most) {
        snprintf(note, sizeof note, "(the first %lu bytes are left out)\r\n", (unsigned long)(size - most));
        crash_put(out, note);
        SetFilePointer(in, (LONG)(size - most), 0, FILE_BEGIN);
    }
    while (ReadFile(in, buf, sizeof buf, &n, 0) && n)
        WriteFile(out, buf, n, &w, 0);
    CloseHandle(in);
}

/* writes the file once; returns its name (without the folder), or 0 */
const char *host_crash_log(const char *what, int box)
{
    static LONG once;
    static char name[96];
    char path[MAX_PATH + 96], line[700];
    SYSTEMTIME t;
    OSVERSIONINFOA v;
    HANDLE out;
    if (InterlockedExchange(&once, 1))
        return name[0] ? name : 0;
    if (!what || !what[0])
        what = crash_what[0] ? crash_what : "the game stopped after an error in its code (the log below says where)";
    GetLocalTime(&t);
    snprintf(name, sizeof name, "crash log %04d-%02d-%02d %02d.%02d.%02d.txt", t.wYear, t.wMonth, t.wDay, t.wHour,
             t.wMinute, t.wSecond);
    snprintf(path, sizeof path, "%s%s", host_dir, name);
    out = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (out == INVALID_HANDLE_VALUE) {
        name[0] = 0;
        return 0;
    }
    host_log("crash log: %s", path);
    if (log_file != INVALID_HANDLE_VALUE)
        FlushFileBuffers(log_file);
    crash_put(out, "Dynasty Warriors 2 (PC, Windows): crash log\r\n\r\n");
    snprintf(line, sizeof line, "When:     %04d-%02d-%02d %02d:%02d:%02d\r\nWhat:     %s\r\nProgram:  built %s %s\r\n",
             t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, what, __DATE__, __TIME__);
    crash_put(out, line);
    memset(&v, 0, sizeof v);
    v.dwOSVersionInfoSize = sizeof v;
    if (GetVersionExA(&v)) {
        snprintf(line, sizeof line, "Windows:  %lu.%lu build %lu\r\n", (unsigned long)v.dwMajorVersion,
                 (unsigned long)v.dwMinorVersion, (unsigned long)v.dwBuildNumber);
        crash_put(out, line);
    }
    crash_put(out, "\r\nThe log below says where it happened. Nothing in this file is sent anywhere; it holds no\r\n"
                   "game data, only settings, folder names and what the program reported.\r\n");
    crash_put(out, "\r\n---- settings (dw2.ini)\r\n");
    crash_copy(out, "dw2.ini", 64 << 10);
    crash_put(out, "\r\n---- this run's log (dw2.log)\r\n");
    crash_copy(out, "dw2.log", 512 << 10);
    CloseHandle(out);
    if (box && !GetEnvironmentVariableA("DW2_NOCRASHBOX", line, 4)) {
        snprintf(line, sizeof line, "Dynasty Warriors 2 stopped because of an error.\n\nA crash log was saved beside the game:\n%s", name);
        MessageBoxA(0, line, "Dynasty Warriors 2", MB_OK | MB_ICONERROR | MB_SETFOREGROUND);
    }
    return name;
}

void host_fatal(const char *fmt, ...)
{
    char buf[1024], all[1200];
    const char *saved = 0;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    host_log("fatal: %s", buf);
    if (host_started)                    /* once the game runs, a fatal error is a crash: keep what is known */
        saved = host_crash_log(buf, 0);
    if (saved)
        snprintf(all, sizeof all, "%s\n\nA crash log was saved beside the game:\n%s", buf, saved);
    else
        snprintf(all, sizeof all, "%s", buf);
    if (!(saved && GetEnvironmentVariableA("DW2_NOCRASHBOX", buf, 4)))
        MessageBoxA(0, all, "Dynasty Warriors 2", MB_OK | MB_ICONERROR);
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
    nt_unmap_t unmap = (nt_unmap_t)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtUnmapViewOfSection");
    HANDLE ram;
    void *v;
    int tries;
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

extern int host_region;
static const char *image_name(void);
static char elf_name[24] = "dw2.elf";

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
    /* the release's own image, dw2-<key>.elf; a lone dw2.elf serves too (its release is checked after loading) */
    snprintf(elf_name, sizeof elf_name, "%s", image_name());
    snprintf(path, sizeof path, "%s%s", host_dir, elf_name);
    elf = read_file(path, &size);
    if (!elf) {
        snprintf(path, sizeof path, "%sdw2.elf", host_dir);
        elf = read_file(path, &size);
        if (!elf)
            host_fatal("The game program %s was not found beside dw2.exe.\n\nThe disc found is another release than "
                       "this copy of the port has a program for.", elf_name);
        snprintf(elf_name, sizeof elf_name, "dw2.elf");
    }
    eh = (const Elf32_Ehdr *)elf;
    if (memcmp(eh->ident, "\177ELF", 4) || eh->ident[4] != 1 || eh->machine != 3 || (eh->type != 2 && eh->type != 3))
        host_fatal("%s is not a 32-bit x86 ELF executable", path);
    ph = (const Elf32_Phdr *)(elf + eh->phoff);
    if (eh->type == 3) {   /* relocatable (PIE, native plan Step 9.6): all of it wherever Windows has room */
        u32 lo = 0xffffffffu, hi = 0;
        u8 *base;
        for (i = 0; i < eh->phnum; i++)
            if (ph[i].type == 1) {
                if (ph[i].vaddr < lo) lo = ph[i].vaddr;
                if (ph[i].vaddr + ph[i].memsz > hi) hi = ph[i].vaddr + ph[i].memsz;
            }
        lo &= ~0xfffu;
        hi = (hi + 0xfffu) & ~0xfffu;
        base = (u8 *)VirtualAlloc(0, hi - lo, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE);
        if (!base)
            host_fatal("dw2.elf: no room for the image (%u KB, error %lu)", (hi - lo) / 1024, GetLastError());
        img_bias = (u32)base - lo;
    } else {   /* the segments outside the PS2 range (the code, tools/pc_port/pc_link.py CODE_BASE): one region */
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
            if (!img_bias && lo < 0x02000000u && (lo < 0x00100000u || hi > 0x01f58000u))   /* ps2mem.h DW2_HEAP_TOP */
                host_fatal("dw2.elf: a segment overlaps the PS2 RAM layout's fixed parts (%08x)", ph[i].vaddr);
            u32 at = ph[i].vaddr + img_bias;
            memcpy((void *)at, elf + ph[i].offset, ph[i].filesz);
            memset((u8 *)at + ph[i].filesz, 0, ph[i].memsz - ph[i].filesz);
            if (at < img_lo) img_lo = at;
            if (at + ph[i].memsz > img_hi) img_hi = at + ph[i].memsz;
            if (ph[i].flags & 1) {        /* PF_X */
                if (at < img_text_lo) img_text_lo = at;
                if (at + ph[i].memsz > img_text_hi) img_text_hi = at + ph[i].memsz;
            }
        } else if (ph[i].type == 2) {    /* PT_DYNAMIC */
            dyn = (const Elf32_Dyn *)(ph[i].vaddr + img_bias);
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
    if (symtab && img_bias)              /* the symbols where the image lies (the file's copy is ours to change) */
        for (i = 0; i < nsyms; i++)
            if (symtab[i].shndx && symtab[i].shndx < 0xff00u)
                ((Elf32_Sym *)symtab)[i].value += img_bias;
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
        case 5: dynstr = (const char *)(dyn->val + img_bias); break;
        case 6: dynsym = (const Elf32_Sym *)(dyn->val + img_bias); break;
        case 23: jmprel = dyn->val + img_bias; break;
        case 2: pltrelsz = dyn->val; break;
        case 17: reltab = dyn->val + img_bias; break;
        case 18: relsz = dyn->val; break;
        case 12: dt_init = dyn->val + img_bias; break;
        case 13: dt_fini = dyn->val + img_bias; break;
        case 25: dt_init_array = dyn->val + img_bias; break;
        case 27: dt_init_arraysz = dyn->val; break;
        case 26: dt_fini_array = dyn->val + img_bias; break;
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
            u32 *at = (u32 *)(rel[i].offset + img_bias);
            void *def;
            if (type == 8) {             /* R_386_RELATIVE */
                *at += img_bias;         /* (0 for a fixed-address executable: already final) */
                continue;
            }
            if (type == 5) {             /* R_386_COPY: library data the image keeps a copy of */
                memset(at, 0, sym->size);   /* only C++ type information nothing in the game compares */
                continue;
            }
            if (type != 6 && type != 7 && type != 1 && type != 2)
                host_fatal("dw2.elf: relocation type %u (%s) is not supported", type, name);
            def = lx_resolve(name);
            if (!def && sym->shndx)      /* the image's own definition (a weak import it also defines) */
                def = (void *)(sym->value + img_bias);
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
            else if (type == 2)          /* R_386_PC32: a call from code built without -fpie (DT_TEXTREL) */
                *at += (u32)def - (u32)at;
            else
                *at = (u32)def;
        }
    }
    host_log("%s loaded: %08x-%08x, %u symbols", elf_name, img_lo, img_hi, nsyms);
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
    void *main_fn = img_symbol("__wrap_main");   /* (runtime.c: the game's stack in PS2 RAM, for now) */
    u32 ret;
    (void)arg;
    lx_thread_setup();
    host_log("game thread: initialisers");
    host_started = 1;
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
            {
                void sig_state(long *v);
                long v[3];
                sig_state(v);
                host_log("  delivery: in a host call %ld, in a handler %ld, tick pending %ld", v[0], v[1], v[2]);
            }
        }
    }
    return 0;
}

/* DW2_HOSTPROFILE=1: sample where each thread that runs image code is, 1000 times a second; every 10 s write the
   busiest functions of each thread with their share of its samples; time in the host or Windows goes to the image
   function that called (the first address of image code on the stack) */
int lx_pool_threads(HANDLE *out, int max);
extern HANDLE host_game_thread;
#define PROF_SLOTS 4096
typedef struct { u32 fn; u32 count; } prof_slot;

static DWORD WINAPI profile_thread(void *arg)
{
    static prof_slot slots[17][PROF_SLOTS];
    static u32 totals[17];
    static double cpu_was[17];             /* each thread's CPU seconds at the last report */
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
            s = img_symbol_at(eip, &off);
            if (!s && eip) {              /* outside the image (the host, Windows): the image function that called */
                const u32 *sp = (const u32 *)c.Esp;
                MEMORY_BASIC_INFORMATION mi;
                u32 via = 0;
                int w, nw = 0;
                if (VirtualQuery(sp, &mi, sizeof mi) && mi.State == MEM_COMMIT && !(mi.Protect & PAGE_GUARD))
                    nw = (int)(((u32)mi.BaseAddress + mi.RegionSize - (u32)sp) / 4);
                if (nw > 96) nw = 96;
                for (w = 0; w < nw && !via; w++)
                    if (img_symbol_at(sp[w], &off))
                        via = sp[w] - off;
                ResumeThread(th[t]);
                eip = via ? via + 1 : 1;  /* odd: host code, called from that function (1: from nowhere in the image) */
            } else {
                ResumeThread(th[t]);
                eip = s ? eip - off : 1;
            }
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
            {   /* the thread's processor time (user and kernel), in the last 10 s and in all */
                FILETIME c0, e0, k0, u0;
                double cpu = 0;
                if (GetThreadTimes(th[t], &c0, &e0, &k0, &u0))
                    cpu = ((double)((unsigned long long)k0.dwHighDateTime << 32 | k0.dwLowDateTime) +
                           (double)((unsigned long long)u0.dwHighDateTime << 32 | u0.dwLowDateTime)) / 1e7;
                host_log("profile: thread %d (%s), %u samples, CPU %.2f s in the last 10 s, %.1f s in all", t,
                         t ? "port" : "game", totals[t], cpu - cpu_was[t], cpu);
                cpu_was[t] = cpu;
            }
            for (r = 0; r < 14; r++) {
                u32 best = 0, k, off = 0;
                for (k = 1; k < PROF_SLOTS; k++)
                    if (slots[t][k].count > slots[t][best].count)
                        best = k;
                if (!slots[t][best].count)
                    break;
                {
                    const char *s = slots[t][best].fn == 1 ? "(host or system)" : img_symbol_at(slots[t][best].fn & ~1u, &off);
                    host_log("  %5.1f%%  %s%s", 100.0 * slots[t][best].count / totals[t],
                             slots[t][best].fn != 1 && (slots[t][best].fn & 1) ? "host or system, called from " : "", s ? s : "?");
                }
                slots[t][best].count = 0;
            }
            memset(slots[t], 0, sizeof slots[t]);
            totals[t] = 0;
        }
    }
    return 0;
}

/* ---------------------------------------------------------------- the game files: which release, which disc

   The folder gamefiles\ beside the program holds the user's disc images, one release to a folder by habit
   (gamefiles\us, gamefiles\de, ...) though any folder name will do: a disc is known by what is on it, the boot
   executable in its root directory (dw2_regions.h). Each release has its own game image, dw2-<key>.elf, built from
   that release's source, and the host runs the one that belongs to the disc. With several discs there, `game=` in
   dw2.ini (or DW2_GAME) says which; left at auto, the first found of US, Europe, Japan, France, Germany. */
#include "dw2_regions.h"

int host_region = -1;                    /* index into dw2_regions: the release that runs */
static int files_from_scan, mod_from_scan;
int host_pal;                            /* the image keeps PAL timing: 50 ticks a second (dw2_image_pal) */
char host_game_pref[8] = "auto";         /* game= in dw2.ini (video.c writes it back) */
/* The folder the discs are looked for in (it and the folders in it): gamefiles= in dw2.ini names one (a full path,
   or one from the program's folder); without it "game files" beside the program, or "gamefiles" as it was first
   called. host_gamefiles_dir ends with a backslash. */
char host_gamefiles_pref[MAX_PATH];      /* gamefiles= as dw2.ini has it (video.c writes it back) */
char host_gamefiles_dir[MAX_PATH + 8];

static void gamefiles_dir(void)
{
    char *p = host_gamefiles_pref;
    int n;
    if (*p) {
        if (p[1] == ':' || (p[0] == '\\' && p[1] == '\\'))
            snprintf(host_gamefiles_dir, sizeof host_gamefiles_dir, "%s", p);
        else
            snprintf(host_gamefiles_dir, sizeof host_gamefiles_dir, "%s%s", host_dir, p);
    } else {
        DWORD a;
        snprintf(host_gamefiles_dir, sizeof host_gamefiles_dir, "%sgame files", host_dir);
        a = GetFileAttributesA(host_gamefiles_dir);
        if (a == INVALID_FILE_ATTRIBUTES || !(a & FILE_ATTRIBUTE_DIRECTORY)) {
            char old[MAX_PATH + 8];
            snprintf(old, sizeof old, "%sgamefiles", host_dir);
            a = GetFileAttributesA(old);
            if (a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY))
                lstrcpynA(host_gamefiles_dir, old, sizeof host_gamefiles_dir);
        }
    }
    n = lstrlenA(host_gamefiles_dir);
    while (n > 0 && (host_gamefiles_dir[n - 1] == '\\' || host_gamefiles_dir[n - 1] == '/'))
        n--;
    host_gamefiles_dir[n] = '\\';
    host_gamefiles_dir[n + 1] = 0;
}
static char region_disc[DW2_REGIONS][MAX_PATH + 64];

#include "disc_id.h"                     /* image_region: which release a disc image is */

/* every .bin and .iso in a folder: a mod disc (undub*.iso) is remembered apart, a game disc by its release */
static char mod_disc[MAX_PATH + 64];
static void scan_folder(const char *dir)
{
    static const char *pat[2] = { "*.bin", "*.iso" };
    char path[MAX_PATH + 64];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    int k, r;
    for (k = 0; k < 2; k++) {
        snprintf(path, sizeof path, "%s%s", dir, pat[k]);
        h = FindFirstFileA(path, &fd);
        if (h == INVALID_HANDLE_VALUE)
            continue;
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                continue;
            snprintf(path, sizeof path, "%s%s", dir, fd.cFileName);
            if (!_strnicmp(fd.cFileName, "undub", 5)) {
                if (!mod_disc[0])
                    lstrcpynA(mod_disc, path, sizeof mod_disc);
                continue;
            }
            r = image_region(path);
            if (r >= 0 && !region_disc[r][0]) {
                lstrcpynA(region_disc[r], path, sizeof region_disc[r]);
                host_log("found %s: %s", dw2_regions[r].title, path);
            }
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
}

/* game= from dw2.ini, before the settings proper are read (video.c): the release is chosen first of all */
static void read_game_pref(void)
{
    char path[MAX_PATH + 16], *p;
    u32 size;
    u8 *text;
    int env = GetEnvironmentVariableA("DW2_GAME", path, sizeof path) != 0;
    if (env)
        lstrcpynA(host_game_pref, path, sizeof host_game_pref);
    snprintf(path, sizeof path, "%sdw2.ini", host_dir);
    text = read_file(path, &size);
    if (!text)
        return;
    text[size] = 0;                                         /* (read_file leaves room) */
    for (p = (char *)text; *p; p++) {
        if (p != (char *)text && p[-1] != '\n')
            continue;
        if (!env && !strncmp(p, "game=", 5)) {
            int n = 0;
            for (p += 5; n < 7 && *p > ' '; p++)
                host_game_pref[n++] = *p | 32;
            host_game_pref[n] = 0;
            p--;
        } else if (!strncmp(p, "gamefiles=", 10)) {
            int n = 0;
            for (p += 10; n < MAX_PATH - 1 && *p && *p != '\r' && *p != '\n'; p++)
                host_gamefiles_pref[n++] = *p;
            while (n > 0 && host_gamefiles_pref[n - 1] == ' ')
                n--;
            host_gamefiles_pref[n] = 0;
            p--;
        }
    }
    VirtualFree(text, 0, MEM_RELEASE);
}

/* the disc image and with it the release: DW2_GAMEFILES names one, else the discs under gamefiles\ */
static void find_game_files(void)
{
    static const int order[DW2_REGIONS] = { 1, 2, 0, 3, 4 };       /* US, Europe, Japan, France, Germany */
    char path[MAX_PATH + 64], have[160];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    int k, r, n = 0;
    read_game_pref();
    gamefiles_dir();
    if (GetEnvironmentVariableA("DW2_GAMEFILES", path, sizeof path)) {
        files_from_scan = 0;
        host_region = image_region(path);
        if (host_region < 0)
            host_fatal("%s\n\nis not a disc image of Dynasty Warriors 2 (the data track as a .bin with 2352-byte "
                       "sectors, or an .iso).", path);
        return;
    }
    host_log("game files folder: %s", host_gamefiles_dir);
    scan_folder(host_gamefiles_dir);
    snprintf(path, sizeof path, "%s*", host_gamefiles_dir);
    h = FindFirstFileA(path, &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && fd.cFileName[0] != '.') {
                snprintf(path, sizeof path, "%s%s\\", host_gamefiles_dir, fd.cFileName);
                scan_folder(path);
            }
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    have[0] = 0;
    for (k = 0; k < DW2_REGIONS; k++) {
        r = order[k];
        if (!region_disc[r][0])
            continue;
        n += snprintf(have + n, sizeof have - n, "%s%s", n ? ", " : "", dw2_regions[r].key);
        if (host_region < 0 || !lstrcmpiA(host_game_pref, dw2_regions[r].key))
            host_region = r;
    }
    if (host_region < 0)
        host_fatal("No game files found.\n\nPut your own copy of the game in\n%s\n(or in a folder inside it) as a "
                   "disc image: the data track .bin (2352-byte sectors) or an .iso. Any one release is enough. The "
                   "launcher shows what it finds, and can name another folder.", host_gamefiles_dir);
    if (lstrcmpiA(host_game_pref, "auto") && lstrcmpiA(host_game_pref, dw2_regions[host_region].key))
        host_log("game=%s in dw2.ini: no such disc in the game files folder (found: %s)", host_game_pref, have);
    SetEnvironmentVariableA("DW2_GAMEFILES", region_disc[host_region]);
    files_from_scan = 1;
}

/* a mod disc: DW2_MODFILES, else an undub*.iso under gamefiles\ (a disc with the UNDUB applied by
   tools/pc_port/apply_xdelta.py). The port's cdvd.c takes voices and movies from it when the settings say so,
   whichever release the game's own disc is. */
static void find_mod_files(void)
{
    extern int host_mod_present;
    char path[MAX_PATH + 64];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    if (!GetEnvironmentVariableA("DW2_MODFILES", path, sizeof path)) {
        if (!mod_disc[0]) {
            snprintf(path, sizeof path, "%s*", host_gamefiles_dir);
            h = FindFirstFileA(path, &fd);
            if (h == INVALID_HANDLE_VALUE)
                return;
            do {                                            /* a patch nobody applied yet: say so once */
                char pat[MAX_PATH + 64];
                WIN32_FIND_DATAA xd;
                HANDLE x;
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || !lstrcmpA(fd.cFileName, ".."))
                    continue;
                snprintf(pat, sizeof pat, "%s%s\\*.xdelta", host_gamefiles_dir, fd.cFileName);
                x = FindFirstFileA(pat, &xd);
                if (x != INVALID_HANDLE_VALUE) {
                    FindClose(x);
                    host_log("a patch is in the game files folder's %s (%s) but not applied: make undub.iso there from it and the "
                             "disc image it is for with tools/pc_port/apply_xdelta.py", fd.cFileName, xd.cFileName);
                }
            } while (FindNextFileA(h, &fd));
            FindClose(h);
            return;
        }
        SetEnvironmentVariableA("DW2_MODFILES", mod_disc);
        mod_from_scan = 1;
        lstrcpynA(path, mod_disc, sizeof path);
    }
    host_mod_present = 1;
    host_log("mod disc: %s", path);
}

static const char *image_name(void)
{
    static char name[24];
    snprintf(name, sizeof name, "dw2-%s.elf", dw2_regions[host_region < 0 ? 1 : host_region].key);
    return name;
}

/* ---------------------------------------------------------------- languages

   Text: the releases that can run here (a disc found and its image beside the program); the option screen's TEXT
   row chooses among them and the program starts again with the chosen one (host_restart).
   Voices: the discs whose sound banks the running game can play. The US, European, French and German games have
   the same banks in the same order, each disc with its own recordings (Europe's are the US disc's); Japan's are
   laid out otherwise and serve only the Japanese game. A mod disc (the UNDUB: Japanese voices in the US layout)
   is one more. The choice is English or Japanese (Daniel, 2026-11-29): the French and German discs lend their
   voices to no other game, and a French or German game speaks English when an English disc is there
   (host_voice_default) and with its own disc's voices only when none is. One disc for each language, the game's
   own first. The game image reads the list from the environment (dw2_host.h DW2_OPT_VOICE) and the option
   screen's VOICE row chooses. */
typedef struct { char key[8]; int lang; char path[MAX_PATH + 64]; } voice_disc;
voice_disc host_voice[6];
int host_voice_count;
int host_voice_default;                  /* the voices when none is chosen: the game's own (0), or the English disc's
                                            in a French or German game */
unsigned int host_text_have;             /* bit r: release r can run */
int host_text_choice = -1;               /* the release the TEXT row shows: the running one until another is set */
/* files_from_scan: the disc was found under gamefiles (not named by DW2_GAMEFILES); mod_from_scan the same */

static int lang_of(int region) { return region == 2 ? 1 : region; }      /* Europe's release is English */

static void find_languages(void)
{
    static const int order[DW2_REGIONS] = { 1, 2, 3, 4, 0 };
    char name[32], val[MAX_PATH + 80];
    int k, r, i, family = host_region != 0;
    host_text_choice = host_region;
    host_text_have = 1u << host_region;
    snprintf(host_voice[0].key, sizeof host_voice[0].key, "disc");
    host_voice[0].lang = lang_of(host_region);
    host_voice_count = 1;
    for (k = 0; k < DW2_REGIONS; k++) {
        r = order[k];
        if (r == host_region || !region_disc[r][0])
            continue;
        snprintf(val, sizeof val, "%sdw2-%s.elf", host_dir, dw2_regions[r].key);
        if (GetFileAttributesA(val) != INVALID_FILE_ATTRIBUTES)
            host_text_have |= 1u << r;
        if ((r != 0) != family)
            continue;                                       /* (its banks are laid out for the other game) */
        if (lang_of(r) >= 3)
            continue;                                       /* (French, German: not offered) */
        for (i = 0; i < host_voice_count && host_voice[i].lang != lang_of(r); i++)
            ;
        if (i < host_voice_count)
            continue;
        snprintf(host_voice[host_voice_count].key, sizeof host_voice[0].key, "%s", dw2_regions[r].key);
        host_voice[host_voice_count].lang = lang_of(r);
        lstrcpynA(host_voice[host_voice_count].path, region_disc[r], sizeof host_voice[0].path);
        host_voice_count++;
    }
    if (family && GetEnvironmentVariableA("DW2_MODFILES", val, sizeof val)) {
        for (i = 0; i < host_voice_count && host_voice[i].lang != 0; i++)
            ;
        if (i == host_voice_count) {
            snprintf(host_voice[i].key, sizeof host_voice[0].key, "undub");
            host_voice[i].lang = 0;
            lstrcpynA(host_voice[i].path, val, sizeof host_voice[0].path);
            host_voice_count++;
        }
    }
    host_voice_default = 0;
    if (host_voice[0].lang >= 3)
        for (i = host_voice_count - 1; i >= 1; i--)
            if (host_voice[i].lang == 1)
                host_voice_default = i;
    snprintf(val, sizeof val, "%d", host_voice_count);
    SetEnvironmentVariableA("DW2_VOICE_COUNT", val);
    for (i = 1; i < host_voice_count; i++) {
        snprintf(name, sizeof name, "DW2_VOICE_%d", i);
        snprintf(val, sizeof val, "%d|%s", host_voice[i].lang, host_voice[i].path);
        SetEnvironmentVariableA(name, val);
        host_log("voices: %s from %s", host_voice[i].lang == 0 ? "Japanese" : host_voice[i].lang == 1 ? "English" :
                 host_voice[i].lang == 3 ? "French" : "German", host_voice[i].path);
    }
}

/* the voice disc voice= in dw2.ini names (video.c): its place in the list, host_voice_default when it is not there */
int host_voice_index(const char *key)
{
    int i;
    if (!lstrcmpiA(key, "japanese")) key = "undub";         /* (the setting's first form: english, japanese) */
    for (i = 1; i < host_voice_count; i++)
        if (!lstrcmpiA(key, host_voice[i].key))
            return i;
    /* not that disc: one in the language of the release the key names (after another text language was chosen
       the voices stay in the language they were: video.c, DW2_OPT_RESTART), the game's own disc first */
    for (i = 0; i < DW2_REGIONS; i++)
        if (!lstrcmpiA(key, dw2_regions[i].key)) {
            int k;
            for (k = host_voice_default ? 1 : 0; k < host_voice_count; k++)
                if (host_voice[k].lang == lang_of(i))
                    return k;
        }
    return host_voice_default;
}

/* ---------------------------------------------------------------- another release in this one's place

   Each text language is its own game (its own program image and disc), so choosing another on the option screen's
   TEXT row is another start of the program. It is made to look like none: the new run opens straight into the
   option screen on that row, with the settings and the game in hand of this run (host_carry: the image's
   gstatus and gstatus2, through a file beside the program), and its window stays hidden until that screen is up.
   This run waits with its last picture on the screen and its sound off, and ends when the new one says it is
   there (an event the new run finds by the name in DW2_RESUME), or after twenty seconds. */
#define CARRY_SLOTS 4
static struct { int size; unsigned char *data; } carry[CARRY_SLOTS];
static unsigned char carry_mem[200000];
static int carry_used;
int host_resume;                         /* this run carries on for the run before (DW2_OPT_RESUME) */
static char resume_event[64];
static DWORD resume_t0;
HWND host_resume_window;                 /* the window of the run before: this run's goes where it is (video.c) */

int host_carry(int op, int slot, void *data, int size)
{
    if (slot < 0 || slot >= CARRY_SLOTS || size <= 0)
        return 0;
    if (op == 0) {
        if (slot == 0) {
            carry_used = 0;
            memset(carry, 0, sizeof carry);
        }
        if (carry_used + size > (int)sizeof carry_mem)
            return 0;
        carry[slot].data = carry_mem + carry_used;
        carry[slot].size = size;
        memcpy(carry[slot].data, data, (size_t)size);
        carry_used += size;
        return size;
    }
    if (!carry[slot].data || carry[slot].size != size)
        return 0;
    memcpy(data, carry[slot].data, (size_t)size);
    return size;
}

static void carry_path(char *path, int size) { snprintf(path, size, "%sdw2-resume.tmp", host_dir); }

static void carry_write(void)
{
    char path[MAX_PATH + 32];
    int head[2 + CARRY_SLOTS], i;
    HANDLE f;
    DWORD w;
    carry_path(path, sizeof path);
    f = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (f == INVALID_HANDLE_VALUE)
        return;
    head[0] = 0x52325744;                                   /* "DW2R" */
    head[1] = host_region != 0;                             /* the family: Japan's game, or the others */
    for (i = 0; i < CARRY_SLOTS; i++)
        head[2 + i] = carry[i].size;
    WriteFile(f, head, sizeof head, &w, 0);
    WriteFile(f, carry_mem, (DWORD)carry_used, &w, 0);
    CloseHandle(f);
}

/* at the start: is this run one that carries on? (DW2_RESUME = "<event>|<window of the run before>") */
static void resume_begin(void)
{
    char val[128], path[MAX_PATH + 32], *bar;
    int head[2 + CARRY_SLOTS], i;
    HANDLE f;
    DWORD n = 0;
    if (!GetEnvironmentVariableA("DW2_RESUME", val, sizeof val))
        return;
    SetEnvironmentVariableA("DW2_RESUME", 0);
    bar = strchr(val, '|');
    if (!bar)
        return;
    *bar = 0;
    lstrcpynA(resume_event, val, sizeof resume_event);
    host_resume_window = (HWND)(ULONG_PTR)strtoul(bar + 1, 0, 16);
    host_resume = 1;
    resume_t0 = GetTickCount();
    carry_path(path, sizeof path);
    f = CreateFileA(path, GENERIC_READ, 0, 0, OPEN_EXISTING, 0, 0);
    if (f == INVALID_HANDLE_VALUE)
        return;
    if (ReadFile(f, head, sizeof head, &n, 0) && n == sizeof head && head[0] == 0x52325744 &&
        ReadFile(f, carry_mem, sizeof carry_mem, &n, 0)) {
        int at = 0;
        for (i = 0; i < CARRY_SLOTS; i++) {
            if (head[2 + i] <= 0 || at + head[2 + i] > (int)n)
                break;
            carry[i].data = carry_mem + at;
            carry[i].size = head[2 + i];
            at += head[2 + i];
        }
        carry_used = head[1];                               /* (kept until the release is known: resume_family) */
    }
    CloseHandle(f);
    DeleteFileA(path);
}

/* once the disc is identified: what a release of the other family kept is not for this one */
static void resume_family(void)
{
    if (host_resume && carry_used != (host_region != 0))
        memset(carry, 0, sizeof carry);
    carry_used = 0;
}

/* the option screen of this run is up (DW2_OPT_RESUME set to 0), or it took too long: the window, and the run
   before can go */
void host_resume_done(void)
{
    void video_show_window(void);
    HANDLE ev;
    if (!host_resume)
        return;
    host_resume = 0;
    host_log("carried on from the run before, %lu ms after this one started", (unsigned long)(GetTickCount() - resume_t0));
    video_show_window();
    ev = OpenEventA(EVENT_MODIFY_STATE, FALSE, resume_event);
    if (ev) {
        SetEvent(ev);
        CloseHandle(ev);
    }
}

/* Start the program again (another release was chosen): what this run put into the environment for itself goes,
   so the new run looks at the game files and dw2.ini afresh. Called when the settings are saved. */
void host_restart(void)
{
    char exe[MAX_PATH], name[32], evname[64], val[128];
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    HANDLE ev;
    HWND video_window(void);
    void audio_quiet(void);
    int i;
    if (!files_from_scan)
        return;
    host_log("starting again as %s", dw2_regions[host_text_choice].title);
    snprintf(evname, sizeof evname, "Local\\dw2-resume-%lu", (unsigned long)GetCurrentProcessId());
    ev = CreateEventA(0, TRUE, FALSE, evname);
    snprintf(val, sizeof val, "%s|%lx", evname, (unsigned long)(ULONG_PTR)video_window());
    SetEnvironmentVariableA("DW2_RESUME", val);
    SetEnvironmentVariableA("DW2_PAD", 0);                  /* (a test's scripted input is this run's) */
    SetEnvironmentVariableA("DW2_STICKS", 0);
    carry_write();
    SetEnvironmentVariableA("DW2_GAMEFILES", 0);
    SetEnvironmentVariableA("DW2_GAME", 0);
    if (mod_from_scan)
        SetEnvironmentVariableA("DW2_MODFILES", 0);
    SetEnvironmentVariableA("DW2_VOICE_COUNT", 0);
    for (i = 1; i < 6; i++) {
        snprintf(name, sizeof name, "DW2_VOICE_%d", i);
        SetEnvironmentVariableA(name, 0);
    }
    GetModuleFileNameA(0, exe, sizeof exe);
    memset(&si, 0, sizeof si);
    si.cb = sizeof si;
    if (log_file != INVALID_HANDLE_VALUE) {
        CloseHandle(log_file);                              /* (the new run writes dw2.log) */
        log_file = INVALID_HANDLE_VALUE;
    }
    if (CreateProcessA(exe, 0, 0, 0, FALSE, 0, 0, host_dir, &si, &pi)) {
        AllowSetForegroundWindow(pi.dwProcessId);
        audio_quiet();
        if (ev) {                                           /* until the new run is on the screen, or is gone */
            HANDLE both[2];
            both[0] = ev;
            both[1] = pi.hProcess;
            WaitForMultipleObjects(2, both, FALSE, 20000);
        }
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
    ExitProcess(0);
}

/* The memory card is a folder of files (port/src/memcard.c, which takes its place from DW2_SAVES): "save folder"
   beside the program. A folder that has the card where it was first kept, saves\card1, and no "save folder"
   goes on using that one. */
static void find_saves(void)
{
    char path[MAX_PATH + 32], old[MAX_PATH + 32];
    DWORD a;
    if (GetEnvironmentVariableA("DW2_SAVES", path, sizeof path))
        return;
    snprintf(path, sizeof path, "%ssave folder", host_dir);
    snprintf(old, sizeof old, "%ssaves\\card1", host_dir);
    a = GetFileAttributesA(path);
    if (a == INVALID_FILE_ATTRIBUTES || !(a & FILE_ATTRIBUTE_DIRECTORY)) {
        a = GetFileAttributesA(old);
        if (a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY)) {
            host_log("saves: %s", old);
            return;                                         /* (memcard.c's own default) */
        }
        CreateDirectoryA(path, 0);
    }
    SetEnvironmentVariableA("DW2_SAVES", "save folder");    /* (from the program's folder, the current one) */
    host_log("saves: %s", path);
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
    resume_begin();
    find_saves();
    find_game_files();
    find_mod_files();
    {
        char gf[MAX_PATH];
        GetEnvironmentVariableA("DW2_GAMEFILES", gf, sizeof gf);
        host_log("game files: %s", gf);
    }
    load_elf();
    resume_family();
    {   /* the image is the disc's release? (dw2_image_region, port/src/cdvd.c; an image without it is the US one) */
        int *reg = (int *)img_symbol("dw2_image_region");
        int is = reg ? *reg : 1;
        if (is != host_region)
            host_fatal("%s is the program of %s, but the disc found is %s.\n\nThis copy of the port has no %s for it.",
                       elf_name, dw2_regions[is < 0 || is >= DW2_REGIONS ? 1 : is].title,
                       dw2_regions[host_region].title, image_name());
        reg = (int *)img_symbol("dw2_image_pal");
        host_pal = reg && *reg;
        host_log("release: %s, %s ticks a second", dw2_regions[host_region].title, host_pal ? "50" : "60");
        find_languages();
    }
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
        host_api.carry = host_carry;
        host_api.rumble = input_rumble;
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
