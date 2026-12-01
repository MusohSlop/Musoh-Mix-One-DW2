#include "ee_macros.h"
#include "ee_float.h"
#include "036_collisionf.h"

static __inline__ int OverlapsXZ(float max_x, float min_x, float max_z, float min_z,
                                 const CollisionObject *object)
{
    return !(max_x < object->minimum[0] || object->maximum[0] < min_x
          || max_z < object->minimum[2] || object->maximum[2] < min_z);
}

int CollisionDetectCobjUnit(const CVector *start, const CVector *end)
{
    CVec4 minimum, maximum, center;
    float x, z;
    float min_x, max_x, min_z, max_z;
    int i, cell_x, cell_z, quarter;
    const CollisionNode *link;
    const float *padding;

    if (start->v[0] == end->v[0] && start->v[2] == end->v[2])
        return 0;
    ee_copy16_nomem(minimum, start);
    ee_copy16_nomem(maximum, end);
    x = start->v[0];
    for (i = 0; i < 3; ++i) {
        if (EE_NUMBER(minimum[i]) > EE_NUMBER(end->v[i]))    /* (end's y can hold an integer) */
            minimum[i] = end->v[i];
        if (EE_NUMBER(maximum[i]) < EE_NUMBER(start->v[i]))
            maximum[i] = start->v[i];
    }
    z = start->v[2];
    cell_x = (int)(x / 5000.0f);
    cell_z = (int)(z / 5000.0f);
    if (cell_x < 0 || cell_x >= 16 || cell_z < 0 || cell_z >= 16)
        return 0;
    center[0] = ((float)cell_x + 0.5f) * 5000.0f;
    center[2] = ((float)cell_z + 0.5f) * 5000.0f;
    if (x < center[0]) {
        if (z < center[2])
            quarter = 0;
        else
            quarter = 2;
    } else {
        if (z < center[2])
            quarter = 1;
        else
            quarter = 3;
    }
    link = fieldObj[cell_z][cell_x].list[quarter];
    if (!link)
        return 0;
    padding = radiusVectorS;
    ee_vsub_xyzw(minimum, minimum, padding);
    ee_vadd_xyzw(maximum, maximum, padding);
    max_x = maximum[0];
    min_x = minimum[0];
    max_z = maximum[2];
    min_z = minimum[2];
    do {
        const CollisionObject *object = link->object;

        if (object) {
            unsigned int flags = object->flags;

            if (flags & 2) {
                if (flags & 1) {
                    if (OverlapsXZ(max_x, min_x, max_z, min_z, object))
                        return 1;
                }
            }
        }
        link = link->next;
    } while (link);
    return 0;
}
