#include "ee_macros.h"
#include "036_collisionf.h"

static __inline__ const CVector *VertexAt(const CVector *vertices, unsigned int index)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    return (const CVector *)(index * sizeof(*vertices) + (__UINTPTR_TYPE__)vertices);
#else
    return (const CVector *)(index * sizeof(*vertices) + (unsigned int)vertices);
#endif
}

/* Height of the first polygon of block whose xz-projection contains point (80000 if none). */
float SearchPoly(FobjPolygon *block, CVector *vertices, const float *point, float *plane)
{
    CVector edge[4], relative[4], product;
    const CPolygon *polygon = block->polygons;
    int count = block->count, valid, n, i;

    for (n = 0; n < count; n++, polygon++) {
        valid = 1;
        if (polygon->plane.v[1] == 0.0f)
            continue;
        {
            unsigned int vertex_count = polygon->count;
            for (i = 0; i < 3; i++) {
                const CVector *a = VertexAt(vertices, polygon->vertex[i]);
                const CVector *b = VertexAt(vertices, polygon->vertex[i + 1]);
                ee_vsub_xyzw(&edge[i], b, a);
                ee_vsub_xyzw(&relative[i], a, point);
            }
            if (vertex_count == 4) {
                const CVector *first = VertexAt(vertices, polygon->vertex[0]);
                const CVector *last = VertexAt(vertices, polygon->vertex[3]);
                ee_vsub_xyzw(&edge[3], first, last);
                ee_vsub_xyzw(&relative[3], last, point);
            }
            for (i = 0; (unsigned int)i < vertex_count; i++) {
                sceVu0OuterProduct(&product, &edge[i], &relative[i]);
                if (product.v[1] < 0.0f) {
                    valid = 0;
                    break;
                }
                vertex_count = polygon->count;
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
