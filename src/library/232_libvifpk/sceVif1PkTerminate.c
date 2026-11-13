#include "230_libvifpk.h"

u_int *sceVif1PkTerminate(sceVif1Packet *pPacket)
{
	u_int *p = pPacket->pCurrent;

	while ((u_int)p & 0xc)
		*p++ = 0;
	if (pPacket->pDmaTag) {
		u_int qwc = ((u_long128 *)p - pPacket->pDmaTag) - 1;
		*(u_int *)pPacket->pDmaTag += qwc;
	}
	pPacket->pCurrent = p;
	pPacket->pDmaTag = 0;
	return p;
}
