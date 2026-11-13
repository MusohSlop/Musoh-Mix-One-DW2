#include "230_libvifpk.h"

void sceVif1PkCloseDirectCode(sceVif1Packet *pPacket)
{
	u_int *end = pPacket->pCurrent - 1;

	*pPacket->pVifCode += (u_int)(end - pPacket->pVifCode) / 4;
	pPacket->pVifCode = 0;
}
