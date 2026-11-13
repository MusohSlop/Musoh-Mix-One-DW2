#include "035_particle.h"

void send_myself_vu1(VuPart *part, int id)
{
    void *pk = gVif1Packet[id];
    int i;

    sceVif1PkCnt(pk, 0);
    sceVif1PkAlign(pk, 2, 0);
    for (i = 0; i < part->count; i++)
        sceVif1PkAddDataN(pk, &part->block[i], 56);
    sceVif1PkTerminate(pk);
}
