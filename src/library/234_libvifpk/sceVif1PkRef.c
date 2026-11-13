#include "230_libvifpk.h"

void sceVif1PkRef(sceVif1Packet *pPacket, u_long128 *addr, u_int size, u_int opt1, u_int opt2, u_int flag)
{
	sceVif1PkTerminate(pPacket);
	*pPacket->pCurrent++ = flag | 0x30000000 | size;
	*pPacket->pCurrent++ = (u_int)addr & 0x9fffffff;
	*pPacket->pCurrent++ = opt1;
	*pPacket->pCurrent++ = opt2;
}
