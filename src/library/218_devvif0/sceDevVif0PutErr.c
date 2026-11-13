#include "218_devvif0.h"

void sceDevVif0PutErr(int interrupt, int miss1, int miss2)
{
	VIF0_ERR = interrupt | (miss1 << 1) | (miss2 << 2);
}
