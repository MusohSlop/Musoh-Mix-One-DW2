#include "219_devvif1.h"

int sceDevVif1Pause(int mode)
{
	int s = sceDevVif1Sync();

	if (s == 0)
		return 0;
	if (s == 1)
		return 0;
	if (mode == 0)
		VIF1_FBRST = 2;
	else if (mode == 1)
		VIF1_FBRST = 4;
	return 1;
}
