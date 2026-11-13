#include "ee_macros.h"
#include "036_collisionf.h"

/* Height of the first polygon of block whose xz-projection contains point (80000 if none). */
float SearchPoly(FobjPolygon *block, CVector *vertices, const float *point, float *plane)
{
    CVector edge[4], relative[4], product;
    const CPolygon *polygon = block->polygons;
    int count = block->count, valid, n, i;
    unsigned int j;

    for (n = 0; n < count; n++, polygon++) {
        if (polygon->plane.v[1] == 0.0f)
            continue;
        valid = 1;
        for (i = 0; i < 3; i++) {
            const CVector *a = &vertices[polygon->vertex[i]];
            const CVector *b = &vertices[polygon->vertex[i + 1]];
            ee_vsub_xyzw(&edge[i], b, a);
            ee_vsub_xyzw(&relative[i], a, point);
        }
        if (polygon->count == 4) {
            const CVector *last = &vertices[polygon->vertex[3]];
            ee_vsub_xyzw(&edge[3], &vertices[polygon->vertex[0]], last);
            ee_vsub_xyzw(&relative[3], last, point);
        }
        for (j = 0; j < polygon->count; j++) {
            sceVu0OuterProduct(&product, &edge[j], &relative[j]);
            if (product.v[1] < 0.0f) {
                valid = 0;
                break;
            }
        }
        if (valid) {
            ee_copy16(plane, &polygon->plane);
            return ee_div_s(-(polygon->plane.v[0] * point[0] + polygon->plane.v[2] * point[2] + polygon->plane.v[3]),
                            polygon->plane.v[1]);
        }
    }
    return 80000.0f;
}
