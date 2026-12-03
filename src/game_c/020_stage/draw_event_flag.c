#include "ee_macros.h"
#include "020_stage.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#include "dw2_fileptr.h"
#endif

typedef struct EventEnvPacket {
    StageQword head;
    StageQword unpack;
    StageMatrix world;
    StageMatrix light;
    StageMatrix clip;
    StageMatrix color;
    StageQword tail;
} EventEnvPacket;

static __inline__ EventEnvPacket *InitializeEnvironment(StageVif1Packet *pk, StageMatrix matrix, void *light, unsigned int flags)
{
    int lights = (flags & 0x10) >> 4;
    int type = (flags & 0xf80) >> 7;
    int mode;
    EventEnvPacket *env;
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
    env = d2_reserve(pk, sizeof(EventEnvPacket) / sizeof(unsigned int));
#else
    env = sceVif1PkReserve(pk, sizeof(EventEnvPacket) / sizeof(unsigned int));
#endif
    init_env_packet(env, matrix, mode, lights);
    return env;
}

void draw_event_flag(StageVif1Packet *packet, StageMatrix matrix)
{
    StageMatrix local;
    VertexAnimObject *object;
    StageModel *model;
    StageRefList *list;
    StageRefEntry *entry;
    EventEnvPacket *env;
    StageQword *ref;
    unsigned int flags, size;
    int i, j, n, total;
    unsigned int size2;

    if (!pEvent_flags)
        return;
    object = pEvent_flags;
    object->flags |= 0x8000;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    model = DW2_VAN_GOBJ(StageModel, object->model);
#else
    model = object->model;
#endif
    /* Same slot-then-list cursor as draw_briefing_object. */
    list = (StageRefList *)((unsigned char *)Stg_free_objp + (unsigned int)model->object * sizeof(Stg_free_objp->list[0]));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC (64-bit): the table keeps the list's offset from itself (include/020_stage.h) */
    list = DW2_FILE_PTR(StageRefList, Stg_free_objp, Stg_free_objp->list[model->object]);
#else
    list = *(StageRefList **)((unsigned char *)list + sizeof(Stg_free_objp->count));
#endif
    /* FAKEMATCH: "(total << 1) & 1" is always 0.  combine drops the term, finds no insn in this block for
     * the register's death note and emits a USE of it at the block head; that insn has no code but takes
     * the second issue slot beside the flags load, so the mode = 0 move issues with the model load. */
    env = InitializeEnvironment(packet, matrix, 0, model->flags | 0x2001 | ((total << 1) & 1));
    entry = list->entry;
    total = list->count;
    for (i = 0; i < total; i++, entry++) {
        if (!(entry->flags & 0x30000000)) {
            n = entry->flags & 0xff;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            ref = DW2_FILE_PTR(StageQword, list, entry->refs);   /* (from its list) */
#else
            ref = (StageQword *)entry->refs;
#endif
            for (j = 0; j < n; j++) {
                size = ref->w[0];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                {   /* the block drawn without the vector unit (port/src/native_stage.c) */
                    extern int dw2_native_ref(void *, const void *, unsigned int);
                    dw2_native_ref(packet, ref + 1, size);
                }
#else
                sceVif1PkRef(packet, ref + 1, size, 0, 0, 0);
#endif
                ref = ref + size + 1;
            }
        }
    }
    env->light[3][0] = 128.0f;
    flags = object->flags;
    if (flags & 2) {
        float angle;
        ee_unit_matrix(local);
        angle = object->angle;
        if (flags & 0x200)
            ee_vu0_rot_matrix_y(local, local, angle);
        else
            ee_vu0_rot_matrix_x(local, local, angle);
        local[3][0] = object->pos[0];
        local[3][1] = object->pos[1];
        local[3][2] = object->pos[2];
        sceVu0MulMatrix(matrix, matrix, local);
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    env = d2_reserve(packet, sizeof(EventEnvPacket) / sizeof(unsigned int));
#else
    env = sceVif1PkReserve(packet, sizeof(EventEnvPacket) / sizeof(unsigned int));
#endif
    init_env_packet(env, matrix, 2, 0);
    n = object->count;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    ref = DW2_FILE_PTR(StageQword, object, object->refs);     /* (from the animation) */
#else
    ref = (StageQword *)object->refs;
#endif
    for (j = 0; j < n; j++) {
        size2 = ref->w[0];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        {   /* the block drawn without the vector unit (port/src/native_stage.c) */
            extern int dw2_native_ref(void *, const void *, unsigned int);
            dw2_native_ref(packet, ref + 1, size2);
        }
#else
        sceVif1PkRef(packet, ref + 1, size2, 0, 0, 0);
#endif
        ref = ref + size2 + 1;
    }
}
