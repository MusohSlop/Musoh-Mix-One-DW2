#include "218_devvif0.h"

void sceDevVif0Reset(void)
{
	VIF0_FBRST = 1;
	VIF0_ERR = 6;
}
