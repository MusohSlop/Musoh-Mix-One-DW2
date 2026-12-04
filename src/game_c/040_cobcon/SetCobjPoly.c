#include "040_cobcon.h"
#include "ee_macros.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
#include "dw2_carve.h"   /* PC (64-bit): the records carved from the cobj heap, for the digest */
#endif

typedef struct CobjImageVertex {
    float x, y, z;
} CobjImageVertex;

typedef struct CobjPolygonHeader {
    unsigned int count;
} CobjPolygonHeader;

void *SetCobjPoly(Cobject *c, void *data)
{
    Matrix m;
    int iv[4] __attribute__((aligned(16)));
    Vector e1, e2;
    CobjPolygonHeader *src = data;
    Vector *ov = 0;
    CobjImageVertex *in = 0;
    Polygon *poly;
    Vector *v, *vt;
    int n, i, vertical, flat;
    unsigned int j;

    n = c->count;
    vertical = 1;
    flat = 1;
    ee_unit_matrix(&m);
    sceVu0RotMatrix(&m, &m, (Vector *)c->rotation);
    sceVu0TransMatrix(&m, &m, (Vector *)c->position);
    poly = (Polygon *)((pCobjHeap += n * sizeof(Polygon)) - n * sizeof(Polygon));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    DW2_CARVE(poly, n * sizeof(Polygon), n * 0x20);
#endif
    if (poly != 0) {
    c->poly = poly;
    for (i = 0; i < n; i++) {
        poly->count = src->count;
        src++;
        v = (Vector *)((pCobjHeap += poly->count * sizeof(Vector)) - poly->count * sizeof(Vector));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
        DW2_CARVE(v, poly->count * sizeof(Vector), poly->count * sizeof(Vector));
#endif
        if (v == 0)
            return 0;
        if (c->kind == 1) {
            ov = (Vector *)((pCobjHeap += poly->count * sizeof(Vector)) - poly->count * sizeof(Vector));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
            DW2_CARVE(ov, poly->count * sizeof(Vector), poly->count * sizeof(Vector));
#endif
            if (ov == 0)
                return 0;
            poly->original = ov;
        } else {
            poly->original = 0;
        }
        poly->vertices = v;
        in = (CobjImageVertex *)src;
        for (j = 0; j < poly->count; j++) {
            v->x = in->x;
            v->y = in->y;
            v->z = in->z;
            v->w = 1.0f;
            sceVu0FTOI0Vector(iv, v);
            sceVu0ITOF0Vector(v, iv);
            if (c->kind == 1) {
                ov->x = in->x;
                ov->y = in->y;
                ov->z = in->z;
                ov->w = 1.0f;
                sceVu0FTOI0Vector(iv, v);
                ov++;
                sceVu0ITOF0Vector(v, iv);
            }
            sceVu0ApplyMatrix(v, &m, v);
            in++;
            v++;
        }
        src = (CobjPolygonHeader *)in;
        vt = poly->vertices;
        ee_vsub_xyzw(&e1, &vt[1], &vt[0]);
        ee_vsub_xyzw(&e2, &vt[2], &vt[1]);
        sceVu0OuterProduct(&poly->normal, &e1, &e2);
        sceVu0Normalize(&poly->normal, &poly->normal);
        {
            float offset = -ee_vdot3(&poly->normal, poly->vertices);

            poly->normal.w = offset;
            if (poly->normal.y != 0.0f)
                vertical = 0;
            if (poly->normal.y == 0.0f)
                flat = 0;
        }
        poly++;
    }
    if (vertical)
        c->state |= 1;
    if (flat)
        c->state |= 2;
    return in;
    }
    return 0;
}
