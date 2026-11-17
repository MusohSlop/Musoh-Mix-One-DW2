/* stage.c: draw_model2 */
#include "020_stage.h"

void draw_model2(void *packet, StageFreeObjects *objects, int index, StageMatrix world, float alpha)
{
    StageRefList **slot = &objects->list[index];
    StageRefList *list = *slot;
    float *env = sceVif1PkReserve(packet, 76);
    StageRefEntry *entry;
    int i, j, n, count;
    unsigned int *ref, size;

    init_env_packet(env, world, 0, 1);
    n = list->count;
    entry = list->entry;
    for (i = 0; i < n; i++, entry++) {
        if (entry->flags & 0x30000000)
            continue;
        count = entry->flags & 0xff;
        ref = entry->refs;
        for (j = 0; j < count; j++) {
            size = ref[0];
            sceVif1PkRef(packet, ref + 4, size, 0, 0, 0);
            ref = ref + size * 4 + 4;
        }
    }
    env[36] = alpha;
}
