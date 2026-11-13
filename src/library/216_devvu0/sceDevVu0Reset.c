#include "216_devvu0.h"
#include "ee_macros.h"

void sceDevVu0Reset(void)
{
	u_int fbrst;

	EE_CFC2_VI(fbrst, 28);
	EE_CTC2_VI(fbrst | 0x2, 28);
}
