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

#define FRAME_PARITY (*(int *)0x70003ffc)

void get_lw(LwCoord *coord)
{
    LwCoord *chain[20];
    int n, clean;

    n = 0;
    while (coord != 0) {
        chain[n] = coord;
        coord = coord->parent;
        n++;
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
}
