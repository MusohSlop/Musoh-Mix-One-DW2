/* Windows startup, crash reporting and game files.
   host_first identifies the disc and selects its release before any game
   constructors run. The unified x64 build does that inside dw2.exe. The
   older single-release builds can start a sibling executable instead.
   main owns the window, Vulkan, input and audio. The game has its own thread.
   All disc files are read at runtime from the user's own images. */
#include "host.h"
#include <stdio.h>
#include <stdarg.h>

haddr img_lo, img_hi, img_text_lo, img_text_hi;   /* the program's image, and its code (.text) */
char host_dir[MAX_PATH];
volatile LONG host_resume;         /* the previous game handles errors until the new Options page is ready */
extern IMAGE_DOS_HEADER __ImageBase;
HMODULE host_module = (HMODULE)&__ImageBase;

/* the port's and the game's names (they are compiled without MinGW's leading underscore: pc_win.py) */
extern dw2_host_api *dw2_host_slot __asm__("dw2_host");             /* port/src/services.c */
extern int dw2_image_region_v __asm__("dw2_image_region");          /* port/src/cdvd.c: the release this is */
extern int dw2_image_pal_v __asm__("dw2_image_pal");
#ifdef DW2_UNIFIED
extern int dw2_select_region(int region);
#endif
#ifdef _WIN64      /* (no leading underscore on x86-64: the game's main is renamed apart from this program's own, pc_win.py) */
extern int dw2_game_main(int argc, char **argv, char **envp) __asm__("dw2_game_main");
#else
extern int dw2_game_main(int argc, char **argv, char **envp) __asm__("main");
#endif

/* ---------------------------------------------------------------- log */

static HANDLE log_file = INVALID_HANDLE_VALUE;
static CRITICAL_SECTION log_lock;
static int log_console;
#ifdef _WIN64
/* (64-bit: the C runtime allocates before host_first (crtexe.c duplicate_ppstrings), the port's malloc lays out
   its arena then (heap.c heap_arena) and mmap logs it: the lock is made by whichever comes first) */
static void log_lock_init(void)
{
    static volatile LONG init;
    if (InterlockedCompareExchange(&init, 1, 0) == 0) {
        InitializeCriticalSection(&log_lock);
        init = 2;
    }
    while (init != 2)
        Sleep(0);
}
#endif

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
    char buf[7 + 1024] = "[host] ";
    int n;
    va_list ap;
    va_start(ap, fmt);
    n = vsnprintf(buf + 7, sizeof buf - 7, fmt, ap);
    va_end(ap);
    if (n < 0) n = 0;
    if (n > (int)sizeof buf - 8) n = sizeof buf - 8;
    buf[7 + n] = '\n';
#ifdef _WIN64
    log_lock_init();
#endif
    EnterCriticalSection(&log_lock);
    host_log_write(buf, 8 + (unsigned int)n);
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
    /* A second modal error in the hidden child would delay recovery in
       the original window. Unattended tests also need startup errors in the log. */
    if (!host_resume && !GetEnvironmentVariableA("DW2_NOCRASHBOX", 0, 0))
        MessageBoxA(0, all, "Dynasty Warriors 2", MB_OK | MB_ICONERROR);
    ExitProcess(9);
}

/* A slow language change can time out while its child still holds the log.
   Both processes append during the handoff so the original game can report
   recovery immediately. A normal launch still starts with an empty file. */
