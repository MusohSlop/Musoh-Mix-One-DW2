#include "ee_macros.h"
#include "036_collisionf.h"

int SearchPoly2(void *out0, void *out1, FobjPolygon *block, void *vertices,
                const float *start, const float *end)
{
    CVector edge[4], relative[4], product, direction, cross, from, to, unit, normal,
        minimum, maximum;
    CPolygon *polygon = block->polygons;
    int count = block->count, valid, n;
    unsigned int num, head;
    int i;

    ee_copy16(&from, start);
    ee_copy16(&to, end);
    ee_copy16(&minimum, start);
    ee_copy16(&maximum, end);
    if (end[1] < minimum.v[1])
        minimum.v[1] = end[1];
    if (maximum.v[1] < start[1])
        maximum.v[1] = start[1];
    ee_vsub_xyzw(&direction, &to, &from);
    sceVu0Normalize(unit.v, direction.v);
    for (n = 0; n < count; n++, polygon++) {
        float first, offset;
        CVector *last;

        valid = 1;
        if (polygon->plane.v[1] == -1.0f)
            continue;
        first = ee_vdot3(&from, &polygon->plane);
        offset = polygon->plane.v[3];
        first += offset;
        if (first <= 0.0f)
            continue;
        if (ee_vdot3_readonly(&to, &polygon->plane) + offset >= 0.0f)
            continue;
        if (!CalcCrossPoint(&cross, &from, &unit, &polygon->plane, first))
            continue;
        num = polygon->count;
        head = polygon->vertex[0];
        for (i = 0; i < 3; i++) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            CVector *a = (CVector *)((__UINTPTR_TYPE__)polygon->vertex[i] * 16u
#else
            CVector *a = (CVector *)((unsigned int)polygon->vertex[i] * 16u
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                                    + (__UINTPTR_TYPE__)vertices);
#else
                                    + (unsigned int)vertices);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            CVector *b = (CVector *)((__UINTPTR_TYPE__)polygon->vertex[i + 1] * 16u
#else
            CVector *b = (CVector *)((unsigned int)polygon->vertex[i + 1] * 16u
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                                    + (__UINTPTR_TYPE__)vertices);
#else
                                    + (unsigned int)vertices);
#endif
            ee_vsub_xyzw(&edge[i], b, a);
            ee_vsub_xyzw(&relative[i], a, &cross);
        }
        if (num == 3) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            last = (CVector *)((__UINTPTR_TYPE__)polygon->vertex[2] * 16u + (__UINTPTR_TYPE__)vertices);
#else
            last = (CVector *)((unsigned int)polygon->vertex[2] * 16u + (unsigned int)vertices);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            ee_vsub_xyzw(&edge[2], (CVector *)(head * 16u + (__UINTPTR_TYPE__)vertices), last);
#else
            ee_vsub_xyzw(&edge[2], (CVector *)(head * 16u + (unsigned int)vertices), last);
#endif
        } else {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            last = (CVector *)((__UINTPTR_TYPE__)polygon->vertex[3] * 16u + (__UINTPTR_TYPE__)vertices);
#else
            last = (CVector *)((unsigned int)polygon->vertex[3] * 16u + (unsigned int)vertices);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            ee_vsub_xyzw(&edge[3], (CVector *)(head * 16u + (__UINTPTR_TYPE__)vertices), last);
#else
            ee_vsub_xyzw(&edge[3], (CVector *)(head * 16u + (unsigned int)vertices), last);
#endif
            ee_vsub_xyzw(&relative[3], last, &cross);
        }
        for (i = 0; i < num; i++) {
            sceVu0OuterProduct(&product, &relative[i], &edge[i]);
            sceVu0Normalize(normal.v, product.v);
            if (ee_vdot3(&normal, &polygon->plane) < 0.0f) {
                valid = 0;
                break;
            }
            num = polygon->count;
        }
        if (valid) {
            ee_copy16(out1, &polygon->plane);
            ee_copy16(out0, &cross);
            return 1;
        }
    }
    return 0;
}
