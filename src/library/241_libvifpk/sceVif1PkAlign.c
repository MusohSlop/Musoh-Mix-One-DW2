#include "230_libvifpk.h"

void sceVif1PkAlign(sceVif1Packet *pPacket, u_int bit, u_int pos)
{
	u_int mask = 0xffffffff >> (32 - ((bit + 2) & 0x1f));
	u_int *aligned = (u_int *)((u_int)pPacket->pCurrent & ~mask) + pos;

	if (aligned < pPacket->pCurrent)
		aligned = (u_int *)((u_int)aligned + (mask + 1));
	while (pPacket->pCurrent < aligned)
		*pPacket->pCurrent++ = 0;
}
