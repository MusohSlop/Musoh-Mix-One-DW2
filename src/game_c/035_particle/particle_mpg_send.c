#include "035_particle.h"
extern unsigned int ParticleMpgStart[];

void particle_mpg_send(void)
{
    sceDmaSend(sceDmaGetChan(1), ParticleMpgStart);
}
