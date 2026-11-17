#include "ee_macros.h"
#include "036_collisionf.h"

static __inline__ float *CopyVector(float *destination, const float *source)
{ ee_copy16(destination, source); return destination; }

int CollisionDetectCobj(float *position, float *normal, const float *from, const float *to,
                        CollisionNode *list, int mode)
{
    CVec4 minimum, maximum;
    int found = 0, i;
    float *max;

    ee_copy16(minimum, from);
    max = CopyVector(maximum, to);
    for (i = 0; i < 3; i++) {
        if (minimum[i] > to[i])
            minimum[i] = to[i];
        if (max[i] < from[i])
            max[i] = from[i];
    }
    if (collAttr & 4) {
        EE_VSUB_XYZW(minimum, minimum, radiusVectorL);
        EE_VADD_XYZW(max, max, radiusVectorL);
    } else {
        EE_VSUB_XYZW(minimum, minimum, radiusVectorS);
        EE_VADD_XYZW(max, max, radiusVectorS);
    }
    for (; list; list = list->next) {
        CollisionObject *object = list->object;
        if (!object || !(object->flags & 1) || object->kind == 5 || (object->collision_flags & 2))
            continue;
        if (CheckInBox(object, minimum, max)) {
            if (SearchCobj(position, normal, object, from, to, mode)) {
                found = 1;
                mode = 0;
            }
        }
    }
    return found;
}
