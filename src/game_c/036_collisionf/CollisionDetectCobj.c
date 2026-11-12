#include "ee_macros.h"
#include "036_collisionf.h"

int CollisionDetectCobj(float *position, float *normal, const float *from, const float *to,
                        CollisionNode *list, int mode)
{
    CVec4 minimum, maximum;
    int found = 0, i;

    ee_copy16(minimum, from);
    ee_copy16(maximum, to);
    for (i = 0; i < 3; i++) {
        if (minimum[i] > to[i])
            minimum[i] = to[i];
        if (maximum[i] < from[i])
            maximum[i] = from[i];
    }
    if (collAttr & 4) {
        ee_vsub_xyzw(minimum, minimum, radiusVectorL);
        ee_vadd_xyzw(maximum, maximum, radiusVectorL);
    } else {
        ee_vsub_xyzw(minimum, minimum, radiusVectorS);
        ee_vadd_xyzw(maximum, maximum, radiusVectorS);
    }
    for (; list; list = list->next) {
        CollisionObject *object = list->object;
        if (!object || !(object->flags & 1) || object->kind == 5 || (object->collision_flags & 2))
            continue;
        if (CheckInBox(object, minimum, maximum)) {
            if (SearchCobj(position, normal, object, from, to, mode)) {
                found = 1;
                mode = 0;
            }
        }
    }
    return found;
}
