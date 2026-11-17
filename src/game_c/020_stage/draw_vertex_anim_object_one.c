#include "ee_macros.h"
#include "020_stage.h"

void draw_vertex_anim_object_one(void *packet, VertexAnimObject *object)
{
    StageMatrix world;
    StageMatrix local;
    unsigned short oflags = object->flags;
    StageModel *model = object->model;
    void *light;
    float *env = &world[0][0];
    unsigned int flags, *ref, size;
    int mode, lights, level, i, n;

    if (oflags & 2) {
        ee_unit_matrix(local);
        if (oflags & 0x200)
            ee_vu0_rot_matrix_y(local, local, object->angle);
        else
            ee_vu0_rot_matrix_x(local, local, object->angle);
        local[3][0] = object->pos[0];
        local[3][1] = object->pos[1];
        local[3][2] = object->pos[2];
        sceVu0MulMatrix(world, model->matrix, local);
    }
    flags = model->flags;
    light = model->light;
    lights = (flags & 0x10) >> 4;
    lights++;
    mode = 0;
    level = (flags & 0xf80) >> 7;
    if (flags & 0x2000) {
        mode = 2;
        lights = 0;
    } else if (light) {
        set_stage_effect_light_for_stage(light, level);
    }
    if (flags & 2)
        mode++;
    { float *buffer = sceVif1PkReserve(packet, 76);
      init_env_packet(buffer, (float (*)[4])env, mode, lights);
      env = buffer; }
    n = object->count;
    ref = object->refs;
    for (i = 0; i < n; i++) {
        size = ref[0];
        sceVif1PkRef(packet, ref + 4, size, 0, 0, 0);
        ref = ref + size * 4 + 4;
    }
    if (model->alpha)
        env[36] = model->alpha;
}
