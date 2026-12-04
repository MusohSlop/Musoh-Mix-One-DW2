/* port/src/digest64.c: the tick digest of the 64-bit program, word for word the 32-bit program's (native plan
   section 13, "64-bit"; lane native-m64-port).

   The 32-bit program hashes four objects of the game's state (platform.c digest: maindata, group_info,
   gPlayerData, the unit groups at unit_group), every 4-byte word as dw2_canon_word gives it: a pointer as the
   address it had in the window build (heap.c). The 64-bit program's objects have other layouts (a pointer is 8
   bytes: the battle unit is 0x280 bytes, not 0x250). With DW2_WIDEMAP=file it hashes the same words as the
   32-bit program: each member read at its 64-bit offset and put at its 32-bit one, each pointer as the 32-bit
   program's canonical word for the same object. Then a 64-bit run compares with a 32-bit run's digest tick for
   tick (digest_compare.py).

   The map (tools/pc_port/digest_map.py, from the two programs' symbols and DWARF), lines of text:
       obj K SIZE32 STRIDE32 STRIDE64 COUNT    object K (0 maindata, 1 group_info, 2 gPlayerData, 3 the unit groups)
       seg KIND OFF32 OFF64 LEN                its parts per element: c copied, p a pointer (LEN 4), z zero,
                                               r a DW2_REL32 word (4 bytes in both: its target's offset from
                                               group_info here, dw2_fileptr.h; a pointer in the 32-bit program),
                                               h a DW2_HEAP32 word (its target's offset in the heap arena plus
                                               one here; a pointer in the 32-bit program)
       sym OFF64 SIZE64 CANON32 SIZE32         a symbol of this program (OFF64 from __executable_start) and the
                                               32-bit program's canonical address of the same symbol
   A heap pointer: the block it points into is found by its allocation number; DW2_ALLOCMAP names the 32-bit
   run's allocation log (heap.c, DW2_ALLOCLOG), which says where the 32-bit program's block of that number lay.
   An offset inside a block or a symbol is the same in both when the sizes are, else it is taken in proportion
   when that is exact (an array of the larger element), else the word is marked (0xdead0000 | the offset's low
   16 bits) and the digest will say so. */
#if __SIZEOF_POINTER__ == 8
#include "dw2_word.h"

char *getenv(const char *name);
int open(const char *path, int flags, ...);
int close(int fd);
long read(int fd, void *buf, __SIZE_TYPE__ n);
void dw2_log(const char *a, const char *b);
void *dw2_big_alloc(unsigned int size);
int snprintf(char *out, __SIZE_TYPE__ size, const char *format, ...);
unsigned int dw2_packet_canon(__UINTPTR_TYPE__ w);                      /* named_memory.c */
void dw2_heap_bounds(dw2_uptr *lo, dw2_uptr *hi);                       /* heap.c */
unsigned int dw2_heap_size32(void);                                     /* heap.c */
extern unsigned int dw2_heap_changes;
void dw2_heap_each(void (*fn)(void *ctx, dw2_uptr block, dw2_uptr end, unsigned int serial, unsigned int asked),
                   void *ctx);
extern char __executable_start[], _end[], __dw2_code_end[];
extern unsigned char maindata[], group_info[], gPlayerData[];
extern unsigned char *unit_group;

typedef unsigned int u32;
#define HDR64 32u                         /* heap.c's block header (64-bit) */

/* ---------------------------------------------------------------- the map */

typedef struct { char kind; u32 off32, off64, len; } dseg;
typedef struct { u32 size32, stride32, stride64, count, nseg, first; } dobj;
typedef struct { u32 off64, size64, canon32, size32; } dsym;
#define MAX_SEG 65536
#define MAX_SYM 131072
static dseg *segs;
static dobj objs[4];
static dsym *syms;
static u32 nsegs, nsyms;
static int map_state;                     /* 0 not read, 1 read, -1 none */

/* the 32-bit run's allocations: [k] for allocation k + 1 (heap.c numbers from 1) */
static u32 (*allocs)[3], nallocs, heap_canon32;

static char *slurp(const char *path, u32 *len)
{
    int fd = open(path, 0);
    char *buf;
    u32 cap = 64u << 20, n = 0;
    long r;
    if (fd < 0)
        return 0;
    buf = dw2_big_alloc(cap);
    while (n < cap - 1 && (r = read(fd, buf + n, cap - 1 - n)) > 0)
        n += (u32)r;
    close(fd);
    buf[n] = 0;
    *len = n;
    return buf;
}

