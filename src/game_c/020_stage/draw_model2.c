/* stage.c: draw_model2 */
#include "020_stage.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#include "dw2_fileptr.h"
#endif

typedef struct DrawModelEnvironment {
    StageQword head, unpack;
    StageMatrix world, light, clip, color;
    StageQword tail;
} DrawModelEnvironment;

void draw_model2(StageVif1Packet *packet, StageFreeObjects *objects, int index, StageMatrix world, float alpha)
{
    unsigned int offset = (unsigned int)index * sizeof(objects->list[0]);
    void *selection = (unsigned char *)objects + offset;
    StageRefList *list;
    DrawModelEnvironment *env;
    StageRefEntry *entry;
    int i, j, n, count;
    StageQword *ref;
    unsigned int qwc;

    /* The pointer table follows the count word. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC (64-bit): the table keeps the list's offset from itself (include/020_stage.h) */
    (void)selection;
    list = DW2_FILE_PTR(StageRefList, objects, objects->list[index]);
#else
    selection = *(StageRefList **)((unsigned char *)selection + sizeof(objects->count));
    list = selection;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    env = d2_reserve(packet, sizeof(DrawModelEnvironment) / sizeof(unsigned int));
#else
    env = sceVif1PkReserve(packet, sizeof(DrawModelEnvironment) / sizeof(unsigned int));
#endif

    init_env_packet(env, world, 0, 1);
    n = list->count;
    entry = list->entry;
    for (i = 0; i < n; i++, entry++) {
        if (entry->flags & 0x30000000)
            continue;
        count = entry->flags & 0xff;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        ref = DW2_FILE_PTR(StageQword, list, entry->refs);   /* (from its list) */
#else
        ref = (StageQword *)entry->refs;
#endif
        for (j = 0; j < count; j++) {
            qwc = ref->w[0];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            {   /* the block drawn without the vector unit (port/src/native_stage.c) */
                extern int dw2_native_ref(void *, const void *, unsigned int);
                dw2_native_ref(packet, ref + 1, qwc);
            }
#else
            sceVif1PkRef(packet, ref + 1, qwc, 0, 0, 0);
#endif
            ref = ref + qwc + 1;
        }
    }
    env->light[3][0] = alpha;
}
