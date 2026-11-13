#include "230_libvifpk.h"

void sceVif1PkEnd(sceVif1Packet *pPacket, u_int flag)
{
	pPacket->pDmaTag = (u_long128 *)sceVif1PkTerminate(pPacket);
	*pPacket->pCurrent++ = flag | 0x70000000;
	*pPacket->pCurrent++ = 0;
	pPacket->pVifCode = 0;
}
