#include "230_libvifpk.h"

void sceVif1PkReset(sceVif1Packet *pPacket)
{
	pPacket->pCurrent = (u_int *)pPacket->pBase;
	pPacket->pDmaTag = 0;
}
