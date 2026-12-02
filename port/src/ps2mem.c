/* port/src/ps2mem.c: the PS2 address space inside the 32-bit PC process (PC build only).

   Game code uses fixed PS2 addresses directly: packet buffers in main RAM (0x100000 ...), the uncached
   mirrors of RAM (address | 0x20000000 and | 0x30000000, also for its own globals: gDBuff | 0x20000000), EE
   hardware registers (timers 0x10000000, DMA 0x10008000, INTC 0x1000f000), VU memory (0x11000000), GS
   privileged registers (0x12000000) and the scratchpad (0x70000000).

   * Main RAM is one shared memory object of 32 MB, mapped at 0x00100000..0x02000000 and again at the two
     uncached mirrors, so a write through any alias is seen through the others.
   * The program's data is linked at 0x00200000 (tools/pc_port/pc_link.py), inside that window, as the PS2 program
     is; its code is outside it (0x13000000), so that the heap is as large as on the PS2. Before anything else
     runs, the loaded image is copied into the RAM object and every writable page of it is remapped in place from
     the object: the game's globals are then aliased at the mirrors too.
   * The heap (malloc, memalign, free, ... for the whole process) comes from the rest of the window, so heap
     objects alias the same way.
   * The register windows and the scratchpad are plain memory that the platform layer (platform.c) maintains.
   A 32-bit process on a 64-bit Linux kernel can map the whole 4 GB range except the lowest 64 KB. */
#include "ps2mem.h"

typedef unsigned int dw2_size_t;
void *mmap(void *addr, dw2_size_t len, int prot, int flags, int fd, long off);
int memfd_create(const char *name, unsigned int flags);
int ftruncate(int fd, long len);
long pwrite(int fd, const void *buf, dw2_size_t n, long off);
int open(const char *path, int flags, ...);
long read(int fd, void *buf, dw2_size_t n);
int close(int fd);
void dw2_log(const char *a, const char *b);
void _exit(int);

#define PROT_RW 3              /* PROT_READ | PROT_WRITE */
#define PROT_RWX 7
#define MAP_SHARED 0x01
#define MAP_PRIVATE 0x02
#define MAP_FIXED 0x10
#define MAP_ANONYMOUS 0x20

static int ram_fd = -1;
static unsigned int heap_lo, heap_hi;   /* the allocator's range inside the window */

static void map_fixed(unsigned int address, unsigned int size, int prot, int fd, long offset, const char *what)
{
    void *p = mmap((void *)address, size, prot, MAP_FIXED | (fd >= 0 ? MAP_SHARED : (MAP_PRIVATE | MAP_ANONYMOUS)), fd, offset);
    if (p != (void *)address) {
        dw2_log("cannot map the PS2 address range for ", what);
        _exit(5);
    }
}

static unsigned int hex(const char **s)
{
    unsigned int v = 0;
    for (;;) {
        char c = **s;
        if (c >= '0' && c <= '9') v = v * 16 + (unsigned int)(c - '0');
        else if (c >= 'a' && c <= 'f') v = v * 16 + (unsigned int)(c - 'a' + 10);
        else break;
        (*s)++;
    }
    return v;
}

/* The program's own mappings inside the RAM window, from /proc/self/maps. */
static int image_maps(unsigned int (*ranges)[3], int max)
{
    static char buf[16384];
    long n;
    int fd = open("/proc/self/maps", 0), count = 0;
    const char *p;
    if (fd < 0)
        return 0;
    n = read(fd, buf, sizeof buf - 1);
    close(fd);
    if (n <= 0)
        return 0;
    buf[n] = 0;
    for (p = buf; *p && count < max;) {
        unsigned int lo = hex(&p), hi;
        p++;
        hi = hex(&p);
        p++;
        if (lo >= DW2_RAM_BASE && hi <= DW2_RAM_SIZE) {
            ranges[count][0] = lo;
            ranges[count][1] = hi;
            ranges[count][2] = p[1] == 'w';
            count++;
        }
        while (*p && *p != '\n')
            p++;
        if (*p)
            p++;
    }
    return count;
}

