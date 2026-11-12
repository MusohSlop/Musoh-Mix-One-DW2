#include "ee_macros.h"
#include "036_collisionf.h"

static __inline__ int CalcCrossPoint(CVector *result, const CVector *start, const CVector *direction,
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

int DetectULine(const CVector *start, const CVector *end, const CVector *direction,
                const CVector *plane, const CVector *limits)
{
    CVector intersection;
    float first = ee_vdot3(start, plane), planeOffset = plane->v[3], sideOffset, dot;

    first += planeOffset;
    if (first < 0.0f)
        return 0;
    if (ee_vdot3(end, plane) + planeOffset > 0.0f)
        return 0;
    dot = ee_vdot3(&limits[0], &normalUL);
    sideOffset = normalUL.v[3];
    dot += sideOffset;
    if (dot > 30.0f)
        return 0;
    if (ee_vdot3(&limits[1], &normalUL) + sideOffset < -30.0f)
        return 0;
    return CalcCrossPoint(&intersection, start, direction, plane, first);
}
