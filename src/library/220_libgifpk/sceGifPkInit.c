#include "220_libgifpk.h"

void sceGifPkInit(sceGifPacket *pPacket, u_long128 *pBase)
{
	pPacket->pBase = pBase;
	pPacket->pCurrent = (u_int *)pBase;
	pPacket->pDmaTag = 0;
}
