#include "035_particle.h"
extern unsigned int ParticleMpgStart[];

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the particles' program is C (port/src/native_stage.c): nothing to upload */
void particle_mpg_send(void)
{
}
#else
void particle_mpg_send(void)
{
    sceDmaSend(sceDmaGetChan(1), ParticleMpgStart);
}
#endif
