#include "036_collisionf.h"

int CheckInCobj(CVec4 position)
{
    CVec4 center;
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
        if (position[0] < center[0]) {
            quarter = 2;
            if (position[2] < center[2])
                quarter = 0;
        } else {
            quarter = 3;
            if (position[2] < center[2])
                quarter = 1;
        }
        link = fieldObj[z][x].list[quarter];
        if (!link)
            return 0;
        for (; link; link = link->next) {
            CollisionObject *object = link->object;
            if (object && (object->flags & 1) && object->minimum[0] < position[0] && position[0] < object->maximum[0]
                && object->minimum[2] < position[2] && position[2] < object->maximum[2])
                return 1;
        }
    }
    return 0;
}
