#include "ee_macros.h"
#include "020_stage.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#include "dw2_fileptr.h"
#endif

static __inline__ void *InitializeEnvironment(void *pk, StageMatrix matrix, void *light, unsigned int flags)
{
    int lights = (flags & 0x10) >> 4;
    int type = (flags & 0xf80) >> 7;
    int mode;
    void *env;
    lights++;
    mode = 0;

    if (flags & 0x2000) {
        mode = 2;
        lights = 0;
    } else if (light) {
        set_stage_effect_light_for_stage(light, type);
    }
    if (flags & 2)
        mode++;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    env = d2_reserve(pk, 76);
#else
    env = sceVif1PkReserve(pk, 76);
#endif
    init_env_packet(env, matrix, mode, lights);
    return env;
}

void draw_vertex_anim_object_one(void *packet, VertexAnimObject *object)
{
    StageMatrix world;
    StageMatrix local;
    unsigned short oflags = object->flags;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    StageModel *model = DW2_VAN_GOBJ(StageModel, object->model);
#else
    StageModel *model = object->model;
#endif
    float *env;
    unsigned int *ref, size;
    int i, n;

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
    env = InitializeEnvironment(packet, world, model->light, model->flags);
    n = object->count;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    ref = DW2_FILE_PTR(unsigned int, object, object->refs);   /* (from the animation) */
#else
    ref = object->refs;
#endif
    for (i = 0; i < n; i++) {
        size = ref[0];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        {   /* the block drawn without the vector unit (port/src/native_stage.c) */
            extern int dw2_native_ref(void *, const void *, unsigned int);
            dw2_native_ref(packet, ref + 4, size);
        }
#else
        sceVif1PkRef(packet, ref + 4, size, 0, 0, 0);
#endif
        ref = ref + size * 4 + 4;
    }
    if (model->alpha)
        env[36] = model->alpha;
}
