#include "220_libgifpk.h"

void sceGifPkRef(sceGifPacket *pPacket, u_long128 *addr, u_int size, u_int opt1, u_int opt2, u_int flag)
{
	sceGifPkTerminate(pPacket);
	*pPacket->pCurrent++ = flag | 0x30000000 | size;
	*pPacket->pCurrent++ = (u_int)addr & 0x9fffffff;
	*pPacket->pCurrent++ = opt1;
	*pPacket->pCurrent++ = opt2;
}