static u32 num(char **p, int base)
{
    u32 v = 0;
    while (**p == ' ' || **p == '\t')
        (*p)++;
    for (;; (*p)++) {
        char c = **p;
        int d = c >= '0' && c <= '9' ? c - '0' : base == 16 && (c | 32) >= 'a' && (c | 32) <= 'f' ? (c | 32) - 'a' + 10 : -1;
        if (d < 0)
            break;
        v = v * (u32)base + (u32)d;
    }
    return v;
}

static int map_load(void)
{
    const char *path = getenv("DW2_WIDEMAP"), *apath = getenv("DW2_ALLOCMAP");
    char *t, *p, line[96];
    u32 len, k = 0;
    int cur = -1;
    if (map_state)
        return map_state > 0;
    map_state = -1;
    if (!path || !(t = slurp(path, &len))) {
        dw2_log("digest (64-bit): no DW2_WIDEMAP: each object is hashed as it lies in this program, which no "
                "32-bit run can match", 0);
        return 0;
    }
    segs = dw2_big_alloc(MAX_SEG * sizeof *segs);
    syms = dw2_big_alloc(MAX_SYM * sizeof *syms);
    for (p = t; *p; ) {
        if (p[0] == 'o' && p[1] == 'b' && p[2] == 'j') {
            p += 3;
            k = num(&p, 10);
            if (k < 4) {
                cur = (int)k;
                objs[k].size32 = num(&p, 16);
                objs[k].stride32 = num(&p, 16);
                objs[k].stride64 = num(&p, 16);
                objs[k].count = num(&p, 10);
                objs[k].first = nsegs;
                objs[k].nseg = 0;
            }
        } else if (p[0] == 's' && p[1] == 'e' && p[2] == 'g' && cur >= 0 && nsegs < MAX_SEG) {
            dseg *s = &segs[nsegs++];
            p += 3;
            while (*p == ' ')
                p++;
            s->kind = *p++;
            s->off32 = num(&p, 16);
            s->off64 = num(&p, 16);
            s->len = num(&p, 16);
            objs[cur].nseg++;
        } else if (p[0] == 's' && p[1] == 'y' && p[2] == 'm' && nsyms < MAX_SYM) {
            dsym *s = &syms[nsyms++];
            p += 3;
            s->off64 = num(&p, 16);
            s->size64 = num(&p, 16);
            s->canon32 = num(&p, 16);
            s->size32 = num(&p, 16);
        }
        while (*p && *p != '\n')
            p++;
        if (*p)
            p++;
    }
    if (apath && (t = slurp(apath, &len)) && len >= 12 && ((u32 *)t)[0] == 0x41325744u) {
        heap_canon32 = ((u32 *)t)[2];
        allocs = (u32 (*)[3])(t + 12);
        nallocs = (len - 12) / 12;
    } else
        dw2_log("digest (64-bit): no DW2_ALLOCMAP (a 32-bit run's DW2_ALLOCLOG): heap pointers are not the 32-bit "
                "program's", 0);
    snprintf(line, sizeof line, "%u parts, %u symbols, %u allocations of the 32-bit run", nsegs, nsyms, nallocs);
    dw2_log("digest (64-bit): the 32-bit layout from DW2_WIDEMAP: ", line);
    map_state = 1;
    return 1;
}

/* ---------------------------------------------------------------- pointers as the 32-bit program's words */

typedef struct { dw2_uptr block, end; u32 serial, asked; } hblk;
static hblk *blocks;
static u32 nblocks, cap_blocks, built_at = 0xffffffffu;

/* every block seen live, by allocation number: a pointer the game keeps into a block it has since freed (the
   units' model pointers after a stage's models go) is the 32-bit program's word for the same place in the same
   allocation, as dw2_canon_word gives any address there */
static hblk *seen;
static u32 seen_cap;

static void take(void *ctx, dw2_uptr block, dw2_uptr end, unsigned int serial, unsigned int asked)
{
    (void)ctx;
    if (serial && serial < seen_cap) {
        seen[serial].block = block;
        seen[serial].end = end;
        seen[serial].serial = serial;
        seen[serial].asked = asked;
    }
    if (nblocks < cap_blocks) {
        blocks[nblocks].block = block;
        blocks[nblocks].end = end;
        blocks[nblocks].serial = serial;
        blocks[nblocks].asked = asked;
        nblocks++;
    }
}

