#include "220_libgifpk.h"

u_int *sceGifPkReserve(sceGifPacket *pPacket, u_int count)
{
	u_int *p = pPacket->pCurrent;

	pPacket->pCurrent += count;
	return p;
}
