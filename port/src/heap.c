/* port/src/heap.c: the game's heap, an arena from the host at any address (native plan Step 9.5), and the port's
   own large buffers (PC build only).

   Until Step 9.7 this file was ps2mem.c and mapped the PS2's 32 MB of main RAM at 0x00100000 with the program's
   data linked into it, the uncached mirrors, the hardware register pages and the scratchpad. None of that is left:
   the image is an ordinary relocatable program (address randomisation on), the frame's packet buffers and what
   the PS2 kept in the scratchpad are named port memory (named_memory.c, frame_parity.c), no unit forms a mirror
   address and nothing reads a hardware register. */

#include "dw2_word.h"
#include "dw2_host.h"                  /* DW2_THREAD_BLOCK: which thread has the display slots' pool open */
/* (a size the game passes: the low 32 bits of the register, whatever width the caller's declaration gives it) */
typedef unsigned int dw2_size_t;
void *mmap(void *addr, __SIZE_TYPE__ len, int prot, int flags, int fd, long off);
void dw2_log(const char *a, const char *b);
void _exit(int);
char *getenv(const char *name);

#define PROT_RW 3              /* PROT_READ | PROT_WRITE */
#define MAP_PRIVATE 0x02
#define MAP_ANONYMOUS 0x20

static dw2_uptr heap_lo, heap_hi;       /* the allocator's arena (heap_arena) */
/* The display slots' pool (EVERY UNIT DRAWN, disp_slots.c): memory just above the arena, from the same mapping, so a
   pointer into it is a heap offset a 4-byte word can keep (dw2_fileptr.h). While the game's thread has it open
   (dw2_heap_pool), malloc and memalign take from it in order and free gives nothing back; opening it again starts
   it over. It is not the arena: a battle loaded without the switch never touches it and the heap is the PS2's. */
/* (POOL_SIZE in a run that writes a digest, where the mapping keeps the place and size it had before EVERY UNIT DRAWN
   put every group on the field; POOL_BIG otherwise, room for DISP_UNITS_MAX slots of each kind: address space,
   which takes memory only as the slots are used) */
#if __SIZEOF_POINTER__ == 8
#define POOL_SIZE 0x03000000u
#else
#define POOL_SIZE 0x02000000u
#endif
#define POOL_BIG 0x10000000u
static dw2_uptr pool_lo, pool_hi, pool_at, pool_size;
static void *pool_thread;          /* the thread that has it open (its DW2_THREAD_BLOCK), or 0 */


/* The PS2 heap runs from the program's _end to the 64 KB stack under 0x1ff0000: 27.07 MB on the US disc, less on
   the European ones, whose programs are larger. A PC heap smaller than the release's own runs out where the PS2
   does not, so the arena has the release's PS2 heap size. */
#ifndef DW2_REGION
#define DW2_REGION 1
#endif
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);
static const unsigned int ps2_end[5] = { 0x00474914u, 0x004ced54u, 0x00501cd4u, 0x00510214u, 0x00511654u };  /* jp us eu fr de */
#ifdef DW2_UNIFIED
/* Windows can allocate argv before host_first has selected a disc. Reserve
   the largest arena (Japan) then, and use the selected size for digests. */
extern int dw2_image_region;
#define PS2_HEAP_SIZE (0x01fe0000u - ps2_end[dw2_image_region < 0 ? 0 : dw2_image_region])
#else
#define PS2_HEAP_SIZE (0x01fe0000u - ps2_end[DW2_REGION])
#endif
static void heap_check(void)
{
    unsigned int ps2 = PS2_HEAP_SIZE;
    if (heap_hi - heap_lo < ps2) {
        char line[64];
        snprintf(line, sizeof line, "%u KB, the PS2's is %u KB", (unsigned int)(heap_hi - heap_lo) / 1024, ps2 / 1024);
        dw2_log("the heap is smaller than this release's on the PS2: ", line);
    }
}

