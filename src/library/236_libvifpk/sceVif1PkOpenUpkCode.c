#include "230_libvifpk.h"

void sceVif1PkOpenUpkCode(sceVif1Packet *pPacket, u_short vuaddr, u_int upkcmd, u_int cl, u_int wl)
{
	u_int bitlen, num;
	u_int cl2, wl2;

	*pPacket->pCurrent++ = (wl << 8) | 0x01000000 | cl;	/* STCYCL */
	pPacket->pVifCode = pPacket->pCurrent;
	*pPacket->pCurrent++ = (upkcmd << 24) | vuaddr;	/* UNPACK, NUM patched by CloseUpkCode */
	bitlen = (32 >> (upkcmd & 3)) * (((upkcmd >> 2) & 3) + 1);
	cl2 = cl ? cl : 256;
	wl2 = wl ? wl : 256;
	if (cl2 >= wl2) {
		num = 1 << 16;
	} else {
		bitlen *= cl2;
		num = wl2 << 16;
	}
	pPacket->numlen = num | bitlen;
}
