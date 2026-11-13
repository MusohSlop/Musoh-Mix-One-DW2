#include "217_devvu1.h"
#include "ee_macros.h"

int sceDevVu1Sync(void)
{
	u_int stat;
	int ret;

	EE_CFC2_VI(stat, 29);
	if (stat & 0x200)
		ret = 1;
	else if (stat & 0x400)
		ret = 2;
	else if (stat & 0x800)
		ret = 3;
	else if (stat & 0x100)
		ret = 4;
	else
		ret = 0;
	return ret;
}
