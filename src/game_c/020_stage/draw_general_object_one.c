/* stage.c: draw_general_object_one */
#include "020_stage.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#include "dw2_fileptr.h"
#endif

typedef union StagePkQuad {
    StageQuad q;
    unsigned long long l[2];
    unsigned int w[4];
    float f[4];
} StagePkQuad;

typedef struct StagePacketRef {
    int qwc;
    unsigned int reserved[2];
    float light_value;
} StagePacketRef;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: a box keeps its 0x380 bytes in 64-bit too (the model pointer and 8 bytes, the Shadow at 16): init_object_shadows
   (slot_D33) and disp_boxpot_shadow (slot_A162) step 0x380 and find the Shadow at 16 */
typedef struct StageShadowBox {
    StageModel *model;
    unsigned char rest[0x380 - sizeof(StageModel *)];
} StageShadowBox;                   /* 0x380 */
#else
typedef struct StageShadowBox {
    StageModel *model;
    unsigned char rest[0x37c];
} StageShadowBox;                   /* 0x380 */
#endif

extern int Boxpot_cnt;
extern StageShadowBox Object_shadow[32];

enum {
    STAGE_PACKET_DMA_HEADER_QWORDS = 1,
    STAGE_PACKET_VIF_TAG_QWORDS = 1,
    STAGE_PACKET_VIF_CALL_QWORDS = 1,
    STAGE_GIF_TAG_QWORDS = 1,
    STAGE_ALPHA_REGS = 3,
    STAGE_TEST_REGS = 2,
    STAGE_GIF_AD = 14,
    STAGE_GS_FOGCOL = 0x3d,
    STAGE_GS_ALPHA_2 = 0x43,
    STAGE_GS_DTHE = 0x45,
    STAGE_GS_TEST_2 = 0x48
};

#define STAGE_QUAD_WORDS (sizeof(StagePkQuad) / sizeof(unsigned int))
#define STAGE_DRAW_QWORDS(registers) (STAGE_GIF_TAG_QWORDS + (registers))
#define STAGE_TRANSFER_QWORDS(registers) \
    (STAGE_PACKET_VIF_TAG_QWORDS + STAGE_DRAW_QWORDS(registers) + STAGE_PACKET_VIF_CALL_QWORDS)
#define STAGE_DRAW_PACKET_WORDS(registers) \
    ((STAGE_PACKET_DMA_HEADER_QWORDS + STAGE_TRANSFER_QWORDS(registers)) * STAGE_QUAD_WORDS)
#define STAGE_DRAW_DMA_CNT(registers) (0x10000000 | STAGE_TRANSFER_QWORDS(registers))
#define STAGE_DRAW_VIF_UNPACK(registers) (0x6c008000 | (STAGE_DRAW_QWORDS(registers) << 16))
#define STAGE_DRAW_GIF_TAG(registers) (0x1000000000008000ULL | (registers))
#define STAGE_DRAW_VIF_MSCAL 0x14000408

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the register writes handed to the natives (port/src/native_stage.c, dw2_native_gs), which read the n (value,
   address) pairs from quadword 3: no VIF code, and no GIF tag in quadword 2 */
extern int dw2_native_gs(void *, int);
static inline void BeginAlpha(void *packet)
{
    StagePkQuad *p = d2_reserve(packet, STAGE_DRAW_PACKET_WORDS(STAGE_ALPHA_REGS));
    p[3].l[0] = 0x8000000044ULL; p[3].l[1] = STAGE_GS_ALPHA_2;
    p[4].l[0] = 0x5000f; p[4].l[1] = STAGE_GS_TEST_2;
    p[5].l[0] = 0; p[5].l[1] = STAGE_GS_DTHE;
    dw2_native_gs(p, STAGE_ALPHA_REGS);
}

