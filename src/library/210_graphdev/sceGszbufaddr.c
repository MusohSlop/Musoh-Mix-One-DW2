#include "194_graphdev.h"

short sceGszbufaddr(int psm, short w, short h)
{
	int fbw = (w + 63) / 64;
	int fbh;

	if (psm & 2)
		fbh = (h + 63) / 64;
	else
		fbh = (h + 31) / 32;
	if (sceGsInterMode == 1 && sceGsFFMode == 0)
		return fbw * fbh;
	return fbw * fbh * 2;
}