/* The heap is an arena (native plan Step 9.5), 64 KB aligned as the window's heap was, so every block keeps its
   offset from the start (memalign's padding depends on the address modulo the alignment). dw2_heap_canon is where
   the window's heap started (_end of the image linked at 0x00200000, rounded to 64 KB).

   Where it lies: an arena of this release's PS2 heap size (out-of-memory behaviour and heap_check as on the PS2),
   where the host maps it. The renderer names what it draws by whole addresses, so the heap need not be in the PS2
   window. DW2_HEAPAT=hex asks for an address (tests). A 32-bit process's own mappings lie around 0xc0000000 to
   0xf7ffffff, where many of the game's negative floats fall (-113.5 is 0xc2e30000): the tick digest's canonical
   words (dw2_canon_word) take a number in the arena's range for a pointer, so a run that writes a digest
   (DW2_DIGEST) and names no address puts the arena at 0xa4000000, where few game numbers lie; at a tick where the
   digest still differs, a dump of the tick decides (tools/pc_port/dump_compare.py). */
extern char _end[], __executable_start[];
unsigned int dw2_heap_canon;
/* (64-bit: twice the PS2's heap. The game's objects that hold pointers are larger there, and every block's header
   is 32 bytes, not 16: the PS2's size would run out where the PS2 does not. heap_check still says when the arena is
   smaller than the PS2's.) */
#if __SIZEOF_POINTER__ == 8
#define ARENA_SIZE (PS2_HEAP_SIZE * 2u)
#else
#define ARENA_SIZE PS2_HEAP_SIZE
#endif
static void heap_arena(void)
{
    dw2_uptr size = (ARENA_SIZE + 15u) & ~15u, hint = 0;
    const char *e = getenv("DW2_HEAPAT");
    char *p, line[64];
    dw2_heap_canon = ((unsigned int)(dw2_uptr)_end - (unsigned int)(dw2_uptr)__executable_start + 0x00200000u + 0xffffu) & ~0xffffu;
    for (; e && *e; e++)
        if ((*e >= '0' && *e <= '9') || ((*e | 32) >= 'a' && (*e | 32) <= 'f'))
            hint = hint * 16 + (unsigned int)(*e <= '9' ? *e - '0' : (*e | 32) - 'a' + 10);
    if (!getenv("DW2_HEAPAT") && getenv("DW2_DIGEST"))
        hint = 0xa4000000u;                        /* (a digest run: away from the process's own mappings) */
    pool_size = getenv("DW2_DIGEST") ? POOL_SIZE : POOL_BIG;
    {
        p = mmap((void *)hint, size + 0x10000u + pool_size, PROT_RW, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p == (char *)-1) {
            dw2_log("cannot allocate the game's heap", 0);
            _exit(5);
        }
        heap_lo = ((dw2_uptr)p + 0xffffu) & ~(dw2_uptr)0xffffu;
        heap_hi = heap_lo + size;
        pool_lo = pool_at = heap_hi;
        pool_hi = pool_lo + pool_size;
    }
    snprintf(line, sizeof line, DW2_PX "-" DW2_PX " (%u KB)", DW2_PXA(heap_lo), DW2_PXA(heap_hi), (unsigned int)(heap_hi - heap_lo) / 1024);
    dw2_log("heap: the arena at ", line);
    heap_check();
}

/* A word of the game's state as the tick digest hashes it (platform.c fnv_canon), so that builds whose memory lies
   elsewhere hash alike:
   * by default, a pointer as the address it had in the window build of 68b20760 (the image's data from 0x00200000,
     its code from 0x13000000, the heap from _end rounded to 64 KB): a build that
     only moves memory then hashes exactly as main's baselines, tick for tick;
   * with DW2_DIGESTREL=1, a pointer as its offset in its region, tagged by region (heap 0xa, data 0xb, code 0xc in
     the top four bits): independent of where the image and the heap lie, for builds whose layout differs from
     the window build's (a relocatable image, address randomisation). Compare such runs with each other.
   A number that happens to fall into a region would be taken for a pointer: the regions lie high (the arena, a
   moved image) or are the window build's own, where canonical and raw words are the same. */
extern char __dw2_data_start[], __dw2_code_start[], __dw2_code_end[];
char *getenv(const char *name);
unsigned int dw2_packet_canon(__UINTPTR_TYPE__ w);
#ifdef DW2_HOST_WINDOWS
/* The Windows program lays out its data and code otherwise than the Linux program (another linker, another format),
   so a pointer into them is hashed as the Linux program has the same object at the same offset in its canonical
   form, and a heap pointer from the Linux program's heap start: the host knows both programs' names
   (port/host_windows/host_main.c, DW2_DIGESTMAP: the Linux program's symbols). Then the Windows program's digest is
   the Linux program's, tick for tick. Returns 0 for a word that points into neither. */
