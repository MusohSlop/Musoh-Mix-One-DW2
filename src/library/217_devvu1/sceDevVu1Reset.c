#include "217_devvu1.h"
#include "ee_macros.h"

void sceDevVu1Reset(void)
{
	u_int fbrst;

	EE_CFC2_VI(fbrst, 28);
	EE_CTC2_VI(fbrst | 0x200, 28);
}
