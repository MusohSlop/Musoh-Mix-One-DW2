/* The heap waits for the drawing thread exactly when memory it has yet to read is given back or read over.
   gcc -m64 -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections -Iport/include -Iinclude \
       -DDW2_PLATFORM=1 -DDW2_REGION=1 port/tests/heap_reuse.c -o "$OUT/heap_reuse"
   "$OUT/heap_reuse" */
#define malloc dw2_test_malloc
#define free dw2_test_free
#define calloc dw2_test_calloc
#define realloc dw2_test_realloc
#define memalign dw2_test_memalign
#define aligned_alloc dw2_test_aligned_alloc
#define posix_memalign dw2_test_posix_memalign
#define valloc dw2_test_valloc
#define malloc_usable_size dw2_test_usable
#include "../src/heap.c"
#undef malloc
#undef free
#undef calloc
#undef realloc

int printf(const char *format, ...);
unsigned char *unit_group;
char __dw2_data_start[1], __dw2_code_start[1], __dw2_code_end[1];
unsigned int dw2_packet_canon(__UINTPTR_TYPE__ w) { (void)w; return 0; }
void dw2_log(const char *a, const char *b) { (void)a; (void)b; }
#ifndef DW2_HOST_WINDOWS
__thread unsigned char dw2_thread_block_storage[DW2_HOST_TLS_BYTES] __attribute__((aligned(16)));
#endif

static unsigned int drawing;               /* the tick being drawn */
static int queued, drains;                 /* anything in the queue; how often the heap waited */
int dw2_draw_pending(unsigned int tick) { return queued && (int)(tick - drawing) >= 0; }
void dw2_draw_drain(void) { drains += queued; queued = 0; }

static int failed;
#define CHECK(c) do { if (!(c)) { printf("line %d: %s\n", __LINE__, #c); failed = 1; } } while (0)
static int waits(void) { int n = drains; drains = 0; return n; }

int main(void)
{
    char *before = dw2_test_malloc(64), *model = dw2_test_malloc(50000), *after_ = dw2_test_malloc(64), *old, *aligned;
    dw2_heap_reuse(model, 50000);
    CHECK(!waits());                        /* nothing was ever drawn */
    drawing = 10; queued = 1;
    dw2_heap_drawn(model, 10);
    dw2_heap_drawn(model + 30000, 11);
    dw2_test_free(before);                  /* its neighbours, on the same pages, are free to go */
    dw2_test_free(after_);
    CHECK(!waits());
    dw2_heap_reuse(model + 30001, 100);     /* beside the address, not over it */
    CHECK(!waits());
    dw2_heap_reuse(model + 29990, 11);      /* a disc read over it */
    CHECK(waits() == 1);
    queued = 1; drawing = 11;
    dw2_test_free(model);                   /* the later picture is still queued */
    CHECK(waits() == 1);
    dw2_test_free(dw2_test_malloc(50000));  /* the same place again: those pictures are drawn */
    CHECK(!waits());

    old = dw2_test_malloc(9000);
    queued = 1; drawing = 20;
    dw2_heap_drawn(old, 20);
    drawing = 21;                           /* drawn meanwhile, other pictures queued: no wait */
    dw2_test_free(old);
    CHECK(!waits());

    aligned = dw2_test_memalign(128, 9000);
    dw2_heap_drawn(aligned, 21);
    dw2_test_free(aligned);
    CHECK(waits() == 1);

    queued = 1;                             /* a tick counter that wraps */
    old = dw2_test_malloc(100);
    drawing = 0xffffffffu;
    dw2_heap_drawn(old, 0);
    dw2_test_free(old);
    CHECK(waits() == 1);

    queued = 1;                             /* outside the arena, and the display slots' pool starting over */
    dw2_heap_drawn(&failed, 5);
    dw2_heap_reuse(&failed, 4);
    CHECK(!waits());
    dw2_heap_pool(1);
    dw2_heap_pool(0);
    CHECK(waits() == 1);
    printf(failed ? "heap_reuse: FAILED\n" : "heap_reuse: ok\n");
    return failed;
}
