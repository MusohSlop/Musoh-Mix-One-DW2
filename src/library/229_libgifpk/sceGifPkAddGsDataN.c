#include "220_libgifpk.h"

void sceGifPkAddGsDataN(sceGifPacket *pPacket, u_long *data, u_int n)
{
	u_long *p = (u_long *)pPacket->pCurrent;

	while (n--)
		*p++ = *data++;
	pPacket->pCurrent = (u_int *)p;
}