static const hblk *block_at(dw2_uptr p)
{
    u32 lo = 0, hi;
    if (built_at != dw2_heap_changes) {
        if (!blocks) {
            cap_blocks = 1u << 20;
            blocks = dw2_big_alloc(cap_blocks * sizeof *blocks);
            seen_cap = nallocs + 1;
            seen = dw2_big_alloc(seen_cap * sizeof *seen);
        }
        nblocks = 0;
        dw2_heap_each(take, 0);
        built_at = dw2_heap_changes;
    }
    hi = nblocks;
    while (lo < hi) {
        u32 m = (lo + hi) / 2;
        if (blocks[m].end <= p)
            lo = m + 1;
        else
            hi = m;
    }
    if (lo < nblocks && blocks[lo].block <= p)
        return &blocks[lo];
    {   /* not in a live block: the latest allocation seen that held the address */
        static u32 last;
        u32 k;
        if (last && last < seen_cap && seen[last].block <= p && p < seen[last].end)
            return &seen[last];
        for (k = seen_cap; k-- > 1;)
            if (seen[k].serial && seen[k].block <= p && p < seen[k].end) {
                last = k;
                return &seen[k];
            }
    }
    return 0;
}

/* the unit groups' element map: an offset inside one group of this program as the 32-bit one's */
static int group_off(const dobj *o, u32 d64, u32 *d32)
{
    u32 g = d64 / o->stride64, r = d64 % o->stride64, i;
    for (i = 0; i < o->nseg; i++) {
        const dseg *s = &segs[o->first + i];
        u32 n64 = s->kind == 'p' ? 8 : s->kind == 'r' ? 4 : s->len;
        if (r >= s->off64 && r < s->off64 + n64 && s->kind != 'z') {
            *d32 = g * o->stride32 + s->off32 + (s->kind == 'p' ? 0 : r - s->off64);
            return 1;
        }
    }
    return 0;
}

/* an offset d64 into something of `size64` bytes here and `size32` in the 32-bit program */
static int inner(u32 d64, u32 size64, u32 size32, u32 *d32)
{
    if (size64 == size32 || !d64) {
        *d32 = d64;
        return 1;
    }
    if (size64 && ((unsigned long long)d64 * size32) % size64 == 0) {
        *d32 = (u32)((unsigned long long)d64 * size32 / size64);
        return 1;
    }
    return 0;
}

/* ---------------------------------------------------------------- records carved from a heap block

   The field heaps (the cobj, gobj, fobj, line and unit-line heaps: one malloc each, records carved in order by
   bumping a pointer) hold records of several sizes, each larger on x86-64 by its own amount, so an offset into the
   block is not in proportion to the 32-bit one. The carvers tell each record's two sizes (dw2_carve64, from the
   64-bit branches of the game's allocators), and a pointer into a carved record is the 32-bit program's word for
   the same record: its block's place, the 32-bit sizes of the records carved before it in the block, its offset
   in the record. */
typedef struct { dw2_uptr at, chain; u32 size64, size32, off32; } carve;
static carve *carves;                     /* by address */
static u32 ncarves, carve_cap;

void dw2_carve64(const void *piece, unsigned int size64, unsigned int size32)
{
    dw2_uptr at = (dw2_uptr)piece, end = at + size64;
    u32 lo = 0, hi, drop = 0;
    carve *c;
    if (!piece || !size64)
        return;
    if (!carves) {
        carve_cap = 1u << 18;
        carves = dw2_big_alloc(carve_cap * sizeof *carves);
    }
    hi = ncarves;
    while (lo < hi) {                     /* the first record that ends after `at` */
        u32 m = (lo + hi) / 2;
        if (carves[m].at + carves[m].size64 <= at)
            lo = m + 1;
        else
            hi = m;
    }
    while (lo + drop < ncarves && carves[lo + drop].at < end)
        drop++;                           /* records of an earlier heap that the new one lies over */
    if (drop == 0) {
        if (ncarves == carve_cap)
            return;
        __builtin_memmove(&carves[lo + 1], &carves[lo], (ncarves - lo) * sizeof *carves);
        ncarves++;
    } else if (drop > 1) {
        __builtin_memmove(&carves[lo + 1], &carves[lo + drop], (ncarves - lo - drop) * sizeof *carves);
        ncarves -= drop - 1;
    }
    c = &carves[lo];
    c->at = at;
    c->size64 = size64;
    c->size32 = size32;
    if (lo && c[-1].at + c[-1].size64 == at) {        /* the next record of a heap */
        c->chain = c[-1].chain;
        c->off32 = c[-1].off32 + c[-1].size32;
    } else {                                          /* the first: the heap's block starts with it */
        c->chain = at;
        c->off32 = 0;
    }
}

