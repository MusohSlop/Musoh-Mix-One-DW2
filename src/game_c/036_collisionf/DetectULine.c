#include "ee_macros.h"
#include "ee_float.h"
#include "036_collisionf.h"

static __inline__ int CrossPoint(CVector *result, const CVector *start, const CVector *direction,
                   const CVector *normal, float distance)
{
    CVector offset;
    int hit = 0;
    float dot = ee_vdot3(direction, normal);

    if (dot < 0.0f) {
        sceVu0ScaleVector(&offset, direction, ee_div_s(-distance, dot));
        ee_vadd_xyzw(result, &offset, start);
        hit = 1;
    }
    return hit;
}

int DetectULine(const CVector *start, const CVector *end, const CVector *direction,
                const CVector *plane, const CVector *limits)
{
    CVector intersection;
    float dot, first, planeOffset, sideOffset;

    dot = ee_vdot3(start, plane);
    planeOffset = plane->v[3];
    first = dot + planeOffset;
    if (!(first < 0.0f)) {
        dot = ee_vdot3(end, plane);
        if (!(dot + planeOffset > 0.0f)) {
            dot = ee_vdot3(&limits[0], &normalUL);
            sideOffset = normalUL.v[3];
            if (!(EE_FADD(dot, sideOffset) > 30.0f)) {
                if (!(EE_FADD(ee_vdot3(&limits[1], &normalUL), sideOffset) < -30.0f))
                    return CrossPoint(&intersection, start, direction, plane, first);
            }
        }
    }
    return 0;
}
