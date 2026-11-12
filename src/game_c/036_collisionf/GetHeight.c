#include "ee_macros.h"
#include "036_collisionf.h"

int GetHeight(CVector *result, CVector *normal, const CVector *point, const CVector *plane,
              const CVector *vertices, int count)
{
    CVector edge[4], relative[4], cross;
    int i;

    for (i = 0; i < count - 1; ++i) {
        ee_vsub_xyzw(&edge[i], &vertices[i + 1], &vertices[i]);
        ee_vsub_xyzw(&relative[i], &vertices[i], point);
    }
    if (count == 4) {
        ee_vsub_xyzw(&edge[3], &vertices[0], &vertices[3]);
        ee_vsub_xyzw(&relative[3], &vertices[3], point);
    } else {
        ee_vsub_xyzw(&edge[2], &vertices[0], &vertices[2]);
        ee_vsub_xyzw(&relative[2], &vertices[2], point);
    }
    for (i = 0; i < count; ++i) {
        sceVu0OuterProduct(&cross, &edge[i], &relative[i]);
        if (cross.v[1] < 0.0f)
            return 0;
    }
    ee_copy16(normal, plane);
    ee_copy16(result, point);
    result->v[1] = -(plane->v[0] * point->v[0] + plane->v[2] * point->v[2] + plane->v[3]) / plane->v[1];
    return 1;
}
