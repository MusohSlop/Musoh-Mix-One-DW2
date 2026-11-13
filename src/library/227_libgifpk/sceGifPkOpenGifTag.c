#include "220_libgifpk.h"

void sceGifPkOpenGifTag(sceGifPacket *pPacket, u_long128 gifTag)
{
	u_int *p = pPacket->pCurrent;

	pPacket->pGifTag = (u_long *)p;
	*(u_long128 *)p = gifTag;
	pPacket->pCurrent = p + 4;
}
