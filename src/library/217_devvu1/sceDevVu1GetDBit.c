#include "217_devvu1.h"
#include "ee_macros.h"

int sceDevVu1GetDBit(void)
{
	u_int fbrst;

	EE_CFC2_VI(fbrst, 28);
	return (fbrst >> 10) & 1;
}
