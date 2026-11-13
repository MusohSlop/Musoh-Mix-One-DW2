#include "ee_macros.h"
#include "036_collisionf.h"

extern int GetHeight(CVector *result, CVector *normal, const CVector *point, const CVector *plane,
                     const CVector *vertices, int count);

int CalcHeightCobj(CVector *result, CVector *normal, CollisionObject *object, const CVector *point)
{
    CamPolygon *polygon;
    int i, count;

    count = object->polygon_count;
    polygon = object->polygon;
    for (i = 0; i < count; i++, polygon++) {
        if (polygon->plane.v[1] == 0.0f)
            continue;
        if (!(object->flags & 0x10)) {
            if (!(ee_vdot3(point, &polygon->plane) + polygon->plane.v[3] >= -50.0f))
                continue;
        }
        if (GetHeight(result, normal, point, &polygon->plane, polygon->vertex, polygon->count))
            return 1;
    }
    return 0;
}
