#include "216_devvu0.h"
#include "ee_macros.h"

int sceDevVu0GetCnd(sceDevVu0Cnd *cnd)
{
	u_int reg;

	if (sceDevVu0CheckBusy())
		return 0;
	EE_CFC2_VI(reg, 16);
	cnd->status = reg;
	EE_CFC2_VI(reg, 17);
	cnd->mac = reg;
	EE_CFC2_VI(reg, 18);
	cnd->clipping = reg;
	EE_CFC2_VI(reg, 20);
	cnd->r = reg;
	EE_CFC2_VI(reg, 21);
	cnd->i = reg;
	EE_CFC2_VI(reg, 22);
	cnd->q = reg;
	EE_CFC2_VI(reg, 0);
	cnd->vi[0] = reg;
	EE_CFC2_VI(reg, 1);
	cnd->vi[1] = reg;
	EE_CFC2_VI(reg, 2);
	cnd->vi[2] = reg;
	EE_CFC2_VI(reg, 3);
	cnd->vi[3] = reg;
	EE_CFC2_VI(reg, 4);
	cnd->vi[4] = reg;
	EE_CFC2_VI(reg, 5);
	cnd->vi[5] = reg;
	EE_CFC2_VI(reg, 6);
	cnd->vi[6] = reg;
	EE_CFC2_VI(reg, 7);
	cnd->vi[7] = reg;
	EE_CFC2_VI(reg, 8);
	cnd->vi[8] = reg;
	EE_CFC2_VI(reg, 9);
	cnd->vi[9] = reg;
	EE_CFC2_VI(reg, 10);
	cnd->vi[10] = reg;
	EE_CFC2_VI(reg, 11);
	cnd->vi[11] = reg;
	EE_CFC2_VI(reg, 12);
	cnd->vi[12] = reg;
	EE_CFC2_VI(reg, 13);
	cnd->vi[13] = reg;
	EE_CFC2_VI(reg, 14);
	cnd->vi[14] = reg;
	EE_CFC2_VI(reg, 15);
	cnd->vi[15] = reg;
	return 1;
}
