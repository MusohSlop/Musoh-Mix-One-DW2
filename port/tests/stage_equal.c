/* Differential test for the battle stage's x64 THIRD, from the checkout:
   gcc -m64 -O2 -msse2 -mfpmath=sse -ffunction-sections -fdata-sections -Wl,--gc-sections \
       -DDW2_PLATFORM=1 -DDW2_REGION=1 -Iport/include port/tests/stage_equal.c -o "$OUT/stage_equal"
   "$OUT/stage_equal" [batches] [timed iterations]
   Uses synthetic data only. The comparison includes every output word, final
   clip flags and the count words the program consumes in its input. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define DW2_TEST_THIRD
#include "../src/native_stage.c"

void dw2_log(const char *prefix, const char *line)
{
    fprintf(stderr, "%s%s\n", prefix, line);
    exit(1);
}

static u32 seed = 0x15166513;
static u32 next_bits(void)
{
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed;
}

static u32 sample(int mode)
{
    static const u32 special[] = {
        0, 0x80000000u, 1, 0x807fffff, 0x00800000, 0x80800000, 0xbf800000, 0x3f800000,
        0x7f800000, 0xff800000, 0x7fc01337, 0xffa01337, 0x7f7fffff, 0xff7fffff, 0x4f000000, 0xcf000000
    };
    u32 x = next_bits();
    if (mode == 1)
        return x;
    if (mode == 2)
        return special[x & 15];
    return fbits((float)(int)(x % 65537) * (1.0f / 1024.0f) - 32.0f);
}

static u32 image[4 * 0x106], old_in[IN_QW * 4], new_in[IN_QW * 4], old_out[4 * 256], new_out[4 * 256];

/* Alternate complete images and sparse V2/V3/V4 writes, including gaps, overlaps,
   an empty tag after a short segment and partially written rejected segments. */
static int layout_equal(void)
{
    u32 src[IN_QW * 4 + 12], i, j;
    in_mem = new_in;
    memset(in_mem, 0x88, sizeof new_in);
    for (i = 0; i < 10000; i++) {
        u32 n = next_bits() % IN_QW;
        memset(old_in, 0, sizeof old_in);
        if (i % 3 == 0) {
            for (j = 0; j < n * 4; j++)
                src[j + 8] = old_in[j] = next_bits();
            if (!lay_out(src, n * 4 + 12))
                return 0;
        } else {
            u32 used = 0, at = 0, seg, bad = i % 5 == 0;
            for (seg = 0; seg < 5; seg++) {
                u32 width = 2 + next_bits() % 3, count = 1 + next_bits() % 64;
                u32 start = next_bits() % (IN_QW + 1 - count);
                src[used++] = ((0x5cu + width * 4) << 24) | (count << 16) | 0x8000 | start;
                for (j = 0; j < count * width; j++)
                    src[used++] = old_in[4 * (start + j / width) + j % width] = next_bits();
            }
            src[used++] = bad ? 0x6c018000u : 0x17000000u;
            if (lay_segment(src, used, &at) != !bad)
                return 0;
        }
        if (memcmp(old_in, new_in, sizeof old_in))
            return 0;
        if (in_written < IN_QW && !stage_file_run(IN_QW - 1))
            return 0;
    }
    return 1;
}

static int clip_equal(int mode)
{
    v4 p;
    int j;
    u32 ref = 0;
    double w;
    for (j = 0; j < 4; j++)
        p[j] = bitsf(sample(mode));
    w = __builtin_fabs(vu_in(p[3]));
    for (j = 0; j < 3; j++) {
        if (vu_in(p[j]) > w) ref |= 1u << (j * 2);
        if (vu_in(p[j]) < -w) ref |= 2u << (j * 2);
    }
    return ref == clip_bits(p);
}

static u32 batch(int mode, int ground)
{
    u32 g, s, i, q = 1;
    for (i = 0; i < 31 * 4; i++)
        st.vf[i / 4][i % 4] = bitsf(sample(mode));
    st_I = mode ? bitsf(sample(mode)) : 255.0f;
    image[0] = ground ? 12 : 1 + next_bits() % 3;
    for (g = 0; g < image[0]; g++) {
        u32 sets = ground ? 1 : 1 + next_bits() % 2;
        image[q * 4] = sets;
        for (i = 4; i < 16; i++)
            image[q * 4 + i] = next_bits();
        q += 4;
        for (s = 0; s < sets; s++) {
            u32 n = ground ? 4 : 1 + next_bits() % 10;
            image[q * 4] = n;
            image[q * 4 + 1] = DW2_RUN_VERTICES_PRIM;
            image[q * 4 + 2] = next_bits();
            image[q * 4 + 3] = next_bits();
            q++;
            for (i = 0; i < n * 16; i++)
                image[q * 4 + i] = sample(mode);
            q += n * 4;
        }
    }
    return q * 16;
}

static double timed(u32 (*fn)(u32 *, u32, u32 *), u32 bytes, int loops)
{
    clock_t start = clock();
    u32 c = 0;
    int i;
    in_mem = new_in;
    for (i = 0; i < loops; i++) {
        memcpy(in_mem, image, bytes);
        if (fn(new_out, 256, &c) != 192)
            exit(1);
    }
    return ((double)clock() - start) * 1e9 / CLOCKS_PER_SEC / loops / 48;
}

int main(int argc, char **argv)
{
    int i, n = argc > 1 ? atoi(argv[1]) : 100000, loops = argc > 2 ? atoi(argv[2]) : 0;
    unsigned int saved = __builtin_ia32_stmxcsr();
    memset(st_lanes, 15, sizeof st_lanes);
    st_own_I = 1;
    __builtin_ia32_ldmxcsr(0xffc0);
    if (!layout_equal()) {
        fprintf(stderr, "stage input layout changed\n");
        return 1;
    }
    puts("10000 sparse segments and complete images, zero differences");
    for (i = 0; i < n; i++) {
        u32 state = seed, bytes = batch(i % 3, i % 5 == 0), ca = next_bits(), cb = ca;
        u32 a, b;
        if (!clip_equal(i % 3)) {
            fprintf(stderr, "clip mismatch for batch %d\n", i);
            return 1;
        }
        memcpy(old_in, image, bytes);
        memcpy(new_in, image, bytes);
        in_mem = old_in;
        a = third_reference(old_out, 256, &ca);
        in_mem = new_in;
        b = third(new_out, 256, &cb);
        if (!a || a != b || ca != cb || memcmp(old_in, new_in, bytes) || memcmp(old_out, new_out, a * 16)) {
            u32 j;
            fprintf(stderr, "batch %d, seed %08x, output %u / %u, clip %06x / %06x\n", i, state, a, b, ca, cb);
            for (j = 0; j < a * 4; j++)
                if (old_out[j] != new_out[j]) {
                    fprintf(stderr, "word %u, old %08x, new %08x\n", j, old_out[j], new_out[j]);
                    break;
                }
            return 1;
        }
    }
    printf("%d THIRD batches, zero differences\n", n);
    if (loops > 0) {
        u32 bytes = batch(0, 1);
        double a = timed(third_reference, bytes, loops);
        double b = timed(third, bytes, loops);
        printf("12 four-corner cells, ns/vertex, reference %.2f, x64 %.2f\n", a, b);
    }
    __builtin_ia32_ldmxcsr(saved);
    return 0;
}
