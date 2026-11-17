/* stage.c: draw_general_object_one */
#include "020_stage.h"

typedef union StagePkQuad {
    StageQuad q;
    unsigned long long l[2];
    unsigned int w[4];
    float f[4];
} StagePkQuad;

typedef struct StageShadowBox {
    StageModel *model;
    unsigned char rest[0x37c];
} StageShadowBox;                   /* 0x380 */

extern int Boxpot_cnt;
extern StageShadowBox Object_shadow[32];

static inline void BeginAlpha(void *packet)
{
        StagePkQuad *p = sceVif1PkReserve(packet, 28);
        p->l[0] = 0; p->l[1] = 0; p->w[0] = 0x10000006; p++;
        p->l[0] = 0; p->l[1] = 0; p->w[3] = 0x6c048000; p++;
        p->l[0] = 0x1000000000008003ULL; p->l[1] = 14; p++;
        p->l[0] = 0x8000000044ULL; p->l[1] = 67; p++;
        p->l[0] = 0x5000f; p->l[1] = 72; p++;
        p->l[0] = 0; p->l[1] = 69; p++;
        p->l[0] = 0; p->l[1] = 0; p->w[0] = 0x14000408;
}

static inline StagePkQuad *BeginTest(void *packet)
{
        StagePkQuad *test;
        StagePkQuad *p = sceVif1PkReserve(packet, 24);
        p->l[0] = 0; p->l[1] = 0; p->w[0] = 0x10000005; p++;
        p->l[0] = 0; p->l[1] = 0; p->w[3] = 0x6c038000; p++;
        p->l[0] = 0x1000000000008002ULL; p->l[1] = 14; p++;
        test = p;
        p->l[0] = 0; p->l[1] = 67; p++;
        p->l[0] = 0; p->l[1] = 61; p++;
        p->l[0] = 0; p->l[1] = 0; p->w[0] = 0x14000408;
        return test;
}

void draw_general_object_one(void *packet, StageModel *model, int mode)
{
    StageRefList *list = Stg_free_objp->list[model->object];
    StagePkQuad *test = 0;
    StageRefEntry *entry;
    unsigned int flags, *ref, size, alpha_test;
    int env_mode, lights, i, j, n, count;
    float *env;
    float base;

    if (mode == 1 && model->alpha > 90) {
        BeginAlpha(packet);
    }
    if (model->flags & 0x8000) {
        test = BeginTest(packet);
    }
    flags = model->flags;
    lights = (flags & 0x10) >> 4;
    lights++;
    env_mode = 0;
    if (flags & 0x2000) {
        env_mode = 2;
        lights = 0;
    } else if (model->light) {
        set_stage_effect_light_for_stage(model->light, (flags & 0xf80) >> 7);
    }
    if (flags & 2)
        env_mode++;
    base = 0.0f;
    env = sceVif1PkReserve(packet, 76);
    init_env_packet(env, model->matrix, env_mode, lights);
    entry = list->entry;
    n = list->count;
    alpha_test = (entry->flags & 0x80000000) ? entry->flags >> 8 : 0;
    for (i = 0; i < n; i++, entry++) {
        if (entry->flags & 0x30000000)
            continue;
        count = entry->flags & 0xff;
        ref = entry->refs;
        base = ((float *)ref)[3];
        for (j = 0; j < count; j++) {
            size = ref[0];
            sceVif1PkRef(packet, ref + 4, size, 0, 0, 0);
            ref = ref + size * 4 + 4;
        }
    }
    env[36] = base;
    if (model->alpha)
        env[36] = model->alpha;
    if (model->flags & 0x8000)
        test->w[0] = alpha_test;
    if ((model->flags & 0x400000) && Boxpot_cnt < 32)
        Object_shadow[Boxpot_cnt++].model = model;
}
