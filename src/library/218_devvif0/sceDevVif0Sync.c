#include "218_devvif0.h"

int sceDevVif0Sync(void)
{
	u_int stat = VIF0_STAT;

	if (!(stat & 0x3))
		return 0;
	if (stat & 0x700)
		return 1;
	if (stat & 0xc)
		return 2;
	if (stat & 0x3000)
		return 3;
	return 4;
}
