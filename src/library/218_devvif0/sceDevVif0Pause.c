#include "218_devvif0.h"

int sceDevVif0Pause(int mode)
{
	int s = sceDevVif0Sync();

	if (s == 0)
		return 0;
	if (s == 1)
		return 0;
	if (mode == 0)
		VIF0_FBRST = 2;
	else if (mode == 1)
		VIF0_FBRST = 4;
	return 1;
}
