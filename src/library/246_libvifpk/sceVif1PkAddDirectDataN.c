#include "230_libvifpk.h"

void sceVif1PkAddDirectDataN(sceVif1Packet *pPacket, u_long128 *data, u_int n)
{
	while (n--) {
		long lo = ((long *)data)[0];
		long hi = ((long *)data)[1];

		*pPacket->pCurrent++ = lo;
		*pPacket->pCurrent++ = lo >> 32;
		*pPacket->pCurrent++ = hi;
		*pPacket->pCurrent++ = hi >> 32;
		data++;
	}
}
