#include "230_libvifpk.h"

void sceVif1PkAddUpkData32N(sceVif1Packet *pPacket, u_int *data, u_int n)
{
	while (n--)
		*pPacket->pCurrent++ = *data++;
}