static HANDLE open_run_log(int continuing)
{
    char path[MAX_PATH + 16];
    snprintf(path, sizeof path, "%sdw2.log", host_dir);
    if (continuing)
        return CreateFileA(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    return CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
}

static void log_open(void)
{
    char path[MAX_PATH + 16];
#ifdef _WIN64
    log_lock_init();
#else
    InitializeCriticalSection(&log_lock);
#endif
    log_file = open_run_log(GetEnvironmentVariableA("DW2_RESUME", 0, 0) != 0);
    /* started from a terminal: also write there */
    if (AttachConsole(ATTACH_PARENT_PROCESS) || GetEnvironmentVariableA("DW2_CONSOLE", path, 4)) {
        if (!GetStdHandle(STD_ERROR_HANDLE) || GetStdHandle(STD_ERROR_HANDLE) == INVALID_HANDLE_VALUE)
            AllocConsole();
        log_console = 1;
    }
}

void host_exit(int code)
{
    host_log("exit %d", code);
    input_rumble_off();
#ifdef _WIN64
    if (!code) {
        void vk_finish_screenshot(void);
        vk_finish_screenshot();
    }
#endif
    if (code == 4 || code == 5 || code == 134)   /* the game's crash report, a failed port buffer, abort() */
        host_crash_log(0, 1);
    if (log_file != INVALID_HANDLE_VALUE)
        FlushFileBuffers(log_file);
    TerminateProcess(GetCurrentProcess(), (UINT)code);
    for (;;) ;
}

/* ---------------------------------------------------------------- the program's own symbols

   The executable keeps its COFF symbol table (build.sh does not strip it): the names of the game's, the port's and
   the host's functions and data, for backtraces, the crash log, the profiler and DW2_PEEK / DW2_POKE (port/src/
   platform.c dlsym, posix.c). It is read from the file once, when first needed, and moved to where Windows put the
   image (address randomisation). */
typedef struct { haddr addr; const char *name; u8 global, func; u16 dup; } img_sym;
static img_sym *syms;                /* by address */
static u32 nsyms;
static volatile LONG syms_state;     /* 0 not read, 1 reading, 2 ready */

/* name tables (open addressing, a fixed size): how often a local name came before (two units may each have a
   static of one name; the k-th of them in one program is the k-th in the other, both linked in one order), and the
   Linux program's symbols by name and that count (dw2_win_canon) */
typedef struct { const char *name; u32 dup, value; } name_slot;
typedef struct { name_slot *s; u32 mask; } name_table;

static void table_make(name_table *t, u32 n)
{
    u32 cap = 1024;
    while (cap < 2 * n)
        cap *= 2;
    t->s = (name_slot *)VirtualAlloc(0, cap * sizeof *t->s, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    t->mask = t->s ? cap - 1 : 0;
}

static name_slot *table_slot(name_table *t, const char *name, u32 dup)
{
    u32 h = 2166136261u ^ dup;
    const char *p;
    if (!t->s)
        return 0;
    for (p = name; *p; p++)
        h = (h ^ (u8)*p) * 16777619u;
    for (h &= t->mask; t->s[h].name; h = (h + 1) & t->mask)
        if (t->s[h].dup == dup && !strcmp(t->s[h].name, name))
            return &t->s[h];
    return &t->s[h];                         /* (empty: the caller fills it) */
}

/* how many times the name came before; counts this one */
static u32 table_count(name_table *t, const char *name)
{
    name_slot *s = table_slot(t, name, 0xffffffffu);
    if (!s)
        return 0;
    if (!s->name) {
        s->name = name;
        s->dup = 0xffffffffu;
    }
    return s->value++;
}

static name_table local_count;
#define name_count(name) table_count(&local_count, (name))

static int cmp_sym(const void *a, const void *b)
{
    haddr x = ((const img_sym *)a)->addr, y = ((const img_sym *)b)->addr;
    return x < y ? -1 : x > y;
}

static void image_ranges(void)
{
    const u8 *base = (const u8 *)GetModuleHandleA(0);
    const IMAGE_NT_HEADERS *nt = (const IMAGE_NT_HEADERS *)(base + ((const IMAGE_DOS_HEADER *)base)->e_lfanew);
    const IMAGE_SECTION_HEADER *sh = IMAGE_FIRST_SECTION(nt);
    int k;
    img_lo = (haddr)base;
    img_hi = img_lo + nt->OptionalHeader.SizeOfImage;
    for (k = 0; k < nt->FileHeader.NumberOfSections; k++)
        if (!memcmp(sh[k].Name, ".text", 6)) {
            img_text_lo = img_lo + sh[k].VirtualAddress;
            img_text_hi = img_text_lo + sh[k].Misc.VirtualSize;
        }
}

static void read_symbols(void)
{
    char path[MAX_PATH];
    const u8 *base = (const u8 *)GetModuleHandleA(0);
    const IMAGE_NT_HEADERS32 *nt = (const IMAGE_NT_HEADERS32 *)(base + ((const IMAGE_DOS_HEADER *)base)->e_lfanew);
    const IMAGE_SECTION_HEADER *sh = IMAGE_FIRST_SECTION(nt);
    u32 symptr = nt->FileHeader.PointerToSymbolTable, n = nt->FileHeader.NumberOfSymbols, i, size;
    DWORD got;
    u8 *t;
    const char *strtab;
    HANDLE f;
    if (!symptr || !n)
        return;
    GetModuleFileNameA(0, path, sizeof path);
    f = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, 0, OPEN_EXISTING, 0, 0);
    if (f == INVALID_HANDLE_VALUE)
        return;
    size = GetFileSize(f, 0);
    if (size == INVALID_FILE_SIZE || size <= symptr || size - symptr < n * 18 + 4) {
        CloseHandle(f);
        return;
    }
    t = (u8 *)VirtualAlloc(0, size - symptr + 1, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!t || SetFilePointer(f, (LONG)symptr, 0, FILE_BEGIN) == INVALID_SET_FILE_POINTER ||
        !ReadFile(f, t, size - symptr, &got, 0) || got != size - symptr) {
        CloseHandle(f);
        return;
    }
    CloseHandle(f);
    strtab = (const char *)t + n * 18;
    syms = (img_sym *)VirtualAlloc(0, n * sizeof *syms + 16, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!syms)
        return;
    table_make(&local_count, n);
    for (i = 0; i < n; i += 1 + t[i * 18 + 17]) {
        const u8 *e = t + i * 18;
        short sec = *(const short *)(e + 12);
        u16 type = *(const u16 *)(e + 14);
        u8 scl = e[16];
        char *name;
        if (sec <= 0 || sec > nt->FileHeader.NumberOfSections || (scl != 2 && scl != 3))
            continue;
        if (*(const u32 *)e == 0) {
            name = (char *)strtab + *(const u32 *)(e + 4);
        } else {                                    /* a short name, in place: end it (the aux words follow) */
            static char shorts[1 << 20];
            static u32 used;
            if (used + 9 > sizeof shorts)
                continue;
            name = shorts + used;
            memcpy(name, e, 8);
            name[8] = 0;
            used += (u32)strlen(name) + 1;
        }
        if (name[0] == '.' || (scl == 3 && name[0] == 'L' && name[1] >= 'A' && name[1] <= 'Z'))
            continue;                               /* sections, the assembler's own labels */
        syms[nsyms].addr = img_lo + sh[sec - 1].VirtualAddress + *(const u32 *)(e + 8);
        syms[nsyms].name = name;
        syms[nsyms].global = scl == 2;
        syms[nsyms].func = (type & 0x30) == 0x20;
        syms[nsyms].dup = scl == 2 ? 0 : (u16)(name_count(name) + 1);   /* (a local: 1 for the first of its name) */
        nsyms++;
    }
    qsort(syms, nsyms, sizeof *syms, cmp_sym);
}

static int symbols_ready(void)
{
    if (syms_state == 2)
        return 1;
    if (InterlockedCompareExchange(&syms_state, 1, 0) == 0) {
        read_symbols();
        syms_state = 2;
        return 1;
    }
    while (syms_state != 2)
        Sleep(1);
    return 1;
}

void *img_symbol(const char *name)
{
    u32 i;
    symbols_ready();
    for (i = 0; i < nsyms; i++)
        if (syms[i].global && !strcmp(syms[i].name, name))
            return (void *)syms[i].addr;
    for (i = 0; i < nsyms; i++)      /* a local one if no global has the name */
        if (!strcmp(syms[i].name, name))
            return (void *)syms[i].addr;
    return 0;
}

/* Find the last symbol starting at or before this address. The digest
   already checks its mapped ranges. Other callers check the image or
   code range first so Windows addresses cannot alias the last symbol. */
static const img_sym *sym_at(haddr addr)
{
    u32 lo = 0, hi;
    symbols_ready();
    hi = nsyms;
    if (!nsyms || addr < syms[0].addr)
        return 0;
    while (hi - lo > 1) {
        u32 mid = lo + (hi - lo) / 2;
        if (syms[mid].addr <= addr) lo = mid; else hi = mid;
    }
    return &syms[lo];
}

const char *img_symbol_at(haddr addr, u32 *offset)
{
    const img_sym *symbol = addr >= img_lo && addr < img_hi ? sym_at(addr) : 0;
    if (!symbol)
        return 0;
    *offset = (u32)(addr - symbol->addr);
    return symbol->name;
}

/* ---------------------------------------------------------------- the tick digest's canonical words

   port/src/heap.c dw2_canon_word hashes a pointer of the game's state as the Linux program has it: into the heap as
   the offset from the heap's start plus where the heap began in the PS2 window build of that program, into its
   data or code as that address in the window build's layout. This program's data and code lie otherwise, so a word
   that points into them is taken as the object it points into (the symbol and the offset) and given the address
   that object has in the Linux program: DW2_DIGESTMAP names a file of the Linux program's symbols (`nm -p`, in its
   symbol table's order: tools/pc_port/win_ab.sh). Then the digest of a lockstep run is the Linux program's, tick for
   tick, where the game did the same. Without the file the heap's offsets are this program's own and data and code
   pointers stay as they are: such digests compare only with this program's. */
/* a whole file, with a byte to spare after it; 0 if it cannot be read */
static u8 *read_file_opt(const char *path, u32 *size)
{
    HANDLE f = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    DWORD n, got;
    u8 *p;
    if (f == INVALID_HANDLE_VALUE)
        return 0;
    n = GetFileSize(f, 0);
    p = n == INVALID_FILE_SIZE ? 0 : (u8 *)VirtualAlloc(0, n + 16, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!p || !ReadFile(f, p, n, &got, 0) || got != n) {
        if (p)
            VirtualFree(p, 0, MEM_RELEASE);
        CloseHandle(f);
        return 0;
    }
    CloseHandle(f);
    *size = n;
    return p;
}

extern char win_data_start[] __asm__("__dw2_data_start"), win_end[] __asm__("_end");
extern char win_code_start[] __asm__("__dw2_code_start"), win_code_end[] __asm__("__dw2_code_end");
static name_table linux_syms;
static u32 linux_heap_canon, linux_ready;

static void linux_map(void)
{
    char path[MAX_PATH];
    u32 size, at, n = 0, exec = 0, end = 0, dstart = 0, cstart = 0, cend = 0, k;
    u8 *text;
    name_table cnt;
    linux_ready = 1;
    if (!GetEnvironmentVariableA("DW2_DIGESTMAP", path, sizeof path) || !(text = read_file_opt(path, &size))) {
        linux_heap_canon = ((u32)(haddr)win_end - (u32)img_lo + 0x00200000u + 0xffffu) & ~0xffffu;
        host_log("digest: without DW2_DIGESTMAP (the Linux program's symbols), this program's own canonical words");
        return;
    }
    text[size] = 0;
    for (at = 0; at < size; at++)
        if (text[at] == '\n')
            n++;
    table_make(&linux_syms, n);
    table_make(&cnt, n);
    for (k = 0; k < 2; k++)                    /* first the ranges, then the names */
        for (at = 0; at < size;) {
            char *line = (char *)text + at, *nl = strchr(line, '\n'), *name;
            u32 addr;
            char type;
            if (!nl)
                nl = line + strlen(line);
            at = (u32)(nl - (char *)text) + 1;
            if (k == 0 && *nl == '\n')
                *nl = 0;
            if (line[0] == ' ' || strlen(line) < 12 || line[8] != ' ' || line[10] != ' ')
                continue;                      /* (an undefined name) */
            addr = strtoul(line, 0, 16);
            type = line[9];
            name = line + 11;
            if (k == 0) {
                if (!strcmp(name, "__executable_start")) exec = addr;
                else if (!strcmp(name, "_end")) end = addr;
                else if (!strcmp(name, "__dw2_data_start")) dstart = addr;
                else if (!strcmp(name, "__dw2_code_start")) cstart = addr;
                else if (!strcmp(name, "__dw2_code_end")) cend = addr;
                continue;
            }
            {
                u32 dup = (type >= 'a' && type <= 'z') ? table_count(&cnt, name) + 1 : 0;
                name_slot *s = table_slot(&linux_syms, name, dup);
                if (!s || s->name)
                    continue;
                if (addr - dstart < end - dstart)
                    s->value = addr - exec + 0x00200000u;
                else if (addr - cstart < cend - cstart)
                    s->value = addr - cstart + 0x13000000u;
                else
                    continue;
                s->name = name;
                s->dup = dup;
            }
        }
    linux_heap_canon = (end - exec + 0x00200000u + 0xffffu) & ~0xffffu;
    host_log("digest: the Linux program's canonical words (%s: heap at %08x)", path, linux_heap_canon);
    if (img_lo < 0x10000000u)               /* (Windows did not give the program its preferred place) */
        host_log("digest: the program lies low, at %08x: a number of the game there is taken for a pointer", (u32)img_lo);
}

int win_canon(u32 w, u32 lo, u32 hi, u32 *out) __asm__("dw2_win_canon");
int win_canon(u32 w, u32 lo, u32 hi, u32 *out)
{
    const img_sym *s;
    name_slot *l;
    if (!linux_ready)
        linux_map();
    if (w - lo < hi - lo) {
        *out = w - lo + linux_heap_canon;
        return 1;
    }
    if (!linux_syms.s || (w - (u32)(haddr)win_data_start >= (u32)(haddr)win_end - (u32)(haddr)win_data_start &&
                          w - (u32)(haddr)win_code_start >= (u32)(haddr)win_code_end - (u32)(haddr)win_code_start))
        return 0;
    s = sym_at(w);
    /* into the code: the game's state holds a function's start (a function pointer), never a place inside one; a
       word inside a function is a number of the game that falls in this image (0x6001xxxx, under Wine at the
       preferred base, in the soak's group_info) and is hashed as the number, as the Linux program hashes it */
    if (s && w - (u32)(haddr)win_code_start < (u32)(haddr)win_code_end - (u32)(haddr)win_code_start &&
        w != (u32)s->addr)
        return 0;
    l = s ? table_slot(&linux_syms, s->name, s->dup) : 0;
    if (!l || !l->name) {
        static int told;
        if (told++ < 20)
            host_log("digest: %08x (%s+%x) has no object of that name in the Linux program", w, s ? s->name : "?",
                     s ? (u32)(w - s->addr) : 0);
        return 0;
    }
    *out = l->value + (u32)(w - s->addr);
    return 1;
}

/* DW2_CANONTEST=in,out (a test of the above): the words of a digest dump (DW2_DIGESTDUMP) as this program hashes
   them, heap at 0xa4000000 as a digest run has it, into out; the program then ends */
static void canon_test(void)
{
    char spec[2 * MAX_PATH], *comma;
    u32 size, i, *w;
    u8 *in;
    HANDLE f;
    DWORD put;
    if (!GetEnvironmentVariableA("DW2_CANONTEST", spec, sizeof spec) || !(comma = strchr(spec, ',')))
        return;
    *comma = 0;
    if (!(in = read_file_opt(spec, &size)))
        host_fatal("DW2_CANONTEST: cannot read %s", spec);
    w = (u32 *)in;
    for (i = 0; i < size / 4; i++) {
        u32 c;
        if (win_canon(w[i], 0xa4000000u, 0xa4000000u + 0x01b112b0u, &c))
            w[i] = c;
    }
    f = CreateFileA(comma + 1, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    WriteFile(f, in, size & ~3u, &put, 0);
    CloseHandle(f);
    host_log("DW2_CANONTEST: %u words", size / 4);
    ExitProcess(0);
}

/* ---------------------------------------------------------------- the crash log's report

   The only handler the program installs (native plan section 15): an exception nothing handled, on any thread,
   is written to dw2.log as the Linux program writes a fault (port/src/runtime.c): what and where, the registers,
   the calls that led there by the frame pointers (game and port code keep them) and the code addresses on the
   stack, each named by the program's symbols; then the crash log file, and the program ends with code 4. */
int host_backtrace_from(const haddr *fp, void **buf, int n);
void host_symbol_line(haddr a, char *line, int size);
/* the registers of a context (the 64-bit program's: pc_link.py --m64) */
#ifdef _WIN64
#define CTX_IP(c) ((haddr)(c)->Rip)
#define CTX_SP(c) ((haddr)(c)->Rsp)
#define CTX_FP(c) ((haddr)(c)->Rbp)
#else
#define CTX_IP(c) ((haddr)(c)->Eip)
#define CTX_SP(c) ((haddr)(c)->Esp)
#define CTX_FP(c) ((haddr)(c)->Ebp)
#endif
extern HANDLE host_game_thread;

static LONG WINAPI crash_filter(EXCEPTION_POINTERS *x)
{
    static volatile LONG once;
    const EXCEPTION_RECORD *r = x->ExceptionRecord;
    const CONTEXT *c = x->ContextRecord;
    char line[300];
    void *frames[48];
    int n, i, m;
    if (InterlockedExchange(&once, 1)) {     /* a second fault while reporting the first */
        Sleep(10000);
        TerminateProcess(GetCurrentProcess(), 4);
    }
    host_crash_note("a fault (exception %08lx) in the program's code (the log below says where)",
                    (unsigned long)r->ExceptionCode);
    host_log("crash: exception %08lx at %p%s", (unsigned long)r->ExceptionCode, r->ExceptionAddress,
             GetCurrentThread() && GetCurrentThreadId() == GetThreadId(host_game_thread) ? " (the game thread)" : "");
    if ((r->ExceptionCode == EXCEPTION_ACCESS_VIOLATION || r->ExceptionCode == EXCEPTION_IN_PAGE_ERROR) &&
        r->NumberParameters >= 2)
        host_log("  %s address %p", r->ExceptionInformation[0] == 0 ? "reading" : r->ExceptionInformation[0] == 8 ?
                 "executing" : "writing", (void *)r->ExceptionInformation[1]);
#ifdef _WIN64
    host_log("  rax rcx rdx rbx rsi rdi rbp rsp %016llx %016llx %016llx %016llx %016llx %016llx %016llx %016llx",
             c->Rax, c->Rcx, c->Rdx, c->Rbx, c->Rsi, c->Rdi, c->Rbp, c->Rsp);
    host_log("  r8-r15 %016llx %016llx %016llx %016llx %016llx %016llx %016llx %016llx",
             c->R8, c->R9, c->R10, c->R11, c->R12, c->R13, c->R14, c->R15);
    host_log("  rip %016llx eflags %08lx", c->Rip, c->EFlags);
#else
    host_log("  eax ecx edx ebx esi edi ebp esp %08lx %08lx %08lx %08lx %08lx %08lx %08lx %08lx",
             c->Eax, c->Ecx, c->Edx, c->Ebx, c->Esi, c->Edi, c->Ebp, c->Esp);
    host_log("  eip %08lx eflags %08lx", c->Eip, c->EFlags);
#endif
    host_log("backtrace:");
    host_symbol_line(CTX_IP(c), line, sizeof line);
    host_log_write(line, (unsigned int)strlen(line));
    n = host_backtrace_from((const haddr *)CTX_FP(c), frames, 48);
    for (i = 0; i < n; i++) {
        host_symbol_line((haddr)frames[i], line, sizeof line);
        host_log_write(line, (unsigned int)strlen(line));
    }
    /* the frame chain stops at a bad call (through a null pointer): the code addresses on the stack instead */
    host_log("code addresses on the stack (newest first):");
    {
        const haddr *sp = (const haddr *)CTX_SP(c);
        MEMORY_BASIC_INFORMATION mi;
        int words = 0;
        if (VirtualQuery(sp, &mi, sizeof mi) && mi.State == MEM_COMMIT && !(mi.Protect & PAGE_GUARD))
            words = (int)(((haddr)mi.BaseAddress + mi.RegionSize - (haddr)sp) / sizeof *sp);
        for (i = 0, m = 0; i < words && i < 256 && m < 24; i++)
            if (sp[i] >= img_text_lo && sp[i] < img_text_hi) {
                host_symbol_line(sp[i], line, sizeof line);
                host_log_write(line, (unsigned int)strlen(line));
                m++;
            }
    }
    host_exit(4);
    return EXCEPTION_EXECUTE_HANDLER;
}

/* ---------------------------------------------------------------- the game thread */

static dw2_host_api host_api;
#ifdef _WIN64
static BOOL (WINAPI *wait_address)(volatile VOID *, PVOID, SIZE_T, DWORD);
static VOID (WINAPI *wake_address)(PVOID);
static void wait_word(volatile unsigned int *word, unsigned int expected)
{
    wait_address(word, &expected, sizeof expected, 1);
}
static void wake_word(volatile unsigned int *word) { wake_address((void *)word); }
static void setup_word_waits(void)
{
    HMODULE base = GetModuleHandleW(L"kernelbase.dll");
    char opt[4];
    if (!base || (GetEnvironmentVariableA("DW2_WORDWAIT", opt, sizeof opt) == 1 && opt[0] == '0'))
        return;
    wait_address = (void *)GetProcAddress(base, "WaitOnAddress");
    wake_address = (void *)GetProcAddress(base, "WakeByAddressSingle");
    if (wait_address && wake_address) {
        host_api.wait_word = wait_word;
        host_api.wake_word = wake_word;
        host_log("render: address waits for model jobs and drawing queue space");
    }
}
#endif
HANDLE host_game_thread;
static u32 main_mxcsr;
static u16 main_fcw;

/* The game's main on a thread of its own with a large stack (the Linux program runs it on the main thread's 8 MB),
   with the floating-point modes the port's constructors set on the first thread (port/src/runtime.c: the EE's
   rounding and flushing), as a Linux thread inherits them. */
static DWORD WINAPI game_thread(void *arg)
{
    static char *argv[2] = { "dw2", 0 };
    static char *envp[1] = { 0 };
    int ret;
    (void)arg;
    __asm__ volatile("ldmxcsr %0" : : "m"(main_mxcsr));
    __asm__ volatile("fldcw %0" : : "m"(main_fcw));
    host_started = 1;
    ret = dw2_game_main(1, argv, envp);
    host_log("the game's main returned %d", ret);
    host_exit(ret);
}

/* where the game thread is: its instruction and the return addresses of its frames */
static haddr game_where(haddr *chain, int max)
{
    CONTEXT c;
    haddr eip = 0;
    int k;
    for (k = 0; k < max; k++)
        chain[k] = 0;
    if (!host_game_thread || SuspendThread(host_game_thread) == (DWORD)-1)
        return 0;
    c.ContextFlags = CONTEXT_CONTROL;
    if (GetThreadContext(host_game_thread, &c)) {
        eip = CTX_IP(&c);
        host_backtrace_from((const haddr *)CTX_FP(&c), (void **)chain, max);
    }
    ResumeThread(host_game_thread);
    return eip;
}

/* every 5 s (DW2_HOSTSTATUS=1, or always until the first frame): vertical blanks, frames, and where the game
   thread is */
extern volatile LONG video_frames;

static DWORD WINAPI status_thread(void *arg)
{
    unsigned int (*vblanks)(void) = (unsigned int (*)(void))img_symbol("dw2_vblanks");
    const unsigned int *heap_top = (const unsigned int *)img_symbol("heap_top");
    const unsigned int *game_frames = (const unsigned int *)img_symbol("giFrameCnt");
    int always = GetEnvironmentVariableA("DW2_HOSTSTATUS", 0, 0) != 0;
    (void)arg;
    for (;;) {
        haddr eip;
        u32 off = 0;
        const char *s;
        Sleep(5000);
        if (!always && video_frames)
            continue;
        {
            haddr chain[8];
            char line[600];
            int k, n = 0;
            eip = game_where(chain, 8);
            s = img_symbol_at(eip, &off);
            host_log("status: game frames %u heap top %08x vblanks %u frames %ld game at %p %s+%x",
                     game_frames ? *game_frames : 0, heap_top ? *heap_top : 0, vblanks ? vblanks() : 0, video_frames,
                     (void *)eip, s ? s : "(Windows)", off);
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

/* DW2_HOSTPROFILE samples only this game's threads. Code addresses can
   share a stack with pointers to data. A global such as the draw queue
   cannot be the function that made a call into the driver. */
int host_port_threads(HANDLE *out, int max);
enum { PROFILE_THREADS = 17, PROFILE_BITS = 12, PROFILE_SLOTS = 1 << PROFILE_BITS, PROFILE_TOP = 14 };

typedef struct {
    const img_sym *function;
    u32 count;
    int caller;
} profile_slot;

typedef struct {
    HANDLE thread;
    double prior_cpu;
    long long started;
    u32 samples;
    profile_slot slot[PROFILE_SLOTS];
} thread_profile;

static const img_sym *profile_code(haddr pc)
{
    if (pc < img_text_lo || pc >= img_text_hi)
        return 0;
    const img_sym *symbol = sym_at(pc);
    return symbol && symbol->addr >= img_text_lo ? symbol : 0;
}

/* Outside the game's code, the nearest code address on the stack is
   a hint to the caller. Keep those samples separate from direct hits. */
static const img_sym *profile_caller(const haddr *stack)
{
    MEMORY_BASIC_INFORMATION page;
    if (!VirtualQuery(stack, &page, sizeof page) || page.State != MEM_COMMIT ||
        (page.Protect & (PAGE_GUARD | PAGE_NOACCESS)))
        return 0;
    haddr end = (haddr)page.BaseAddress + page.RegionSize;
    size_t words = (end - (haddr)stack) / sizeof *stack;
    for (size_t i = 0; i < words && i < 96; ++i) {
        const img_sym *symbol = profile_code(stack[i]);
        if (symbol)
            return symbol;
    }
    return 0;
}

static void sample_thread(thread_profile *profile)
{
    CONTEXT context;
    if (SuspendThread(profile->thread) == (DWORD)-1)
        return;
    context.ContextFlags = CONTEXT_CONTROL;
    if (!GetThreadContext(profile->thread, &context)) {
        ResumeThread(profile->thread);
        return;
    }
    const img_sym *function = profile_code(CTX_IP(&context));
    int caller = !function;
    if (caller)
        function = profile_caller((const haddr *)CTX_SP(&context));
    ResumeThread(profile->thread);

    u32 index = ((u32)(haddr)function * 2654435761u) >> (32 - PROFILE_BITS);
    for (u32 step = 0; step < 64; ++step) {
        profile_slot *slot = &profile->slot[(index + step) & (PROFILE_SLOTS - 1)];
        if (!slot->count || (slot->function == function && slot->caller == caller)) {
            slot->function = function;
            slot->caller = caller;
            ++slot->count;
            ++profile->samples;
            return;
        }
    }
}

static double thread_cpu_seconds(HANDLE thread)
{
    FILETIME created, exited, kernel, user;
    if (!GetThreadTimes(thread, &created, &exited, &kernel, &user))
        return -1;
    return (host_time_count(kernel) + host_time_count(user)) / 1e7;
}

static void report_thread(thread_profile *profile, int index)
{
    long long now = host_now_us();
    double elapsed = (now - profile->started) / 1e6;
    double cpu = thread_cpu_seconds(profile->thread);
    const char *kind = index ? "port" : "game";
    if (cpu >= 0 && profile->prior_cpu >= 0)
        host_log("profile: thread %d (%s), %u samples, CPU %.2f s in %.2f s, %.1f s in all",
                 index, kind, profile->samples, cpu - profile->prior_cpu, elapsed, cpu);
    else
        host_log("profile: thread %d (%s), %u samples in %.2f s, CPU time unavailable",
                 index, kind, profile->samples, elapsed);
    profile->started = now;
    profile->prior_cpu = cpu;
    for (int row = 0; row < PROFILE_TOP; ++row) {
        profile_slot *best = profile->slot;
        for (int k = 1; k < PROFILE_SLOTS; ++k)
            if (profile->slot[k].count > best->count)
                best = &profile->slot[k];
        if (!best->count)
            break;
        const char *name = best->function ? best->function->name : "(host or system)";
        const char *prefix = best->caller && best->function ? "host or system, called from " : "";
        host_log("  %5.1f%%  %s%s", 100.0 * best->count / profile->samples, prefix, name);
        best->count = 0;
    }
    memset(profile->slot, 0, sizeof profile->slot);
    profile->samples = 0;
}

static DWORD WINAPI profile_thread(void *arg)
{
    HANDLE threads[PROFILE_THREADS];
    thread_profile *profiles = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, PROFILE_THREADS * sizeof *profiles);
    (void)arg;
    if (!profiles) {
        host_log("profile: could not allocate sample tables");
        return 0;
    }
    /* Load the symbols before pausing any thread that might own the heap.
       Sleep(1) does not guarantee 1,000 samples per second under load. */
    symbols_ready();
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
    long long next = host_now_us() + 10000000;
    for (;;) {
        Sleep(1);
        threads[0] = host_game_thread;
        int n = 1 + host_port_threads(threads + 1, PROFILE_THREADS - 1);
        for (int t = 0; t < n; ++t) {
            thread_profile *p = &profiles[t];
            if (!threads[t])
                continue;
            if (threads[t] != p->thread) {
                if (p->thread)
                    memset(p, 0, sizeof *p);
                p->thread = threads[t];
                p->started = host_now_us();
                p->prior_cpu = thread_cpu_seconds(p->thread);
            }
            sample_thread(p);
        }
        long long now = host_now_us();
        if (now < next)
            continue;
        next = now + 10000000;
        for (int t = 0; t < n; ++t)
            if (profiles[t].samples)
                report_thread(&profiles[t], t);
    }
}

/* ---------------------------------------------------------------- the game files: which release, which disc

   The launcher and the game share the folder and boot-file lookup. The
   game= preference (or DW2_GAME) chooses between available discs. */
#include "disc_id.h"

int host_region = -1;                    /* index into dw2_regions: the release that runs */
static int files_from_scan, mod_from_scan;
int host_pal;                            /* the image keeps PAL timing: 50 ticks a second (dw2_image_pal) */
char host_game_pref[8] = "auto";         /* game= in dw2.ini (video.c writes it back) */
/* The folder the discs are looked for in (it and the folders in it): gamefiles= in dw2.ini names one (a full path,
   or one from the program's folder); without it "game files" beside the program, or "gamefiles" as it was first
   called. host_gamefiles_dir ends with a backslash. */
char host_gamefiles_pref[MAX_PATH];      /* gamefiles= as dw2.ini has it (video.c writes it back) */
char host_gamefiles_dir[MAX_PATH + 8];

static DiscFiles discs;

/* An insufficient buffer returns the required size, not a usable path. */
static int read_disc_override(const char *name, char *value, DWORD capacity)
{
    DWORD length = GetEnvironmentVariableA(name, value, capacity);
    if (length >= capacity)
        host_fatal("%s is too long.", name);
    return length != 0;
}

static u8 *read_file(const char *path, u32 *size)
{
    return read_file_opt(path, size);
}

/* game= from dw2.ini, before the settings proper are read (video.c): the release is chosen first of all */
static void read_game_pref(void)
{
    char path[MAX_PATH + 16], *p;
    u32 size;
    u8 *text;
    int env = read_disc_override("DW2_GAME", path, sizeof host_game_pref);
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
    int k, r, n = 0;
    read_game_pref();
    if (!disc_folder(host_gamefiles_dir, sizeof host_gamefiles_dir, host_dir, host_gamefiles_pref))
        host_fatal("The game files folder path is too long.");
    if (read_disc_override("DW2_GAMEFILES", path, sizeof path)) {
        files_from_scan = 0;
        host_region = image_region(path);
        if (host_region < 0)
            host_fatal("%s\n\nis not a disc image of Dynasty Warriors 2 (the data track as a .bin with 2352-byte "
                       "sectors, or an .iso).", path);
        host_log("game files: %s", path);
        return;
    }
    host_log("game files folder: %s", host_gamefiles_dir);
    scan_discs(&discs, host_gamefiles_dir);
    have[0] = 0;
    for (k = 0; k < DW2_REGIONS; k++) {
        r = order[k];
        if (!discs.game[r][0])
            continue;
        host_log("found %s: %s", dw2_regions[r].title, discs.game[r]);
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
    if (!SetEnvironmentVariableA("DW2_GAMEFILES", discs.game[host_region]))
        host_fatal("Could not set the disc image path for %s.", dw2_regions[host_region].title);
    host_log("game files: %s", discs.game[host_region]);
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
    if (!read_disc_override("DW2_MODFILES", path, sizeof path)) {
        /* DW2_GAMEFILES pins one disc. There was no folder scan from
           which to infer a missing patch or a second voice disc. */
        if (!files_from_scan)
            return;
        if (!discs.undub[0]) {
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
        if (!SetEnvironmentVariableA("DW2_MODFILES", discs.undub))
            host_fatal("Could not set the optional voice disc path.");
        mod_from_scan = 1;
        lstrcpynA(path, discs.undub, sizeof path);
    }
    host_mod_present = 1;
    host_log("mod disc: %s", path);
}

/* Changing the text language restarts the same unified program. */
static void program_of(int region, char *path, int size)
{
#ifdef DW2_UNIFIED
    DWORD length = GetModuleFileNameA(0, path, size);
    (void)region;
    if (!length || length >= (DWORD)size)
        host_fatal("Cannot resolve the game executable path.");
#else
    snprintf(path, size, "%sdw2-%s.exe", host_dir, dw2_regions[region < 0 || region >= DW2_REGIONS ? 1 : region].key);
#endif
}

#ifndef DW2_UNIFIED
/* The disc found is another release's: that release's program runs in this one's place, with the same environment
   and command line (as the Linux program executes the other, host_linux.c become). This one waits for it and ends
   with its exit code, so whoever started this one sees the game end. */
static void become(int region)
{
    char exe[MAX_PATH + 32];
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    DWORD code = 9;
    program_of(region, exe, sizeof exe);
    if (GetFileAttributesA(exe) == INVALID_FILE_ATTRIBUTES)
        host_fatal("This is the program of %s, but the disc found is %s.\n\nThis copy of the port has no %s for it.",
                   dw2_regions[dw2_image_region_v].title, dw2_regions[region].title, exe + lstrlenA(host_dir));
    host_log("the disc is %s: %s runs in this program's place", dw2_regions[region].title, exe + lstrlenA(host_dir));
    if (files_from_scan)
        SetEnvironmentVariableA("DW2_GAMEFILES", 0);    /* (it looks at the game files itself, as this one did) */
    if (log_file != INVALID_HANDLE_VALUE) {
        CloseHandle(log_file);                          /* (the other program writes dw2.log) */
        log_file = INVALID_HANDLE_VALUE;
    }
    memset(&si, 0, sizeof si);
    si.cb = sizeof si;
    if (!CreateProcessA(exe, GetCommandLineA(), 0, 0, TRUE, 0, 0, host_dir, &si, &pi)) {
        log_open();
        host_fatal("%s could not be started (error %lu).", exe, GetLastError());
    }
    AllowSetForegroundWindow(pi.dwProcessId);
    WaitForSingleObject(pi.hProcess, INFINITE);
    GetExitCodeProcess(pi.hProcess, &code);
    ExitProcess(code);
}
#endif

/* ---------------------------------------------------------------- languages

   The TEXT row lists the available releases. Saving a different choice restarts the game (host_restart).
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

static void find_languages(void)
{
    static const int order[DW2_REGIONS] = { 1, 2, 3, 4, 0 };
    char name[32], val[MAX_PATH + 80];
    int k, r, i, family = host_region != 0;
    host_text_choice = host_region;
    host_text_have = 1u << host_region;
    snprintf(host_voice[0].key, sizeof host_voice[0].key, "disc");
    host_voice[0].lang = dw2_voice_language(host_region);
    host_voice_count = 1;
    for (k = 0; k < DW2_REGIONS; k++) {
        r = order[k];
        if (r == host_region || !discs.game[r][0])
            continue;
#ifdef DW2_UNIFIED
        host_text_have |= 1u << r;
#else
        program_of(r, val, sizeof val);
        if (GetFileAttributesA(val) != INVALID_FILE_ATTRIBUTES)
            host_text_have |= 1u << r;
#endif
        if ((r != 0) != family)
            continue;                                       /* (its banks are laid out for the other game) */
        if (dw2_voice_language(r) >= 3)
            continue;                                       /* (French, German: not offered) */
        for (i = 0; i < host_voice_count && host_voice[i].lang != dw2_voice_language(r); i++)
            ;
        if (i < host_voice_count)
            continue;
        snprintf(host_voice[host_voice_count].key, sizeof host_voice[0].key, "%s", dw2_regions[r].key);
        host_voice[host_voice_count].lang = dw2_voice_language(r);
        lstrcpynA(host_voice[host_voice_count].path, discs.game[r], sizeof host_voice[0].path);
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
                if (host_voice[k].lang == dw2_voice_language(i))
                    return k;
        }
    return host_voice_default;
}

/* Changing text languages restarts the program. The old window remains
   available until the child reaches the options page. */
#include "language_change.h"
static LanguageChange change;
static char resume_event[64];
static DWORD resume_t0;
HWND host_resume_window;

int host_carry(int op, int slot, void *data, int size)
{
    return carry_copy(&change.game, op, slot, data, size);
}

/* Only the new process clears settings derived from the previous scan.
   A failed launch leaves the original game and its environment intact. */
static void resume_begin(void)
{
    DWORD size = GetEnvironmentVariableA("DW2_RESUME", resume_event, sizeof resume_event);
    if (!size)
        return;
    SetEnvironmentVariableA("DW2_RESUME", 0);
    if (size >= sizeof resume_event || !read_language_change(resume_event, &change)) {
        host_log("the language change is no longer available");
        ExitProcess(1);
    }
    host_resume = 1;
    resume_t0 = GetTickCount();
    host_resume_window = change.previous;
    SetEnvironmentVariableA("DW2_GAMEFILES", 0);
    SetEnvironmentVariableA("DW2_GAME", dw2_regions[change.to].key);
    SetEnvironmentVariableA("DW2_PAD", 0);
    SetEnvironmentVariableA("DW2_STICKS", 0);
    if (change.reset_mod)
        SetEnvironmentVariableA("DW2_MODFILES", 0);
    /* find_languages replaces the voice list and count for this release. */
}

/* the option screen of this run is up (DW2_OPT_RESUME set to 0), or it took too long: the window, and the run
   before can go */
void host_resume_done(void)
{
    void video_show_window(void);
    HANDLE ev;
    /* The options thread and the window timer can both signal readiness. */
    if (!InterlockedExchange(&host_resume, 0))
        return;
    ev = OpenEventA(EVENT_MODIFY_STATE, FALSE, resume_event);
    if (!ev) {
        host_log("the previous game cancelled the language change");
        ExitProcess(1);
    }
    host_log("carried on from the run before, %lu ms after this one started", (unsigned long)(GetTickCount() - resume_t0));
    video_show_window();
    SetEvent(ev);
    CloseHandle(ev);
}

static void restart_log(int reopen)
{
    EnterCriticalSection(&log_lock);
    if (reopen)
        log_file = open_run_log(1);
    else if (log_file != INVALID_HANDLE_VALUE) {
        CloseHandle(log_file);
        log_file = INVALID_HANDLE_VALUE;
    }
    LeaveCriticalSection(&log_lock);
}

/* Return to the current game if launch fails or the child exits before
   the handoff. A live child can also show its window via its own timer. */
void host_restart(void)
{
    char exe[MAX_PATH], event_name[64];
    STARTUPINFOA si = { sizeof si };
    PROCESS_INFORMATION pi;
    HANDLE ready, state, both[2];
    DWORD result;
    HWND video_window(void);
    void audio_suspend(int);
    if (!files_from_scan || (unsigned)host_text_choice >= DW2_REGIONS)
        return;
    program_of(host_text_choice, exe, sizeof exe);
    host_log("starting again as %s", dw2_regions[host_text_choice].title);
    snprintf(event_name, sizeof event_name, "Local\\dw2-resume-%lu-%lu",
             (unsigned long)GetCurrentProcessId(), (unsigned long)GetTickCount());
    ready = CreateEventA(0, TRUE, FALSE, event_name);
    if (!ready)
        return;
    change.length = sizeof change;
    change.from = host_region;
    change.to = host_text_choice;
    change.previous = video_window();
    change.reset_mod = mod_from_scan;
    state = share_language_change(event_name, &change);
    if (!state || !SetEnvironmentVariableA("DW2_RESUME", event_name)) {
        if (state) CloseHandle(state);
        CloseHandle(ready);
        return;
    }
    restart_log(0);
    if (CreateProcessA(exe, 0, 0, 0, FALSE, 0, 0, host_dir, &si, &pi)) {
        SetEnvironmentVariableA("DW2_RESUME", 0);
        AllowSetForegroundWindow(pi.dwProcessId);
        audio_suspend(1);
        both[0] = ready;
        both[1] = pi.hProcess;
        result = WaitForMultipleObjects(2, both, FALSE, 20000);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        if (result == WAIT_OBJECT_0)
            ExitProcess(0);
        /* A stalled child must not take the current session down with it.
           Closing the event also cancels a late request to show its window. */
        CloseHandle(ready);
        CloseHandle(state);
        audio_suspend(0);
        restart_log(1);
        host_log("language change did not complete (wait status %lu)", (unsigned long)result);
        return;
    } else {
        DWORD error = GetLastError();
        SetEnvironmentVariableA("DW2_RESUME", 0);
        restart_log(1);
        host_log("could not start %s (error %lu)", exe, (unsigned long)error);
    }
    CloseHandle(state);
    CloseHandle(ready);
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

/* ---------------------------------------------------------------- the start

   First of all, before the port's own start-up (its constructors have the numbers 101 and up, and they read the
   disc): the folder, the log, the crash filter, the disc and with it the release to initialize. */
__attribute__((constructor(100))) static void host_first(void)
{
    char *slash;
#ifdef _WIN64
    extern void dw2_heap_renumber(void);
    dw2_heap_renumber();      /* (the game's allocations numbered as the Linux programs number them: heap.c) */
#endif
    GetModuleFileNameA(0, host_dir, sizeof host_dir);
    slash = strrchr(host_dir, '\\');
    if (slash) slash[1] = 0; else host_dir[0] = 0;
    SetCurrentDirectoryA(host_dir);
    log_open();
    image_ranges();
    host_log("the program: %p-%p", (void *)img_lo, (void *)img_hi);
    SetUnhandledExceptionFilter(crash_filter);
    canon_test();
    resume_begin();
    find_game_files();
    if (host_resume && host_region != change.to) {
        host_log("the disc for %s is no longer available", dw2_regions[change.to].key);
        ExitProcess(1);
    }
#ifdef DW2_UNIFIED
    if (!dw2_select_region(host_region))
        host_fatal("Cannot initialize the game for release %d.", host_region);
    host_log("shared game: selected %s (%s)", dw2_regions[host_region].key, dw2_regions[host_region].exe);
#else
    if (host_region != dw2_image_region_v)
        become(host_region);
#endif
    find_saves();
    find_mod_files();
    host_pal = dw2_image_pal_v;
    host_log("release: %s, %s ticks a second", dw2_regions[host_region].title, host_pal ? "50" : "60");
    find_languages();
}

/* ... and after the constructors: the window, the renderer, the pad and the sound for the game, and its thread */
int main(int argc, char **argv)
{
    DWORD tid;
    HANDLE th;
    (void)argc; (void)argv;
    host_api.version = DW2_HOST_API_VERSION;
#ifdef _WIN64
    setup_word_waits();
#endif
    host_api.present = video_present;
    host_api.pad = input_pad;
    host_api.audio_start = audio_start;
    {
        int video_setting(int which);
        void video_set_setting(int which, int value);
        int input_bind(int op, int button, char *text, int size);
        int input_prompt(int button, char *text, int size);
        host_api.setting = video_setting;
        host_api.set_setting = video_set_setting;
        host_api.bind = input_bind;
        host_api.prompt = input_prompt;
        host_api.carry = host_carry;
        host_api.rumble = input_rumble;
    }
    video_init();
    {
        const dw2_gpu_api *video_gpu(void);
        host_api.gpu = video_gpu();
    }
    input_init();
    audio_init();
    dw2_host_slot = &host_api;
    __asm__ volatile("stmxcsr %0" : "=m"(main_mxcsr));
    __asm__ volatile("fnstcw %0" : "=m"(main_fcw));
    th = CreateThread(0, 16u << 20, game_thread, 0, CREATE_SUSPENDED | STACK_SIZE_PARAM_IS_A_RESERVATION, &tid);
    if (!th)
        host_fatal("cannot start the game thread (error %lu)", GetLastError());
    host_game_thread = th;
    CreateThread(0, 64 << 10, status_thread, 0, 0, 0);
    if (GetEnvironmentVariableA("DW2_HOSTPROFILE", 0, 0))
        CreateThread(0, 64 << 10, profile_thread, 0, 0, 0);
    host_log("the host is up, the game starts");
    ResumeThread(th);
    video_run();
}

