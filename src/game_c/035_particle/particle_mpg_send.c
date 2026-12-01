#include "035_particle.h"
extern unsigned int ParticleMpgStart[];

void particle_mpg_send(void)
{
    sceDmaSend(sceDmaGetChan(1), ParticleMpgStart);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* where the particle program is, for it to run without the vector unit (port/src/native_stage.c) */
        extern void dw2_native_particle_code(const void *);
        dw2_native_particle_code(ParticleMpgStart);
    }
#endif
}
