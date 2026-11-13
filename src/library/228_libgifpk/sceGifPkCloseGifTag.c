#include "220_libgifpk.h"

void sceGifPkCloseGifTag(sceGifPacket *pPacket)
{
	u_long tag = *pPacket->pGifTag;
	u_int n = ((u_long *)pPacket->pCurrent - pPacket->pGifTag) - 2;
	u_int t = tag >> 60;
	u_int nreg = 16;
	u_int m = n / 2;
	u_int *p;

	if (t)
		nreg = t;
	if (tag & 0x0c00000000000000)	/* FLG != PACKED: one 64-bit word per register */
		m = n;
	*pPacket->pGifTag = tag + (m + nreg - 1) / nreg;
	pPacket->pGifTag = 0;
	p = pPacket->pCurrent;
	while ((u_int)p & 0xc)
		*p++ = 0;
	pPacket->pCurrent = p;
}
