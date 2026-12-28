/* Check packed ApplyMatrix against the scalar SDK arithmetic. Run on the guest:
   gcc -m64 -O2 -msse2 -mfpmath=sse -ffp-contract=off -ffunction-sections -fdata-sections \
       -Wl,--gc-sections port/tests/vu0lib_apply.c -lm -o "$OUT/vu0lib_apply"
   "$OUT/vu0lib_apply" */
#include <stdio.h>
#include <string.h>
#include "../src/vu0lib.c"

static unsigned int seed = 0x59a7f12bu;

static void fill(float *p)
{
    static const unsigned int edge[] = {
        0, 0x80000000u, 1, 0x807fffffu, 0x00800000u, 0x80800000u, 0x3f800000u, 0xbf800000u,
        0x7f800000u, 0xff800000u, 0x7f7fffffu, 0xff7fffffu, 0x7f800001u, 0xff800001u, 0x7fc00000u, 0xffc00000u
    };
    for (int j = 0; j < 4; j++) {
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        unsigned int u = seed & 1 ? seed : edge[seed >> 28];
        memcpy(p + j, &u, sizeof u);
    }
}

static void reference(float *dst, const vec *m, const float *v)
{
    for (int i = 0; i < 4; ++i) {
        float a = VM(m[0][i], v[0]);
        for (int j = 1; j < 4; ++j)
            a = VA(a, VM(m[j][i], v[j]));
        dst[i] = a;
    }
}

int main(void)
{
    unsigned int mxcsr = 0x1f80u | (3u << 13) | (1u << 15) | (1u << 6);
    __asm__ volatile("ldmxcsr %0" : : "m"(mxcsr));
    for (int k = 0; k < 250000; ++k) {
        vec m[4], in, ref, other;
        for (int j = 0; j < 4; j++) fill(m[j]);
        fill(in);
        if (k % 7 == 0) memcpy(in, m[k % 4], sizeof in);
        reference(ref, m, in);
        float *result = k % 3 == 0 ? in : k % 3 == 1 ? m[k % 4] : other;
        dw2m_ApplyMatrix(result, m, in);
        if (memcmp(result, ref, sizeof ref)) {
            printf("matrix difference on case %d\n", k);
            return 1;
        }
    }
    puts("250000 matrix applications matched");
    return 0;
}
