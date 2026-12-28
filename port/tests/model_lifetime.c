/* Exercise validation and draw-queue lifetime separately. Synthetic meshes only.
   gcc -m64 -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections -Iport/include -Iinclude \
       -DDW2_PLATFORM=1 -DDW2_REGION=1 port/tests/model_lifetime.c -o "$OUT/model_lifetime"
   "$OUT/model_lifetime" */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../src/native_model.c"

unsigned int dw2_heap_changes = 1;
static int in_heap = 1;
int dw2_in_heap(__UINTPTR_TYPE__ address) { return address && in_heap; }

static unsigned char arena[5 * 1024 * 1024] __attribute__((aligned(16)));
static unsigned int allocated;
void *dw2_big_alloc(unsigned int bytes)
{
    void *mem = arena + allocated;
    allocated += (bytes + 15u) & ~15u;
    assert(allocated <= sizeof arena);
    return mem;
}

static unsigned definitions, references, direct, flushed;
static r_skin_item sent[R_SK_SLOTS];
static unsigned published[R_SK_SLOTS];
static r_skin_item last;

void r_object(__UINTPTR_TYPE__ address, unsigned int qwc) { assert(address && qwc); }
unsigned int dw2_draw_tick_sent;
static const void *drawn;
void dw2_heap_drawn(const void *p, unsigned int tick) { assert(p && tick == dw2_draw_tick_sent); drawn = p; }
void r_skin_template(r_skin_list *list, u32 count, u32 slot)
{
    assert(count == 1 && slot < R_SK_SLOTS);
    if (list) {
        definitions++;
        sent[slot] = list->rows[0];
        published[slot] = skin_generation;
    } else {
        references++;
        assert(published[slot] == skin_generation);
    }
    last = sent[slot];
}
void r_skin_list_send(r_skin_list *list, u32 count) { assert(list && count); flushed++; }
void r_skin(const void *mesh, u32 bytes, u32 count, u32 kind, u32 bone,
            const unsigned long long *pairs, u32 prim)
{
    assert(mesh && bytes && count && pairs);
    direct++;
}

/* The fallback must keep a wide attachment's visible triangles without
   weakening the vertical and depth cuts or moving the 4:3 boundary. */
static void attachment_guard_test(void)
{
    u32 in[13 * 4] = {0}, out[13 * 4], unit[14 * 4] = {0};
    const v4 points[] = {{2388,2048,1,1}, {2467,2048,1,1}, {2496,2048,1,1},
                         {2467,2389,1,1}, {2467,2048,100,1}};
    in[12] = 3;
    unit_near[0] = unit_near[1] = 100;
    for (int i = 0; i < 4; i++) screen_rows[i][i] = 1;
    for (int i = 0; i < 5; i++) {
        memcpy(in + 12 * 4, points + i, sizeof(v4));
        for (int wide = 0; wide <= 1; wide++) {
            assert(draw_batch_nw(in, out, unit, 0, 0, 0, 2388.0f + wide * 107) == 13);
            assert(!!(out[13 * 4 - 1] & 0x8000) == (i > wide));
        }
    }
}

int main(void)
{
    /* 19 quadwords containing three vertices, an MSCAL and two NOPs. */
    u32 data[80] = {0}, *in = data + 1;
    nref part = {0, 20, data, 0};
    nheader h = {{0}, data, 1, &part};
    u32 epoch = model_epoch(h.refs);
    r_skin_item first;
    data[0] = 0x6c138000;
    data[77] = 0x14000000;
    in[4] = 31;
    in[6] = 8;
    in[8] = 123;
    in[10] = 6;
    in[12] = 3;
    in[13] = 1 << 14;
    assert(epoch && model_shape(&h, epoch) && skin_blocks_ok(&part, 1, epoch));
    skin_generation = 1;
    skin_emit(&part, 1, 0, 32, 0, epoch);
    first = last;
    assert(drawn == data);                  /* the heap keeps what the queue points to */
    assert(first.wrap == 31 && first.count == 3 && first.descriptor == (32ull << 32) + 123);
    skin_emit(&part, 1, 0, 32, 0, epoch);
    assert(definitions == 1 && references == 1);
    skin_generation++;
    /* The render thread still owns its queued generation. */
    dw2_heap_changes++;
    skin_emit(&part, 1, 0, 32, 0, epoch);
    assert(definitions == 2 && references == 1 && !memcmp(&first, &last, sizeof last));
    skin_emit(&part, 1, 1, 12, 132, epoch);
    assert(last.bone == 132 && (last.flags & R_SK_WEAPON) && last.descriptor == (12ull << 32) + 123);
    /* A new file may have exactly the old addresses, sizes and palette. */
    epoch = model_epoch(h.refs);
    data[77] = 0;
    assert(!model_shape(&h, epoch));
    data[77] = 0x14000002;
    in[13] = 0;
    assert(model_shape(&h, epoch) && !skin_blocks_ok(&part, 1, epoch));
    in[13] = 1 << 14;
    in[4] = 42;
    assert(skin_blocks_ok(&part, 1, epoch));
    skin_emit(&part, 1, 0, 32, 0, epoch);
    assert(last.wrap == 42);
    /* Force slot replacement, then revisit each palette in reverse order.
       The submission must always carry its own rows or a current definition. */
    for (int pass = 0; pass < 2; pass++) {
        skin_generation++;
        for (u32 j = 0; j < 2 * R_SK_SLOTS; j++) {
            u32 y = pass ? 2 * R_SK_SLOTS - 1 - j : j;
            skin_emit(&part, 1, 0, y, 0, epoch);
            assert(last.wrap == 42 && last.descriptor == ((unsigned long long)y << 32) + 123);
        }
    }
    /* A list spanning two packets cannot leave a reusable partial definition. */
    {
        static u32 long_data[80 * (R_SK_MAX + 1)];
        nref many = {0, 20 * (R_SK_MAX + 1), long_data, 0};
        u32 before = definitions + references;
        for (int i = 0; i <= R_SK_MAX; i++)
            memcpy(long_data + i * 80, data, sizeof data);
        for (int i = 0; i < 2; i++) {
            skin_generation++;
            skin_emit(&many, 1, 0, 32, 0, epoch);
        }
        assert(flushed == 4 && definitions + references == before);
    }
    /* Untracked allocations and unusual state writes must not be reused. */
    in_heap = 0;
    epoch = model_epoch(h.refs);
    assert(epoch == 0);
    for (int i = 0; i < 2; i++) {
        skin_generation++;
        in[4]++;
        skin_emit(&part, 1, 0, 32, 0, epoch);
        assert(last.wrap == in[4]);
    }
    skin_generation++;
    in[6] = 0;
    skin_emit(&part, 1, 0, 32, 0, epoch);
    assert(direct == 1 && flushed == 4);
    attachment_guard_test();
    puts("model validation, reload, queue lifetime and fallback passed");
    return 0;
}
