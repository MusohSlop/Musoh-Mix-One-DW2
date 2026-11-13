#include "216_devvu0.h"
#include "ee_macros.h"

int sceDevVu0GetTBit(void)
{
	u_int fbrst;

	EE_CFC2_VI(fbrst, 28);
	return (fbrst >> 3) & 1;
}
