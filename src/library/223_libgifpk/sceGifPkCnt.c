#include "220_libgifpk.h"

void sceGifPkCnt(sceGifPacket *pPacket, u_int opt1, u_int opt2, u_int flag)
{
	pPacket->pDmaTag = (u_long128 *)sceGifPkTerminate(pPacket);
	*pPacket->pCurrent++ = flag | 0x10000000;
	*pPacket->pCurrent++ = 0;
	*pPacket->pCurrent++ = opt1;
	*pPacket->pCurrent++ = opt2;
}
