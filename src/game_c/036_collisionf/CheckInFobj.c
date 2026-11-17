#include "036_collisionf.h"

int CheckInFobj(const float *position)
{
    float z;
    StageCell *cell;
    int ix, iz;
    int result = 0;

    if (position[0] >= 0.0f && (z = position[2]) >= 0.0f) {
        if (position[0] <= 80000.0f && z <= 80000.0f) {
            ix = fptosi(position[0]);
            iz = fptosi(z);
            cell = Stg_basep;
            cell += ix / 500;
            cell += (iz / 500) * 161;
            result = !(cell->flags & 7);
        }
    }
    return result;
}
