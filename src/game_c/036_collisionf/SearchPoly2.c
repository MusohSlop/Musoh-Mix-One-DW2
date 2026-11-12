#include "ee_macros.h"
#include "036_collisionf.h"

int SearchPoly2(void *out0, void *out1, FobjPolygon *block, void *vertexData,
                const float *start, const float *end)
{
    CVector edge[4], relative[4], product, direction, cross, from, to, unit, normal,
        minimum, maximum;
    CVector *vertices = vertexData;
    CPolygon *polygon = block->polygons;
    int count = block->count, valid, n;
    unsigned int num, head;
    unsigned int j;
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
        float first;
        CVector *last;

        valid = 1;
        if (polygon->plane.v[1] == -1.0f)
            continue;
        first = ee_vdot3(&from, &polygon->plane) + polygon->plane.v[3];
        if (first <= 0.0f)
            continue;
        if (ee_vdot3(&to, &polygon->plane) + polygon->plane.v[3] >= 0.0f)
            continue;
        if (!CalcCrossPoint(&cross, &from, &unit, &polygon->plane, first))
            continue;
        num = polygon->count;
        head = polygon->vertex[0];
        for (i = 0; i < 3; i++) {
            CVector *a = &vertices[polygon->vertex[i]];
            CVector *b = &vertices[polygon->vertex[i + 1]];
            ee_vsub_xyzw(&edge[i], b, a);
            ee_vsub_xyzw(&relative[i], a, &cross);
        }
        if (num == 3) {
            last = &vertices[polygon->vertex[2]];
            ee_vsub_xyzw(&edge[2], &vertices[head], last);
        } else {
            last = &vertices[polygon->vertex[3]];
            ee_vsub_xyzw(&edge[3], &vertices[head], last);
        }
        ee_vsub_xyzw(&relative[3], last, &cross);
        for (j = 0; j < polygon->count; j++) {
            sceVu0OuterProduct(&product, &relative[j], &edge[j]);
            sceVu0Normalize(normal.v, product.v);
            if (ee_vdot3(&normal, &polygon->plane) < 0.0f) {
                valid = 0;
                break;
            }
        }
        if (valid) {
            ee_copy16(out1, &polygon->plane);
            ee_copy16(out0, &cross);
            return 1;
        }
    }
    return 0;
}