int dw2_win_canon(unsigned int w, unsigned int lo, unsigned int hi, unsigned int *out);
#endif
unsigned int dw2_canon_word(unsigned int w)
{
    static int rel;                          /* 0: not read yet, 1: off, 2: on (BSS: no port .data moves the game's) */
    if (!rel)
        rel = getenv("DW2_DIGESTREL") ? 2 : 1;
#ifdef DW2_HOST_WINDOWS
    if (rel == 1) {
        unsigned int c;
        if (dw2_win_canon(w, heap_lo, heap_hi, &c))
            return c;
        c = dw2_packet_canon(w);
        return c ? c : w;
    }
#endif
#if __SIZEOF_POINTER__ == 8
    return w;           /* (the 64-bit program hashes its state through its 32-bit layout: digest64.c) */
#else
    if (w - heap_lo < heap_hi - heap_lo)
        return rel == 2 ? 0xa0000000u + (w - heap_lo) : w - heap_lo + dw2_heap_canon;
    if (w - (unsigned int)__dw2_data_start < (unsigned int)_end - (unsigned int)__dw2_data_start)
        return rel == 2 ? 0xb0000000u + (w - (unsigned int)__dw2_data_start) : w - (unsigned int)__executable_start + 0x00200000u;
    if (w - (unsigned int)__dw2_code_start < (unsigned int)__dw2_code_end - (unsigned int)__dw2_code_start)
        return rel == 2 ? 0xc0000000u + (w - (unsigned int)__dw2_code_start) : w - (unsigned int)__dw2_code_start + 0x13000000u;
    {   /* the frame's packet buffers (named_memory.c): as their PS2 addresses, 0x100000.. (in both modes) */
        unsigned int p = dw2_packet_canon(w);
        if (p)
            return p;
    }
    return w;
#endif
}

#if __SIZEOF_POINTER__ == 8
/* the 32-bit program's arena size (heap_arena: the release's PS2 heap, 16-byte rounded), for the 64-bit
   program's digest: the 32-bit digest takes a number in that arena's range for a pointer (digest64.c) */
unsigned int dw2_heap_size32(void)
{
    return (PS2_HEAP_SIZE + 15u) & ~15u;
}

/* the arena's bounds (the 64-bit program's digest, digest64.c) */
void dw2_heap_bounds(dw2_uptr *lo, dw2_uptr *hi)
{
    *lo = heap_lo;
    *hi = heap_hi;
}
#endif

/* the display slots' pool (above): 1 opens it for this thread, from its start; 0 closes it. Returns the bytes
   taken since it was last opened. */
static void dw2_heap_init(void);
unsigned int dw2_heap_pool(int on)
{
    void dw2_draw_drain(void);
    dw2_heap_init();
    if (on) {
        dw2_draw_drain();                   /* (queued pictures may still be of the models it held) */
        pool_at = pool_lo;
    }
    pool_thread = on ? DW2_THREAD_BLOCK() : 0;
    return (unsigned int)(pool_at - pool_lo);
}

/* the pool's size (disp_slots.c: how many display slots it holds) */
unsigned int dw2_heap_pool_size(void)
{
    dw2_heap_init();
    return (unsigned int)pool_size;
}

static void *pool_take(dw2_size_t n, dw2_size_t align)
{
    dw2_uptr p;
    if (align < 16)
        align = 16;
    p = (pool_at + align - 1) & ~(dw2_uptr)(align - 1);
    if (p + n > pool_hi) {
        dw2_log("heap: the display slots' pool is full", 0);
        _exit(5);
    }
    pool_at = p + ((n + 15u) & ~15u);
    return (void *)p;
}

/* an address inside the game's heap (the crash log's argument dumps, runtime.c) */
int dw2_in_heap(dw2_uptr a)
{
    return a - heap_lo < heap_hi - heap_lo;
}

/* the arena, made once: before main (the constructor below) or at the first allocation, whichever comes first */
static void dw2_heap_init(void)
{
    if (heap_hi)
        return;
    heap_arena();
}

