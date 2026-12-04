#include "ee_macros.h"
#include "036_collisionf.h"

/* Field object header initialized by SetFobject. */
typedef struct CameraFieldObject {
    struct CameraFieldObject *previous, *next;
    int id, block_count;
    CVector minimum, maximum;
    FobjPolygon *blocks;
    int flags, reserved[2];
} CameraFieldObject;

enum {
    CAMERA_FIELD_CELLS = 16,
    CAMERA_FIELD_CELL_SIZE = 5000,
    CAMERA_FIELD_LIMIT = CAMERA_FIELD_CELLS * CAMERA_FIELD_CELL_SIZE,
    CAMERA_RAY_SAMPLE_COUNT = 8
};

int CollisionDetectFobjCamera(CVec4 position_out, CVec4 normal_out,
                              const CVec4 start, const CVec4 end)
{
    CVec4 delta, step, sample;
    int i, previous_x, previous_z;
    int intervals = CAMERA_RAY_SAMPLE_COUNT - 1;

    if (!(start[0] > 0.0f && start[0] < (float)CAMERA_FIELD_LIMIT
          && start[2] > 0.0f && start[2] < (float)CAMERA_FIELD_LIMIT
          && end[0] > 0.0f && end[0] < (float)CAMERA_FIELD_LIMIT
          && end[2] > 0.0f && end[2] < (float)CAMERA_FIELD_LIMIT))
        return 0;
    ee_vsub_xyzw(delta, end, start);
    previous_x = previous_z = CAMERA_FIELD_CELLS;
    sceVu0DivVector(step, delta, (float)intervals);
    ee_copy16(sample, start);
    for (i = 0; i <= intervals; i++) {
        int x = fptosi(ee_div_s((float)fptosi(sample[0]), (float)CAMERA_FIELD_CELL_SIZE));
        int z = fptosi(ee_div_s((float)fptosi(sample[2]), (float)CAMERA_FIELD_CELL_SIZE));
        const FieldCell *cell;
        int offset;
        const CameraFieldObject *object;
        const FobjVertex *vertex;

        if (previous_x == x && previous_z == z) {
            ee_vadd_xyzw(sample, sample, step);
            continue;
        }
        if ((unsigned int)x >= CAMERA_FIELD_CELLS || z < 0 || z >= CAMERA_FIELD_CELLS)
            return 0;
        /* Check the finer stage grid before marking the coarse cell visited. */
        if (!CheckInFobj(sample)) {
            ee_vadd_xyzw(sample, sample, step);
            continue;
        }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        offset = x * (__SIZEOF_POINTER__ == 8 ? 64 : 32) + z * (__SIZEOF_POINTER__ == 8 ? 1024 : 512);
#else
        offset = x * 32 + z * 512;
#endif
        cell = (const FieldCell *)((char *)fieldObj + offset);
        previous_x = x;
        previous_z = z;
        object = (const CameraFieldObject *)cell->object;
        vertex = cell->vertex;
        if (!object) {
            ee_vadd_xyzw(sample, sample, step);
            continue;
        }
        for (; object; object = object->next, vertex = vertex->next) {
            FobjPolygon *first_block = object->blocks;

            if (object->block_count == 1) {
                if (SearchPoly2(position_out, normal_out, first_block, vertex->data, start, end))
                    return 1;
            } else {
                if (SearchPoly2(position_out, normal_out, first_block->next, vertex->data, start, end))
                    return 1;
                if (SearchPoly2(position_out, normal_out, first_block, vertex->data, start, end))
                    return 1;
            }
        }
        ee_vadd_xyzw(sample, sample, step);
    }
    return 0;
}