/* the 32-bit offset of p in its block (whose user part starts at `user`) when p lies in a record carved from it */
static int carved_off(dw2_uptr p, dw2_uptr user, u32 *d32)
{
    u32 lo = 0, hi = ncarves, in;
    const carve *c;
    while (lo < hi) {
        u32 m = (lo + hi) / 2;
        if (carves[m].at <= p)
            lo = m + 1;
        else
            hi = m;
    }
    if (!lo)
        return 0;
    c = &carves[lo - 1];
    if (p >= c->at + c->size64 || c->chain != user)
        return 0;
    in = (u32)(p - c->at);
    if (in && c->size64 != c->size32) {   /* inside a record of another size: in proportion when that is exact */
        if (((unsigned long long)in * c->size32) % c->size64)
            return 0;
        in = (u32)((unsigned long long)in * c->size32 / c->size64);
    }
    *d32 = c->off32 + in;
    return 1;
}

static u32 canon_serial;                  /* the allocation the last heap pointer went through (0: none) */

static u32 canon_ptr(dw2_uptr p)
{
    dw2_uptr lo, hi;
    u32 d32, c;
    canon_serial = 0;
    if (!p)
        return 0;
    dw2_heap_bounds(&lo, &hi);
    if (p - lo < hi - lo) {
        const hblk *b = block_at(p);
        u32 k, align;
        dw2_uptr user;
        if (!b || !allocs || !b->serial || b->serial > nallocs)
            return 0xdead0000u | 0xffffu;
        canon_serial = b->serial;
        k = b->serial - 1;
        align = allocs[k][2];
        user = align > 16 ? (b->block + HDR64 + 16 + align - 1) & ~(dw2_uptr)(align - 1) : b->block + HDR64;
        if (p < user)
            return 0xdead0000u | 0xfffeu;
        if (objs[3].count && unit_group && user == (dw2_uptr)unit_group) {
            if (!group_off(&objs[3], (u32)(p - user), &d32))
                return 0xdead0000u | ((u32)(p - user) & 0xffffu);
        } else if (ncarves && carved_off(p, user, &d32)) {
            /* a record carved from a field heap */
        } else if (!inner((u32)(p - user), b->asked, allocs[k][1], &d32))
            return 0xdead0000u | ((u32)(p - user) & 0xffffu);
        return heap_canon32 + allocs[k][0] + d32;
    }
    if (p >= (dw2_uptr)__executable_start && p < (dw2_uptr)(__dw2_code_end > _end ? __dw2_code_end : _end)) {
        u32 off = (u32)(p - (dw2_uptr)__executable_start), a = 0, z = nsyms;
        while (a < z) {                     /* the last symbol that starts at or below off */
            u32 m = (a + z) / 2;
            if (syms[m].off64 <= off)
                a = m + 1;
            else
                z = m;
        }
        if (a && off - syms[a - 1].off64 <= syms[a - 1].size64) {
            const dsym *s = &syms[a - 1];
            if (inner(off - s->off64, s->size64, s->size32, &d32))
                return s->canon32 + d32;
        }
        return 0xdead0000u | (off & 0xffffu);
    }
    c = dw2_packet_canon(p);
    return c ? c : (u32)p;
}

/* ---------------------------------------------------------------- the objects */

static unsigned char *wide[4];
static u32 wide_cap[4];

/* the pointer words' last values: a word the game has not changed keeps the word it was given, as the 32-bit
   program's does (dw2_canon_word maps an address the same way whatever lies there now). Without this a pointer
   the game keeps into a block it has freed changes its word when a later allocation covers the place (the
   opening's units' frame motions at tick 9761: the arena of the next scene), though nothing in the game moved. */
typedef struct { dw2_uptr raw; u32 word, serial; } memo;
static memo *memos[4];
static u32 memo_cap[4];
static const unsigned char *memo_src[4];

