#include "036_collisionf.h"

enum {
    STAGE_SAMPLE_SPACING = 500,
    STAGE_SAMPLE_COUNT = 161,
    STAGE_MAX_COORDINATE = (STAGE_SAMPLE_COUNT - 1) * STAGE_SAMPLE_SPACING,
    STAGE_WALK_ATTRIBUTE_MASK = 7
};

typedef StageCell StageBaseRow[STAGE_SAMPLE_COUNT];
typedef StageBaseRow StageBaseGrid[STAGE_SAMPLE_COUNT];

int CheckInFobj(const CVec4 position)
{
    float x, z;
    const StageCell *cell;
    const StageBaseGrid *grid;
    const unsigned char *address;
    int ix, iz;
    int result = 0;
    int nb;

    x = position[0];
    if (!(x >= 0.0f))
        return 0;
    z = position[2];
    if (!(z >= 0.0f))
        return 0;
    if (!(x <= (float)STAGE_MAX_COORDINATE))
        return 0;
again2: /* FAKEMATCH: the original keeps a block boundary at this join through both cse passes, so cse never
           folds the position[2] re-read into z; gcse PRE then builds the reaching copy (mov.s $f1,$f20 in the
           z >= 0 delay slot) that the bound compare reads. The goto below gives this label a real use; the
           do-while(0) loop notes stop cse1's scan, so cse1 keeps the nb test and the label survives into cse2,
           which ignores loop notes, folds nb == 0 and deletes the goto; jump then drops the label. */
    if (position[2] <= (float)STAGE_MAX_COORDINATE) {
        do {
            nb = 0;
        } while (0);
        if (nb)
            goto again2;
        ix = fptosi(x);
        iz = fptosi(z);
        { const unsigned char *mid;
        address = (const unsigned char *)Stg_basep;
        mid = address + (ix / STAGE_SAMPLE_SPACING) * (int)sizeof(StageCell);
        address = mid + (iz / STAGE_SAMPLE_SPACING) * (int)sizeof(StageBaseRow); }
        cell = (const StageCell *)address;
        result = !(cell->flags & STAGE_WALK_ATTRIBUTE_MASK);
    }
    return result;
}