/* The PS2 heap runs from the program's _end to the 64 KB stack under 0x1ff0000: 27.07 MB on the US disc, less on
   the European ones, whose programs are larger. A PC heap smaller than the release's own runs out where the PS2
   does not (large static buffers in port/ belong in dw2_big_alloc; the Linux host's data lies outside the
   window, port/host_linux/host.ld). */
#ifndef DW2_REGION
#define DW2_REGION 1
#endif
int snprintf(char *out, unsigned int size, const char *format, ...);
static void heap_check(void)
{
    static const unsigned int ps2_end[5] = { 0x00474914u, 0x004ced54u, 0x00501cd4u, 0x00510214u, 0x00511654u };  /* jp us eu fr de */
    unsigned int ps2 = 0x01fe0000u - ps2_end[DW2_REGION];
    if (heap_hi - heap_lo < ps2) {
        char line[64];
        snprintf(line, sizeof line, "%u KB, the PS2's is %u KB", (heap_hi - heap_lo) / 1024, ps2 / 1024);
        dw2_log("the heap is smaller than this release's on the PS2: ", line);
    }
}

#ifdef DW2_HOST_WINDOWS
/* The Windows host (port/host_windows) maps the RAM object at the window and both mirrors, the register windows
   and the scratchpad, and loads this image into the window, before any of the image's code runs. */
extern char _end[];
void dw2_ps2mem_init(void)
{
    if (heap_hi)
        return;
    heap_lo = ((unsigned int)_end + 0xffffu) & ~0xffffu;   /* (64 KB: a few KB more port data does not move the heap) */
    heap_hi = DW2_HEAP_TOP;
    heap_check();
}
#else
void dw2_ps2mem_init(void)
{
    unsigned int maps[32][3], image_lo = 0xffffffffu, image_hi = 0, cursor;
    int n, i;
    if (ram_fd >= 0)
        return;
    ram_fd = memfd_create("dw2-ps2-ram", 0);
    if (ram_fd < 0 || ftruncate(ram_fd, DW2_RAM_SIZE) != 0) {
        dw2_log("cannot create the PS2 main RAM object", 0);
        _exit(5);
    }
    n = image_maps(maps, 32);
    for (i = 0; i < n; i++) {
        if (maps[i][0] < image_lo) image_lo = maps[i][0];
        if (maps[i][1] > image_hi) image_hi = maps[i][1];
        /* the image's current contents into the RAM object, so every alias starts with them */
        pwrite(ram_fd, (void *)maps[i][0], maps[i][1] - maps[i][0], (long)maps[i][0]);
    }
    if (!n)
        image_lo = image_hi = DW2_RAM_BASE;
    /* free parts of the window: below and above the image */
    cursor = DW2_RAM_BASE;
    if (image_lo > cursor)
        map_fixed(cursor, image_lo - cursor, PROT_RW, ram_fd, (long)cursor, "main RAM");
    image_hi = (image_hi + 0xfffu) & ~0xfffu;           /* brk is after the code, outside the window */
    if (image_hi < DW2_RAM_SIZE)
        map_fixed(image_hi, DW2_RAM_SIZE - image_hi, PROT_RW, ram_fd, (long)image_hi, "main RAM");
    /* the program's writable pages, in place, from the RAM object */
    for (i = 0; i < n; i++)
        if (maps[i][2])
            map_fixed(maps[i][0], maps[i][1] - maps[i][0], PROT_RW, ram_fd, (long)maps[i][0], "program data");
    map_fixed(0x20000000u + DW2_RAM_BASE, DW2_RAM_SIZE - DW2_RAM_BASE, PROT_RW, ram_fd, DW2_RAM_BASE, "uncached RAM");
    map_fixed(0x30000000u + DW2_RAM_BASE, DW2_RAM_SIZE - DW2_RAM_BASE, PROT_RW, ram_fd, DW2_RAM_BASE, "uncached-accelerated RAM");
    map_fixed(0x10000000u, 0x10000, PROT_RW, -1, 0, "EE registers");
    map_fixed(0x11000000u, 0x10000, PROT_RW, -1, 0, "VU memory");
    map_fixed(0x12000000u, 0x2000, PROT_RW, -1, 0, "GS privileged registers");
    map_fixed(0x70000000u, 0x4000, PROT_RW, -1, 0, "scratchpad");
    /* as on the PS2: from the end of the program to the top of RAM (fixed game buffers are below the image,
       0x100000..0x200000); its start rounded to 64 KB, as above */
    heap_lo = (image_hi + 0xffffu) & ~0xffffu;
    heap_hi = DW2_HEAP_TOP;
    heap_check();
}
#endif

