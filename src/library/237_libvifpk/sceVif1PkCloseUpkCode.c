#include "230_libvifpk.h"

void sceVif1PkCloseUpkCode(sceVif1Packet *pPacket)
{
	u_int *end = pPacket->pCurrent - 1;
	u_int len = pPacket->numlen & 0xffff;
	u_int nw = end - pPacket->pVifCode;

	*pPacket->pVifCode += (pPacket->numlen & 0xffff0000) * ((nw * 32 + len - 1) / len);
	pPacket->pVifCode = 0;
}
