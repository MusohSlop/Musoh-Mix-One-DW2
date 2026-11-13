#include "230_libvifpk.h"

u_int *sceVif1PkReserve(sceVif1Packet *pPacket, u_int count)
{
	u_int *p = pPacket->pCurrent;

	pPacket->pCurrent += count;
	return p;
}