/* Large port buffers that need no PS2 address (GS local memory, frame dumps): anonymous memory outside the
   emulated RAM window, so they do not take the game's heap. */
void *dw2_big_alloc(dw2_size_t size)
{
    void *p = mmap((void *)0x40000000u, size, PROT_RW, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == (void *)-1) {
        dw2_log("cannot allocate a port buffer", 0);
        _exit(5);
    }
    return p;
}

/* The stage clipper's draw-link list (include/037_stageclp.h), which the PS2 keeps in the scratchpad from
   0x70000000: room for 441 nodes, the last one the node that starts at 0x70002260 (native plan Step 9.2). */
struct StageLink;
struct StageLink *dw2_stage_link_last;
struct StageLink *dw2_stage_link_start(unsigned int node_size)
{
    static char *links;
    if (!links) {
        links = dw2_big_alloc(441 * node_size);
        dw2_stage_link_last = (struct StageLink *)(links + 440 * node_size);
    }
    return (struct StageLink *)links;
}

__attribute__((constructor(101))) static void dw2_ps2mem_ctor(void)
{
    dw2_ps2mem_init();
}

/* ---------------------------------------------------------------- the heap, inside the window

   A first-fit allocator with boundary tags, 16-byte aligned. Every block starts with a 16-byte header
   {next, prev, prev_size, size}: size (a multiple of 16, bit 0 = free) and the size of the block physically
   before it, so free() merges a block with both neighbours, and a free block at the top gives its space back.
   next/prev link the free list and are only meaningful while the block is free. It serves the whole process
   (libc and libstdc++ included), so it must work before main (dw2_ps2mem_init runs on first use).

   memalign beyond 16 bytes over-allocates and stores, just below the aligned address, the block's address and an
   odd marker (a header's prev_size is never odd), so free() finds the block again. */

typedef struct dw2_block { struct dw2_block *next, *prev; unsigned int prev_size, size; } dw2_block;
#define HDR 16u
#define FREE 1u
#define ALIGNED_MARK 0xa11a11edu
static dw2_block *free_list;
static unsigned int heap_top;
/* No lock: every allocation is on the game's thread (the DMA thread never allocates), and a lock would deadlock
   when the vertical-blank interrupt, which runs on that same thread, frees or allocates. */
static void lock(void) { }
static void unlock(void) { }

static void heap_init(void)
{
    dw2_ps2mem_init();
    if (!heap_top)
        heap_top = heap_lo;
}

static unsigned int bsize(const dw2_block *b) { return b->size & ~FREE; }
static dw2_block *after(dw2_block *b) { return (dw2_block *)((char *)b + bsize(b)); }

static void unlink_block(dw2_block *b)
{
    if (b->prev) b->prev->next = b->next; else free_list = b->next;
    if (b->next) b->next->prev = b->prev;
}

static void push_free(dw2_block *b)
{
    b->size |= FREE;
    b->prev = 0;
    b->next = free_list;
    if (free_list) free_list->prev = b;
    free_list = b;
}

static unsigned int last_size;           /* size of the block just below heap_top */

static dw2_block *grow(unsigned int size)
{
    dw2_block *b;
    if (heap_top + size > heap_hi)
        return 0;
    b = (dw2_block *)heap_top;
    b->size = size;
    b->prev_size = last_size;
    heap_top += size;
    last_size = size;
    return b;
}

