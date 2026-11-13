#include "230_libvifpk.h"

void sceVif1PkOpenDirectCode(sceVif1Packet *pPacket, int flag)
{
	sceVif1PkAlign(pPacket, 2, 3);
	pPacket->pVifCode = pPacket->pCurrent;
	*pPacket->pCurrent++ = flag ? 0xd0000000 : 0x50000000;	/* DIRECT, with the interrupt bit if flag */
}
