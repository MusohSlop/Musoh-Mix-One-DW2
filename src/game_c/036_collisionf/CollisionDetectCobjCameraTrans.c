#include "ee_macros.h"
#include "036_collisionf.h"

static __inline__ int CheckCameraBox(const CollisionObject *object, const float *minimum, const float *maximum)
{
    if (object->minimum[0] > maximum[0] || minimum[0] > object->maximum[0]
        || object->minimum[2] > maximum[2] || minimum[2] > object->maximum[2]
        || maximum[1] < object->minimum[1] || minimum[1] > object->maximum[1])
        return 0;
    return 1;
}

CollisionObject *CollisionDetectCobjCameraTrans(float *position, float *normal, const float *from,
                                             const float *to, float *distance)
{
    CVec4 minimum, maximum, center;
    int x, z, i, any = 0, quadrant;
    CollisionNode *list;

    x = fptosi(ee_div_s(to[0], 5000.0f));
    z = fptosi(ee_div_s(to[2], 5000.0f));
    if (x < 0 || x >= 16 || z < 0 || z >= 16)
        return 0;
    for (i = 0; i < 4; i++) {
        if (fieldObj[z][x].list[i]) {
            any = 1;
            break;
        }
    }
    if (!any)
        return 0;
    center[0] = (x + 0.5f) * 5000.0f;
    center[2] = (z + 0.5f) * 5000.0f;
    if (to[0] < center[0]) {
        if (to[2] < center[2])
            quadrant = 0;
        else
            quadrant = 2;
    } else {
        if (to[2] < center[2])
            quadrant = 1;
        else
            quadrant = 3;
    }
    list = fieldObj[z][x].list[quadrant];
    if (!list)
        return 0;
    ee_copy16(minimum, from);
    ee_copy16(maximum, to);
    for (i = 0; i < 3; i++) {
        if (minimum[i] > to[i])
            minimum[i] = to[i];
        if (maximum[i] < from[i])
            maximum[i] = from[i];
    }
    ee_vsub_xyzw(minimum, minimum, radiusVectorS);
    ee_vadd_xyzw(maximum, maximum, radiusVectorS);
    for (; list; list = list->next) {
        CollisionObject *object = list->object;
        if ((object->flags & 1) && CheckCameraBox(object, minimum, maximum)) {
            if (SearchCobjCamera(position, normal, object, from, to)) {
                *distance = GetRadius(object);
                return object;
            }
        }
    }
    return 0;
}
