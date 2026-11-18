#include "036_collisionf.h"

static __inline__ int InsideXZ(const CollisionObject *object, float x, float z)
{
    return object->minimum[0] < x && x < object->maximum[0] && object->minimum[2] < z && z < object->maximum[2];
}

static __inline__ int CheckList(CollisionNode *link, const CVec4 position, float copy_x, float copy_z)
{
    float px, pz;
    if (!link)
        return 0;
    px = position[0];
    pz = position[2];
    for (; link; link = link->next) {
        CollisionObject *object = link->object;
        if (object && (object->flags & 1) && object->minimum[0] < px && copy_x < object->maximum[0]
            && object->minimum[2] < pz && copy_z < object->maximum[2])
            return 1;
    }
    return 0;
}

int CheckInCobj(CVec4 position)
{
    CVec4 center;
    float px, pz;
    int x, z, quarter;
    CollisionNode *link;

    x = fptosi(position[0] / 5000.0f);
    z = fptosi(position[2] / 5000.0f);
    if (x < 0 || x >= 16 || z < 0 || z >= 16)
        return 0;
    center[0] = (x + 0.5f) * 5000.0f;
    center[2] = (z + 0.5f) * 5000.0f;
    px = position[0];
    if (px < center[0]) {
        pz = position[2];
        quarter = 2;
        if (pz < center[2])
            quarter = 0;
    } else {
        pz = position[2];
        quarter = 3;
        if (pz < center[2])
            quarter = 1;
    }
    link = fieldObj[z][x].list[quarter];
    return CheckList(link, position, px, pz);
}
