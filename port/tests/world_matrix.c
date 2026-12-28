/* Compare the two PC skeleton walks, including a moving root above clean
   descendants. Run from the repo root in the build guest:
   flags="-m64 -O1 -fno-strict-aliasing -Iinclude -Iport/include -DDW2_PLATFORM=1 -DDW2_REGION=1"
   gcc $flags -DDW2_TEST_LINEAR_LW -Dget_lw=linear_lw -c src/game_c/009_gsfunc/get_lw.c -o "$OUT/linear_lw.o"
   gcc $flags port/tests/world_matrix.c "$OUT/linear_lw.o" -o "$OUT/world_matrix" && "$OUT/world_matrix" */
#include <stdio.h>
#include <string.h>
#include <xmmintrin.h>
#include "../../src/game_c/009_gsfunc/get_lw.c"

extern void linear_lw(LwCoord *coord);
int dw2_frame_parity;

static unsigned seed = 0xd2fe3547u;
static unsigned next_word(void)
{
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed;
}

typedef float Matrix[4][4];
static void fill(Matrix m)
{
    int i, j;
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++) {
            unsigned u = next_word();
            if (u & 1)
                m[i][j] = (int)u * 0x1p-29f;
            else
                memcpy(&m[i][j], &u, sizeof u);
        }
}

int main(void)
{
    LwCoord nodes[20] = {0}, before[20], expected[20];
    Matrix results[20][2], old[20][2], ref[20][2];
    int k, i;
    _mm_setcsr(0xffc0);
    for (k = 0; k < 50000; k++) {
        int len = 1 + k % 20;
        dw2_frame_parity = (k / 20) & 1;
        for (i = 0; i < 20; i++) {
            LwCoord *c = nodes + i;
            c->parent = i ? c - 1 : 0;
            c->dirty = next_word() & 1;
            if (k % 7 == 0) c->dirty = i != 0;
            if (k % 7 == 1) c->dirty = 0;
            if (k % 7 == 2) c->dirty = 1;
            c->world[0] = results[i][0];
            c->world[1] = results[i][1];
            fill(c->matrix);
            fill(results[i][0]);
            fill(results[i][1]);
        }
        memcpy(before, nodes, sizeof nodes);
        memcpy(old, results, sizeof results);
        linear_lw(nodes + len - 1);
        memcpy(expected, nodes, sizeof nodes);
        memcpy(ref, results, sizeof results);
        memcpy(nodes, before, sizeof nodes);
        memcpy(results, old, sizeof results);
        get_lw(nodes + len - 1);
        if (memcmp(ref, results, sizeof results) || memcmp(expected, nodes, sizeof nodes)) {
            fprintf(stderr, "world matrix mismatch on chain %d, length %d, parity %d\n", k, len, dw2_frame_parity);
            return 1;
        }
    }
    puts("50000 world matrix chains matched");
    return 0;
}
