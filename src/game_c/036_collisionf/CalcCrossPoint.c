#include "ee_macros.h"
#include "036_collisionf.h"

int CalcCrossPoint(CVector *result, const CVector *start, const CVector *direction,
                   const CVector *normal, float distance)
{
    CVector offset;
    float dot = ee_vdot3(direction, normal);

    if (dot < 0.0f) {
        sceVu0ScaleVector(&offset, direction, -distance / dot);
        ee_vadd_xyzw(result, &offset, start);
        return 1;
    }
    return 0;
}
