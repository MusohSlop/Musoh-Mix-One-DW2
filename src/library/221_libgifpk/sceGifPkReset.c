#include "220_libgifpk.h"

void sceGifPkReset(sceGifPacket *pPacket)
{
	pPacket->pCurrent = (u_int *)pPacket->pBase;
	pPacket->pDmaTag = 0;
}
