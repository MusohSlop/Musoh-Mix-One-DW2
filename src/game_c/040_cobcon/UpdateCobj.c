#include "ee_macros.h"
#include "040_cobcon.h"

void UpdateCobj(Object *object, int mode)
{
    Matrix matrix;
    Vector first, second;
    int polygon_count = object->count;
    int i, j;
    Polygon *polygon;
    Vector *vertex;
    int count;
    Vector *original;

    if (!(object->flags & 1)) return;
    ee_unit_matrix(&matrix);
    ee_vu0_rot_matrix_x(&matrix, &matrix, object->rotation.x);
    ee_vu0_rot_matrix_z(&matrix, &matrix, object->rotation.z);
    ee_vu0_rot_matrix_y(&matrix, &matrix, object->rotation.y);
    sceVu0TransMatrix(&matrix, &matrix, &object->position);
    polygon = object->polygons;
    if (!polygon) return;
    for (i = 0; i < polygon_count; i++, polygon++) {
        count = polygon->count;
        vertex = polygon->vertices;
        original = polygon->original;
        if (!vertex || !original) return;
        memcpy(vertex, original, count * 16);
        for (j = 0; j < count; j++, vertex++)
            sceVu0ApplyMatrix(vertex, &matrix, vertex);
        {
            Vector *points = polygon->vertices;
            ee_vsub_xyzw(&first, points + 1, points);
            ee_vsub_xyzw(&second, points + 2, points + 1);
        }
        sceVu0OuterProduct(&polygon->normal, &first, &second);
        sceVu0Normalize(&polygon->normal, &polygon->normal);
        polygon->normal.w = ee_vdot3(&polygon->normal, polygon->vertices);
        polygon->normal.w = -polygon->normal.w;
    }
    SetBoundingBox(object, mode);
}
