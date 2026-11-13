#include "ee_macros.h"
#include "020_stage.h"

void draw_event_flag(void *packet, StageMatrix matrix)
{
    StageMatrix local;
    VertexAnimObject *object;
    StageModel *model;
    StageRefList *list;
    StageRefEntry *entry;
    float *env;
    unsigned int mflags, flags, *ref, size;
    int mode, lights, i, j, n, total;
    unsigned int size2;

    if (!pEvent_flags)
        return;
    object = pEvent_flags;
    object->flags |= 0x8000;
    model = object->model;
    mflags = model->flags | 0x2001;
    list = Stg_free_objp->list[model->object];
    mode = 0;
    lights = (mflags & 0x10) >> 4;
    lights++;
    if (mflags & 0x2000) {
        mode = 2;
        lights = 0;
    }
    if (mflags & 2)
        mode++;
    env = sceVif1PkReserve(packet, 76);
    init_env_packet(env, matrix, mode, lights);
    entry = list->entry;
    total = list->count;
    for (i = 0; i < total; i++, entry++) {
        if (!(entry->flags & 0x30000000)) {
            n = entry->flags & 0xff;
            ref = entry->refs;
            for (j = 0; j < n; j++) {
                size = ref[0];
                sceVif1PkRef(packet, ref + 4, size, 0, 0, 0);
                ref = ref + size * 4 + 4;
            }
        }
    }
    env[36] = 128.0f;
    flags = object->flags;
    if (flags & 2) {
        ee_unit_matrix(local);
        if (flags & 0x200)
            ee_vu0_rot_matrix_y(local, local, object->angle);
        else
            ee_vu0_rot_matrix_x(local, local, object->angle);
        local[3][0] = object->pos[0];
        local[3][1] = object->pos[1];
        local[3][2] = object->pos[2];
        sceVu0MulMatrix(matrix, matrix, local);
    }
    env = sceVif1PkReserve(packet, 76);
    init_env_packet(env, matrix, 2, 0);
    n = object->count;
    ref = object->refs;
    for (j = 0; j < n; j++) {
        size2 = ref[0];
        sceVif1PkRef(packet, ref + 4, size2, 0, 0, 0);
        ref = ref + size2 * 4 + 4;
    }
}
