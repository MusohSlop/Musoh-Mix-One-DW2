#include "219_devvif1.h"

int sceDevVif1Continue(void)
{
	if (sceDevVif1Sync() != 1)
		return 0;
	VIF1_FBRST = 8;
	return 1;
}
