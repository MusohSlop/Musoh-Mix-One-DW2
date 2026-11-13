#include "219_devvif1.h"

void sceDevVif1Reset(void)
{
	VIF1_FBRST = 1;
	VIF1_ERR = 6;
}
