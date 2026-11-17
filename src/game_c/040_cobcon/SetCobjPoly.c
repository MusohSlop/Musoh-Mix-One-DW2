#include "040_cobcon.h"
#include "ee_macros.h"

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
    if (poly != 0) {
    c->poly = poly;
    for (i = 0; i < n; i++) {
        poly->count = src->count;
        src++;
        v = (Vector *)((pCobjHeap += poly->count * sizeof(Vector)) - poly->count * sizeof(Vector));
        if (v == 0)
            return 0;
        if (c->kind == 1) {
            ov = (Vector *)((pCobjHeap += poly->count * sizeof(Vector)) - poly->count * sizeof(Vector));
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
            if (poly->normal.y != 0.0f) {
                poly->normal.w = offset;
                vertical = 0;
            } else {
                poly->normal.w = offset;
            }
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