static void *alloc_aligned(dw2_size_t n, dw2_size_t align)
{
    dw2_block *b;
    unsigned int need;
    heap_init();
    if (align < 16)
        align = 16;
    need = ((unsigned int)n + HDR + 15u) & ~15u;
    if (align > 16)
        need += align + 16;                   /* room for the marker words after the header */
    lock();
    for (b = free_list; b; b = b->next)
        if (bsize(b) >= need)
            break;
    if (b) {
        unlink_block(b);
        b->size &= ~FREE;
        if (bsize(b) >= need + 64) {          /* split: the rest stays free */
            dw2_block *rest = (dw2_block *)((char *)b + need);
            rest->size = bsize(b) - need;
            rest->prev_size = need;
            if ((unsigned int)after(rest) < heap_top)
                after(rest)->prev_size = rest->size;
            else
                last_size = rest->size;
            b->size = need;
            push_free(rest);
        }
        b->next = b->prev = 0;
    } else if ((b = grow(need)) != 0) {
        b->next = b->prev = 0;
    } else {
        unlock();
        {
            char line[64];
            int k = 0, d;
            for (d = 1000000000; d; d /= 10)
                if (n / d || d == 1 || k) line[k++] = (char)('0' + (n / d) % 10);
            line[k] = 0;
            dw2_log("heap: out of memory for a block of ", line);
            {
                dw2_block *f;
                unsigned int total = 0, largest = 0, count = 0, v[5], i;
                for (f = free_list; f; f = f->next) {
                    total += bsize(f);
                    if (bsize(f) > largest) largest = bsize(f);
                    count++;
                }
                v[0] = heap_lo; v[1] = heap_top; v[2] = total; v[3] = largest; v[4] = count;
                k = 0;
                for (i = 0; i < 5; i++) {
                    int dd;
                    for (dd = 28; dd >= 0; dd -= 4) line[k++] = "0123456789abcdef"[(v[i] >> dd) & 15];
                    line[k++] = ' ';
                }
                line[k] = 0;
                dw2_log("heap: lo top free largest blocks: ", line);
            }
        }
        return 0;
    }
    unlock();
    if (align > 16) {
        unsigned int user = ((unsigned int)b + HDR + 16 + align - 1) & ~(align - 1);
        ((unsigned int *)user)[-1] = (unsigned int)b;
        ((unsigned int *)user)[-2] = ALIGNED_MARK;
        return (void *)user;
    }
    return (char *)b + HDR;
}

static dw2_block *block_of(void *p)
{
    unsigned int *w = (unsigned int *)p;
    if (w[-2] == ALIGNED_MARK)
        return (dw2_block *)w[-1];
    return (dw2_block *)((char *)p - HDR);
}

/* DW2_HEAPLOG=N (debug): report every allocation of N bytes or more with its caller and address */
char *getenv(const char *name);
int snprintf(char *out, unsigned int size, const char *format, ...);
void backtrace_symbols_fd(void *const *buffer, int size, int fd);
int backtrace(void **buffer, int size);
static void heap_log(dw2_size_t n, void *p, void *caller)
{
    static int limit = -2;
    if (limit == -2) {
        const char *e = getenv("DW2_HEAPLOG");
        limit = -1;
        if (e) {
            limit = 0;
            while (*e >= '0' && *e <= '9')
                limit = limit * 10 + (*e++ - '0');
        }
    }
    if (limit >= 0 && n >= (dw2_size_t)limit) {
        char line[96];
        snprintf(line, sizeof line, "%u bytes at %08x, top %08x, caller:", n, (unsigned int)p, heap_top);
        dw2_log("heap: ", line);
        {   /* caller: the frame of the game function that called the allocator (game code keeps frame pointers) */
            void *frames[5];
            const unsigned int *fp = (const unsigned int *)caller;
            int k;
            for (k = 0; k < 5 && fp && (unsigned int)fp > 0x00100000u && (unsigned int)fp < 0x02000000u; k++) {
                frames[k] = (void *)fp[1];
                fp = (const unsigned int *)fp[0];
            }
            backtrace_symbols_fd(frames, k, 2);
        }
    }
}

/* DW2_HEAPCHECK=1 (debug): after every allocation and before every free, walk the heap's blocks; the first time a
   header is not what the block before it says, report it, with who allocated that block before it (kept in the
   header's free-list word while the block is in use) and who is calling now. Code that writes past its block is
   found at the next allocator call instead of as a hang or a crash much later. */
