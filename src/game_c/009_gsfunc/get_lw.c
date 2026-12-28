#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8 && !defined(DW2_TEST_LINEAR_LW)
/* Unroll the four fixed-size row loops in the PC matrix primitives. */
#pragma GCC optimize ("O3", "fp-contract=off")
#endif
#include "frame_parity.h"
#include "ee_macros.h"

/* get_lw: bring the world matrices of a coordinate chain up to date (GsGetLw-style): walk to
   the root, skip the leading clean nodes, then multiply each dirty node's local matrix by its
   parent's world matrix. World matrices are double buffered by the scratchpad frame parity. */
typedef struct LwCoord {
    char pad00[0x40];
    float matrix[4][4];         /* 0x40 */
    float (*world[2])[4];       /* 0x80 */
    struct LwCoord *parent;     /* 0x88 */
    unsigned char dirty;        /* 0x8c */
    char pad8d[3];
} LwCoord;

#define FRAME_PARITY (DW2_FRAME_PARITY)

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8 && !defined(DW2_TEST_LINEAR_LW)
/* Most local matrices contain finite float inputs. Test all eight rows
   together and leave packed exceptional values to the original primitive. */
static __inline__ void world_mul(void *out, const void *left, const void *right)
{
    typedef float row __attribute__((vector_size(16), may_alias, aligned(4)));
    const row *a = left, *b = right;
    row *r = out;
    dw2n_vec x = a[0], y = a[1], z = a[2], w = a[3], v[4];
    dw2n_ivec bad = { 0, 0, 0, 0 };
    int i;
    for (i = 0; i < 4; i++) {
        v[i] = b[i];
        bad |= (((dw2n_ivec)a[i] & 0x7f800000) == 0x7f800000);
        bad |= (((dw2n_ivec)v[i] & 0x7f800000) == 0x7f800000);
    }
    if (__builtin_expect(__builtin_ia32_movmskps((dw2n_vec)bad), 0)) {
        ee_vu0_mul_matrix(out, left, right);
        return;
    }
    for (i = 0; i < 4; i++)
        r[i] = x * v[i][0] + y * v[i][1] + z * v[i][2] + w * v[i][3];
}
#endif

void get_lw(LwCoord *coord)
{
    LwCoord *chain[20];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8 && !defined(DW2_TEST_LINEAR_LW)
    int n = 0, first = -1, frame = FRAME_PARITY;

    /* A clean child can have a stale parent, e.g. after moving a mount.
       Remember the highest stale ancestor on the way up. */
    for (; coord; coord = coord->parent) {
        if (!coord->dirty)
            first = n;
        chain[n++] = coord;
    }
    if (first == n - 1 && first >= 0) {
        LwCoord *root = chain[first--];
        ee_vu0_copy_matrix(root->world[frame], root->matrix);
        root->dirty = 1;
    }
    for (; first >= 0; first--) {
        LwCoord *node = chain[first];
        world_mul(node->world[frame], chain[first + 1]->world[frame], node->matrix);
        node->dirty = 1;
    }
#else
    int n, clean;

    for (n = 0; coord != 0; coord = coord->parent, n++) {
        chain[n] = coord;
    }
    n--;
    clean = 0;
    for (; n >= 0; n--) {
        if (chain[n]->dirty == 0)
            break;
        clean++;
    }
    if (clean == 0) {
        LwCoord *node = chain[n];

        ee_vu0_copy_matrix(node->world[FRAME_PARITY], node->matrix);
        n--;
        node->dirty = 1;
    }
    for (; n >= 0; n--) {
        LwCoord *node = chain[n];

        ee_vu0_mul_matrix(node->world[FRAME_PARITY], chain[n + 1]->world[FRAME_PARITY], node->matrix);
        node->dirty = 1;
    }
#endif
}
