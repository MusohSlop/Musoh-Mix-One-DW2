/* port/src/ps2mem.c: the PS2 address space inside the 32-bit PC process (PC build only).

   Game code uses fixed PS2 addresses directly: packet buffers in main RAM (0x100000 ...), the uncached
   mirrors of RAM (address | 0x20000000 and | 0x30000000, also for its own globals: gDBuff | 0x20000000), EE
   hardware registers (timers 0x10000000, DMA 0x10008000, INTC 0x1000f000), VU memory (0x11000000), GS
   privileged registers (0x12000000) and the scratchpad (0x70000000).

   * Main RAM is one shared memory object of 32 MB, mapped at 0x00100000..0x02000000 and again at the two
     uncached mirrors, so a write through any alias is seen through the others.
   * The program is linked at 0x00400000 (tools/pc_port/pc_link.py), inside that window. Before anything else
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
    image_hi = (image_hi + 0xfffffu) & ~0xfffffu;      /* leave the gap after the image to brk */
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
    heap_lo = image_hi > 0x01000000u ? image_hi : 0x01000000u;   /* fixed game buffers sit below 16 MB */
    heap_hi = DW2_RAM_SIZE;
}

__attribute__((constructor(101))) static void dw2_ps2mem_ctor(void)
{
    dw2_ps2mem_init();
}

/* ---------------------------------------------------------------- the heap, inside the window

   A first-fit allocator with boundary sizes and a free list, 16-byte aligned. It serves the whole process
   (libc and libstdc++ included), so it must work before main (dw2_ps2mem_init runs on first use). */

typedef struct dw2_block { unsigned int size; unsigned int free_; struct dw2_block *next, *prev; } dw2_block;
#define HDR 16u
static dw2_block *free_list;
static unsigned int heap_top;

static void heap_init(void)
{
    dw2_ps2mem_init();
    if (!heap_top)
        heap_top = heap_lo;
}

static dw2_block *grow(unsigned int size)
{
    dw2_block *b;
    if (heap_top + size > heap_hi)
        return 0;
    b = (dw2_block *)heap_top;
    b->size = size;
    b->free_ = 0;
    heap_top += size;
    return b;
}

static void unlink_block(dw2_block *b)
{
    if (b->prev) b->prev->next = b->next; else free_list = b->next;
    if (b->next) b->next->prev = b->prev;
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
        need += align;
    for (b = free_list; b; b = b->next)
        if (b->size >= need)
            break;
    if (b) {
        unlink_block(b);
        if (b->size >= need + 64) {
            dw2_block *rest = (dw2_block *)((char *)b + need);
            rest->size = b->size - need;
            rest->free_ = 1;
            rest->prev = 0;
            rest->next = free_list;
            if (free_list) free_list->prev = rest;
            free_list = rest;
            b->size = need;
        }
        b->free_ = 0;
    } else if (!(b = grow(need))) {
        return 0;
    }
    if (align > 16) {
        unsigned int user = ((unsigned int)b + HDR + align - 1) & ~(align - 1);
        /* a back pointer just before the aligned address finds the block again */
        ((unsigned int *)user)[-1] = (unsigned int)b;
        ((unsigned int *)user)[-2] = 0xa11a11edu;
        return (void *)user;
    }
    return (char *)b + HDR;
}

static dw2_block *block_of(void *p)
{
    unsigned int *w = (unsigned int *)p;
    if (w[-2] == 0xa11a11edu)
        return (dw2_block *)w[-1];
    return (dw2_block *)((char *)p - HDR);
}

void *malloc(dw2_size_t n) { return alloc_aligned(n, 16); }
void *memalign(dw2_size_t align, dw2_size_t n) { return alloc_aligned(n, align); }
void *aligned_alloc(dw2_size_t align, dw2_size_t n) { return alloc_aligned(n, align); }
int posix_memalign(void **out, dw2_size_t align, dw2_size_t n) { *out = alloc_aligned(n, align); return *out ? 0 : 12; }
void *valloc(dw2_size_t n) { return alloc_aligned(n, 4096); }

void free(void *p)
{
    dw2_block *b;
    if (!p)
        return;
    b = block_of(p);
    b->free_ = 1;
    b->prev = 0;
    b->next = free_list;
    if (free_list) free_list->prev = b;
    free_list = b;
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
