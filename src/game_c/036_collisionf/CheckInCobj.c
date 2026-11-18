#include "036_collisionf.h"

int CheckInCobj(CVec4 position)
{
    CVec4 center;
    float px, pz, lower_x, lower_z;
    int x, z, quarter;
    CollisionNode *link;

    x = fptosi(position[0] / 5000.0f);
    z = fptosi(position[2] / 5000.0f);
    if ((unsigned int)x >= 16)
        return 0;
    if (z >= 0) {
        if (z >= 16)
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
        if (!link)
            return 0;
        lower_x = position[0];
        lower_z = position[2];
        for (; link; link = link->next) {
            CollisionObject *object = link->object;
            if (object && (object->flags & 1) && object->minimum[0] < lower_x && px < object->maximum[0]
                && object->minimum[2] < lower_z && pz < object->maximum[2])
                return 1;
        }
    }
    return 0;
}
