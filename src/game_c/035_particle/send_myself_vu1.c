#include "035_particle.h"

void send_myself_vu1(VuPart *part, int id)
{
    void *pk = gVif1Packet[id];
    int i;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* PC: the batches handed to the natives in place of the quadwords copied into the packet
           (port/src/native_stage.c); copied only when the particles are not drawn there */
        extern int dw2_native_particle_blocks(void *, const void *, int, int);
        if (dw2_native_particle_blocks(pk, part->block[0].vertex, part->count, sizeof(PBlock)))
            return;
    }
    (void)i;                            /* (the vector unit is gone: nothing is copied into the packet) */
#else
    sceVif1PkCnt(pk, 0);
    sceVif1PkAlign(pk, 2, 0);
    for (i = 0; i < part->count; i++)
        sceVif1PkAddDataN(pk, &part->block[i], 56);
    sceVif1PkTerminate(pk);
#endif
}
