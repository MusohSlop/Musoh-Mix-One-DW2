#include "216_devvu0.h"
#include "ee_macros.h"

int sceDevVu0GetDBit(void)
{
	u_int fbrst;

	EE_CFC2_VI(fbrst, 28);
	return (fbrst >> 2) & 1;
}
