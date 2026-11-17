/* stage.c: draw_briefing_object */
#include "020_stage.h"

typedef struct BriefingRef {
    int qwc;
    unsigned int reserved[2];
    float light_value;
} __attribute__((aligned(16))) BriefingRef;

extern StageFreeObjects *Briefing_objp;
extern void sceVu0CopyMatrix(StageMatrix dst, StageMatrix src);

void draw_briefing_object(StageMatrix world, int index, StageMatrix light, StageMatrix color, float alpha)
{
    void *packet = &gVif1Packet[*(int *)0x70003ffc];
    StageRefList *list = Briefing_objp->list[index];
    float *env = sceVif1PkReserve(packet, 76);
    StageRefEntry *entry;
    int i, j, n, count;
    BriefingRef *ref;
    int size;
    float base = 0.0f;

    init_env_packet(env, world, 0, 0);
    ((unsigned int *)env)[72] = 0x14000380;
    n = list->count;
    entry = list->entry;
    for (i = 0; i < n; i++, entry++) {
        if (entry->flags & 0x30000000)
            continue;
        count = entry->flags & 0xff;
        {
            BriefingRef *header = (BriefingRef *)entry->refs;
            base = header->light_value;
            ref = header;
        }
        for (j = 0; j < count; j++) {
            size = ref->qwc;
            sceVif1PkRef(packet, ref + 1, size, 0, 0, 0);
            ref = ref + size + 1;
        }
    }
    env[36] = base;
    sceVu0CopyMatrix((float (*)[4])(env + 24), light);
    sceVu0CopyMatrix((float (*)[4])(env + 56), color);
    env[36] = alpha;
}