static dw2_block *block_of(void *p);
static int heap_checking(void)
{
    static int on = -1;
    if (on < 0)
        on = getenv("DW2_HEAPCHECK") != 0;
    return on;
}
static void heap_verify(const char *what, void *caller, void *fresh, void *freed)
{
    static int reported;
    dw2_block *b, *prev = 0, *bad = 0, *want = freed ? block_of(freed) : 0;
    const char *why = "damaged header";
    int seen = 0;
    if (!heap_checking() || reported)
        return;
    if (fresh && (unsigned int)caller > 0x00100000u && (unsigned int)caller < 0x02000000u)
        block_of(fresh)->next = (dw2_block *)((const unsigned int *)caller)[1];
    for (b = (dw2_block *)heap_lo; (unsigned int)b < heap_top; prev = b, b = after(b)) {
        unsigned int size = bsize(b);
        if (size < 16 || (size & 15) || (unsigned int)b + size > heap_top || (prev && b->prev_size != bsize(prev))) {
            bad = b;
            break;
        }
        if (b == want && !(b->size & FREE))
            seen = 1;
    }
    if (!bad && want && !seen) {
        bad = want;
        why = "free of what is not a block in use";
        prev = 0;
    }
    if (bad) {
        char line[200];
        void *frames[6];
        const unsigned int *fp = (const unsigned int *)caller;
        int k;
        reported = 1;
        snprintf(line, sizeof line, "%s at %08x (size %08x, size before %08x), top %08x, seen at a %s of %08x; the block before it: %08x, %u bytes, allocated by:",
                 why, (unsigned int)bad, bad->size, bad->prev_size, heap_top, what, (unsigned int)(fresh ? fresh : freed),
                 (unsigned int)prev, prev ? bsize(prev) : 0);
        dw2_log("heap: ", line);
        if (prev && !(prev->size & FREE)) {
            frames[0] = (void *)prev->next;
            backtrace_symbols_fd(frames, 1, 2);
        }
        dw2_log("heap: the call that found it:", 0);
        for (k = 0; k < 6 && fp && (unsigned int)fp > 0x00100000u && (unsigned int)fp < 0x02000000u; k++) {
            frames[k] = (void *)fp[1];
            fp = (const unsigned int *)fp[0];
        }
        backtrace_symbols_fd(frames, k, 2);
    }
}

/* A check, not a remedy: blocks allocated while a span is open (dw2_heap_span: the attract opening) carry the
   span's number and the address they were asked from, in the two list words a block in use does not need. When
   the span closes, what is still allocated from it is counted and said in the log; nothing is freed here.

   The opening returns with everything it allocated freed, by its own destructors (on the PS2, and on the PC
   since `delete` goes through the objects' tables: tools/pc_port/cxx_virtual.py, DELETE). Before that it left
   1.5 MB behind each time it played and the attract loop ran out of memory after the second; for a day this
   function gave the rest back itself. It only watches now: a line in the log means a destructor is not doing
   its work again. DW2_HEAPSPAN=1 lists what is left by who asked. */
static unsigned int heap_span;
static void span_mark(void *p, void *fp)
{
    dw2_block *b;
    if (!p)
        return;
    b = block_of(p);
    b->prev = (dw2_block *)heap_span;
    if (heap_span && !heap_checking())
        b->next = (unsigned int)fp > 0x00100000u && (unsigned int)fp < 0x02000000u ? (dw2_block *)((const unsigned int *)fp)[1] : 0;
}

void *malloc(dw2_size_t n)
{
    void *fp, *p;
    __asm__ volatile("movl %%ebp, %0" : "=r"(fp));
    p = alloc_aligned(n, 16);
    heap_log(n, p, fp);
    heap_verify("malloc", fp, p, 0);
    span_mark(p, fp);
    return p;
}
void *memalign(dw2_size_t align, dw2_size_t n)
{
    void *fp, *p;
    __asm__ volatile("movl %%ebp, %0" : "=r"(fp));
    p = alloc_aligned(n, align);
    heap_log(n, p, fp);
    heap_verify("memalign", fp, p, 0);
    span_mark(p, fp);
    return p;
}

/* on 1: a span opens. on 0: it closes; returns the bytes still allocated from it (and says so in the log when
   there are any). With `report` (DW2_HEAPSPAN) they are listed by the address that asked (the 24 largest sums). */
