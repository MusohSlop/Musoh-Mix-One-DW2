#include "216_devvu0.h"
#include "ee_macros.h"

void sceDevVu0PutDBit(int bit)
{
	u_int fbrst;

	EE_CFC2_VI(fbrst, 28);
	if (bit == 1)
		fbrst |= 0x4;
	else
		fbrst &= ~0x4;
	EE_CTC2_VI(fbrst, 28);
}
