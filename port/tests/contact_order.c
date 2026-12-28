/* Compare the x64 collision index with the original PC walk, including
   all writes made to earlier slots. From the root on the build guest:
   ccflags="-m64 -O2 -ffunction-sections -fdata-sections -Iport/include -Iinclude -DDW2_PLATFORM=1 -DDW2_REGION=1"
   gcc $ccflags -DDW2_TEST_LINEAR_CONTACTS -Dcheck_chara_coregion=linear_contacts \
       -c src/game_c/009_gsfunc/check_chara_coregion.c -o "$OUT/linear.o"
   gcc $ccflags -Wl,--gc-sections port/tests/contact_order.c "$OUT/linear.o" port/src/native_vu0.c -lm -o "$OUT/contact_order"
   "$OUT/contact_order" */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../src/game_c/009_gsfunc/check_chara_coregion.c"

extern void linear_contacts(void);
int dw2_disp_more;
CcUnit *gDData;
static Frame *f, *before, *expected;
static CcInfo side[2];
static unsigned seed = 0x5479bd31u;

static unsigned next_value(void)
{
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed;
}

static void compare(int n)
{
    size_t bytes = n * sizeof(Frame);
    memcpy(before, f, bytes);
    linear_contacts();
    memcpy(expected, f, bytes);
    memcpy(f, before, bytes);
    check_chara_coregion();
    for (int i = 0; i < n; i++)
        if (memcmp(&f[i], &expected[i], sizeof(Frame))) {
            fprintf(stderr, "contact mismatch at motion %d of %d, seed %u\n", i, n, seed);
            exit(1);
        }
}

int main(void)
{
    int limit = 2 * DISP_UNITS_MAX;
    unsigned mxcsr = 0x1f80u | (3u << 13) | (1u << 15) | (1u << 6);
    __asm__ volatile("ldmxcsr %0" : : "m"(mxcsr));
    gDData = calloc(limit, sizeof *gDData);
    f = calloc(limit, sizeof *f);
    before = calloc(limit, sizeof *before);
    expected = calloc(limit, sizeof *expected);
    assert(gDData && f && before && expected);
    side[1].allied = 1;
    /* The first movable body crosses cell 0 into cell 1 after a push.
       The next body in cell 2 can now touch it. A shared motion also
       appears in the lower half, where it must get the same new cell. */
    int slots[] = {55, 54, 53, 1};
    for (int i = 0; i < 4; ++i) {
        CcUnit *u = gDData + slots[i];
        u->active = 1;
        u->motion = f + (i == 3 ? 1 : i);
        u->info = side + 1;
    }
    f[0].motion = 79;
    f[0].pivot_x = 70;
    f[1].pivot_x = 126;
    f[2].pivot_x = 258;
    compare(3);
    assert(f[2].pivot_x > 258);

    for (int pass = 0; pass < 256; ++pass) {
        static const int sizes[] = {28, 32, 33, 63, 64, 65, 128, 257};
        dw2_disp_more = (pass == 255 ? DISP_UNITS_MAX : sizes[pass % 8]) - 28;
        int n = DISP_SLOTS;
        memset(f, 0, n * sizeof *f);
        for (int i = 0; i < n; ++i) {
            CcUnit *u = gDData + i;
            u->active = pass % 3 == 0 || next_value() % 5 != 0;
            u->kind = pass != 255 && next_value() % 40 == 0;
            u->info = side + (next_value() & 1);
            u->motion = f + ((i && next_value() % 29 == 0) ? i - 1 : i);
            f[i].rider = next_value() % 19 == 0 ? f : 0;
            f[i].motion = next_value() % 112;
            f[i].angle = ((int)(next_value() % 600) - 300) * .01f;
            int r = pass % 4 == 0 ? 128 : 8192;
            f[i].pivot_x = (int)(next_value() % (r * 2)) - r;
            f[i].pivot_y = (int)(next_value() % 400) - 200;
            f[i].pivot_z = (int)(next_value() % (r * 2)) - r;
            if (i % 23 == 0) f[i].pivot_x = i % 2 ? -16777344.0f : 16777344.0f;
        }
        compare(n);
    }
    puts("257 contact layouts matched, including 6144 slots");
    return 0;
}