unsigned int dw2_heap_span(int on, int report)
{
    static unsigned int number;
    struct { unsigned int from, bytes, count; } who[256];
    dw2_block *b;
    unsigned int total = 0, blocks = 0;
    int n = 0, i, k;
    heap_init();
    if (on) {
        heap_span = ++number ? number : ++number;
        return 0;
    }
    if (!heap_span)
        return 0;
    for (b = (dw2_block *)heap_lo; (unsigned int)b < heap_top; b = after(b)) {
        if (bsize(b) < 16)
            break;                          /* (a damaged heap: no further) */
        if ((b->size & FREE) || (unsigned int)b->prev != heap_span)
            continue;
        total += bsize(b);
        blocks++;
        for (i = 0; i < n && who[i].from != (unsigned int)b->next; i++)
            ;
        if (i == n && n < 256) {
            who[n].from = (unsigned int)b->next; who[n].bytes = 0; who[n].count = 0;
            n++;
        }
        if (i < n) {
            who[i].bytes += bsize(b);
            who[i].count++;
        }
    }
    if (report && total) {
        char line[120];
        snprintf(line, sizeof line, "%u bytes in %u blocks; heap top %08x of %08x", total, blocks, heap_top, heap_hi);
        dw2_log("heap: allocated in the span and not freed: ", line);
        for (k = 0; k < 24; k++) {
            void *frame[1];
            int best = -1;
            for (i = 0; i < n; i++)
                if (who[i].bytes && (best < 0 || who[i].bytes > who[best].bytes))
                    best = i;
            if (best < 0)
                break;
            snprintf(line, sizeof line, "%u bytes in %u blocks, asked from:", who[best].bytes, who[best].count);
            dw2_log("heap:   ", line);
            frame[0] = (void *)who[best].from;
            backtrace_symbols_fd(frame, 1, 2);
            who[best].bytes = 0;
        }
    }
    heap_span = 0;
    if (total) {
        char line[96];
        snprintf(line, sizeof line, "%u bytes in %u blocks", total, blocks);
        dw2_log("heap: still allocated when the opening returned (its destructors left them): ", line);
    } else if (report)
        dw2_log("heap: the opening returned with everything it allocated freed", 0);
    return total;
}
void *aligned_alloc(dw2_size_t align, dw2_size_t n) { return alloc_aligned(n, align); }
int posix_memalign(void **out, dw2_size_t align, dw2_size_t n) { *out = alloc_aligned(n, align); return *out ? 0 : 12; }
void *valloc(dw2_size_t n) { return alloc_aligned(n, 4096); }

void free(void *p)
{
    dw2_block *b, *nb;
    if (!p)
        return;
    if (heap_checking()) {
        void *fp;
        __asm__ volatile("movl %%ebp, %0" : "=r"(fp));
        heap_verify("free", fp, 0, p);
    }
    b = block_of(p);
    lock();
    b->size &= ~FREE;
    /* merge with the next block */
    nb = after(b);
    if ((unsigned int)nb < heap_top && (nb->size & FREE)) {
        unlink_block(nb);
        b->size += bsize(nb);
    }
    /* merge with the previous block */
    if ((unsigned int)b > heap_lo && b->prev_size) {
        dw2_block *pb = (dw2_block *)((char *)b - b->prev_size);
        if (pb->size & FREE) {
            unlink_block(pb);
            pb->size = (pb->size & ~FREE) + bsize(b);
            b = pb;
        }
    }
    nb = after(b);
    if ((unsigned int)nb >= heap_top) {      /* the top block: give it back */
        heap_top = (unsigned int)b;
        last_size = b->prev_size;
    } else {
        nb->prev_size = bsize(b);
        push_free(b);
    }
    unlock();
}

void *calloc(dw2_size_t a, dw2_size_t b)
{
    dw2_size_t n = a * b, i;
    unsigned char *p = malloc(n);
    if (p)
        for (i = 0; i < n; i++)
            p[i] = 0;
    return p;
}

dw2_size_t malloc_usable_size(void *p)
{
    dw2_block *b;
    if (!p)
        return 0;
    b = block_of(p);
    return b->size - (dw2_size_t)((char *)p - (char *)b);
}

void *realloc(void *p, dw2_size_t n)
{
    unsigned char *q;
    dw2_size_t old, i;
    if (!p)
        return malloc(n);
    old = malloc_usable_size(p);
    if (n <= old)
        return p;
    q = malloc(n);
    if (!q)
        return 0;
    for (i = 0; i < old; i++)
        q[i] = ((unsigned char *)p)[i];
    free(p);
    return q;
}
