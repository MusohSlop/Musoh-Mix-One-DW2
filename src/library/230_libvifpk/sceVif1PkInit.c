#include "230_libvifpk.h"

void sceVif1PkInit(sceVif1Packet *pPacket, u_long128 *pBase)
{
	pPacket->pBase = pBase;
	pPacket->pCurrent = (u_int *)pBase;
	pPacket->pDmaTag = 0;
}
