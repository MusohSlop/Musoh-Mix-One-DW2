#include "218_devvif0.h"

int sceDevVif0Continue(void)
{
	if (sceDevVif0Sync() != 1)
		return 0;
	VIF0_FBRST = 8;
	return 1;
}
