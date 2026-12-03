#include "frame_parity.h"
/* stage.c: draw_briefing_object */
#include "020_stage.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#include "dw2_fileptr.h"
#include "dw2_native.h"
#endif

typedef struct BriefingRef {
    int qwc;
    unsigned int reserved[2];
    float light_value;
} __attribute__((aligned(16))) BriefingRef;

typedef struct BriefingEnvironment {
    StageQword head, unpack;
    StageMatrix world, light, clip, color;
    StageQword tail;
} BriefingEnvironment;

extern StageFreeObjects *Briefing_objp;
extern void sceVu0CopyMatrix(StageMatrix dst, StageMatrix src);

void draw_briefing_object(StageMatrix world, int index, StageMatrix light, StageMatrix color, float alpha)
{
    void *packet = &gVif1Packet[DW2_FRAME_PARITY];
    unsigned int offset = (unsigned int)index * sizeof(Briefing_objp->list[0]);
    void *selection = (unsigned char *)Briefing_objp + offset;
    StageRefList *list;
    BriefingEnvironment *env;
    StageRefEntry *entry;
    int i, j, n, count;
    BriefingRef *ref;
    int size;
    float base;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC (64-bit): the table keeps the list's offset from itself (include/020_stage.h) */
    (void)selection;
    list = DW2_FILE_PTR(StageRefList, Briefing_objp, Briefing_objp->list[index]);
#else
    selection = *(StageRefList **)((unsigned char *)selection + sizeof(Briefing_objp->count));
    list = selection;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    env = d2_reserve(packet, 76);
#else
    env = sceVif1PkReserve(packet, 76);
#endif
    base = 0.0f;
    init_env_packet(env, world, 0, 0);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    env->tail.w[0] = DW2_STAGE_BASE;    /* (PC: the briefing map's program, by name: port/include/dw2_native.h) */
#else
    env->tail.w[0] = 0x14000380;
#endif
    n = list->count;
    entry = list->entry;
    for (i = 0; i < n; i++, entry++) {
        if (entry->flags & 0x30000000)
            continue;
        count = entry->flags & 0xff;
        {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            BriefingRef *header = DW2_FILE_PTR(BriefingRef, list, entry->refs);   /* (from its list) */
#else
            BriefingRef *header = (BriefingRef *)entry->refs;
#endif
            base = header->light_value;
            ref = header;
        }
        for (j = 0; j < count; j++) {
            size = ref->qwc;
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
    env->light[3][0] = base;
    sceVu0CopyMatrix(env->light, light);
    sceVu0CopyMatrix(env->color, color);
    env->light[3][0] = alpha;
}
