#include "230_libvifpk.h"

void sceVif1PkAddUpkData32(sceVif1Packet *pPacket, u_int data)
{
	*pPacket->pCurrent++ = data;
}