static u32 canon_kept(int k, u32 at32, dw2_uptr raw, u32 (*fresh)(dw2_uptr))
{
    memo *m = &memos[k][at32 / 4];
    u32 w = fresh(raw);
    if (raw && m->raw == raw && m->serial && canon_serial != m->serial)
        return m->word;                   /* the same word over a block made since: the word it had */
    m->raw = raw;
    m->word = w;
    m->serial = canon_serial;
    return w;
}

/* object k (0 maindata, 1 group_info, 2 gPlayerData, 3 the unit groups) as the 32-bit program hashes it, and its
   size; 0 when the game has not made it (the unit groups before a battle) */
const unsigned char *dw2_wide_object(int k, unsigned int *size)
{
    const unsigned char *src = k == 0 ? maindata : k == 1 ? group_info : k == 2 ? gPlayerData : unit_group;
    static const u32 sizes32[4] = { 0x3e00, 0x9f60, 0x30, 145 * 5344 };
    const dobj *o = &objs[k];
    unsigned char *out;
    u32 e, i;
    if (!src)
        return 0;
    if (!map_load() || !o->size32) {
        *size = sizes32[k];
        return src;
    }
    if (wide_cap[k] < o->size32) {
        wide[k] = dw2_big_alloc(o->size32);
        wide_cap[k] = o->size32;
    }
    out = wide[k];
    __builtin_memset(out, 0, o->size32);
    if (memo_cap[k] < o->size32 / 4 + 1 || memo_src[k] != src) {
        if (memo_cap[k] < o->size32 / 4 + 1) {
            memos[k] = dw2_big_alloc((o->size32 / 4 + 1) * sizeof(memo));
            memo_cap[k] = o->size32 / 4 + 1;
        }
        __builtin_memset(memos[k], 0, memo_cap[k] * sizeof(memo));
        memo_src[k] = src;
    }
    for (e = 0; e < (o->count ? o->count : 1); e++) {
        const unsigned char *s64 = src + (dw2_uptr)e * o->stride64;
        unsigned char *s32 = out + e * o->stride32;
        u32 room = o->count ? o->stride32 : o->size32;
        for (i = 0; i < o->nseg; i++) {
            const dseg *g = &segs[o->first + i];
            if (g->off32 + (g->kind == 'p' || g->kind == 'r' || g->kind == 'h' ? 4 : g->len) > room)
                continue;
            if (g->kind == 'c')
                __builtin_memcpy(s32 + g->off32, s64 + g->off64, g->len);
            else if (g->kind == 'r') {     /* a DW2_REL32 word (dw2_fileptr.h): its target's offset from group_info */
                int off;
                u32 w;
                __builtin_memcpy(&off, s64 + g->off64, 4);
                w = off ? canon_kept(k, (u32)(s32 + g->off32 - out), (dw2_uptr)group_info + (dw2_uptr)(long)off,
                                     canon_ptr) : 0;
                __builtin_memcpy(s32 + g->off32, &w, 4);
            } else if (g->kind == 'h') {     /* a DW2_HEAP32 word (dw2_fileptr.h): its target's arena offset plus one */
                u32 off, w;
                dw2_uptr lo, hi;
                __builtin_memcpy(&off, s64 + g->off64, 4);
                dw2_heap_bounds(&lo, &hi);
                w = off ? canon_kept(k, (u32)(s32 + g->off32 - out), lo + off - 1u, canon_ptr) : 0;
                __builtin_memcpy(s32 + g->off32, &w, 4);
            } else if (g->kind == 'p') {
                dw2_uptr v;
                u32 w;
                __builtin_memcpy(&v, s64 + g->off64, 8);
                w = canon_kept(k, (u32)(s32 + g->off32 - out), v, canon_ptr);
                __builtin_memcpy(s32 + g->off32, &w, 4);
            }
        }
    }
    /* a number that falls into the 32-bit run's arena (a digest run puts it at 0xa4000000: heap.c heap_arena),
       as the 32-bit program's dw2_canon_word takes it: for a pointer (a member of bytes such as a group's 00 02 00 a5
       is one). The pointers above are canonical already, none of them in that range. */
    if (heap_canon32) {
        u32 lo32 = 0xa4000000u, n32 = dw2_heap_size32(), w;
        for (i = 0; i + 4 <= o->size32; i += 4) {
            __builtin_memcpy(&w, out + i, 4);
            if (w - lo32 < n32) {
                w = w - lo32 + heap_canon32;
                __builtin_memcpy(out + i, &w, 4);
            }
        }
    }
    *size = o->size32;
    return out;
}
#endif
