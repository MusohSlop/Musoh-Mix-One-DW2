#include "219_devvif1.h"

void sceDevVif1PutErr(int interrupt, int miss1, int miss2)
{
	VIF1_ERR = interrupt | (miss1 << 1) | (miss2 << 2);
}
