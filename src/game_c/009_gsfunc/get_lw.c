#include "ee_macros.h"
#include "009_gsfunc.h"

/* Current frame buffer index, kept at the end of the scratchpad. */
#define GS_FRAME_INDEX (*(int *)0x70003ffc)

extern void sceVu0MulMatrix(float (*out)[4], float (*left)[4], float (*right)[4]);

/* Bring the world matrices of a coordinate chain up to date, root first. */
void get_lw(GsCoord *coord)
{
    GsCoord *chain[20];
    int depth = 0;
    int clean;

    while (coord != 0) {
        chain[depth] = coord;
        coord = coord->parent;
        depth++;
    }
    depth--;
    clean = 0;
    while (depth >= 0 && chain[depth]->dirty) {
        clean++;
        depth--;
    }
    if (clean == 0) {
        GsCoord *root = chain[depth];
        float (*world)[4] = root->workm[GS_FRAME_INDEX];

        ee_copy16(world[0], root->matrix[0]);
        ee_copy16(world[1], root->matrix[1]);
        ee_copy16(world[2], root->matrix[2]);
        ee_copy16(world[3], root->matrix[3]);
        root->dirty = 1;
        depth--;
    }
    for (; depth >= 0; depth--) {
        GsCoord *node = chain[depth];

        sceVu0MulMatrix(node->workm[GS_FRAME_INDEX], chain[depth + 1]->workm[GS_FRAME_INDEX], node->matrix);
        node->dirty = 1;
    }
}
