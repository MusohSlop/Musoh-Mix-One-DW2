#include "ee_macros.h"
#include "036_collisionf.h"

int SearchCobj(float *position, float *normal, CollisionObject *object,
               const float *from, const float *to, int mode)
{
    CVector delta, direction;
    CamPolygon *polygon;
    int i, count, hit = 0;

    ee_vsub_xyzw(&delta, to, from);
    sceVu0Normalize(direction.v, delta.v);
    count = object->polygon_count;
    polygon = object->polygon;
    for (i = 0; i < count; i++, polygon++) {
        if (polygon->plane.v[1] == 0.0f) {
            if (CalcPolyVert(position, normal, from, to, direction.v, polygon, polygon->vertex,
                             polygon->count, mode)) {
                ee_copy16((void *)to, position);
                ee_vsub_xyzw(&delta, to, from);
                sceVu0Normalize(direction.v, delta.v);
                hit = 1;
                mode = 0;
            }
        }
    }
    return hit;
}
