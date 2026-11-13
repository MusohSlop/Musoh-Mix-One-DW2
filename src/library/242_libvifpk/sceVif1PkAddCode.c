#include "230_libvifpk.h"

void sceVif1PkAddCode(sceVif1Packet *pPacket, u_int code)
{
	*pPacket->pCurrent++ = code;
}
