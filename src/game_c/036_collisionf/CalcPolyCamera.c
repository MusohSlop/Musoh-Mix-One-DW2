#include "ee_macros.h"
#include "036_collisionf.h"

static __inline__ int CrossPoint(CVector *result, const CVector *start, const CVector *direction,
                                 const CVector *normal, float distance)
{
    CVector offset;
    float dot = ee_vdot3(direction, normal);

    if (dot < 0.0f) {
        sceVu0ScaleVector(&offset, direction, -distance / dot);
        ee_vadd_xyzw(result, &offset, start);
        return 1;
    }
    return 0;
}

int CalcPolyCamera(CVector *result, CVector *normal, const CVector *start, const CVector *end,
                   const CVector *direction, CamPolygon *polygon, unsigned char kind)
{
    CVector edge[4], relative[4], cross, face, minimum, maximum;
    int count = polygon->count, i, j, n;
    float first, dot, offset;

    dot = ee_vdot3(start, &polygon->plane);
    offset = polygon->plane.v[3];
    first = dot + offset;
    if (first <= 0.0f)
        return 0;
    dot = ee_vdot3(end, &polygon->plane);
    if (dot + offset >= 0.0f)
        return 0;
    if (!CrossPoint(&cross, start, direction, &polygon->plane, first))
        return 0;
    if (kind == 5) {
        float plane_z;

        ee_copy16_nomem(&minimum, &polygon->vertex[0]);
        ee_copy16_nomem(&maximum, &polygon->vertex[0]);
        plane_z = polygon->plane.v[2];
        for (i = 0; i < 3; i++) {
            for (j = 1; j < count; j++) {
                if (minimum.v[i] > polygon->vertex[j].v[i])
                    minimum.v[i] = polygon->vertex[j].v[i];
                if (maximum.v[i] < polygon->vertex[j].v[i])
                    maximum.v[i] = polygon->vertex[j].v[i];
            }
        }
        {
            float zero = 0.0f;
            if (plane_z != zero
                && !(minimum.v[0] <= cross.v[0] && cross.v[0] <= maximum.v[0]))
                return 0;
            if (polygon->plane.v[0] != zero
                && !(minimum.v[2] <= cross.v[2] && cross.v[2] <= maximum.v[2]))
                return 0;
        }
    } else {
        CVector *vertex;
        n = count == 3 ? 2 : 3;
        i = 0;
        vertex = polygon->vertex;
        if (n != 0)
            do {
                ee_vsub_xyzw(&edge[i], &vertex[i + 1], &vertex[i]);
                ee_vsub_xyzw(&relative[i], &vertex[i], &cross);
            } while (++i < n);
        if (count == 3) {
            EE_VSUB_XYZW(&edge[2], &vertex[0], &vertex[2]);
            EE_VSUB_XYZW(&relative[2], &vertex[2], &cross);
        } else {
            EE_VSUB_XYZW(&edge[3], &vertex[0], &vertex[3]);
            EE_VSUB_XYZW(&relative[3], &vertex[3], &cross);
        }
        for (i = 0; i < count; i++) {
            sceVu0OuterProduct(&face, &relative[i], &edge[i]);
            sceVu0Normalize(face.v, face.v);
            if (ee_vdot3(&face, &polygon->plane) < 0.0f)
                return 0;
        }
    }
    ee_copy16_nomem(normal, &polygon->plane);
    ee_copy16_nomem(result, &cross);
    return 1;
}
