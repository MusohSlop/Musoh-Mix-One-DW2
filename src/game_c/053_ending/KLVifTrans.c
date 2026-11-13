#include "053_ending.h"

void KLVifTrans(int frame)
{
    sceVif1Packet *packet = &gVif1Packet[frame];
    u_long128 *logo = klp->logo[frame];
    u_long128 *tile0 = klp->tile[frame][0];
    u_long128 *tile1 = klp->tile[frame][1];
    u_long128 *back = klp->back[frame];

    sceVif1PkRef(packet, logo, 10, 0, 0, 0);
    sceVif1PkRef(packet, tile0, 9, 0, 0, 0);
    sceVif1PkRef(packet, tile1, 9, 0, 0, 0);
    sceVif1PkRef(packet, back, 10, 0, 0, 0);
}