/* Large port buffers (frame dumps, the named buffers of named_memory.c): anonymous memory anywhere, so they do not
   take the game's heap. In a run that writes a digest (DW2_DIGEST) they are asked for from 0xb0000000 down, above
   the arena: the canonical words take a number inside the packet block or the stage clipper's list for a pointer
   there, and where the system put them by itself, around 0xc0000000-0xf7ffffff, the game's negative floats fall
   (2026-12-03: in about one soak run in seven the packet block lay over -1220.0, 0xc4988000, a unit's coordinate,
   and the digest differed from tick 5626 to 12904 with the game the same; the Windows host does this since Step
   14.4, port/host_windows/posix.c). */
void *dw2_big_alloc(dw2_size_t size)
{
    static int digest = -1;
    static dw2_uptr below = 0xb0000000u;
    void *p;
    if (digest < 0)
        digest = getenv("DW2_DIGEST") != 0;
    if (digest) {
        dw2_uptr want = (below - size) & ~(dw2_uptr)0xfffu;
        p = mmap((void *)want, size, PROT_RW, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (p != (void *)-1 && (dw2_uptr)p < below)
            below = (dw2_uptr)p;
    } else
        p = mmap(0, size, PROT_RW, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == (void *)-1) {
        dw2_log("cannot allocate a port buffer", 0);
        _exit(5);
    }
    return p;
}

__attribute__((constructor(101))) static void dw2_heap_ctor(void)
{
    dw2_heap_init();
}

/* ---------------------------------------------------------------- the heap, in its arena

   A first-fit allocator with boundary tags, 16-byte aligned. Every block starts with a 16-byte header
   {next, prev, prev_size, size}: size (a multiple of 16, bit 0 = free) and the size of the block physically
   before it, so free() merges a block with both neighbours, and a free block at the top gives its space back.
   next/prev link the free list and are only meaningful while the block is free. It serves the whole process
   (libc and libstdc++ included), so it must work before main (dw2_heap_init runs on first use).

   memalign beyond 16 bytes over-allocates and stores, just below the aligned address, the block's address and an
   odd marker (a header's prev_size is never odd), so free() finds the block again. */

#if __SIZEOF_POINTER__ == 8
/* (64-bit: the two links are 8 bytes each, so the header is 32 bytes; its last two words keep the block's
   allocation number and the size asked for, which the digest across widths reads: digest64.c) */
typedef struct dw2_block { struct dw2_block *next, *prev; unsigned int prev_size, size, serial, asked; } dw2_block;
#define HDR 32u
static unsigned int alloc_serial;
unsigned int dw2_heap_changes;         /* (allocations and frees so far: digest64.c's index of the blocks) */
#else
typedef struct dw2_block { struct dw2_block *next, *prev; unsigned int prev_size, size; } dw2_block;
#define HDR 16u
#endif
#define FREE 1u
#define ALIGNED_MARK 0xa11a11edu
static dw2_block *free_list;
static dw2_uptr heap_top;
/* A spin lock around the free list and the arena's top. Most allocations are the game thread's, but in the Windows
   program this malloc is the whole program's: the controller thread's Steam scan (input.c steam_scan, every 2 s in a
   Steam launch) and the window thread's settings saves (settings.c) allocate and free here too, and without the lock
   they raced the game thread's free list (2026-12-20). Nothing inside a locked region allocates or waits, and the
   vertical blank no longer interrupts the game's thread (it runs at its waits, platform.c dw2_vblank_poll), so the
   lock cannot be taken twice by one thread. */
static volatile int heap_lock_word;
static void lock(void)
{
    while (__atomic_exchange_n(&heap_lock_word, 1, __ATOMIC_ACQUIRE))
        while (__atomic_load_n(&heap_lock_word, __ATOMIC_RELAXED))
            __asm__ volatile("pause");
}
static void unlock(void) { __atomic_store_n(&heap_lock_word, 0, __ATOMIC_RELEASE); }

static void heap_init(void)
{
    dw2_heap_init();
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

/* DW2_ALLOCLOG=file (with a digest run): every allocation in order, three words each: where the block given out
   lies (its offset from the arena's start), the size and the alignment asked for; the first record is the marker
   "DW2A", 1, and the window address the digest hashes the arena's start as (dw2_heap_canon). The 64-bit program's
   digest reads a 32-bit run's log (DW2_ALLOCMAP, digest64.c) to hash a heap pointer as the 32-bit program has the
   same block, allocation for allocation. Kept in port memory (no static of the image grows: the heap's canonical
   start, from _end, stays where it is), written out when full and at every tick of the digest
   (dw2_alloc_log_flush). */
int open(const char *path, int flags, ...);
long write(int fd, const void *buf, __SIZE_TYPE__ n);
#define ALLOG_RECORDS 4096
void dw2_alloc_log_flush(void);
static unsigned int *allog;              /* [0] the file (-1: none), [1] records held, then the records */
static void alloc_log(dw2_uptr user, dw2_size_t n, dw2_size_t align)
{
    unsigned int *r;
    if (!allog) {
        const char *e = getenv("DW2_ALLOCLOG");
        static unsigned int off[1] = { 0xffffffffu };
        if (!e) {
            allog = off;
            return;
        }
        allog = dw2_big_alloc((2 + 3 * (ALLOG_RECORDS + 1)) * 4);
        allog[0] = (unsigned int)open(e, 0x241, 0644);      /* O_WRONLY | O_CREAT | O_TRUNC */
        allog[1] = 1;
        allog[2] = 0x41325744u;                              /* "DW2A" */
        allog[3] = 1;
        allog[4] = dw2_heap_canon;
    }
    if (allog[0] == 0xffffffffu)
        return;
    r = allog + 2 + 3 * allog[1]++;
    r[0] = (unsigned int)(user - heap_lo);
    r[1] = n;
    r[2] = align;
    if (allog[1] == ALLOG_RECORDS + 1)
        dw2_alloc_log_flush();
}
void dw2_alloc_log_flush(void)
{
    if (!allog || allog[0] == 0xffffffffu || !allog[1])
        return;
    write((int)allog[0], allog + 2, allog[1] * 12u);
    allog[1] = 0;
}

static void release_units(void);
static int digest_heap(void);
#if __SIZEOF_POINTER__ == 8
static void heap_fill(void *p, dw2_size_t n);
#endif
static void *alloc_aligned(dw2_size_t n, dw2_size_t align)
{
    dw2_block *b;
    unsigned int need;
    heap_init();
    release_units();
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
            if ((dw2_uptr)after(rest) < heap_top)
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
#if __SIZEOF_POINTER__ == 8
    b->serial = ++alloc_serial;
    b->asked = n;
    dw2_heap_changes++;
#endif
    if (align > 16) {
        /* the block's address in the word below the aligned address, the marker in the 4 bytes below that */
        dw2_uptr user = ((dw2_uptr)b + HDR + 16 + align - 1) & ~(dw2_uptr)(align - 1);
        ((dw2_uptr *)user)[-1] = (dw2_uptr)b;
        ((unsigned int *)((dw2_uptr *)user - 1))[-1] = ALIGNED_MARK;
        alloc_log(user, n, align);
        if (digest_heap())
            __builtin_memset((void *)user, 0, n);
#if __SIZEOF_POINTER__ == 8
        else
            heap_fill((void *)user, n);
#endif
        return (void *)user;
    }
    alloc_log((dw2_uptr)b + HDR, n, align);
    if (digest_heap())
        __builtin_memset((char *)b + HDR, 0, n);
#if __SIZEOF_POINTER__ == 8
    else
        heap_fill((char *)b + HDR, n);
#endif
    return (char *)b + HDR;
}

#if __SIZEOF_POINTER__ == 8
/* the blocks in use, in address order: where each starts (its header), ends, its allocation number and the size
   asked for (the 64-bit program's digest, digest64.c, finds the block a heap pointer points into) */
void dw2_heap_each(void (*fn)(void *ctx, dw2_uptr block, dw2_uptr end, unsigned int serial, unsigned int asked),
                   void *ctx)
{
    dw2_block *b;
    for (b = (dw2_block *)heap_lo; (dw2_uptr)b < heap_top && bsize(b) >= 16; b = after(b))
        if (!(b->size & FREE))
            fn(ctx, (dw2_uptr)b, (dw2_uptr)b + bsize(b), b->serial, b->asked);
}

/* the allocations from here on numbered from 1, the earlier blocks given none and left out of DW2_ALLOCLOG: the
   64-bit Windows host calls it first thing (host_main.c host_first), after the C runtime's own start-up has
   allocated from this heap (crtexe.c's copies of the arguments), so that the game's blocks have the numbers the
   Linux programs give them (the 32-bit run's allocation log, DW2_ALLOCMAP, is paired with them by number) */
void dw2_heap_renumber(void)
{
    dw2_block *b;
    heap_init();
    for (b = (dw2_block *)heap_lo; (dw2_uptr)b < heap_top && bsize(b) >= 16; b = after(b))
        if (!(b->size & FREE))
            b->serial = 0;
    alloc_serial = 0;
    dw2_heap_changes++;
    if (allog && allog[0] != 0xffffffffu)
        allog[1] = 1;                     /* (the log's records held so far: the marker only) */
}
#endif

static dw2_block *block_of(void *p)
{
    dw2_uptr *w = (dw2_uptr *)p;
    if (((unsigned int *)(w - 1))[-1] == ALIGNED_MARK)
        return (dw2_block *)w[-1];
    return (dw2_block *)((char *)p - HDR);
}

/* DW2_HEAPLOG=N (debug): report every allocation of N bytes or more with its caller and address */
char *getenv(const char *name);
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);
void backtrace_symbols_fd(void *const *buffer, int size, int fd);
int backtrace(void **buffer, int size);
/* a frame pointer of the calling thread's stack: at or above this function's own frame and within 1 MB of it
   (the walks below follow frames up the stack; game code keeps frame pointers) */
static __attribute__((noinline)) int on_stack(const void *fp)
{
    char here;
    return fp && !((dw2_uptr)fp & (sizeof(void *) - 1)) && (dw2_uptr)fp - (dw2_uptr)&here < 0x100000u;
}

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
        snprintf(line, sizeof line, "%u bytes at " DW2_PX ", top " DW2_PX ", caller:", n, DW2_PXA(p), DW2_PXA(heap_top));
        dw2_log("heap: ", line);
        {   /* caller: the frame of the game function that called the allocator (game code keeps frame pointers) */
            void *frames[5];
            const dw2_uptr *fp = (const dw2_uptr *)caller;
            int k;
            for (k = 0; k < 5 && on_stack(fp); k++) {
                frames[k] = (void *)fp[1];
                fp = (const dw2_uptr *)fp[0];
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
    if (fresh && on_stack(caller))
        block_of(fresh)->next = (dw2_block *)((const dw2_uptr *)caller)[1];
    for (b = (dw2_block *)heap_lo; (dw2_uptr)b < heap_top; prev = b, b = after(b)) {
        unsigned int size = bsize(b);
        if (size < 16 || (size & 15) || (dw2_uptr)b + size > heap_top || (prev && b->prev_size != bsize(prev))) {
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
        const dw2_uptr *fp = (const dw2_uptr *)caller;
        int k;
        reported = 1;
        snprintf(line, sizeof line, "%s at " DW2_PX " (size %08x, size before %08x), top " DW2_PX ", seen at a %s of " DW2_PX "; the block before it: " DW2_PX ", %u bytes, allocated by:",
                 why, DW2_PXA(bad), bad->size, bad->prev_size, DW2_PXA(heap_top), what, DW2_PXA(fresh ? fresh : freed),
                 DW2_PXA(prev), prev ? bsize(prev) : 0);
        dw2_log("heap: ", line);
        if (prev && !(prev->size & FREE)) {
            frames[0] = (void *)prev->next;
            backtrace_symbols_fd(frames, 1, 2);
        }
        dw2_log("heap: the call that found it:", 0);
        for (k = 0; k < 6 && on_stack(fp); k++) {
            frames[k] = (void *)fp[1];
            fp = (const dw2_uptr *)fp[0];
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
/* the calling function's frame pointer (its caller's frame: where the allocation was asked from) */
#if __SIZEOF_POINTER__ == 8
#define DW2_FRAME(fp) __asm__ volatile("movq %%rbp, %0" : "=r"(fp))
#else
#define DW2_FRAME(fp) __asm__ volatile("movl %%ebp, %0" : "=r"(fp))
#endif
static void span_mark(void *p, void *fp)
{
    dw2_block *b;
    if (!p)
        return;
    b = block_of(p);
    b->prev = (dw2_block *)(dw2_uptr)heap_span;
    if (heap_span && !heap_checking())
        b->next = on_stack(fp) ? (dw2_block *)((const dw2_uptr *)fp)[1] : 0;
}

void *malloc(dw2_size_t n)
{
    void *fp, *p;
    if (pool_thread && DW2_THREAD_BLOCK() == pool_thread)
        return pool_take(n, 16);
    DW2_FRAME(fp);
    p = alloc_aligned(n, 16);
    heap_log(n, p, fp);
    heap_verify("malloc", fp, p, 0);
    span_mark(p, fp);
    return p;
}
void *memalign(dw2_size_t align, dw2_size_t n)
{
    void *fp, *p;
    if (pool_thread && DW2_THREAD_BLOCK() == pool_thread)
        return pool_take(n, align);
    DW2_FRAME(fp);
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
    struct { dw2_uptr from; unsigned int bytes, count; } who[256];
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
    for (b = (dw2_block *)heap_lo; (dw2_uptr)b < heap_top; b = after(b)) {
        if (bsize(b) < 16)
            break;                          /* (a damaged heap: no further) */
        if ((b->size & FREE) || (dw2_uptr)b->prev != heap_span)
            continue;
        total += bsize(b);
        blocks++;
        for (i = 0; i < n && who[i].from != (dw2_uptr)b->next; i++)
            ;
        if (i == n && n < 256) {
            who[n].from = (dw2_uptr)b->next; who[n].bytes = 0; who[n].count = 0;
            n++;
        }
        if (i < n) {
            who[i].bytes += bsize(b);
            who[i].count++;
        }
    }
    if (report && total) {
        char line[120];
        snprintf(line, sizeof line, "%u bytes in %u blocks; heap top " DW2_PX " of " DW2_PX, total, blocks, DW2_PXA(heap_top), DW2_PXA(heap_hi));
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

/* DW2_DIGESTHEAP=1 (a digest run across widths): the heap as the digest compares it in both programs.
   - A block is given out zeroed: the digest hashes the units' padding bytes, which the game never writes, and in a
     block made over memory used before (the opening's second demo battle) each program's padding held whatever its
     own earlier blocks left there (the digests differed from tick 16261 to the end with the game the same).
   - The unit groups' block is kept when the game frees it (end_comalgo) until the game points unit_group
     elsewhere: the digest hashes the memory at unit_group every tick (platform.c) and the game keeps the pointer
     after the free, so otherwise each program hashes whatever its own later allocations put there, and the 64-bit
     program's blocks are larger and lie elsewhere.
   Without the variable nothing changes. */
extern unsigned char *unit_group;
static void *held_units;
static void heap_release(void *p);
static int digest_heap(void)
{
    static int on = -1;
    if (on < 0)
        on = getenv("DW2_DIGESTHEAP") != 0;
    return on;
}
#if __SIZEOF_POINTER__ == 8
/* DW2_HEAPFILL=N (64-bit, a check; not with DW2_DIGESTHEAP): every block given out, and every block freed, filled with
   the byte N (0x..: hex). With a byte such as 0xa5 a pointer of which the game wrote only four bytes (an int's room
   on x86-64) is no address at all, and the first use faults where it is read; a block read after its free reads the
   pattern. tools/pc_port/m64_check.sh's "user" test runs hosted Free Mode with it and the arena high in the address
   space (DW2_HEAPAT), as a player's run has the heap (no DW2_DIGESTHEAP). */
static void heap_fill(void *p, dw2_size_t n)
{
    static int fill = -2;
    if (fill == -2) {
        const char *e;
        fill = -1;                                   /* (before getenv: it may allocate) */
        e = getenv("DW2_HEAPFILL");
        if (e && *e) {
            int v = 0, base = 10;
            if (e[0] == '0' && (e[1] == 'x' || e[1] == 'X'))
                e += 2, base = 16;
            for (; *e; e++) {
                int d = *e >= '0' && *e <= '9' ? *e - '0' : (*e | 0x20) >= 'a' && (*e | 0x20) <= 'f' ? (*e | 0x20) - 'a' + 10 : 99;
                if (d >= base)
                    break;
                v = v * base + d;
            }
            fill = v & 0xff;
        }
    }
    if (fill >= 0 && n)
        __builtin_memset(p, fill, n);
}
#endif
static void release_units(void)
{
    if (held_units && (void *)unit_group != held_units) {
        void *p = held_units;
        held_units = 0;
        heap_release(p);
    }
}

/* Model data the drawing thread has yet to read. A figure drawn on the GPU goes into the queue as the address of its
   batches (native_model.c, skin_emit): the drawing thread copies them when it comes to that picture, so when it was
   behind and the game had let a screen's models go, the next file read into their place was drawn as a figure (the
   dark triangle over character select after a character was confirmed, 2026-12-22). For each 4 KB page of the arena:
   the range of such addresses in it and the last tick that drew one. Memory in such a range is given back, or read
   over from the disc, only once those pictures are drawn; for any other memory this is a look at the table. */
static struct drawn_page { unsigned int lo, hi, tick; } *drawn;       /* (offsets in the arena, both inclusive) */
int dw2_draw_pending(unsigned int tick);                              /* render_gpu.c */
void dw2_draw_drain(void);
void dw2_heap_drawn(const void *p, unsigned int tick)                 /* (the render thread) */
{
    dw2_uptr at = (dw2_uptr)p - heap_lo;
    struct drawn_page *d;
    unsigned int off = (unsigned int)at;
    if (at >= heap_hi - heap_lo)
        return;
    if (!drawn)
        __atomic_store_n(&drawn, dw2_big_alloc((unsigned int)((heap_hi - heap_lo) / 4096 + 1) * sizeof *drawn), __ATOMIC_RELEASE);
    d = &drawn[at / 4096];
    if (!d->hi || (d->tick != tick && !dw2_draw_pending(d->tick)))
        d->lo = d->hi = off;
    else if (off < d->lo)
        d->lo = off;
    else if (off > d->hi)
        d->hi = off;
    d->tick = tick;
}
void dw2_heap_reuse(const void *p, unsigned int n)
{
    const struct drawn_page *table = __atomic_load_n(&drawn, __ATOMIC_ACQUIRE);
    dw2_uptr at = (dw2_uptr)p - heap_lo, end = at + n, k;
    if (!table || !n || at >= heap_hi - heap_lo || end > heap_hi - heap_lo)
        return;
    for (k = at / 4096; k <= (end - 1) / 4096; k++)
        if (table[k].hi >= at && table[k].lo < end && table[k].hi && dw2_draw_pending(table[k].tick)) {
            dw2_draw_drain();
            return;
        }
}

void free(void *p)
{
    if (!p)
        return;
    if (pool_hi && (dw2_uptr)p - pool_lo < pool_size)
        return;                             /* (the display slots' pool: given back when it opens again) */
    if (heap_checking()) {
        void *fp;
        DW2_FRAME(fp);
        heap_verify("free", fp, 0, p);
    }
    release_units();
    if (p == (void *)unit_group && digest_heap()) {
        held_units = p;
        return;
    }
    {
        dw2_block *b = block_of(p);
        dw2_heap_reuse(p, (b->size & ~FREE) - (unsigned int)((char *)p - (char *)b));
    }
#if __SIZEOF_POINTER__ == 8
    {
        dw2_block *b = block_of(p);
        heap_fill(p, (b->size & ~FREE) - (dw2_size_t)((char *)p - (char *)b));
    }
#endif
    heap_release(p);
}

static void heap_release(void *p)
{
    dw2_block *b, *nb;
#if __SIZEOF_POINTER__ == 8
    dw2_heap_changes++;
#endif
    b = block_of(p);
    lock();
    b->size &= ~FREE;
    /* merge with the next block */
    nb = after(b);
    if ((dw2_uptr)nb < heap_top && (nb->size & FREE)) {
        unlink_block(nb);
        b->size += bsize(nb);
    }
    /* merge with the previous block */
    if ((dw2_uptr)b > heap_lo && b->prev_size) {
        dw2_block *pb = (dw2_block *)((char *)b - b->prev_size);
        if (pb->size & FREE) {
            unlink_block(pb);
            pb->size = (pb->size & ~FREE) + bsize(b);
            b = pb;
        }
    }
    nb = after(b);
    if ((dw2_uptr)nb >= heap_top) {      /* the top block: give it back */
        heap_top = (dw2_uptr)b;
        last_size = b->prev_size;
    } else {
        nb->prev_size = bsize(b);
        push_free(b);
    }
    unlock();
}

void *calloc(dw2_size_t a, dw2_size_t b)
{
    /* (memalign, not malloc: GCC makes a malloc whose block is then zeroed a call to calloc, which made this function
       jump to itself for ever in the 32-bit programs; nothing called calloc until EVERY UNIT DRAWN's slots) */
    dw2_size_t n = a * b;
    unsigned char *p = memalign(16, n);
    if (p)
        __builtin_memset(p, 0, n);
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
