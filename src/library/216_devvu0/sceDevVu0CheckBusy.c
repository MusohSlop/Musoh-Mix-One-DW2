#include "216_devvu0.h"
#include "ee_macros.h"

int sceDevVu0CheckBusy(void)
{
	u_int stat;

	EE_CFC2_VI(stat, 29);
	return (stat & 0xf) == 1;
}
