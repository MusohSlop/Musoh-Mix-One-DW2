#include "216_devvu0.h"
#include "ee_macros.h"

int sceDevVu0Sync(void)
{
	u_int stat;

	EE_CFC2_VI(stat, 29);

	if (stat & 0x2)
		return 1;
	if (stat & 0x4)
		return 2;
	if (stat & 0x8)
		return 3;
	return (stat & 0x1) << 2;
}
