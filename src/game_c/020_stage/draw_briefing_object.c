/* stage.c: draw_briefing_object */
#include "020_stage.h"

typedef struct Vif1Packet {
    unsigned char data[32];
} Vif1Packet;

extern StageFreeObjects *Briefing_objp;
extern Vif1Packet gVif1Packet[2];
extern void sceVu0CopyMatrix(StageMatrix dst, StageMatrix src);

void draw_briefing_object(StageMatrix world, int index, StageMatrix light, StageMatrix color, float alpha)
{
    void *packet = &gVif1Packet[*(int *)0x70003ffc];
    StageRefList *list = Briefing_objp->list[index];
    float *env = sceVif1PkReserve(packet, 76);
    StageRefEntry *entry;
    int i, j, n, count;
    unsigned int *ref, size;
    float base = 0.0f;

    init_env_packet(env, world, 0, 0);
    ((unsigned int *)env)[72] = 0x14000380;
    n = list->count;
    entry = list->entry;
    for (i = 0; i < n; i++, entry++) {
        if (entry->flags & 0x30000000)
            continue;
        count = entry->flags & 0xff;
        base = ((float *)entry->refs)[3];
        ref = entry->refs;
        for (j = 0; j < count; j++) {
            size = ref[0];
            sceVif1PkRef(packet, ref + 4, size, 0, 0, 0);
            ref = ref + size * 4 + 4;
        }
    }
    env[36] = base;
    sceVu0CopyMatrix((float (*)[4])(env + 24), light);
    sceVu0CopyMatrix((float (*)[4])(env + 56), color);
    env[36] = alpha;
}
