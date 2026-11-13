#include "219_devvif1.h"

int sceDevVif1Sync(void)
{
	u_int stat = VIF1_STAT;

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
