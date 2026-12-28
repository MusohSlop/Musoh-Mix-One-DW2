/* Synthetic loader-table test. From the checkout on the Linux build guest:
   gcc -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections port/tests/texture_pages.c -o "$OUT/texture_pages"
   "$OUT/texture_pages" */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "../src/texstore.c"

void *dw2_big_alloc(unsigned int bytes) { return calloc(1, bytes); }

static u8 src[1024 * 256];
static u32 ref[1024 * 256], rgba[1024 * 256], palette[256];

static int compare(u32 psm, u32 bp, u32 bw, u32 w, u32 h)
{
    int n = tn_texels(psm, bp, bw, 0, 0, w, h, ref, 0);
    assert(n >= 0 && tn_indexed(psm, bp, bw, w, h, palette, rgba) == n);
    for (u32 i = 0; i < w * h; i++)
        assert(rgba[i] == palette[ref[i]]);
    return n;
}

int main(void)
{
    for (u32 i = 0; i < sizeof src; i++)
        src[i] = (u8)(i * 23 + (i >> 5) * 41);
    for (u32 i = 0; i < 256; i++)
        palette[i] = 0xff540087u ^ (i * 0x31759u);
    for (u32 psm = 0x13; psm <= 0x14; psm++) {
        int p = plane_of(psm);
        u32 bp = p == P8 ? NBLK - 57 : 2049;
        assert(tn_indexed(psm, bp, 16, 1024, 256, palette, rgba) == -1);
        tn_write(bp, 16, p, 0, 0, 1024, 256, src, 1);
        assert(compare(psm, bp, 16, 1024, 256) == 0);
        assert(compare(psm, bp, 4, 256, 256) == 0);
        assert(compare(psm, bp, 0, 128, 64) == 0);
        assert(tn_indexed(psm, bp, 16, 31, 16, palette, rgba) == -1);
        assert(tn_indexed(psm, bp, 16, 32, 15, palette, rgba) == -1);
        /* Leave one block in another format and refill a patch of a second
           block. Check both the missing count and the colour of index zero. */
        tn_write(bp, 1, P32, 0, 0, 16, 8, src, 2);
        tn_write(bp, 16, p, 4, 3, 8, 2, src, 3);
        assert(compare(psm, bp, 16, 1024, 256) == 2 * blk_w[p] * blk_h[p] - 16);
        assert(rgba[0] == palette[0]);
        assert(compare(psm, 5000, 4, 256, 128) == 0 && rgba[0] == palette[0]);
    }
    puts("indexed texture page comparisons passed");
    return 0;
}