static inline StagePkQuad *BeginTest(void *packet)
{
    StagePkQuad *p = d2_reserve(packet, STAGE_DRAW_PACKET_WORDS(STAGE_TEST_REGS));
    p[3].l[0] = 0; p[3].l[1] = STAGE_GS_ALPHA_2;
    p[4].l[0] = 0; p[4].l[1] = STAGE_GS_FOGCOL;
    dw2_native_gs(p, STAGE_TEST_REGS);
    return p + 3;
}
#else
static inline void BeginAlpha(void *packet)
{
    StagePkQuad *p = sceVif1PkReserve(packet, STAGE_DRAW_PACKET_WORDS(STAGE_ALPHA_REGS));
    p->l[0] = 0; p->l[1] = 0; p->w[0] = STAGE_DRAW_DMA_CNT(STAGE_ALPHA_REGS); p++;
    p->l[0] = 0; p->l[1] = 0; p->w[3] = STAGE_DRAW_VIF_UNPACK(STAGE_ALPHA_REGS); p++;
    p->l[0] = STAGE_DRAW_GIF_TAG(STAGE_ALPHA_REGS); p->l[1] = STAGE_GIF_AD; p++;
    p->l[0] = 0x8000000044ULL; p->l[1] = STAGE_GS_ALPHA_2; p++;
    p->l[0] = 0x5000f; p->l[1] = STAGE_GS_TEST_2; p++;
    p->l[0] = 0; p->l[1] = STAGE_GS_DTHE; p++;
    p->l[0] = 0; p->l[1] = 0; p->w[0] = STAGE_DRAW_VIF_MSCAL;
}

static inline StagePkQuad *BeginTest(void *packet)
{
    StagePkQuad *test;
    StagePkQuad *p = sceVif1PkReserve(packet, STAGE_DRAW_PACKET_WORDS(STAGE_TEST_REGS));
    p->l[0] = 0; p->l[1] = 0; p->w[0] = STAGE_DRAW_DMA_CNT(STAGE_TEST_REGS); p++;
    p->l[0] = 0; p->l[1] = 0; p->w[3] = STAGE_DRAW_VIF_UNPACK(STAGE_TEST_REGS); p++;
    p->l[0] = STAGE_DRAW_GIF_TAG(STAGE_TEST_REGS); p->l[1] = STAGE_GIF_AD; p++;
    test = p;
    p->l[0] = 0; p->l[1] = STAGE_GS_ALPHA_2; p++;
    p->l[0] = 0; p->l[1] = STAGE_GS_FOGCOL; p++;
    p->l[0] = 0; p->l[1] = 0; p->w[0] = STAGE_DRAW_VIF_MSCAL;
    return test;
}
#endif

static inline void *InitializeEnvironment(void *pk, StageMatrix matrix, void *light, unsigned int flags)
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

void draw_general_object_one(void *packet, StageModel *model, int mode)
{
    /* Same slot-then-list cursor as draw_briefing_object. */
    StageRefList *list = (StageRefList *)((unsigned char *)Stg_free_objp + (unsigned int)model->object * sizeof(Stg_free_objp->list[0]));
    StagePkQuad *test = 0;
    StageRefEntry *entry;
    StagePacketRef *ref;
    unsigned int alpha_test;
    int i, j, n, count;
    float *env;
    float base;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC (64-bit): the table keeps the list's offset from itself (include/020_stage.h) */
    list = DW2_FILE_PTR(StageRefList, Stg_free_objp, Stg_free_objp->list[model->object]);
#else
    list = *(StageRefList **)((unsigned char *)list + sizeof(Stg_free_objp->count));
#endif
    if (mode == 1 && model->alpha > 90) {
        BeginAlpha(packet);
    }
    if (model->flags & 0x8000) {
        test = BeginTest(packet);
    }
    env = InitializeEnvironment(packet, model->matrix, model->light, model->flags);
    base = 0.0f;
    entry = list->entry;
    n = list->count;
    alpha_test = (entry->flags & 0x80000000) ? entry->flags >> 8 : 0;
    for (i = 0; i < n; i++, entry++) {
        if (entry->flags & 0x30000000)
            continue;
        count = entry->flags & 0xff;
        {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            StagePacketRef *data = DW2_FILE_PTR(StagePacketRef, list, entry->refs);   /* (from its list) */
#else
            StagePacketRef *data = (StagePacketRef *)entry->refs;
#endif

            base = data->light_value;
            ref = data;
        }
        for (j = 0; j < count; j++) {
            int size = ref->qwc;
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
    env[36] = base;
    if (model->alpha)
        env[36] = model->alpha;
    if (model->flags & 0x8000)
        test->w[0] = alpha_test;
    if ((model->flags & 0x400000) && Boxpot_cnt < 32)
        Object_shadow[Boxpot_cnt++].model = model;
}
