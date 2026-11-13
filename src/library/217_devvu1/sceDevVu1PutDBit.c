#include "217_devvu1.h"
#include "ee_macros.h"

void sceDevVu1PutDBit(int bit)
{
	u_int fbrst;

	EE_CFC2_VI(fbrst, 28);
	if (bit == 1)
		fbrst |= 0x400;
	else
		fbrst &= ~0x400;
	EE_CTC2_VI(fbrst, 28);
}
