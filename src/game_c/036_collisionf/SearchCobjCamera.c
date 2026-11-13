#include "ee_macros.h"
#include "036_collisionf.h"

int SearchCobjCamera(float *position, float *normal, CollisionObject *object,
                     const float *from, const float *to)
{
    CVector delta, direction;
    CamPolygon *polygon;
    int i, count;

    ee_vsub_xyzw(&delta, to, from);
    sceVu0Normalize(direction.v, delta.v);
    count = object->polygon_count;
    polygon = object->polygon;
    for (i = 0; i < count; i++, polygon++) {
        if (CalcPolyCamera((CVector *)position, (CVector *)normal, (const CVector *)from, (const CVector *)to,
                           &direction, polygon, object->kind))
            return 1;
    }
    return 0;
}
